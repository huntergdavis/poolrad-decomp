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
the data segment or in other units are not looked at); and jumps in bytes that
the walk does not reach, to the middle of an instruction.

The walk knows very little, on purpose. It follows the values of 8- and 16-bit
registers and of [bp+d] words and bytes, and only through cmp, a conditional
jump, jmp and mov al,imm. Any other instruction, every call and every store
included, makes every value unknown again. An unknown value is every value. So it
proves short guards such as "0 > a byte" and "a word cannot be > 0 after it was
found <= 0 with no store between", and refuses everything it does not follow.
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
KIND = "guard-values"
PROLOGUE = b"\x55\x89\xe5"
JCC = ("jo", "jno", "jb", "jae", "je", "jne", "jbe", "ja", "js", "jns", "jp", "jnp", "jl", "jge", "jle", "jg")
LOOPS = ("loop", "loope", "loopne", "jcxz")
RETURNS = ("ret", "retf", "iret")
CALLS = ("call", "lcall", "int", "int1", "int3", "into")
LATER = ("iretd", "syscall", "sysenter", "sysret", "sysexit", "xbegin")     # they leave; the walk knows no way how
PREFIXES = bytes.fromhex("262e363e64656667f0f2f3")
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
        need(isinstance(e, dict) and set(e) == KEYS and all(isinstance(e[k], str) and e[k] for k in KEYS),
             "an entry has exactly these text fields", sorted(KEYS), e)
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


def walk(body, start, elsewhere=()):
    """{address: state before it} for every instruction that some path may reach, and the decode.

    A state is (values of followed places, the two operands of the cmp that set the flags).
    """
    insns = {i.address: i for i in decoder().disasm(body, start)}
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

    def reach(address, state):
        need(address in insns, "a path leaves the routine or enters an instruction", hex(address))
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
        if m == "jmp":
            reach(target(i), (values, flags))
        elif m in JCC:
            jump = target(i)
            for wanted, way in ((True, jump), (False, after)):
                state = edge(m, values, flags, wanted)
                if state is not None:
                    reach(way, state)
        elif m in LOOPS:
            reach(target(i), unknown)
            reach(after, unknown)
        elif m == "cmp":
            reach(after, (values, tuple(operand(i, op) for op in i.operands)))
        elif m == "call" and start < target(i) < end:       # a call into the routine itself
            reach(target(i), unknown)
            reach(after, unknown)
        elif loads_al(i):
            kept = {k: v for k, v in values.items() if k not in (("reg", 8, "ah"), ("reg", 16, "ax"))}
            kept[("reg", 8, "al")] = frozenset((i.operands[1].imm & 0xFF,))
            reach(after, (kept, None))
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
        if name[0] in ("reg", "bp"):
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
            keeps = i.mnemonic in JCC + ("jmp", "cmp") or loads_al(i)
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


def outside_references(code, start, end, address, stub_entries, insns):
    """Fail if the rest of the overlay unit leads into the routine past its first instruction.

    code is the whole unit, stub_entries its overlay stub words (tools/overlay
    overlay_inventory.find_units), insns the routine's decode (walk()). Where the
    code cannot be followed this refuses.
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
                offset = int(re.split("[:,]", i.op_str)[1], 0) & 0xFFFF       # "seg, off" or "seg:off"
                need(not start < offset < end, "a far transfer names an offset inside the routine", hex(a))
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
    for p, t in jumped_to(code, start, end):
        need(t != address, "bytes outside the routine may jump to the address", hex(p))
    at = code.find(address.to_bytes(2, "little"))
    need(at < 0, "a word in the unit holds the address", hex(at))


def jumped_to(code, start, end):
    """(position, target) of every near jump or call that bytes outside the routine form, walked or not."""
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
        if size is None or p + size > len(code):
            continue
        rel = int.from_bytes(code[p + size - width:p + size], "little", signed=True)
        yield p, (p + size + rel) & 0xFFFF


def words_inside(code, start, end, insns):
    """Every instruction of the routine, past its first, that the unit names: the walk starts there too.

    Named by a word anywhere in the unit, by the sign-extended byte behind a 6A (push imm8), or as the target
    of a near jump or call that bytes outside the routine form. The routine's own words and bytes count: code
    outside can read them there.
    """
    named = {int.from_bytes(code[p:p + 2], "little") for p in range(len(code) - 1)}
    named |= {(code[p + 1] - ((code[p + 1] & 0x80) << 1)) & 0xFFFF for p in range(len(code) - 1) if code[p] == 0x6A}
    named |= {t for _, t in jumped_to(code, start, end)}
    return sorted(w for w in named if start < w < end and w in insns)


def prove(entries, start, end, routine_sha256, code, stub_entries):
    """({addresses}, report lines) for one overlay routine; raises when an entry does not hold."""
    body = code[start:end]
    need(sha256(body).hexdigest() == routine_sha256, "the routine is not the one in its case file")
    _, insns = walk(body, start)
    # A computed return (push X / ret), a table or a jump outside can go to any of these, with anything known.
    held = words_inside(code, start, end, insns)
    states, insns = walk(body, start, held)
    out, lines = set(), []
    if held:
        lines.append("also walked, with every value unknown, from the addresses that the unit names (a word, a "
                     "pushed byte, a near jump or call outside the routine): %s" % " ".join("%#x" % w for w in held))
    for e in entries:
        address = int(e["address"], 16)
        where = e["routine"], hex(address)
        need(e["routine_sha256"] == routine_sha256, "routine hash changed", where)
        need(address in insns, "not needed: no instruction of the routine starts there", where)
        i = insns[address]
        need(bytes(i.bytes).hex() == e["bytes"], "instruction bytes differ", where)
        need(address not in states, "a path reaches it", where)
        outside_references(code, start, end, address, stub_entries, insns)
        out.add(address)
        reasons = why_not(states, insns, address)
        lines += ["%s %#x can never run: %s" % (e["routine"], address, reasons[0])] + reasons[1:]
    return out, lines
