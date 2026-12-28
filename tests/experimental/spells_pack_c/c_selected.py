"""Selected-dispatch adapter: registered direct sites and two indirect sites."""
from c_bridge import Value, need
from c_services import args, byte_args, literal, low
from c_more import direct, ds


def dispatch(b, op, label, q):
    need(b.row == '86_0C20', 'unbound typed service')
    if op == 'DISPATCH_TEXT':
        args(b, q)
        local, source, ret, staged_line = {
            'PRIMARY': (-0x23, 0x0bae, 0x0c95, 0x14), 'SECONDARY': (-0x13, 0x0bc8, 0x0ca9, None),
            'TERTIARY': (-0x13, 0x0bd2, 0x0cde, 0x13), 'QUATERNARY': (-0x22, 0x0bdc, 0x0cfb, 0x14),
            'FIFTH': (-0x12, 0x0bf5, 0x0d0f, None), 'SIXTH': (-0x17, 0x0c04, 0x0eef, None),
            'SEVENTH': (-0x25, 0x0c12, 0x0f10, None),
        }[label]
        if staged_line is not None:
            byte_args(b, 1, staged_line, 0x0a)
        literal(b, local, source, ret)
        return Value()
    if op == 'DISPATCH_PRINT':
        ret = {'PRIMARY': 0x0c7d, 'SECONDARY': 0x0c9a, 'TERTIARY': 0x0ce3, 'QUATERNARY': 0x0d00}[label]
        if label == 'PRIMARY':
            args(b, q, key=255)
            byte_args(b, 1, 0x13, 0x0a)
            ds(b, 0x28e9 + 0x29 * q.key.value)
        else:
            args(b, q)
        return direct(b, 0x709, 0x626, 10, ret)
    if op == 'DISPATCH_ASK':
        args(b, q)
        ret = {'PRIMARY': 0x0cb7, 'SECONDARY': 0x0d1d, 'TERTIARY': 0x0efd}[label]
        byte_args(b, *( (0x0e, 0x0a, 0x0f) if label == 'TERTIARY' else (0x0d, 0x0f, 0x0a)))
        return low(b.call(0x3c5, 0x39, 10, ret))
    if op == 'DISPATCH_USE':
        ret = {'PRIMARY': 0x0cc4, 'SECONDARY': 0x0eac, 'TERTIARY': 0x0f25}[label]
        args(b, q, key=255)
        byte_args(b, q.key)
        return direct(b, 0xba, 0x148b, 2, ret)
    if op == 'DISPATCH_NOTICE':
        args(b, q, refs=('MEMBER',))
        b.push_ref(q.object, 'MEMBER')
        literal(b, -0x0f, 0x0bfe, 0x0d52)
        return Value()
    if op == 'DISPATCH_SELECT':
        args(b, q, key=255)
        byte_args(b, q.key)
        return direct(b, 0, 0x331a, 10, 0x0d5a)
    if op == 'DISPATCH_TARGET':
        args(b, q, refs=('FLAG',), key=255, first=255)
        byte_args(b, q.key, q.first)
        b.push_ref(q.object, 'FLAG', loaded=True)
        b.indirect(0x0d70, 0x6b84, 8, 0x0d74)
        return Value()
    if op == 'DISPATCH_GRID':
        args(b, q, first=255, second=255, third=255, fourth=255, key=255)
        byte_args(b, q.first, q.second, q.third, q.fourth, q.key)
        return low(b.call(0x3db, 0x34, 10, 0x0dcf))
    if op in ('DISPATCH_FRAME', 'DISPATCH_PRESENT'):
        args(b, q, refs=('MEMBER',), key=255, first=255, second=255)
        b.push_ref(q.object, 'MEMBER')
        byte_args(b, q.key, q.first, q.second)
        ret = 0x0ded if op == 'DISPATCH_FRAME' else {'PRIMARY': 0x0e73, 'SECONDARY': 0x0e91}[label]
        return direct(b, 0x3e0, 0x57, 10, ret)
    if op == 'DISPATCH_SOUND':
        args(b, q, amount=65535)
        ret = {'PRIMARY': 0x0df5, 'SECONDARY': 0x0e43}[label]
        b.word_arg(q.amount.value)
        return direct(b, 0x8ae, 0x1a5, 2, ret)
    if op == 'DISPATCH_SOUND_SELECT':
        args(b, q)
        source, ret = {'PRIMARY': (0x262a, 0x0e05), 'SECONDARY': (0x2624, 0x0e14),
                       'TERTIARY': (0x2618, 0x0e1f)}[label]
        b.push(b.fetch(b.ds, source, 2))
        return direct(b, 0x8ae, 0xdc, 2, ret)
    if op == 'DISPATCH_QUERY':
        args(b, q, refs=('MEMBER',), first=255)
        b.push_ref(q.object, 'MEMBER')
        byte_args(b, q.first)
        return low(b.call(0x3e0, 0x4d, 6, 0x0e51))
    if op == 'DISPATCH_PREPARE':
        args(b, q, refs=('MEMBER',))
        b.push_ref(q.object, 'MEMBER')
        return direct(b, 0xb0, 0x5c, 4, 0x0e9c)
    if op == 'DISPATCH_INVOKE':
        args(b, q, key=255)
        b.high = 0
        b.indirect(0x0ebd, 0x6b84 + 4 * q.key.value, 0, 0x0ec1)
        return Value()
    if op == 'DISPATCH_CANCEL':
        args(b, q)
        return direct(b, 0xba, 0x1693, 4, 0x0f15)
    if op == 'DISPATCH_FINISH':
        args(b, q)
        return direct(b, 0xba, 0x17e3, 0, 0x0f31)
    if op == 'DISPATCH_CLEAR':
        args(b, q)
        byte_args(b, 0, 0x17, 0x27, 0x17)
        return direct(b, 0x3f1, 0x137, 8, 0x0f49)
    raise RuntimeError('unbound selected-dispatch service')
