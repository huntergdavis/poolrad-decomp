"""Helper ABI only; branch decisions remain in the typed C routine."""
from c_bridge import Value, need, present


SCALARS = ('key', 'amount', 'first', 'second', 'third', 'fourth')


def args(b, q, *, refs=(), **scalars):
    for k, maximum in scalars.items():
        value = getattr(q, k)
        need(value.present == 1 and value.value <= maximum, 'required service scalar missing or out of range')
    for k in set(SCALARS) - set(scalars):
        value = getattr(q, k)
        need(not value.value and not value.present, 'undeclared service scalar')
    for i, reference in enumerate((q.object, q.other)):
        if i < len(refs):
            b.lease(reference, (refs[i],), True)
        else:
            need(not reference.token and not reference.role, 'undeclared service reference')


def byte_args(b, *values):
    for value in values:
        b.byte_arg(value.value if hasattr(value, 'value') else value)


def literal(b, local, source, ret):
    b.local_pair(local)
    b.pair((b.cs << 16) | source)
    return b.call(0xaf8, 0xb0b, 4, ret)


def low(reply):
    return present(reply['ax'] & 255) if reply is not None else Value()


def word(reply):
    return present(reply['ax']) if reply is not None else Value()


def service(b, op, label, q):
    row = b.row
    if op == 'SELECT_TARGET':
        ret = {'38_2B7D': 0x2b8f, '38_2A87': 0x2a99}[row]
        args(b, q, refs=('MEMBER',))
        b.push_ref(q.object, 'MEMBER')
        reply = b.call(0, 0x101d, 4, ret)
        return Value() if reply is None else Value(ref=b.mint((reply['dx'] << 16) | reply['ax'], 'TARGET'))
    if op == 'CLEAR_KEY':
        ret = {('38_29F0', 'PRIMARY'): 0x29fa, ('38_29F0', 'SECONDARY'): 0x2a01,
               ('38_2556', 'PRIMARY'): 0x256a, ('38_2556', 'SECONDARY'): 0x259c}[row, label]
        args(b, q, key=255)
        byte_args(b, q.key)
        b.call(0, 0, 2, ret)
    elif op == 'POISON':
        ret = {'38_1685': 0x1695, '38_170B': 0x171b}[row]
        args(b, q, refs=('RECORD',), first=255)
        b.push_ref(q.object, 'RECORD')
        byte_args(b, q.first)
        b.call(0, 0x1545, 6, ret)
    elif op in ('ROLL_DIRECT', 'ROLL_LATCHED', 'HEAL_ROLL'):
        off, ret = {('38_1730', 'ROLL_DIRECT'): (0x48, 0x173e),
                    ('38_2C1C', 'ROLL_DIRECT'): (0x48, 0x2c44),
                    ('38_2B20', 'ROLL_LATCHED'): (0x4d, 0x2b57),
                    ('38_2D38', 'ROLL_LATCHED'): (0x4d, 0x2d6f),
                    ('86_106B', 'HEAL_ROLL'): (0x48, 0x108a)}[row, op]
        args(b, q, refs=('TARGET',) if op == 'HEAL_ROLL' else (), first=255, second=255)
        if op == 'HEAL_ROLL':
            b.push_ref(q.object, 'TARGET')
        byte_args(b, q.first, q.second)
        r = b.call(0xb0, off, 4, ret)
        return word(r) if op == 'HEAL_ROLL' else low(r)
    elif op == 'APPEND':
        ret = {'38_10DE': 0x1162, '38_1730': 0x175a}[row]
        args(b, q, refs=('RECORD',), key=255, amount=65535, first=255, second=255)
        b.push_ref(q.object, 'RECORD')
        byte_args(b, q.key)
        b.word_arg(q.amount.value)
        byte_args(b, q.first, q.second)
        b.call(0xb0, 0x52, 12, ret)
    elif op == 'DISEASE_GATE':
        need(row == '38_10DE', 'disease gate outside row')
        args(b, q, refs=('RECORD',), key=255, first=255, amount=65535)
        b.push_ref(q.object, 'RECORD')
        byte_args(b, q.key, q.first)
        b.word_arg(q.amount.value)
        return low(b.call(0, 0x1f, 10, 0x10fd))
    elif op == 'DISEASE_LOOKUP':
        need(row == '38_10DE', 'disease lookup outside row')
        args(b, q, refs=('RECORD',), key=255)
        b.push_ref(q.object, 'RECORD')
        byte_args(b, q.key)
        b.local_pair(-4)
        return low(b.call(0xba, 0x2199, 10, 0x1147))
    elif op == 'DISEASE_NOTICE_LOAD':
        need(row == '38_10DE', 'disease notice outside row')
        args(b, q, refs=('RECORD',))
        b.push_ref(q.object, 'RECORD')
        literal(b, -16, 0x10d2, 0x1120)
    elif op in ('DISEASE_NOTICE_SHOW', 'MISSILE_SHOW'):
        ret = {('38_10DE', 'DISEASE_NOTICE_SHOW'): 0x112b, ('38_2556', 'MISSILE_SHOW'): 0x258a}[row, op]
        args(b, q, first=255, second=255)
        byte_args(b, q.first, q.second)
        b.call(0xba, 0x16ec, 12, ret)
    elif op == 'MISSILE_TEXT':
        need(row == '38_2556', 'missile notice outside row')
        args(b, q)
        b.pair_from(b.ss, b.bp + 12)
        literal(b, -14, 0x2548, 0x257f)
    elif op == 'ITEM_REFRESH':
        need(row == '38_30A5', 'item refresh outside row')
        args(b, q)
        b.call(0xba, 0x2b88, 0, 0x30fb)
    elif op == 'ACTOR_UPDATE':
        need(row == '38_30A5', 'actor update outside row')
        args(b, q, refs=('ACTOR',), first=255, second=255, third=255)
        b.push_ref(q.object, 'ACTOR')
        byte_args(b, q.first, q.second, q.third)
        b.call(0xb0, 0x7f, 10, 0x3110)
    elif op in ('NOTICE_LOAD', 'NOTICE_DISPATCH'):
        local, source, copy_ret, show_ret = {
            ('86_225D', 'BLINDNESS'): (-9, 0x2254, 0x2282, 0x2286),
            ('86_234C', 'DISEASE'): (-12, 0x2340, 0x2371, 0x2375),
            ('86_19C3', 'HAMMER'): (-1, 0x19c2, 0x19e8, 0x19ec),
        }[row, label]
        if op == 'NOTICE_LOAD':
            args(b, q, key=255, first=255, second=255, third=255, fourth=255)
            byte_args(b, q.key, q.first, q.second, q.third, q.fourth)
            literal(b, local, source, copy_ret)
        else:
            args(b, q)
            b.call(0, 0x8c3, 14, show_ret)
    elif op == 'HEAL_APPLY':
        need(row == '86_106B', 'heal outside row')
        args(b, q, amount=65535, first=255)
        b.word_arg(q.amount.value)
        byte_args(b, q.first)
        return low(b.call(0xb0, 0x89, 8, 0x1093))
    elif op == 'HEAL_REFRESH':
        need(row == '86_106B', 'heal refresh outside row')
        args(b, q, refs=('TARGET',))
        b.push_ref(q.object, 'TARGET')
        b.call(0xba, 0x234a, 4, 0x10a4)
    elif op == 'BLIND_REMOVE':
        need(row == '86_2217', 'blindness removal outside row')
        args(b, q, refs=('TARGET',), key=255)
        b.push_ref(q.object, 'TARGET')
        byte_args(b, q.key)
        return low(b.call(0xb0, 0x6b, 6, 0x222d))
    elif op == 'BLIND_TEXT':
        need(row == '86_2217', 'blindness text outside row')
        args(b, q, refs=('TARGET',), first=255)
        b.push_ref(q.object, 'TARGET')
        byte_args(b, q.first)
        literal(b, -8, 0x220f, 0x224b)
    elif op == 'BLIND_REFRESH':
        need(row == '86_2217', 'blindness refresh outside row')
        args(b, q)
        b.call(0xba, 0x1feb, 10, 0x2250)
    elif op == 'HAMMER_EFFECT':
        need(row == '86_19C3', 'hammer effect outside row')
        args(b, q, refs=('TARGET',), key=255, first=255)
        byte_args(b, q.key)
        b.push_ref(q.object, 'TARGET')
        b.push(0)
        b.word_arg(0)
        byte_args(b, q.first)
        b.call(0xb0, 0x25, 12, 0x1a05)
    elif op == 'LOOKUP_TEST':
        need(row == 'BA_0B73', 'indexed lookup outside row')
        args(b, q, refs=('RECORD',), key=255)
        b.push_ref(q.object, 'RECORD')
        byte_args(b, q.key)
        b.local_pair(-6)
        return low(b.call(0, 0x2199, 10, 0x0ba1))
    elif op in ('SLOT_CLEANUP', 'SLOT_UPDATE', 'SLOT_PREPARE', 'SLOT_PROBE'):
        need(row == '5E_3A86', 'slot helper outside row')
        if op == 'SLOT_CLEANUP':
            args(b, q, refs=('SLOT_MEMBER',), key=255)
            b.push_ref(q.object, 'SLOT_MEMBER')
            byte_args(b, q.key)
            b.push(0)
            b.word_arg(0)
            b.call(0xb0, 0x2a, 10, 0x3add)
        elif op == 'SLOT_UPDATE':
            ret = {'PRIMARY': 0x3aff, 'SECONDARY': 0x3b73}[label]
            args(b, q, refs=('ACTOR', 'SLOT'), key=255)
            b.push_ref(q.object, 'ACTOR')
            byte_args(b, q.key)
            b.push_ref(q.other, 'SLOT')
            b.call(0xb0, 0x2a, 10, ret)
        elif op == 'SLOT_PREPARE':
            args(b, q, refs=('ACTOR', 'SLOT_MEMBER'), first=255)
            b.push_ref(q.object, 'ACTOR')
            b.push_ref(q.other, 'SLOT_MEMBER')
            byte_args(b, q.first)
            b.push(0)
            b.word_arg(0)
            b.local_pair(-1)
            b.call(0, 0x1884, 18, 0x3b45)
        else:
            args(b, q, refs=('ACTOR',))
            b.push_ref(q.object, 'ACTOR')
            return low(b.call(0xba, 0x2637, 4, 0x3b50))
    elif op == 'NOTIFY_ITEM_SLOT':
        need(row == '86_328A', 'item notification outside row')
        args(b, q, refs=('ITEM', 'ACTOR'))
        b.push_ref(q.other, 'ACTOR')
        b.push_ref(q.object, 'ITEM')
        b.call(0xba, 0x1509, 8, 0x32ff)
    else:
        from c_more import extra
        return extra(b, op, label, q)
    return Value()
