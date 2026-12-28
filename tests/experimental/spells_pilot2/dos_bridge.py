"""Test-only bridge. The typed DLL receives no guest RAM or machine registers."""
import ctypes as C
from dataclasses import dataclass
from pathlib import Path
import re

from fields import FIELDS, FRAME

U8, U16, U32 = C.c_uint8, C.c_uint16, C.c_uint32
OK, STOPPED, UNSUPPORTED = 0, 1, 2


class Ref(C.Structure):
    _fields_ = [("identity", U32)]


class Place(C.Structure):
    _fields_ = [("object", Ref), ("index", C.c_int32), ("field", C.c_int)]


class Cell(C.Structure):
    _fields_ = [("ref", Ref), ("word", U16), ("byte", U8), ("reserved", U8)]


class Request(C.Structure):
    _fields_ = [("subject", Ref), ("value", U16), ("amount", U16),
                ("key", U8), ("option_a", U8), ("option_b", U8),
                ("option_c", U8), ("option_d", U8), ("label", C.c_int)]


class Reply(C.Structure):
    _fields_ = [("subject", Ref), ("word", U16), ("byte", U8),
                ("matched", C.c_bool), ("carried", Request)]


ACCESS = C.CFUNCTYPE(C.c_bool, C.c_void_p, Place, C.POINTER(Cell), C.c_bool)
INVOKE = C.CFUNCTYPE(C.c_int, C.c_void_p, C.c_int, C.POINTER(Request), C.POINTER(Reply))
WALK = C.CFUNCTYPE(C.c_bool, C.c_void_p)


class Context(C.Structure):
    _fields_ = [("user", C.c_void_p), ("access", ACCESS), ("invoke", INVOKE),
                ("continue_walk", WALK), ("status", C.c_int)]


class Refused(RuntimeError):
    pass


def guard(test, label):
    if not test:
        raise Refused(label)


def clone(obj):
    return type(obj).from_buffer_copy(obj)


def encode(seg, off):
    return ((seg & 0xffff) << 16) | (off & 0xffff)


def split(ref):
    return ref >> 16, ref & 0xffff


def high(word):
    return word >> 8


def enum_names(header, typename):
    suffix = "} " + typename + ";"
    body = header.split(suffix, 1)[0].rsplit("typedef enum {", 1)[1]
    fields = re.findall(r"\bP2_[A-Z0-9_]+\b", body)
    guard(fields and len(fields) == len(set(fields)) and "=" not in body, "typed enum ABI")
    return tuple(f[3:] for f in fields)


HEADER = (Path(__file__).resolve().parents[3] / "src/experimental/spells_pilot2/spells.h").read_text()
FIELD = enum_names(HEADER, "P2Field")
SERVICE = enum_names(HEADER, "P2Service")
LABEL = enum_names(HEADER, "P2Label")

# (argument types, binding IDs) are intentionally separate from field
# addresses. For 025C and 2BC8 the retained ABI consists of unlabeled words.
ENTRY = {
    "p2_request_effect_if_not_up": ((Ref,), ("INPUT_MEMBER",)),
    "p2_silence_target": ((Ref,), ("INPUT_MEMBER",)),
    "p2_clear_if_damage_flag_0": ((U8,), ("DAMAGE_FLAGS",)),
    "p2_clear_if_damage_flag_1": ((U8,), ("DAMAGE_FLAGS",)),
    "p2_poison_mode_4": ((Ref,), ("INPUT_MEMBER",)),
    "p2_avoidance_for_link_kind": ((U16, U16), (14, 12)),
    "p2_rot_charisma_and_restage": ((Ref,), ("INPUT_MEMBER",)),
    "p2_scan_linked_strings": ((Ref,), ("INPUT_MEMBER",)),
    "p2_roll_paralysis": ((Ref,), ("INPUT_MEMBER",)),
    "p2_append_keyed_effect": ((U8, U16, U8, U8),
                               ("APPEND_INPUT_KEY", "APPEND_INPUT_WORD",
                                "APPEND_INPUT_BYTE_3", "APPEND_INPUT_BYTE_4")),
    "p2_spell_capacity_remaining": ((U8, U8, C.POINTER(U16)), (6, 8, "out16")),
    "p2_complete_memorization": ((Ref, Ref, C.POINTER(U8)), ("MEMO_MEMBER", "MEMO_FLAG", "out8")),
    "p2_invisibility_notice": ((U8,), ("CURRENT_SPELL",)),
    "p2_rolled_spell_notice": ((U8,), ("CURRENT_SPELL",)),
    "p2_spell_roll_value": ((U8, C.POINTER(U16)), ("VALUE_SPELL", "out16")),
    "p2_bestow_curse_notice": ((U8,), ("CURRENT_SPELL",)),
    "p2_resist_cold_notice": ((U8,), ("CURRENT_SPELL",)),
    "p2_ray_of_enfeeblement_notice": ((U8,), ("CURRENT_SPELL",)),
}


def configure(lib, entry):
    guard(re.search(r"\bbool " + re.escape(entry) + r"\(", HEADER), "not a declared typed entry")
    types, _ = ENTRY.get(entry, ((), ()))
    fn = getattr(lib, entry)
    fn.argtypes = [] if entry == "p2_shared_noop" else [C.POINTER(Context), *types]
    fn.restype = C.c_bool


@dataclass(frozen=True)
class Boundary:
    seg: int
    offset: int
    sp: int
    ss: int
    ds: int
    caller_cs: int
    return_ip: int
    target_cs: int
    bp: int
    pop_bytes: int
    pending: tuple
    ram: bytes


class Bridge:
    def __init__(self, runner, row, image, case, calls):
        self.runner = runner
        self.case = case
        self.row = row["id"].removeprefix("OVL_")
        guard(self.row in FRAME and self.row in FIELDS, "row outside field ABI grant")
        self.calls = calls
        self.ram, self.initial, self.return_pc = runner.entry(row, image, case)
        self.ds, self.ss, self.cs = (self.initial[r] for r in ("ds", "ss", "cs"))
        self.targets = {(x["seg"], x["off"]): (x["load"] if x["far"] else self.cs)
                        for x in row["calls"]}
        self.high = high(self.initial["ax"])
        self.sp = self.initial["sp"]
        self._stack(self.initial["bp"])
        self.bp = self.sp
        self.frame_size, self.exit_pop = FRAME[self.row]
        self.sp = (self.sp - self.frame_size) & 0xffff
        self.steps = []
        self.pending = []
        self.error = None
        self.stop = False
        self.returned = None
        self.result = None
        self.refs = {0}
        self.carry = None
        self.notice_ticket = None
        self.walks = 0
        self.service_calls = {}
        self.cb = ACCESS(self._access), INVOKE(self._invoke), WALK(self._walk)
        self.ctx = Context(None, *self.cb, OK)

    def address(self, seg, off):
        linear = self.runner.linear(seg, off)
        guard(0 <= linear < len(self.ram), "physical address outside bounded replay")
        return linear

    def fetch(self, seg, off, width=1):
        return int.from_bytes(bytes(self.ram[self.address(seg, off + n)]
                                    for n in range(width)), "little")

    def store(self, seg, off, width, value):
        where = tuple(self.address(seg, off + n) for n in range(width))
        data = value.to_bytes(width, "little")
        guard(len(set(where)) == width, "dirty scatter aliases itself")
        # Validate the complete leased range before the first dirty byte.
        for address, old, new in zip(where, (self.ram[a] for a in where), data, strict=True):
            if old != new:
                self.ram[address] = new

    def _stack(self, value):
        self.sp = (self.sp - 2) & 0xffff
        self.store(self.ss, self.sp, 2, value)

    def push(self, value):
        self._stack(value)
        self.pending.append(self.sp)

    def byte_arg(self, value):
        guard(0 <= value <= 255, "byte operand out of width")
        self.push((self.high << 8) | value)

    def word_arg(self, value):
        guard(0 <= value <= 65535, "word operand out of width")
        self.high = high(value)
        self.push(value)

    def pair(self, ref):
        seg, off = split(ref)
        self.push(seg)
        self.push(off)

    def pair_from(self, seg, off, expected=None):
        # The offset must not be sampled until the segment push is committed.
        part_seg = self.fetch(seg, off + 2, 2)
        self.push(part_seg)
        part_off = self.fetch(seg, off, 2)
        self.push(part_off)
        value = encode(part_seg, part_off)
        if expected is not None:
            guard(value == expected, "ordered reference differs from typed binding")
        return value

    def local_pair(self, offset):
        self.pair(encode(self.ss, self.bp + offset))

    def argument(self, offset, width):
        return self.fetch(self.ss, self.bp + offset, width)

    def local(self, offset, width=1):
        return self.fetch(self.ss, self.bp + offset, width)

    def remember(self, ref):
        self.refs.add(ref)
        return ref

    def field_address(self, name, obj, index, write=False):
        spec = FIELDS[self.row].get(name)
        guard(spec is not None, "field is not granted to this row")
        guard(("w" if write else "r") in spec.mode, "field access mode not granted")
        guard(spec.low <= index <= spec.high, "field index out of grant")
        off = spec.offset + spec.stride * index
        if spec.origin == "object":
            guard(obj in self.refs, "unbound object reference")
            seg, base = split(obj)
            return seg, (base + off) & 0xffff, spec.width
        guard(obj == 0, "object used for scalar binding")
        if spec.origin == "data":
            return self.ds, off, spec.width
        if spec.origin == "local":
            guard(-self.frame_size <= off < 0 and off + spec.width <= 0, "local exceeds grant")
        else:
            guard(6 <= off and off + spec.width <= 6 + self.exit_pop, "argument exceeds grant")
        return self.ss, (self.bp + off) & 0xffff, spec.width

    def value(self, name, obj=0, index=0):
        seg, off, width = self.field_address(name, obj, index)
        value = self.fetch(seg, off, width)
        return self.remember(value) if width == 4 else value

    def _read_effect(self, name, value):
        if self.row == "0038_2BC8" and name == "MEMBER_LINK":
            # The retained caller publishes a temporary pair before its nil test.
            self.store(self.ss, self.bp - 4, 4, value)
            seg, off = split(value)
            self.high = high(seg | off)
        if self.row == "006A_0B5B":
            if name == "BOOK_SLOT_STATE":
                self.high = 0
            elif name == "BOOK_INVENTORY_CURSOR":
                seg, off = split(value)
                self.high = high(seg | off)

    def _access(self, _user, place, data, write):
        if self.error or self.stop:
            return False
        try:
            guard(0 <= place.field < len(FIELD), "unknown declared object field")
            name = FIELD[place.field]
            seg, off, width = self.field_address(name, place.object.identity, place.index, write)
            cell = data.contents
            candidates = {1: cell.byte, 2: cell.word, 4: cell.ref.identity}
            guard(cell.reserved == 0 and all(v == 0 for k, v in candidates.items() if k != width),
                  "dirty data outside declared field width")
            if write:
                value = candidates[width]
                if width == 4:
                    guard(value in self.refs, "write of unbound reference")
                if self.row == "009E_0E52" and name in ("EFFECT_KEY", "EFFECT_WORD", "EFFECT_BYTE_3", "EFFECT_BYTE_4"):
                    arg = name.removeprefix("EFFECT_")
                    guard(value == self.value("APPEND_INPUT_" + arg), "append scalar argument changed")
                self.store(seg, off, width, value)
            else:
                guard(not candidates[width], "nonempty gather destination")
                value = self.fetch(seg, off, width)
                if width == 1:
                    cell.byte = value
                elif width == 2:
                    cell.word = value
                else:
                    cell.ref = Ref(self.remember(value))
                self._read_effect(name, value)
            return True
        except Exception as exc:
            self.error = str(exc) if isinstance(exc, Refused) else type(exc).__name__
            return False

    def _invoke(self, _user, service, request, reply):
        if self.error or self.stop:
            return UNSUPPORTED
        try:
            from services import invoke
            guard(0 <= service < len(SERVICE), "unknown semantic service")
            request, output = clone(request.contents), Reply()
            guard(0 <= request.label < len(LABEL), "unknown semantic label")
            name = SERVICE[service]
            self.service_calls[name] = self.service_calls.get(name, 0) + 1
            invoke(self, name, LABEL[request.label], request, output)
            reply[0] = output
            return STOPPED if self.stop else OK
        except Exception as exc:
            self.error = str(exc) if isinstance(exc, Refused) else type(exc).__name__
            return UNSUPPORTED

    def _walk(self, _user):
        self.walks += 1
        if self.walks > self.runner.INSTRUCTION_LIMIT:
            self.error = "typed walk limit"
        return not self.error and not self.stop

    def call(self, seg, off, pop, ret):
        guard(not self.stop and not self.error, "helper after terminal boundary")
        guard(self.calls.get((seg, off)) == pop, "helper target/pop not in locked ABI")
        guard(len(self.pending) >= pop // 2, "helper consumes unowned arguments")
        guard(self.pending == [((self.sp + 2*i) & 0xffff)
                               for i in range(len(self.pending) - 1, -1, -1)],
              "pending arguments are not the materialized sequence")
        target_cs = self.targets[seg, off]
        if seg:
            guard(self.fetch(self.cs, ret - 2, 2) == target_cs, "loaded helper segment changed")
        self._stack(self.cs)
        self._stack(ret)
        b = Boundary(seg, off, self.sp, self.ss, self.ds, self.cs, ret, target_cs, self.bp,
                     pop, tuple(self.pending), bytes(self.ram))
        self.steps.append(b)
        ordinal = len(self.steps)
        guard(ordinal <= 4096, "bridge helper limit")
        if ordinal == self.case["stop"]:
            self.stop = True
            return None
        state = dict(self.initial, sp=self.sp)
        self.runner.stub(self.case, ordinal, self.ram, state, pop, "far")
        guard(state["ip"] == ret and state["cs"] == self.cs, "helper nonlocal transfer")
        self.sp = state["sp"]
        self.high = high(state["ax"])
        if pop:
            del self.pending[-(pop // 2):]
        return state

    def run(self, lib, entry):
        types, sources = ENTRY.get(entry, ((), ()))
        values, result = [], None
        for ty, source in zip(types, sources, strict=True):
            if source in ("out8", "out16"):
                result = U8() if source == "out8" else U16()
                values.append(C.byref(result))
            elif isinstance(source, int):
                values.append(self.argument(source, C.sizeof(ty)))
            else:
                v = self.value(source)
                values.append(Ref(v) if ty is Ref else v)
        fn = getattr(lib, entry)
        ok = fn() if entry == "p2_shared_noop" else fn(C.byref(self.ctx), *values)
        if self.error:
            return 1
        if not ok:
            if self.ctx.status == STOPPED and self.stop:
                return 2
            self.error = "typed body did not complete or stop consistently"
            return 1
        if self.ctx.status != OK or self.stop:
            self.error = "typed body returned after terminal boundary"
            return 1
        if result is not None:
            self.result = (8 if isinstance(result, U8) else 16, result.value)
            if self.row == "0086_07D6":
                self.store(self.ss, self.bp - 4, 2, result.value)
                self.store(self.ss, self.bp - 2, 2, result.value)
        # No-frame bodies must consume their own pending arguments before POP BP.
        guard(self.frame_size or not self.pending, "live arguments at frameless return")
        end_bp = self.local(0, 2)
        end_ip, end_cs = self.local(2, 2), self.local(4, 2)
        guard(self.runner.linear(end_cs, end_ip) == self.return_pc, "unexpected return target")
        self.returned = dict(bp=end_bp, ip=end_ip, cs=end_cs, ss=self.ss,
                             ds=self.ds, sp=(self.bp + 6 + self.exit_pop) & 0xffff)
        return 0

    def masked_bytes(self):
        return 0

    def compare(self, status, other):
        want_status, events, regs, ram = other
        if status != want_status:
            return "status"
        if len(self.steps) != len(events):
            return "ordered helper length"
        for i, (mine, ref) in enumerate(zip(self.steps, events, strict=True), 1):
            seg, off, state, memory, kind, pop, size = ref
            if (mine.seg, mine.offset, mine.pop_bytes) != (seg, off, pop) or kind != "far" or size != 0:
                return f"helper target/kind/pop {i}"
            if (mine.target_cs, mine.offset) != (state["cs"], state["ip"]):
                return f"helper entry binding {i}"
            if (mine.sp, mine.ss, mine.ds, mine.bp) != (state["sp"], state["ss"], state["ds"], state["bp"]):
                return f"helper frame {i}"
            ret_ip = self.runner.word(memory, mine.ss, mine.sp)
            ret_cs = self.runner.word(memory, mine.ss, (mine.sp + 2) & 0xffff)
            if ret_ip != mine.return_ip or ret_cs != mine.caller_cs:
                return f"helper return binding {i}"
            for off in mine.pending:
                addresses = self.address(mine.ss, off), self.address(mine.ss, off + 1)
                if any(mine.ram[a] != memory[a] for a in addresses):
                    return f"pending argument {i}"
            if mine.ram != memory:
                return f"external RAM at helper {i}"
        if self.ram != ram:
            return "external RAM at exit"
        if self.returned is not None and any(regs[k] != v for k, v in self.returned.items()):
            return "return binding"
        if self.result is not None:
            bits, result = self.result
            if result != regs["ax"] & ((1 << bits) - 1):
                return "typed return value"
        return None
