"""Bindings for typed services from the selected retained C. No case decisions."""
from dos_bridge import Ref, Refused, clone, encode, guard, high

# Source literal identity, local destination, and return site (no literal bytes).
# Entries are scoped to the row that proves the exact call shape.
NOTICE = {
    "SILENCE_NOTICE": ("0038_070F", -0x0c, 0x0703, 0x0739),
    "ROT_NOTICE": ("0038_1399", -8, 0x1382, 0x13be),
    "ROT_REMOVAL_NOTICE": ("0038_1399", -0x0f, 0x138a, 0x1448),
    "POISON_PROMPT": ("001E_0751", -0x117, 0x072e, 0x079c),
    "POISON_CONFIRM": ("001E_0751", -0x118, 0x073f, 0x07bb),
    "BLINDNESS_PROMPT": ("001E_0249", -0x113, 0x022c, 0x0283),
    "BLINDNESS_CONFIRM": ("001E_0249", -0x114, 0x023a, 0x02a2),
    "STONE_PROMPT": ("001E_0928", -0x114, 0x090a, 0x0955),
    "STONE_CONFIRM": ("001E_0928", -0x114, 0x0919, 0x0974),
    "RESIST_COLD_NOTICE": ("0086_1162", -0x12, 0x1150, 0x1187),
    "CURSE_FILTER_NOTICE": ("0086_1040", -0x0a, 0x1036, 0x1063),
    "RAY_NOTICE": ("0086_1ACC", -0x0c, 0x1ac0, 0x1af1),
    "BESTOW_CURSE_NOTICE": ("0086_2604", -0x11, 0x25f3, 0x2629),
    "INVISIBILITY_NOTICE": ("0086_302A", -0x0d, 0x301d, 0x304f),
    "EMPTY_NOTICE": ("0086_3058", -1, 0x3057, 0x308a),
    "PARTY_VARIANT_0_TO_3": ("0038_1AAA", -0x1c, 0x1a7f, 0x1b39),
    "PARTY_VARIANT_4_TO_5": ("0038_1AAA", -0x19, 0x1a96, 0x1b70),
    "MEMORIZE_OPEN": ("006A_090A", -0x1f, 0x08bf, 0x0958),
    "MEMORIZE_UNAVAILABLE": ("006A_090A", -0x22, 0x08d7, 0x09bb),
    "MEMORIZE_CLOSE": ("006A_090A", -0x1f, 0x08f2, 0x0a8c),
    "SCRIBE_OPEN": ("006A_0B5B", -0x23, 0x0ab9, 0x0ba9),
    "SCRIBE_UNAVAILABLE": ("006A_0B5B", -0x25, 0x0acf, 0x0c20),
    "SCRIBE_KNOWN": ("006A_0B5B", -0x29, 0x0ae7, 0x0c59),
    "SCRIBE_ALREADY_MARKED": ("006A_0B5B", -0x30, 0x0b03, 0x0cd4),
    "SCRIBE_NO_CAPACITY": ("006A_0B5B", -0x2c, 0x0b26, 0x0dca),
    "SCRIBE_CLOSE": ("006A_0B5B", -0x23, 0x0b45, 0x0e0a),
    "MEMORIZATION_COMPLETE_NOTICE": ("007D_0925", -0x11, 0x0917, 0x09ab),
}


def copy_notice(b, label, out):
    row, buf, literal, ret = NOTICE[label]
    guard(row == b.row, "notice identity outside row scope")
    b.local_pair(buf)
    b.pair(encode(b.cs, literal))
    service(b, 0x0af8, 0x0b0b, 4, ret, out)


def service(b, seg, off, pop, ret, out):
    reply = b.call(seg, off, pop, ret)
    if reply is not None:
        out.word = reply["ax"]
        out.byte = reply["ax"] & 255
        out.matched = bool(reply["flags"] & 0x40)
    return reply


def bound_member(b, expected):
    return b.pair_from(b.ss, b.bp + 12, expected)


def active_member(b):
    return b.pair_from(b.ds, 0x5d92)


def stored_pair(b, offset, expected):
    return b.pair_from(b.ss, b.bp + offset, expected)


def peek(b, prefix):
    guard(len(b.pending) >= len(prefix), "missing carried operands")
    return [b.fetch(b.ss, off, 2) for off in b.pending[:len(prefix)]]


def save_carry(b, q, out, *, fields=(), pair=False, buffer=None):
    if b.stop:
        return
    carried = clone(q)
    ops = len(fields) + (2 if pair else 0) + (2 if buffer is not None else 0)
    guard(len(b.pending) == ops, "unexpected carried operand shape")
    words = peek(b, range(ops))
    if pair:
        seg, off, *words = words
        carried.subject = Ref(b.remember(encode(seg, off)))
    if buffer is not None:
        seg, off = words[-2:]
        guard(encode(seg, off) == encode(b.ss, b.bp + buffer), "carried notice buffer changed")
        words = words[:-2]
    for name, word in zip(fields, words, strict=True):
        setattr(carried, name.removesuffix(":byte"), word & 255 if name.endswith(":byte") else word)
    out.carried = carried
    b.carry = clone(carried)


def request_fields(q):
    return q.subject.identity, q.value, q.amount, q.key, q.option_a, q.option_b, q.option_c, q.option_d, q.label


def use_carry(b, q):
    guard(b.carry is not None and request_fields(b.carry) == request_fields(q),
          "typed carried operands do not match materialized service inputs")
    b.carry = None


def bytes_args(b, *values):
    for value in values:
        b.byte_arg(value)


def load_notice(b, label, q, out):
    if label in ("SILENCE_NOTICE", "ROT_NOTICE", "ROT_REMOVAL_NOTICE"):
        bound_member(b, q.subject.identity)
        if label == "ROT_REMOVAL_NOTICE":
            b.high = 0  # unsigned payload-nibble test before this branch
            b.byte_arg(q.key)
    elif label in ("MEMORIZE_UNAVAILABLE", "SCRIBE_UNAVAILABLE"):
        active_member(b)
    elif label == "MEMORIZATION_COMPLETE_NOTICE":
        stored_pair(b, 10, q.subject.identity)
    copy_notice(b, label, out)
    if not b.stop and label in ("SILENCE_NOTICE", "ROT_NOTICE", "MEMORIZE_UNAVAILABLE", "SCRIBE_UNAVAILABLE"):
        guard(b.notice_ticket is None, "duplicate staged standard notice")
        b.notice_ticket = (q.label, q.subject.identity)
    if label == "ROT_REMOVAL_NOTICE":
        save_carry(b, q, out, fields=("key:byte",), pair=True, buffer=-0x0f)


def pending_filters(b, op, q, out):
    if op == "FILTER_PENDING_KEY":
        if b.row == "0038_29B6":
            ret = {0x0b: 0x29c0, 0x35: 0x29c7}[q.key]
        else:
            ret = {"0038_29CB": 0x29d5, "0038_29D9": 0x29ec, "0038_2A11": 0x2a24}[b.row]
        b.byte_arg(q.key)
        service(b, 0, 0, 2, ret, out)
    elif op == "FILTER_PENDING_ROLL":
        guard(b.row == "0038_2984", "ungranted class roll helper")
        b.byte_arg(q.amount)
        service(b, 0, 0x2915, 2, 0x298e, out)
    elif op == "FILTER_PENDING_MEMBER_ROLL":
        guard(b.row == "0038_2BC8", "ungranted member roll helper")
        guard(b.local(-4, 4) == q.subject.identity, "avoidance link identity changed")
        guard(b.argument(14, 2) == q.value, "first avoidance operand rebound")
        b.push(q.value)
        guard(b.argument(12, 2) == q.amount, "second avoidance operand rebound")
        b.push(q.amount)
        b.byte_arg(q.key)
        service(b, 0, 0x0fac, 6, 0x2c0b, out)
    else:
        guard(b.row == "0038_2D88", "ungranted linked target helper")
        active_member(b)
        r = service(b, 0, 0x101d, 4, 0x2d9a, out)
        if r is not None:
            target = encode(r["dx"], r["ax"])
            b.store(b.ss, b.bp - 4, 4, target)
            out.subject = Ref(b.remember(target))


def treatment(b, op, label, q, out):
    if op == "PROBE_TREATMENT_KEY":
        ret = {"001E_0751": 0x077c, "001E_0249": 0x026f}[b.row]
        active_member(b)
        b.byte_arg(q.key)
        b.local_pair(-4)
        service(b, 0x00ba, 0x2199, 10, ret, out)
    elif op == "ASK_TREATMENT":
        ret = {"POISON_PROMPT": 0x07a0, "BLINDNESS_PROMPT": 0x0287, "STONE_PROMPT": 0x0959}[label]
        guard(NOTICE[label][0] == b.row, "ungranted treatment prompt")
        service(b, 0, 0x0013, 4, ret, out)
    elif op == "CONFIRM_TREATMENT":
        ret = {"POISON_CONFIRM": 0x07c3, "BLINDNESS_CONFIRM": 0x02aa, "STONE_CONFIRM": 0x097c}[label]
        guard(NOTICE[label][0] == b.row, "ungranted treatment confirmation")
        b.word_arg(q.amount)
        service(b, 0, 0x00bf, 6, ret, out)
    elif op == "REMOVE_TREATMENT_KEY":
        ret = {("001E_0751", 0x37): 0x07e9, ("001E_0751", 0x16): 0x07ff,
               ("001E_0751", 0x0f): 0x0815, ("001E_0249", 0x21): 0x02cb}[b.row, q.key]
        active_member(b)
        b.byte_arg(q.key)
        b.word_arg(0)
        b.word_arg(0)
        service(b, 0x00b0, 0x002a, 10, ret, out)


def spell_notice(b, op, label, q, out):
    if op == "SPELL_NOTICE_ROLL":
        guard(b.row == "0086_3058", "ungranted spell notice roll")
        bytes_args(b, q.key, q.option_a, q.option_b, q.option_c, q.option_d)
        service(b, 0x00b0, 0x004d, 4, 0x3073, out)
        save_carry(b, q, out, fields=("key:byte", "option_a:byte", "option_b:byte"))
    elif op == "PREPARE_SPELL_NOTICE":
        row, buf, _, _ = NOTICE[label]
        guard(b.row == row, "ungranted spell notice")
        if label == "CURSE_FILTER_NOTICE":
            b.word_arg(q.value)
            copy_notice(b, label, out)
            save_carry(b, q, out, fields=("value",), buffer=buf)
            return
        if label == "EMPTY_NOTICE":
            guard(b.carry is not None and (q.key, q.option_a, q.option_b) ==
                  (b.carry.key, b.carry.option_a, b.carry.option_b), "spell-roll carry changed")
            b.word_arg(q.amount)
            b.byte_arg(q.option_d)
            fields = ("key:byte", "option_a:byte", "option_b:byte", "amount", "option_d:byte")
        else:
            bytes_args(b, q.key, q.option_a, q.option_b, q.option_c, q.option_d)
            fields = ("key:byte", "option_a:byte", "option_b:byte", "option_c:byte", "option_d:byte")
        copy_notice(b, label, out)
        save_carry(b, q, out, fields=fields, buffer=buf)
    else:
        use_carry(b, q)
        if op == "FILTER_SPELL_TARGETS":
            guard(label == "CURSE_FILTER_NOTICE" and b.row == "0086_1040", "ungranted curse target filter")
            service(b, 0, 0x0f4f, 6, 0x1067, out)
        else:
            ret = {"0086_1162": 0x118b, "0086_1ACC": 0x1af5, "0086_2604": 0x262d,
                   "0086_302A": 0x3053, "0086_3058": 0x308e}[b.row]
            service(b, 0, 0x08c3, 14, ret, out)


def dice(b, q, out):
    if b.row == "0038_16E6":
        bound_member(b, q.subject.identity)
        ret = 0x16fa
    else:
        guard(b.row == "0086_07D6", "ungranted dice helper")
        ret = {(1, 6): 0x07ee, (5, 4): 0x080e, (1, 4): 0x0825,
               (2, 10): 0x084b, (1, 10): 0x0862}[q.option_a, q.option_b]
    bytes_args(b, q.option_a, q.option_b)
    service(b, 0x00b0, 0x0048, 4, ret, out)
    if b.row == "0038_16E6":
        save_carry(b, q, out, pair=True)


def pick_book_slot(b, q, out):
    nth = b.service_calls["PICK_BOOK_SLOT"]
    if b.row == "006A_090A":
        ret, saved = ((0x09de if q.option_a == 1 else 0x093c if nth == 1 else 0x0a74), -7)
    else:
        guard(b.row == "006A_0B5B", "ungranted scribing menu")
        ret, saved = ((0x0bf6 if q.option_a == 3 else 0x0b8d if nth == 1 else 0x0df2), -8)
    bytes_args(b, q.option_a, q.option_b)
    b.local_pair(saved)
    b.local_pair(-2)
    service(b, 0x0085, 0x005c, 12, ret, out)


def book(b, op, label, q, out):
    guard(b.row in ("006A_090A", "006A_0B5B"), "ungranted spell book service")
    queue = b.row == "006A_090A"
    if op == "OPEN_SPELL_BOOK":
        b.byte_arg(q.key)
        service(b, 0, 0x036c, 2, 0x0917 if queue else 0x0b68, out)
    elif op == "PICK_BOOK_SLOT":
        pick_book_slot(b, q, out)
    elif op == "ASK_BOOK":
        ret = {"MEMORIZE_OPEN": 0x0966, "MEMORIZE_CLOSE": 0x0a9a,
               "SCRIBE_OPEN": 0x0bb7, "SCRIBE_CLOSE": 0x0e18}[label]
        guard(NOTICE[label][0] == b.row, "ungranted book prompt")
        bytes_args(b, 0x0e, 0x0a, 0x0f)
        service(b, 0x03c5, 0x0039, 10, ret, out)
    elif op == "RESET_BOOK":
        ret = {"MEMORIZE_OPEN": 0x0976, "MEMORIZE_CLOSE": 0x0aaa,
               "SCRIBE_OPEN": 0x0bc7, "SCRIBE_CLOSE": 0x0e28}[label]
        guard(NOTICE[label][0] == b.row, "ungranted book reset")
        active_member(b)
        service(b, 0, 0x0159 if queue else 0x019c, 4, ret, out)
    elif op == "BOOK_CAN_CONTINUE":
        service(b, 0, 0x05a4, 0, 0x0994, out)
    elif op == "BOOK_FIND_CAPACITY":
        guard(queue, "ungranted queue capacity")
        b.high = 0
        b.byte_arg(q.option_a)
        b.byte_arg(q.option_b)
        service(b, 0, 0x025c, 4, 0x0a15, out)
    elif op == "BOOK_AFTER_MARK":
        service(b, 0, 0x0824, 0, 0x0a51, out)
    elif op == "BOOK_FINISH":
        service(b, 0x00ba, 0x27d9, 0, 0x0ab5 if queue else 0x0e33, out)
    elif op == "INVENTORY_CAN_MATCH":
        stored_pair(b, -12, q.subject.identity)
        service(b, 0x0096, 0x003e, 4, 0x0c92, out)
    elif op == "SHOW_BOOK_NOTICE":
        guard(NOTICE[label][0] == b.row, "ungranted book notice")
        ret = {"SCRIBE_KNOWN": 0x0c5e, "SCRIBE_ALREADY_MARKED": 0x0cd9,
               "SCRIBE_NO_CAPACITY": 0x0dcf}[label]
        service(b, 0x00ba, 0x1693, 4, ret, out)


def invoke(b, op, label, q, out):
    guard(q.subject.identity in b.refs, "service subject is not in scope")
    if op in ("FILTER_PENDING_KEY", "FILTER_PENDING_ROLL", "FILTER_PENDING_MEMBER_ROLL", "SELECT_LINKED_TARGET"):
        return pending_filters(b, op, q, out)
    if op in ("PROBE_TREATMENT_KEY", "ASK_TREATMENT", "CONFIRM_TREATMENT", "REMOVE_TREATMENT_KEY"):
        return treatment(b, op, label, q, out)
    if op in ("SPELL_NOTICE_ROLL", "PREPARE_SPELL_NOTICE", "FILTER_SPELL_TARGETS", "APPLY_SPELL_NOTICE"):
        return spell_notice(b, op, label, q, out)
    if op in ("OPEN_SPELL_BOOK", "PICK_BOOK_SLOT", "ASK_BOOK", "RESET_BOOK", "BOOK_CAN_CONTINUE",
              "BOOK_FIND_CAPACITY", "BOOK_AFTER_MARK", "BOOK_FINISH", "INVENTORY_CAN_MATCH", "SHOW_BOOK_NOTICE"):
        return book(b, op, label, q, out)
    if op == "LOAD_NOTICE":
        return load_notice(b, label, q, out)
    if op == "SHOW_STANDARD_NOTICE":
        guard(NOTICE[label][0] == b.row, "ungranted standard notice")
        guard(b.notice_ticket == (q.label, q.subject.identity), "standard notice subject not staged")
        b.notice_ticket = None
        ret = {"SILENCE_NOTICE": 0x0744, "ROT_NOTICE": 0x13c9,
               "MEMORIZE_UNAVAILABLE": 0x09c6, "SCRIBE_UNAVAILABLE": 0x0c2b}[label]
        bytes_args(b, 0x0a, 1)
        return service(b, 0x00ba, 0x16ec, 12, ret, out)
    if op == "RUN_EFFECT_REMOVAL":
        use_carry(b, q)
        return service(b, 0, 0x0058, 10, 0x144c, out)
    if op == "QUERY_GET_UP":
        guard(b.row == "0038_19D9", "ungranted get-up helper")
        bound_member(b, q.subject.identity)
        member = b.value("INPUT_MEMBER")
        guard(q.key == b.value("MEMBER_FLAG_11B", member), "get-up selector changed by prior operands")
        b.byte_arg(q.key)
        return service(b, 0x00b0, 0x008e, 6, 0x19f3, out)
    if op == "REQUEST_MEMBER_EFFECT":
        ret = {"0038_19D9": 0x1a10, "0038_1399": 0x142a}[b.row]
        bound_member(b, q.subject.identity)
        if b.row == "0038_1399":
            b.high = 0
        b.byte_arg(q.key)
        item = b.value("INPUT_ITEM")
        guard(q.option_a == b.value("EFFECT_PAYLOAD", item), "effect payload changed by prior operands")
        b.byte_arg(q.option_a)
        b.word_arg(q.value)
        return service(b, 0, 0x001f, 10, ret, out)
    if op == "POISON_WORKER":
        guard(b.row == "0038_1671", "ungranted poison worker")
        bound_member(b, q.subject.identity)
        b.byte_arg(q.key)
        return service(b, 0, 0x1545, 6, 0x1681, out)
    if op == "COMPARE_CHECK_STRING":
        guard(b.row == "0038_0947", "ungranted string comparison")
        # LES gathers a complete pair; unlike push-from-memory, its offset was
        # read before any stack write. The table index is taken after the push.
        guard(q.subject.identity == b.value("CHECK_SCRATCH"), "string reference changed")
        b.pair(q.subject.identity)
        guard(q.key == b.value("CHECK_INDEX"), "comparison index changed by prior operands")
        b.pair(encode(b.ds, 0x0372 + 16 * q.key))
        return service(b, 0x0af8, 0x0c10, 8, 0x09a0, out)
    if op == "ROLL_DICE":
        return dice(b, q, out)
    if op == "APPLY_PARALYSIS":
        guard(b.row == "0038_16E6" and b.carry is not None and
              q.subject.identity == b.carry.subject.identity, "paralysis subject was not carried")
        b.carry = None
        b.word_arg(q.amount)
        b.byte_arg(q.key)
        return service(b, 0, 0x15eb, 8, 0x1707, out)
    if op == "ALLOCATE_EFFECT_NODE":
        guard(b.row == "009E_0E52", "ungranted node allocator")
        b.word_arg(q.amount)
        r = service(b, 0x0af8, 0x023f, 2, 0x0e61, out)
        if r is not None:
            out.subject = Ref(b.remember(encode(r["dx"], r["ax"])))
        return r
    if op == "MEMBER_PREDICATE":
        if b.row == "0086_1040":
            active_member(b)
            ret = 0x1053
        else:
            guard(b.row == "0038_1AAA", "ungranted party predicate")
            bound_member(b, q.subject.identity)
            ret = 0x1ae1
        return service(b, 0x00ba, 0x23b7, 4, ret, out)
    if op == "VALUE_MULTIPLIER":
        guard(b.row == "0086_07D6", "ungranted value multiplier")
        b.byte_arg(q.key)
        return service(b, 0x00ba, 0x26c2, 2, 0x0885, out)
    if op == "QUERY_VARIANT_FLAG":
        guard(b.row == "0038_1AAA", "ungranted party flag query")
        stored_pair(b, -4, q.subject.identity)
        bytes_args(b, q.key, q.option_a)
        return service(b, 0x00b0, 0x0043, 8, 0x1aff, out)
    if op == "LOAD_VARIANT_NOTICE":
        guard(b.row == "0038_1AAA", "ungranted variant notice")
        stored_pair(b, -4, q.subject.identity)
        b.byte_arg(q.key)
        b.word_arg(q.value)
        bytes_args(b, q.option_a, q.option_b, q.option_c)
        guard(q.option_d == b.value("PARTY_VARIANT_FLAG"), "variant flag changed by prior operands")
        b.byte_arg(q.option_d)
        copy_notice(b, label, out)
        return save_carry(b, q, out, pair=True, buffer=NOTICE[label][1],
                          fields=("key:byte", "value", "option_a:byte", "option_b:byte",
                                  "option_c:byte", "option_d:byte"))
    if op == "DISPATCH_VARIANT":
        use_carry(b, q)
        ret = {"PARTY_VARIANT_0_TO_3": 0x1b3e, "PARTY_VARIANT_4_TO_5": 0x1b75}[label]
        return service(b, 0x00b0, 0x0084, 20, ret, out)
    if op == "MEMO_ADVANCE":
        guard(b.row == "007D_0925", "ungranted memorization completion")
        b.word_arg(q.value)
        return service(b, 0, 0x05f0, 2, 0x0996, out)
    if op == "MEMO_NOTIFY":
        guard(b.row == "007D_0925", "ungranted memorization notification")
        b.word_arg(q.key)
        return service(b, 0x0096, 0x0048, 10, 0x09bf, out)
    raise Refused("service outside contract")
