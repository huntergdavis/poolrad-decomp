"""Instructions that can never run: the named list and the proof of each entry.

check_dos16_handlers.py demands that cases run every instruction of a routine. An
entry in dos16_unreachable.json takes one address out of that demand, and only
when prove() below succeeds on the original bytes in the same run:

  * the entry names the routine's SHA-256 and the instruction's bytes;
  * walking every path from the routine's start, and on from every call it gets to,
    no path gets to the address (walk()). A call that no path reaches never runs,
    so nothing returns behind it;
  * the same holds when the walk also starts, with every value and flag unknown,
    at each instruction of the routine that the unit names (words_inside()): its
    address stands as a word or as the byte of a push imm8, where a push / ret or
    a table could go, or bytes outside the routine, walked or not, form a near
    jump or call to it (jumped_to());
  * nothing found in the rest of the unit leads into it (outside_references()).
    Where that cannot follow a path it refuses; it does not model more.
    docs/re/RES_00BA_2B5E_CPU.md lists what is checked and what is assumed.

The proof is made for the pinned file (GAME.OVR SHA-256 872964a3...; the checker
refuses any other). It leaves open: jumps into the middle of an instruction;
targets that are calculated and stand as a word nowhere in the unit (words in
the data segment or in other units are not looked at), a calculated jump into a
string or read of a displacement's bytes included; and jumps in bytes that the
walk does not reach, to the middle of an instruction.

The walk knows very little, on purpose. It follows the values of 8- and 16-bit
registers and of [bp+d] words and bytes, and only through cmp, a conditional
jump, jmp, mov al,imm and and al,imm (and, for SAME_BYTE, through its two les
and its two reads of a byte). Any other
instruction, every call and every store included, makes every value unknown
again. An unknown value is every value. So it proves short guards such as "0 > a
byte" and "a word cannot be > 0 after it was found <= 0 with no store between",
and refuses everything it does not follow.

Five facts, each with its reason. Three of them rest on an assumption; an entry
lists the numbers of those its proof needs ("assumptions": [1, 2]) and prove()
finds them by trying without each:
  * a far call or jump into a resident segment (RESIDENT_SEGMENTS) does not
    enter the unit: those paragraphs hold the resident program's code, so the
    offset is an address there, and the unit is still entered only through its
    stubs, a call back from resident code included. A transfer to any other
    segment, an overlay stub segment too, is judged by its offset as before;
  * and al,imm leaves in AL only the bits of imm;
  * assumption 1: the two bytes of a near jump's or call's 16-bit displacement
    name no address, they say how far the instruction goes from itself
    (displacements()). Only where the unit keeps CS as compiled code does
    (cs_stays_put()), so that no code can read them through it, and no word or
    pushed byte names them. Assumed: no code calculates their address
    otherwise;
  * assumption 2: a string constant's bytes form no jump, they are text
    (strings()). Only the literal's length byte and characters, all printable;
    only when walked code passes its address once, straight to 0AF8:0B0B or
    0AF8:0B98, and nothing keeps it after the call, in DI or in SI
    (kept_nowhere(): after 0B0B, which leaves SI behind the literal, a called
    routine is taken not to hand SI back);
    and only when nothing decoded leads into the text: it lies behind a return,
    a jmp or another such text that is kept, no walked code runs it, no word or
    pushed byte names a position in it, and no jump or call goes into it that
    bytes form which neither walked code nor such a text holds.
    Assumed: no code calculates a way into it;
  * none of the three assumptions is used for a unit whose walked code has a 66h
    or 67h prefix (of_8086()): the program is 8086 code;
  * assumption 3, for OVL_0077_1CEE only: neither the byte nor the argument
    [bp+6] changes between +1D1D and +1D27. The byte es:[di+2Eh] that the cmp
    at +1D1D reads is the one the cmp at +1D27 reads, through the jne at +1D22
    and the second "les di,[bp+6]" at +1D24, which loads the pointer again.
    SAME_BYTE names these instructions and the les before them by address and
    bytes; with any other instruction, order or way in, nothing is carried over.
    Assumed: no interrupt handler and no device writes either of the two.
"""
import functools
from hashlib import sha256
import json
from pathlib import Path
import re

if not __debug__:
    raise SystemExit("dos16_unreachable.py needs assertions: run Python without -O")     # -O strips every assert, and so every check

LIST = Path(__file__).with_name("dos16_unreachable.json")
KEYS = {"routine", "address", "bytes", "routine_sha256", "proof", "reason"}
# What a proof may rest on; an entry that rests on any lists their numbers under "assumptions".
ASSUMPTIONS = {1: "no code calculates the address of a jump's displacement bytes",
               2: "no code calculates a way into a string constant",
               3: "neither the byte nor the argument [bp+6] changes between +1D1D and +1D27"}
# Assumption 3 is allowed for one row and these instructions only (VP rulings of 2026-12-26): the first load of the
# pointer, the first read, the jne, the second load and the second read, each by address and bytes.
SAME_BYTE = {"OVL_0077_1CEE": ((0x1D1A, "c47e06"), (0x1D1D, "26807d2e49"), (0x1D22, "750a"), (0x1D24, "c47e06"),
                               (0x1D27, "26807d2e1c"))}
LOADED_HERE = ("the first load", 0, None)       # in a state: ES:DI is what the first load of SAME_BYTE put there
FAR_BYTE = ("the byte read", 8, None)           # and the byte es:[di+n] that the reads compare
KIND = "guard-values"
PROLOGUE = b"\x55\x89\xe5"
JCC = ("jo", "jno", "jb", "jae", "je", "jne", "jbe", "ja", "js", "jns", "jp", "jnp", "jl", "jge", "jle", "jg")
LOOPS = ("loop", "loope", "loopne", "jcxz")
RETURNS = ("ret", "retf", "iret")
CALLS = ("call", "lcall", "int", "int1", "int3", "into")
LATER = ("iretd", "syscall", "sysenter", "sysret", "sysexit", "xbegin")     # they leave; the walk knows no way how
PREFIXES = bytes.fromhex("262e363e64656667f0f2f3")
# Paragraphs of the unpacked START.EXE that hold resident code and that the rows proved here call. No far transfer
# that the unit's walked code makes into one lands on an overlay stub (test_dos16_unreachable.py, owner's files).
RESIDENT_SEGMENTS = (0x00BA, 0x08AE, 0x0AF8)
# lcall 0AF8:0B0B and 0AF8:0B98, the runtime's string routines that the texts of the rows proved here are passed to.
STRING_ROUTINES = (bytes.fromhex("9a0b0bf80a"), bytes.fromhex("9a980bf80a"))
MOST_PAIRS = 1 << 16          # more combinations than this and a jump may go either way


def need(condition, *message):
    """An assert that python -O does not remove."""
    if not condition:
        raise AssertionError(message)


def load_list(rows, path=None):
    """{routine: [entries]}. An entry for a routine that no checker runs would never be proved."""
    entries = json.loads(Path(path or LIST).read_text())
    need(isinstance(entries, list), "the list must be a JSON array")
    listed, seen = {}, set()
    for e in entries:
        need(isinstance(e, dict) and set(e) - {"assumptions"} == KEYS
             and all(isinstance(e[k], str) and e[k] for k in KEYS), "an entry has exactly these text fields", sorted(KEYS), e)
        if "assumptions" in e:
            numbers = e["assumptions"]
            need(isinstance(numbers, list) and numbers and all(type(n) is int and n in ASSUMPTIONS for n in numbers)
                 and numbers == sorted(set(numbers)), "assumptions are numbers of ASSUMPTIONS, sorted; none: no key", e)
        need(e["routine"] in rows, "entry for a routine that this checker does not run", e["routine"])
        need(e["proof"] == KIND, "unknown kind of proof", e["proof"])
        key = e["routine"], int(e["address"], 16)
        need(key not in seen, "entry listed twice", e["routine"], e["address"])
        seen.add(key)
        listed.setdefault(e["routine"], []).append(e)
    return listed


def decoder():
    from capstone import Cs, CS_ARCH_X86, CS_MODE_16
    cs = Cs(CS_ARCH_X86, CS_MODE_16)
    cs.detail = True
    return cs


def taken(mnemonic, a, b, bits):
    """Whether the jump is taken after cmp a, b."""
    sign, mask = 1 << (bits - 1), (1 << bits) - 1
    r = (a - b) & mask
    signed_a, signed_b = a - ((a & sign) << 1), b - ((b & sign) << 1)
    flag = {"o": not -sign <= signed_a - signed_b < sign, "b": a < b, "e": a == b, "be": a <= b,
            "s": bool(r & sign), "p": bin(r & 0xFF).count("1") % 2 == 0, "l": signed_a < signed_b,
            "le": signed_a <= signed_b}
    opposite = {"ae": "b", "ne": "e", "a": "be", "ge": "l", "g": "le"}
    name = mnemonic[1:]
    if name in flag:
        return flag[name]
    if name in opposite:
        return not flag[opposite[name]]
    return not flag[name[1:]]      # jno, jns, jnp


@functools.lru_cache(2)
def every(bits):
    return frozenset(range(1 << bits))


def operand(insn, op):
    """A name for what a cmp reads; ("any", bits) is a place the walk does not follow."""
    from capstone import x86
    bits = op.size * 8
    need(bits in (8, 16), "compare that is not 8 or 16 bits", hex(insn.address))
    if op.type == x86.X86_OP_IMM:
        return "imm", bits, op.imm & ((1 << bits) - 1)
    if op.type == x86.X86_OP_REG:
        return "reg", bits, insn.reg_name(op.reg)
    m = op.mem
    if m.base == x86.X86_REG_BP and not m.index and not m.segment:
        return "bp", bits, m.disp
    return "any", bits, None


def values_of(state, name):
    kind, bits, what = name
    if kind == "imm":
        return frozenset((what,))
    return state.get(name, every(bits))


@functools.lru_cache(64)
def split(mnemonic, lefts, rights, bits, wanted):
    """Of all combinations, those for which the jump is (wanted) or is not taken: each side's values, and how many."""
    a_out, b_out, count = set(), set(), 0
    for a in lefts:
        for b in rights:
            if taken(mnemonic, a, b, bits) is wanted:
                a_out.add(a)
                b_out.add(b)
                count += 1
    return frozenset(a_out), frozenset(b_out), count


def join(old, new):
    """What is true on both ways in: a place keeps the union of its values, else it is unknown."""
    values = {k: old[0][k] | new[0][k] for k in old[0].keys() & new[0].keys()}
    return values, old[1] if old[1] == new[1] else None


def loads_al(insn):
    """mov al,imm: the one load the walk follows."""
    from capstone import x86
    return (insn.mnemonic == "mov" and insn.operands[1].type == x86.X86_OP_IMM
            and insn.op_str.startswith("al, "))


def masks_al(insn):
    """and al,imm."""
    from capstone import x86
    return (insn.mnemonic == "and" and insn.operands[1].type == x86.X86_OP_IMM
            and insn.op_str.startswith("al, "))


def after_al(values, al):
    """What is known after an instruction that set AL and nothing else of AX."""
    kept = {k: v for k, v in values.items() if k not in (("reg", 8, "ah"), ("reg", 16, "ax"))}
    kept[("reg", 8, "al")] = al
    return kept


def walk(body, start, elsewhere=(), guard=None):
    """{address: state before it} for every instruction that some path may reach, and the decode.

    A state is (values of followed places, the two operands of the cmp that set the flags).
    """
    insns = {i.address: i for i in decoder().disasm(body, start)}
    first_load = first = kept_jcc = second_load = second = None
    if guard and all(a in insns and bytes(insns[a].bytes).hex() == b for a, b in guard) \
            and all(guard[n][0] + len(guard[n][1]) // 2 == guard[n + 1][0] for n in range(len(guard) - 1)):
        first_load, first, kept_jcc, second_load, second = (a for a, _ in guard)
    end = start + len(body)
    need(insns and sum(i.size for i in insns.values()) == len(body), "the routine does not decode")
    order = list(insns)
    returns = [a for a in order if insns[a].mnemonic in RETURNS]
    need(returns == [order[-1]] and len(order) > 1 and insns[order[-2]].mnemonic == "pop"
         and insns[order[-2]].op_str == "bp",
         "the only return must be the last instruction, after pop bp", [hex(a) for a in returns])

    def target(i):
        need(i.op_str.startswith("0x") or i.op_str.isdigit(), "indirect jump or call", hex(i.address), i.op_str)
        return int(i.op_str, 0) & 0xFFFF

    unknown = ({}, None)
    for a, i in insns.items():
        m = i.mnemonic
        word = m.split()[-1]
        need(word not in LATER, "instruction of a later processor that moves control", hex(a), m)
        need(word == m or not (word.startswith("j") or word in LOOPS + RETURNS + CALLS + ("ljmp",)),
             "jump, call or return with a prefix", hex(a), m)
        need(m != "ljmp", "far jump", hex(a))
        need(not m.startswith("j") or m == "jmp" or m in JCC + LOOPS, "jump the walk does not know", hex(a), m)
        if m == "lcall":
            need("[" not in i.op_str, "indirect jump or call", hex(a), i.op_str)
        elif m.startswith("j") or m in LOOPS or m == "call":
            target(i)

    states, work = {}, []

    def reach(address, state, keeps_byte=False):
        need(address in insns, "a path leaves the routine or enters an instruction", hex(address))
        if not keeps_byte:
            state = ({k: v for k, v in state[0].items() if k not in (LOADED_HERE, FAR_BYTE)}, state[1])
        new = state if address not in states else join(states[address], state)
        if states.get(address) != new:
            states[address] = new
            work.append(address)

    for root in (start, *elsewhere):
        reach(root, unknown)
    while work:
        a = work.pop()
        i, (values, flags) = insns[a], states[a]
        m, after = i.mnemonic, a + insns[a].size
        if m in RETURNS:
            continue
        if a == first_load:
            reach(after, ({LOADED_HERE: frozenset((1,))}, None), keeps_byte=True)
        elif a in (first, second) and LOADED_HERE in values:        # a read of the byte through that pointer
            left, right = (operand(i, op) if n else FAR_BYTE for n, op in enumerate(i.operands))
            if a == first:
                values = {k: v for k, v in values.items() if k != FAR_BYTE}
            reach(after, (values, (left, right)), keeps_byte=True)
        elif a == second_load and LOADED_HERE in values:
            # ES:DI as before; the values hold the marker and the byte, no register. The flags go: a load leaves no
            # compare's flags behind here.
            reach(after, (values, None), keeps_byte=True)
        elif m == "jmp":
            reach(target(i), (values, flags))
        elif m in JCC:
            jump = target(i)
            for wanted, way in ((True, jump), (False, after)):
                state = edge(m, values, flags, wanted)
                if state is not None:
                    reach(way, state, keeps_byte=a == kept_jcc and way == after)
        elif m in LOOPS:
            reach(target(i), unknown)
            reach(after, unknown)
        elif m == "cmp":
            reach(after, (values, tuple(operand(i, op) for op in i.operands)))
        elif m == "call" and start < target(i) < end:       # a call into the routine itself
            reach(target(i), unknown)
            reach(after, unknown)
        elif loads_al(i):
            reach(after, (after_al(values, frozenset((i.operands[1].imm & 0xFF,))), None))
        elif masks_al(i):
            mask = i.operands[1].imm & 0xFF
            al = frozenset(v & mask for v in values.get(("reg", 8, "al"), every(8)))
            reach(after, (after_al(values, al), None))          # AND sets the flags itself: no compare's any more
        else:                      # anything else, stores and calls included
            reach(after, unknown)
    return states, insns


def edge(mnemonic, values, flags, wanted):
    """The state on one side of a conditional jump, or None when no value takes that side."""
    if flags is None:
        return values, flags
    left, right = flags
    lefts, rights = values_of(values, left), values_of(values, right)
    if len(lefts) * len(rights) > MOST_PAIRS:
        return values, flags
    a_out, b_out, _ = split(mnemonic, lefts, rights, left[1], wanted)
    if not a_out:
        return None
    narrowed = dict(values)
    for name, found in ((left, a_out), (right, b_out)):
        if name[0] in ("reg", "bp") or name == FAR_BYTE:
            narrowed[name] = found
    return narrowed, flags


def ways_in(insns, address):
    """The instructions that name the address as a next one."""
    out = []
    for a, i in insns.items():
        m = i.mnemonic
        jumps = (m == "jmp" or m in JCC or m in LOOPS) and int(i.op_str, 0) & 0xFFFF == address
        if jumps or a + i.size == address and m not in RETURNS + ("jmp",):
            out.append(a)
    return out


def why_not(states, insns, address):
    """What keeps every way in shut, then every compare and jump that the answer rests on."""
    shut = []
    for a in ways_in(insns, address):
        need(a not in states or insns[a].mnemonic in JCC, "unexplained way in", hex(a))
        shut.append("%#x %s %s" % (a, insns[a].mnemonic, "never goes there" if a in states else "is never reached"))
    lines = ["; ".join(shut) or "no instruction leads to it"]
    seen, todo = set(), [address]
    while todo:                       # back through the instructions that keep what is known
        for a in ways_in(insns, todo.pop()):
            i = insns[a]
            keeps = i.mnemonic in JCC + ("jmp", "cmp", "les") or loads_al(i) or masks_al(i)
            if a in states and a not in seen and keeps:
                seen.add(a)
                todo.append(a)
    for a in sorted(seen):
        values, flags = states[a]
        if insns[a].mnemonic in JCC and flags is not None:
            left, right = flags
            lefts, rights = values_of(values, left), values_of(values, right)
            total = len(lefts) * len(rights)
            if total <= MOST_PAIRS:
                jumps = split(insns[a].mnemonic, lefts, rights, left[1], True)[2]
                lines.append("  %#x %s after cmp: %d x %d = %d combinations, %d jump, %d do not" % (
                    a, insns[a].mnemonic, len(lefts), len(rights), total, jumps, total - jumps))
    return lines


def routine_start(code, word):
    """The routine a stub word leads to; five stub words hold the start plus 800h."""
    for start in (word, word - 0x800):
        if start >= 0 and code[start:start + 3] == PROLOGUE:
            return start
    return word


def outside_references(code, start, end, address, stub_entries, insns, text=(), jumps=()):
    """Fail if the rest of the overlay unit leads into the routine past its first instruction.

    code is the whole unit, stub_entries its overlay stub words (tools/overlay
    overlay_inventory.find_units), insns the routine's decode (walk()), text the
    string constants (strings()) and jumps the displacement positions
    (displacements()). Where the code cannot be followed this refuses.
    """
    entries = [routine_start(code, w) for w in stub_entries]
    for e in entries + list(stub_entries):
        need(not start < e < end, "an overlay stub enters the routine", hex(e))
    for w in stub_entries:                       # a stub word may hold the start plus 800h
        need(code[w:w + 3] == PROLOGUE or not start < w - 0x800 < end,
             "a stub word is an address inside the routine plus 800h", hex(w))

    def inside(t, where):
        need(not start < t < end, "code outside the routine leads into it", "from %#x to %#x" % (where, t))

    cs = decoder()
    work = entries + [m.start() for m in re.finditer(re.escape(PROLOGUE), code)]
    # the routine's own near helpers, which need no prologue
    work += [int(i.op_str, 0) & 0xFFFF for i in insns.values() if i.mnemonic == "call"]
    work = [a for a in work if not start <= a < end]
    seen = set()
    while work:                                  # follow the code from every start outside
        a = work.pop()
        while a not in seen and not start <= a < end:
            need(0 <= a < len(code), "a path outside the routine leaves the unit", hex(a))
            seen.add(a)
            i = next(cs.disasm(code[a:a + 16], a, 1), None)
            need(i is not None, "code outside the routine does not decode", hex(a))
            m, after = i.mnemonic.split()[-1], a + i.size      # without a prefix
            if m in RETURNS:
                break
            if m in ("lcall", "ljmp"):
                need("[" not in i.op_str, "far transfer through memory in the unit", hex(a))
                segment, offset = (int(x, 0) & 0xFFFF for x in re.split("[:,]", i.op_str))  # "seg, off" or "seg:off"
                need(segment in RESIDENT_SEGMENTS or not start < offset < end,
                     "a far transfer names an offset inside the routine", hex(a))
            if m.startswith("j") or m in LOOPS or m == "call":
                need(i.op_str.startswith("0x") or i.op_str.isdigit(), "indirect jump or call in the unit", hex(a))
                t = int(i.op_str, 0) & 0xFFFF
                inside(t, a)
                work.append(t)
            if m in ("jmp", "ljmp"):
                break
            inside(after, a)
            a = after

    # Without trusting the decode above: no bytes outside the routine form a near
    # jump or call to the address, and no word in the unit holds it (a table).
    for p, t in jumped_to(code, start, end, text):
        need(t != address, "bytes outside the routine may jump to the address", hex(p))
    word = address.to_bytes(2, "little")
    at = next((p for p in range(len(code) - 1) if code[p:p + 2] == word and p not in jumps), None)
    need(at is None, "a word in the unit holds the address", hex(at or 0))


def code_outside(code, start, end, stub_entries, insns):
    """{address: instruction}: what outside_references() follows, without its refusals (prove() calls that too).
    With the routine's own instructions this is the code the two facts about bytes are read from."""
    cs = decoder()
    work = [routine_start(code, w) for w in stub_entries] + [m.start() for m in re.finditer(re.escape(PROLOGUE), code)]
    work += [int(i.op_str, 0) & 0xFFFF for i in insns.values() if i.mnemonic == "call"]
    seen = {}
    while work:
        a = work.pop()
        while 0 <= a < len(code) and a not in seen and not start <= a < end:
            i = next(cs.disasm(code[a:a + 16], a, 1), None)
            if i is None:
                break
            seen[a] = i
            m = i.mnemonic.split()[-1]
            if m in RETURNS:
                break
            if (m.startswith("j") or m in LOOPS or m == "call") and (i.op_str.startswith("0x") or i.op_str.isdigit()):
                work.append(int(i.op_str, 0) & 0xFFFF)
            if m in ("jmp", "ljmp"):
                break
            a += i.size
    return seen


def named_positions(code, but=()):
    """Every value the unit holds as a word (not at a position in but) or as the byte of a push imm8."""
    named = {int.from_bytes(code[p:p + 2], "little") for p in range(len(code) - 1) if p not in but}
    return named | {(code[p + 1] - ((code[p + 1] & 0x80) << 1)) & 0xFFFF
                    for p in range(len(code) - 1) if code[p] == 0x6A}


def of_8086(walked):
    """No walked instruction has a 66h or 67h prefix. The program is 8086 code; with one, the three facts that
    rest on an assumption are off."""
    return not any(set(i.prefix) & {0x66, 0x67} for i in walked.values())


def procedure(code, walked, start):
    """{address: instruction} of one procedure from its start: straight on and through its jumps, to its returns."""
    cs, seen, todo = decoder(), {}, [start]
    while todo:
        a = todo.pop()
        while 0 <= a < len(code) and a not in seen:
            i = walked.get(a) or next(cs.disasm(code[a:a + 16], a, 1), None)
            if i is None:
                break
            seen[a] = i
            m = i.mnemonic.split()[-1]
            if m in RETURNS:
                break
            if (m.startswith("j") or m in LOOPS) and (i.op_str.startswith("0x") or i.op_str.isdigit()):
                todo.append(int(i.op_str, 0) & 0xFFFF)
            if m in ("jmp", "ljmp"):
                break
            a += i.size
    return seen


# What stands between "push cs / push di" and its far call in compiled code: more arguments, nothing that pops.
ARGUMENTS = {"push", "mov", "lea", "les", "cwde", "cbw", "shl", "add", "xor"}


def odd_pop(inside):
    """Whether a procedure has a pop that compiled code does not have: any pop but "pop bp / ret" and a pop whose
    register is at once the source of an add or sub, with a push before it in the same straight line."""
    targets = {int(j.op_str, 0) & 0xFFFF for j in inside.values()
               if (j.mnemonic.startswith("j") or j.mnemonic in LOOPS) and (j.op_str.startswith("0x") or j.op_str.isdigit())}
    pushed, last = 0, None
    for a in sorted(inside):
        j = inside[a]
        if a in targets or a != last:
            pushed = 0
        m, after = j.mnemonic, inside.get(a + j.size)
        if m.startswith("push"):
            pushed += 1
        elif m.startswith("pop") and not (j.op_str == "bp" and after is not None and after.mnemonic in ("ret", "retf")):
            used = after is not None and after.mnemonic in ("add", "sub") and after.op_str.endswith(", " + j.op_str)
            if m != "pop" or pushed < 1 or not used or after.op_str == "%s, %s" % (j.op_str, j.op_str):
                return True
            pushed -= 1
        last = None if m.startswith("j") or m in RETURNS else a + j.size
    return False


def cs_stays_put(code, walked, stub_entries=()):
    """Whether the unit's code can use CS only as compiled code does, so that no register gets it:
      * nothing is read or written through CS, and CS is never moved;
      * "push cs" is either "mov di,imm / push cs / push di / more arguments / lcall", or a near call of a
        procedure of this unit that has a frame and leaves by retf only; a procedure that bytes anywhere in the
        unit call that way leaves by retf only too;
      * every stub leads to a procedure with a frame;
      * no procedure takes a return segment off the stack: none has a pop that compiled code does not have
        (odd_pop()) or reads SS:[reg+2..5]; one that leaves by retf does not read [bp+2..5] either, and copies
        SP and BP nowhere.
    What a called routine removes from the stack is not followed."""
    from capstone import x86
    cs = decoder()

    def framed(a):
        return code[a:a + 3] == PROLOGUE

    for a, i in walked.items():
        m = i.mnemonic
        if m == "mov" and i.op_str.endswith(", cs"):
            return False
        if 0x2E in i.prefix and m.split()[-1] not in LOOPS + JCC:       # the only way to a CS operand
            return False
        if bytes(i.bytes) != b"\x0e":
            continue
        if code[a + 1:a + 2] == b"\x57":
            if a - 3 not in walked or code[a - 3:a - 2] != b"\xbf":
                return False
            b = a + 2
            while True:
                j = next(cs.disasm(code[b:b + 16], b, 1), None)
                if j is None or j.mnemonic != "lcall" and (j.mnemonic not in ARGUMENTS or
                                                           re.search(r"\bsp\b", j.op_str)):
                    return False
                if j.mnemonic == "lcall":
                    if "[" in j.op_str:
                        return False
                    break
                b += j.size
        elif code[a + 1:a + 2] == b"\xe8":
            t = (a + 4 + int.from_bytes(code[a + 2:a + 4], "little")) & 0xFFFF
            if not framed(t):               # that it returns far is asked of every such call, below
                return False
        else:
            return False
    for at in (m.start() for m in re.finditer(b"\\x0e\\xe8", code)):       # walked or not: nobody else looks at these
        t = (at + 4 + int.from_bytes(code[at + 2:at + 4], "little")) & 0xFFFF
        if framed(t) and any(j.mnemonic.split()[-1] in RETURNS and j.mnemonic != "retf"
                             for j in procedure(code, walked, t).values()):
            return False
    if not all(framed(routine_start(code, w)) for w in stub_entries):
        return False
    for start in (m.start() for m in re.finditer(re.escape(PROLOGUE), code)):
        inside = procedure(code, walked, start)
        if odd_pop(inside):
            return False
        far = any(j.mnemonic == "retf" for j in inside.values())
        for j in inside.values():
            for op in j.operands:
                if op.type == x86.X86_OP_MEM and 2 <= op.mem.disp < 6 and (
                        op.mem.segment == x86.X86_REG_SS or far and op.mem.base == x86.X86_REG_BP):
                    return False
            m, text = j.mnemonic, re.sub(r"\[[^]]*\]", "", j.op_str)
            if far and re.search(r"\b(sp|bp)\b", text) and not (
                    (m, text) in (("push", "bp"), ("pop", "bp"), ("mov", "bp, sp"), ("mov", "sp, bp"))
                    or m in ("add", "sub") and text.startswith("sp, ")):
                return False
    return True


def displacements(code, walked, stub_entries=()):
    """The positions p whose two bytes are the 16-bit displacement of a walked near jump or call, and nothing else:
    no walked instruction decodes these bytes otherwise, and none can read them as data: the unit keeps CS where
    compiled code has it (cs_stays_put), and no word or pushed byte names them."""
    if not of_8086(walked) or not cs_stays_put(code, walked, stub_entries):
        return set()
    owners, taken_as, data = {}, {}, named_positions(code)
    for a, i in walked.items():
        raw = bytes(i.bytes)
        place = (a + 1 if raw[:1] in (b"\xe8", b"\xe9") and len(raw) == 3 else
                 a + 2 if raw[:1] == b"\x0f" and 0x80 <= raw[1] <= 0x8F and len(raw) == 4 else None)
        if place is not None:
            owners[place] = a
        for k in range(i.size):
            taken_as.setdefault(a + k, set()).add(a)
    return {p for p, a in owners.items()
            if taken_as[p] == taken_as[p + 1] == {a} and not {p - 1, p, p + 1} & data}


# What surely puts something else into DI or SI. "bsf di,ax" counts as a write and leaves DI as it was when AX is 0.
LOADS = ("mov", "lea", "les", "lds", "pop")


def kept_nowhere(code, at, cut_short=True):
    """Whether nothing keeps the text's address after the call that takes it, on every path from `at`:
      * DI, where "mov di" put it, is written before it is read;
      * SI, which the string routine loads from it, is not read before it is written. 0AF8:0B0B copies all of the
        literal and leaves SI behind it; 0AF8:0B98 (cut_short) can stop inside it, so there SI must be written,
        by a string routine or otherwise, before any other call or a return.
    A far call into a resident segment passes (its arguments are on the stack). Any other call, an INT, a far or
    indirect jump ends the path: refused while DI or a cut-short SI is live."""
    from capstone import x86
    di_names, si_names = {x86.X86_REG_DI, x86.X86_REG_EDI}, {x86.X86_REG_SI, x86.X86_REG_ESI}
    cs, seen = decoder(), set()
    todo = [(at, True, True)]
    while todo:
        a, di, si = state = todo.pop()
        if state in seen or not (di or si):
            continue
        seen.add(state)
        i = next(cs.disasm(code[a:a + 16], a, 1), None) if 0 <= a < len(code) else None
        if i is None:
            return False
        m = i.mnemonic.split()[-1]
        if bytes(i.bytes) in STRING_ROUTINES:           # it loads DI and SI anew
            continue
        if m in RETURNS:
            if m == "iret" or si and cut_short:
                return False
            continue
        if m == "ljmp" or m in LATER:
            return False
        read, written = i.regs_access()
        if di and di_names & set(read) or si and si_names & set(read):
            return False
        if m in CALLS:
            resident = m == "lcall" and "[" not in i.op_str and int(re.split("[:,]", i.op_str)[0], 0) in RESIDENT_SEGMENTS
            if si and cut_short:
                return False
            if not resident:
                if di:
                    return False
                continue                                # only an SI that is behind the literal is left
        if m not in LOADS and (di and di_names & set(written) or si and si_names & set(written)):
            return False
        di, si = di and not di_names & set(written), si and not si_names & set(written)
        if m.startswith("j") or m in LOOPS:
            if not (i.op_str.startswith("0x") or i.op_str.isdigit()):
                return False
            todo.append((int(i.op_str, 0) & 0xFFFF, di, si))
        if m != "jmp":
            todo.append((a + i.size, di, si))
    return True


def strings(code, start, end, walked):
    """[(from, to)] of the string constants outside the routine that are text and nothing else, as assumption 2
    says in the module's text: length byte and characters of a literal that walked code passes once, straight to a
    string routine ("mov di,x / push cs / push di / lcall"), and that nothing decoded leads into."""
    if not of_8086(walked):
        return []
    run = {a + k for a, i in walked.items() for k in range(i.size)}
    takers = [a for a, i in walked.items() if bytes(i.bytes)[:1] == b"\xbf" and i.size == 3
              and code[a + 3:a + 5] == b"\x0e\x57" and code[a + 5:a + 10] in STRING_ROUTINES]
    taken = {a: int.from_bytes(code[a + 1:a + 3], "little") for a in takers}
    named = named_positions(code, {a + 1 for a in takers})
    found = set()
    for a in takers:
        x = taken[a]
        if x >= len(code) or not kept_nowhere(code, a + 10, code[a + 5:a + 10] == STRING_ROUTINES[1]):
            continue
        stop = x + 1 + code[x]
        inside = set(range(x, stop))
        if (stop <= len(code) and (stop <= start or x >= end) and not run & inside
                # One use: no other word, pushed byte or second "mov di" names a position in the literal.
                and not (named | {v for b, v in taken.items() if b != a}) & inside
                and all(0x20 <= c <= 0x7E for c in code[x + 1:stop])):
            found.add((x, stop))
    # Nothing leads in: a text lies behind a return, a jmp or another text that does, and no jump or call formed
    # by bytes that no walked code holds (and no such text) goes into it. A text that is dropped is bytes again,
    # for the texts behind it and for the jumps, so both are worked out anew until nothing changes.
    shut_by_code = {a + i.size for a, i in walked.items() if i.mnemonic.split()[-1] in RETURNS + ("jmp", "ljmp")}
    while True:
        shut, behind = set(shut_by_code), set()
        for x, stop in sorted(found):
            if x in shut:
                behind.add((x, stop))
                shut.add(stop)
        entered = {t for p, t in jumped_to(code, start, end, behind) if p not in run}
        left = {(x, stop) for x, stop in behind if not entered & set(range(x, stop))}
        if left == found:
            return sorted(left)
        found = left


def jumped_to(code, start, end, text=()):
    """(position, target) of every near jump or call that bytes outside the routine form, walked or not; bytes
    that lie wholly inside a string constant (text) form none."""
    for p in range(len(code)):
        if start <= p < end:
            continue
        op, size = code[p], None
        following = code[p + 1:p + 2]
        if op == 0x66:                               # 32-bit displacement, perhaps with more prefixes behind
            q = p + 1
            while q < min(p + 14, len(code)) and code[q] in PREFIXES:
                q += 1
            if code[q:q + 1] in (b"\xe8", b"\xe9"):
                size, width = q - p + 5, 4
            elif q + 1 < len(code) and code[q] == 0x0F and 0x80 <= code[q + 1] <= 0x8F:
                size, width = q - p + 6, 4
        elif op in (0xE8, 0xE9):
            size, width = 3, 2
        elif op == 0x0F and following and 0x80 <= following[0] <= 0x8F:
            size, width = 4, 2
        elif 0x70 <= op <= 0x7F or op == 0xEB or 0xE0 <= op <= 0xE3:
            size, width = 2, 1
        if size is None or p + size > len(code) or any(lo <= p and p + size <= hi for lo, hi in text):
            continue
        rel = int.from_bytes(code[p + size - width:p + size], "little", signed=True)
        yield p, (p + size + rel) & 0xFFFF


def words_inside(code, start, end, insns, text=(), jumps=()):
    """Every instruction of the routine, past its first, that the unit names: the walk starts there too.

    Named by a word anywhere in the unit, by the sign-extended byte behind a 6A (push imm8), or as the target
    of a near jump or call that bytes outside the routine form. The routine's own words and bytes count: code
    outside can read them there.
    """
    named = {int.from_bytes(code[p:p + 2], "little") for p in range(len(code) - 1) if p not in jumps}
    named |= {(code[p + 1] - ((code[p + 1] & 0x80) << 1)) & 0xFFFF for p in range(len(code) - 1) if code[p] == 0x6A}
    named |= {t for _, t in jumped_to(code, start, end, text)}
    return sorted(w for w in named if start < w < end and w in insns)


def prove(entries, start, end, routine_sha256, code, stub_entries):
    """({addresses}, report lines) for one overlay routine; raises when an entry does not hold, or when it does
    not list exactly the assumptions its proof needs."""
    body = code[start:end]
    need(sha256(body).hexdigest() == routine_sha256, "the routine is not the one in its case file")
    _, insns = walk(body, start)
    walked = code_outside(code, start, end, stub_entries, insns)
    walked.update(insns)

    @functools.lru_cache(None)
    def proof(routine, assumed):
        """(states, instructions, held starts, texts, displacement positions) under these assumptions."""
        if not of_8086(walked):
            assumed = frozenset()           # a prefix the program cannot have: none of the three facts
        text = strings(code, start, end, walked) if 2 in assumed else []
        jumps = displacements(code, walked, stub_entries) if 1 in assumed else set()
        # A computed return (push X / ret), a table or a jump outside can go to any of these, with anything known.
        held = words_inside(code, start, end, insns, text, jumps)
        states, decoded = walk(body, start, held, SAME_BYTE.get(routine) if 3 in assumed else None)
        return states, decoded, held, text, jumps

    def refusal(routine, address, where, assumed):
        states, decoded, _, text, jumps = proof(routine, assumed)
        try:
            need(address not in states, "a path reaches it", where)
            outside_references(code, start, end, address, stub_entries, decoded, text, jumps)
        except AssertionError as error:
            return error
        return None

    out, lines = set(), []
    for e in entries:
        address = int(e["address"], 16)
        where = e["routine"], hex(address)
        need(e["routine_sha256"] == routine_sha256, "routine hash changed", where)
        need(address in insns, "not needed: no instruction of the routine starts there", where)
        need(bytes(insns[address].bytes).hex() == e["bytes"], "instruction bytes differ", where)
        routine, rests = e["routine"], frozenset()
        if refusal(routine, address, where, rests):
            rests = frozenset(ASSUMPTIONS)
            against = refusal(routine, address, where, rests)
            if against:
                raise against
            for n in sorted(ASSUMPTIONS, reverse=True):          # leave out each that the proof does without
                if not refusal(routine, address, where, rests - {n}):
                    rests -= {n}
        rests = sorted(rests)
        need(e.get("assumptions", []) == rests, "the entry does not list the assumptions its proof rests on", where,
             "needed %s, listed %s" % (rests, e.get("assumptions", [])))
        states, decoded, held = proof(routine, frozenset(rests))[:3]
        if held and not any(l.startswith("also walked") for l in lines):
            lines.append("also walked, with every value unknown, from the addresses that the unit names (a word, a "
                         "pushed byte, a near jump or call outside the routine): %s" % " ".join("%#x" % w for w in held))
        out.add(address)
        reasons = why_not(states, decoded, address)
        said = ", proved under assumption%s %s" % ("s" if len(rests) > 1 else "",
                                                   " and ".join(map(str, rests))) if rests else ""
        lines += ["%s %#x can never run%s: %s" % (e["routine"], address, said, reasons[0])] + reasons[1:]
        lines += ["  assumption %d: %s" % (n, ASSUMPTIONS[n]) for n in rests]
    return out, lines
