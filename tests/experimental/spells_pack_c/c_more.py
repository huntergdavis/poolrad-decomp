"""Additional row-specific wire bindings; no selection or spell policy."""
from c_bridge import Value, need, present
from c_services import args, byte_args, literal, low, word


def direct(b, seg, off, pop, ret):
    b.call(seg, off, pop, ret)
    return Value()


def cs(b, offset):
    b.pair((b.cs << 16) | offset)


def ds(b, offset):
    b.pair((b.ds << 16) | offset)


def member(b, q, value, offset, ret):
    byte_args(b, value)
    cs(b, offset)
    r = b.call(0xaf8, 0xdc0, 6, ret)
    return Value() if r is None else present(int(bool(r['flags'] & 0x40)))


def points(b, op, label, q):
    x = op == 'POSITION_X'
    if b.row == '38_2C1C':
        role, rx, ry = {'PRIMARY': ('ACTOR', 0x2ca6, 0x2cb2),
                        'SECONDARY': ('TARGET', 0x2cc0, 0x2cce)}[label]
        args(b, q, refs=(role,))
        if (label, x) != ('PRIMARY', True):
            b.word_arg(b.last_result['ax'])
        b.push_ref(q.object, role)
        return word(b.call(0x3e0, 0x5c if x else 0x61, 4, rx if x else ry))
    need(b.row == '86_0C20' and label == 'NO_LABEL', 'coordinate binding outside row')
    args(b, q, refs=('MEMBER',))
    b.push_ref(q.object, 'MEMBER')
    return low(b.call(0x3e0, 0x5c if x else 0x61, 4, 0x0da1 if x else 0x0daf))


def extra(b, op, label, q):
    row = b.row
    if op in ('POSITION_X', 'POSITION_Y'):
        return points(b, op, label, q)
    if op == 'SAME_REFERENCE':
        role = {'86_008A': 'ITEM', '7D_0000': 'NODE'}[row]
        args(b, q, refs=(role, role))
        return present(int(b.physical(q.object, role, allow_nil=True) == b.physical(q.other, role, allow_nil=True)))
    if op == 'ANIMATION':
        ret = {'86_0C20': 0x0d96, '38_2C1C': 0x2c9b}[row]
        args(b, q, key=255)
        byte_args(b, q.key)
        return direct(b, 0xba, 0x19de, 2, ret)
    if op == 'POSITION_DRAW':
        if row == '38_2C1C':
            args(b, q, first=65535, second=65535, third=65535, fourth=65535, key=255, amount=255)
            need(len(b.pending) == 3 and [b.fetch(b.ss, off, 2) for off in b.pending] ==
                 [q.first.value, q.second.value, q.third.value] and b.last_result['ax'] == q.fourth.value,
                 'coordinate carry mismatch')
            b.word_arg(q.fourth.value)
            ret = 0x2cda
        else:
            need(row == '86_0C20', 'draw outside row')
            args(b, q, first=255, second=255, third=255, fourth=255, key=255, amount=255)
            byte_args(b, q.first, q.second, q.third, q.fourth)
            ret = 0x0e3a
        byte_args(b, q.key, q.amount)
        return direct(b, 0xba, 0x1a29, 12, ret)
    if op.startswith('ACID_') or op.startswith('DAMAGE_'):
        need(row == '38_2C1C', 'acid helper outside row')
        if op == 'ACID_RANGE':
            args(b, q, refs=('ACTOR', 'TARGET'))
            b.push_ref(q.object, 'ACTOR')
            b.push_ref(q.other, 'TARGET')
            return low(b.call(0xba, 0x255b, 8, 0x2c5e))
        if op in ('ACID_PROBE', 'ACID_TEXT'):
            args(b, q, refs=('ACTOR',))
            b.push_ref(q.object, 'ACTOR')
            if op == 'ACID_PROBE':
                return low(b.call(0xba, 0x2637, 4, 0x2c70))
            literal(b, -12, 0x2c11, 0x2c88)
            return Value()
        if op == 'ACID_SHOW':
            args(b, q, first=255, second=255)
            byte_args(b, q.first, q.second)
            return direct(b, 0xba, 0x16ec, 12, 0x2c93)
        if op == 'DAMAGE_ROLL':
            args(b, q, refs=('TARGET',), first=255, second=255)
            b.push_ref(q.object, 'TARGET')
            byte_args(b, q.first, q.second)
            return word(b.call(0xb0, 0x4d, 4, 0x2ced))
        if op == 'DAMAGE_PREPARE':
            args(b, q, refs=('TARGET',), amount=65535, first=255, second=255, third=255)
            b.word_arg(q.amount.value)
            byte_args(b, q.first)
            b.push_ref(q.object, 'TARGET')
            byte_args(b, q.second, q.third)
            return word(b.call(0xb0, 0x43, 8, 0x2d04))
        if op == 'DAMAGE_APPLY':
            args(b, q, amount=65535)
            b.word_arg(q.amount.value)
            return direct(b, 0xb0, 0x7f, 10, 0x2d0a)
        if op == 'ACID_FINISH':
            ret = {'PRIMARY': 0x2d1e, 'SECONDARY': 0x2d32}[label]
            args(b, q, refs=('ACTOR', 'ITEM') if label == 'PRIMARY' else ('ACTOR',), key=255)
            b.push_ref(q.object, 'ACTOR')
            byte_args(b, q.key)
            if label == 'PRIMARY':
                b.push_ref(q.other, 'ITEM')
            else:
                b.push(0)
                b.word_arg(0)
            return direct(b, 0xb0, 0x2a, 10, ret)
    if op.startswith('SCRIBE_'):
        need(row == '7D_09E7', 'scribe helper outside row')
        if op == 'SCRIBE_TEST':
            args(b, q, refs=('ITEM',))
            b.push_ref(q.object, 'ITEM')
            return low(b.call(0x96, 0x3e, 4, 0x0a27))
        if op == 'SCRIBE_APPLY':
            args(b, q, refs=('RECORD', 'ITEM'), key=255)
            b.push_ref(q.object, 'RECORD')
            b.push_ref(q.other, 'ITEM')
            byte_args(b, q.key)
            return direct(b, 0x96, 0x43, 10, 0x0ab5)
        if op == 'SCRIBE_RESET':
            args(b, q, first=255)
            byte_args(b, q.first)
            return direct(b, 0, 0x5f0, 2, 0x0abc)
        if op == 'SCRIBE_TEXT':
            args(b, q, refs=('RECORD',))
            b.push_ref(q.object, 'RECORD')
            literal(b, -20, 0x09db, 0x0ad1)
            return Value()
        if op == 'SCRIBE_SHOW':
            args(b, q, key=255)
            byte_args(b, q.key)
            return direct(b, 0x96, 0x48, 10, 0x0ada)
    if op.startswith('MEM_'):
        need(row == '6A_04A1', 'memorized spell helper outside row')
        if op == 'MEM_AVAILABLE':
            args(b, q, first=255)
            byte_args(b, q.first)
            return low(b.call(0, 0x36c, 2, 0x04bf))
        if op == 'MEM_CHOOSE':
            args(b, q, first=255, second=255)
            byte_args(b, q.first, q.second)
            b.local_pair(-2)
            b.local_pair(-3)
            return low(b.call(0x85, 0x5c, 12, 0x04db))
        if op in ('MEM_OPEN', 'MEM_CLEAR'):
            args(b, q)
            byte_args(b, 1, 0x11, 0x26, 0x16)
            if op == 'MEM_OPEN':
                byte_args(b, 0)
                return direct(b, 0x3f1, 0, 10, 0x04fc)
            return direct(b, 0x3f1, 0x137, 8, 0x050d)
        if op == 'MEM_SELECT':
            args(b, q, key=255)
            byte_args(b, q.key, 0, 1)
            b.local_pair(-5)
            return direct(b, 0x96, 0x39, 10, 0x0521)
        if op == 'MEM_NOTICE':
            args(b, q, refs=('MEMBER',))
            b.push_ref(q.object, 'MEMBER')
            literal(b, -30, 0x0489, 0x054b)
            return Value()
        if op == 'MEM_SHOW':
            args(b, q, first=255, second=255)
            byte_args(b, q.first, q.second)
            return direct(b, 0xba, 0x16ec, 12, 0x0556)
        if op == 'MEM_DISPATCH':
            args(b, q)
            return direct(b, 0xba, 0x27d9, 0, 0x056a)
    if op.startswith('MENU_'):
        need(row == '6A_13F1', 'camp menu helper outside row')
        if op == 'MENU_ALLOWED':
            args(b, q, key=255)
            return member(b, q, q.key, 0x13d1, 0x1415)
        if op == 'MENU_TEXT':
            args(b, q)
            literal(b, -3, 0x13d2, 0x1429)
            return Value()
        if op == 'MENU_KEY':
            args(b, q)
            ds(b, 0x0531)
            byte_args(b, 0x0d, 0x0a, 0x0f, 1, 1)
            b.local_pair(-2)
            return low(b.call(0x3c5, 0x2a, 22, 0x1447))
        if op == 'MENU_FORWARD':
            args(b, q, key=255)
            byte_args(b, q.key)
            return direct(b, 0x85, 0x52, 2, 0x1459)
        if op == 'MENU_REFRESH':
            args(b, q, refs=('MEMBER',))
            b.push_ref(q.object, 'MEMBER')
            return direct(b, 0xba, 0x767, 4, 0x1466)
        if op == 'MENU_COMMAND':
            is_reset = q.key.value == ord('R')
            args(b, q, refs=('FLAG',) if is_reset else (), key=255)
            off, ret = {ord('C'): (0x04a1, 0x1473), ord('M'): (0x090a, 0x147d),
                        ord('S'): (0x0b5b, 0x1487), ord('D'): (0x0fbc, 0x1491), ord('R'): (0x077a, 0x14a0)}[q.key.value]
            if is_reset:
                b.push_ref(q.object, 'FLAG', loaded=True)
            return direct(b, 0, off, 4 if is_reset else 0, ret)
    if op.startswith('CHOICE_'):
        need(row == '86_008A', 'choice selector helper outside row')
        if op == 'CHOICE_COPY':
            if label == 'PRIMARY':
                args(b, q, key=4)
                source, ret = {1: (0, 0x00aa), 2: (5, 0x00c3), 3: (0x0e, 0x00dc), 4: (0x15, 0x00f5)}[q.key.value]
                local = -0x5b
            else:
                need(label == 'SECONDARY', 'choice copy label')
                args(b, q)
                source, local, ret = 0x003b, -0x32, 0x011e
            cs(b, source)
            b.local_pair(local)
            b.word_arg(0x28)
            return direct(b, 0xaf8, 0xb25, 10, ret)
        if op == 'CHOICE_MEMBER':
            args(b, q, key=255)
            offset, ret = {'PRIMARY': (0x001b, 0x0109), 'SECONDARY': (0x004a, 0x01ed),
                           'TERTIARY': (0x006a, 0x023e)}[label]
            return member(b, q, q.key, offset, ret)
        if op == 'CHOICE_BOX_TEXT':
            args(b, q, first=255)
            byte_args(b, 1, 3, 0x26, q.first, 0, 0)
            literal(b, -0x62, 0x001c, 0x0173)
            return Value()
        if op == 'CHOICE_BOX':
            args(b, q)
            return direct(b, 0x3f1, 0x2e8, 16, 0x0178)
        if op == 'CHOICE_PICK':
            args(b, q, refs=('POSITION',), first=255, second=255)
            b.local_pair(-0x32)
            b.local_pair(-0x5b)
            byte_args(b, 0x0d, 0x0a, 0x0f, 1, 5, 0x26, q.first)
            b.pair_from(b.ds, 0x4766)
            byte_args(b, q.second)
            b.local_pair(-0x61)
            b.push_ref(q.object, 'POSITION', loaded=True)
            b.local_pair(-5)
            return low(b.call(0x3c5, 0x34, 40, 0x01dc))
        if op == 'CHOICE_RELEASE':
            args(b, q)
            ds(b, 0x4766)
            return direct(b, 0x3c5, 0x43, 4, 0x027e)
    if op == 'DURATION_FILL':
        need(row == '7D_0000', 'duration fill outside row')
        args(b, q, amount=65535, first=255)
        ds(b, 0x471e)
        b.word_arg(q.amount.value)
        byte_args(b, q.first)
        return direct(b, 0xaf8, 0x16a8, 8, 0x001e)
    if op == 'EXPIRE_EFFECT':
        need(row == '7D_0000', 'expiration outside row')
        args(b, q, refs=('MEMBER', 'NODE'), key=255)
        b.push_ref(q.object, 'MEMBER')
        byte_args(b, q.key)
        b.push_ref(q.other, 'NODE')
        return direct(b, 0xb0, 0x2a, 10, 0x0203)
    from c_selected import dispatch
    return dispatch(b, op, label, q)
