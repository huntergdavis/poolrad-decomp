"""Helper ABI only; branch decisions remain in the typed C routine."""
from e_bridge import Value, need, present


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


NOTICES = {
    '86_1A8A': ('MIRROR', -14, 0x1a7c, 0x1ab8, 0x1abc),
    '86_190F': ('CHARM', -15, 0x1904, 0x19ba, 0x19be),
    '86_30A2': ('READING', -11, 0x3097, 0x30c7, 0x30cb),
    '86_10A7': ('WORKER', -1, 0x10a6, 0x10d5, 0x10d9),
    '86_1822': ('SILENCE', -12, 0x1816, 0x1847, 0x184b),
    '86_1439': ('MISSILE', -2, 0x1438, 0x1485, 0x1489),
    '86_1A4F': ('KNOCK', -12, 0x1a43, 0x1a74, 0x1a78),
}
CHOICE = {'ADD_PREPARED': (0x28d,0x611), 'ADD_EXPENDED': (0x28d,0x64d),
          'ADD_KNOWN': (0x28d,0x67d), 'ADD_AVAILABLE': (0x28d,0x70d),
          'INVENTORY': (0x44e,0x691)}
CLASS = {'38_2915':0x2924, '86_0729':0x73f, '86_1439':0x1448}


def notice(b, op, label, q):
    want, dst, src, load, dispatch = NOTICES[b.row]
    need(label == want, 'mismatched notice')
    if op == 'NOTICE_SHOW':
        args(b,q)
        b.call(0,0x8c3,14,dispatch)
    elif op == 'MIRROR_ROLL':
        need(label == 'MIRROR', 'wrong roll family')
        args(b,q,key=255,first=255,second=255)
        b.staged = q.key.value
        byte_args(b,q.key,q.first,q.second)
        return word(b.call(0xb0,0x48,4,0x1a9f))
    elif op == 'WORKER_ROLL':
        need(label in ('WORKER','MISSILE'), 'wrong worker')
        args(b,q,key=255,first=255,second=255)
        b.staged = q.key.value
        byte_args(b,q.key,0,0)
        if label == 'MISSILE':
            b.high = 0
        byte_args(b,q.first,q.second)
        return word(b.call(0xb0,0x4d,4,0x1465 if label == 'MISSILE' else 0x10c2))
    else:
        need(op == 'NOTICE_TEXT', 'unknown notice call')
        args(b,q,key=255,first=65535 if label=='MIRROR' else 255,second=255,
             third=65535 if label in ('WORKER','MISSILE') else 255,fourth=255)
        if label in ('MIRROR','WORKER','MISSILE'):
            need(b.staged == q.key.value, 'changed pending spell')
            b.staged = None
            if label == 'MIRROR':
                b.word_arg(q.first.value)
                byte_args(b,q.second,q.third,q.fourth)
            else:
                need(q.first.value == q.second.value == 0, 'changed pending options')
                b.word_arg(q.third.value)
                b.byte_arg(q.fourth.value)
        else:
            byte_args(b,q.key,q.first,q.second,q.third,q.fourth)
        literal(b,dst,src,load)
    return Value()


def collect(b,op,q):
    if op == 'SAME_REFERENCE':
        args(b,q,refs=('MEMBER','MEMBER'))
        # Exact pair comparison, not normalized physical address equality.
        a = b.physical(q.object,'MEMBER',allow_nil=True)
        c = b.physical(q.other,'MEMBER',allow_nil=True)
        return present(int(a == c))
    if op in ('FIRST_X','FIRST_Y','MARK_X','MARK_Y'):
        extra = {'first':65535} if op == 'MARK_Y' else {}
        args(b,q,refs=('MEMBER',),**extra)
        if op == 'MARK_Y':
            b.word_arg(q.first.value)
        if op.startswith('MARK'):
            b.high = 0
        b.push_ref(q.object,'MEMBER')
        ret = dict(FIRST_X=0x20e7,FIRST_Y=0x20f7,MARK_X=0x23b5,MARK_Y=0x23ce)[op]
        reply = b.call(0x3e0,0x5c if op.endswith('X') else 0x61,4,ret)
        return (word if op.startswith('MARK') else low)(reply)
    if op == 'MARK_POSITION':
        args(b,q,second=65535)
        b.word_arg(q.second.value)
        b.call(0x3e0,0x34,4,0x23d4)
    elif op in ('PICK_LINK','PICK_AREA','PICK_NEXT'):
        args(b,q,key=255,first=255,second=255)
        byte_args(b,q.key,q.first,q.second)
        b.local_pair(-10)
        return low(b.call(0,0x1e16,10,dict(PICK_LINK=0x2140,PICK_AREA=0x2238,PICK_NEXT=0x230e)[op]))
    elif op in ('AREA_LINKED','AREA_RANGE'):
        args(b,q,refs=('LIST',),key=255,first=255,second=255,third=255,fourth=255)
        b.high = b.area_high
        byte_args(b,q.first,q.second)
        b.word_arg(q.key.value)
        byte_args(b,q.third,q.fourth)
        b.push_ref(q.object,'LIST')
        b.call(0x3db,0x3e,14,0x21ae if op=='AREA_LINKED' else 0x226e)
    elif op == 'DUPLICATE_TEXT':
        args(b,q)
        literal(b,-33,0x20ad,0x2393)
    elif op == 'DUPLICATE_SHOW':
        args(b,q)
        b.call(0xba,0x1693,4,0x2398)
    else:
        need(False,'unknown collection service')
    return Value()


def service(b, op, label, q):
    row = b.row
    if op in ('NOTICE_TEXT','NOTICE_SHOW','MIRROR_ROLL','WORKER_ROLL'):
        if op == 'MIRROR_ROLL':
            need(label=='NO_LABEL','unexpected roll label')
            label='MIRROR'
        return notice(b,op,label,q)
    if op not in ('CURSE_TEXT','CURSE_SHOW'):
        need(label=='NO_LABEL','unexpected label')
    if row=='5E_20C3':
        return collect(b,op,q)
    if op=='CLASS_VALUE':
        args(b,q,key=255)
        b.byte_arg(q.key.value)
        return low(b.call(0xba,0x26c2,2,CLASS[row]))
    if op=='EFFECT_QUERY' and row in ('9E_0FD2','86_185B'):
        args(b,q,refs=('MEMBER',),key=255)
        b.push_ref(q.object,'MEMBER')
        b.byte_arg(q.key.value)
        b.local_pair(-4)
        return low(b.call(0xba,0x2199,10,0xfeb if row=='9E_0FD2' else 0x1896))
    if op=='REMOVE_EFFECT' and row=='9E_0FD2':
        args(b,q,refs=('MEMBER','NODE'),key=255)
        b.push_ref(q.object,'MEMBER')
        b.byte_arg(q.key.value)
        b.push_ref(q.other,'NODE')
        b.call(0,0x26,10,0x1002)
    elif op in ('ROLL','LATCH_ROLL'):
        args(b,q,first=255,second=255)
        byte_args(b,q.first,q.second)
        return low(b.call(*{('ROLL','38_2915'):(0xb0,0x48,4,0x2964),
                            ('LATCH_ROLL','9E_0E2E'):(0,0xde3,4,0xe46)}[op,row]))
    elif op=='CLEAR_PENDING' and row=='38_2915':
        args(b,q,key=255)
        b.byte_arg(q.key.value)
        b.call(0,0,2,0x2970)
    elif op=='SAVE':
        args(b,q,refs=('MEMBER',),key=255,amount=255)
        b.push_ref(q.object,'MEMBER')
        byte_args(b,q.key,q.amount)
        return low(b.call(0xb0,0x43,8,{'38_1545':0x1576,'86_136E':0x138e}[row]))
    elif op=='HAS_KEY':
        args(b,q,refs=('MEMBER',),key=255)
        b.push_ref(q.object,'MEMBER')
        b.byte_arg(q.key.value)
        return low(b.call(0xb0,0x6b,6,{'86_136E':0x13a2,'86_2540':0x2556}[row]))
    elif op in ('POISON_TEXT','REDUCTION_TEXT'):
        args(b,q,refs=('MEMBER',))
        b.push_ref(q.object,'MEMBER')
        literal(b,*{('38_1545','POISON_TEXT'):(-12,0x152f,0x1591),
                    ('86_136E','REDUCTION_TEXT'):(-17,0x135d,0x13bd)}[row,op])
    elif op in ('POISON_SHOW','REDUCTION_SHOW'):
        args(b,q,first=255,second=255)
        byte_args(b,q.first,q.second)
        b.call(0xba,0x16ec,12,{('38_1545','POISON_SHOW'):0x159c,
                               ('86_136E','REDUCTION_SHOW'):0x13c8}[row,op])
    elif op=='PAUSE' and row=='38_1545':
        args(b,q)
        b.call(0x709,0xdbe,0,0x15a1)
    elif op=='APPLY_POISON':
        args(b,q,refs=('MEMBER',),key=255,first=65535,second=255,third=255)
        b.push_ref(q.object,'MEMBER')
        b.byte_arg(q.key.value)
        b.word_arg(q.first.value)
        byte_args(b,q.second,q.third)
        b.call(0xb0,0x52,12,{'38_1545':0x15ba,'86_185B':0x1900}[row])
    elif op=='LAST_TEXT' and row=='38_1545':
        args(b,q,refs=('MEMBER',),key=255)
        b.push_ref(q.object,'MEMBER')
        b.byte_arg(q.key.value)
        literal(b,-10,0x153b,0x15d4)
    elif op=='LAST_SHOW' and row=='38_1545':
        args(b,q)
        b.call(0,0x58,10,0x15d8)
    elif op in ('SLOW_TEXT','FILTER_SHOW'):
        args(b,q,key=255,first=255,second=255,third=255,fourth=255)
        byte_args(b,q.key,q.first,q.second,q.third,q.fourth)
        if op=='SLOW_TEXT' and row=='86_185B':
            literal(b,-20,0x184f,0x18cd)
        else:
            need(op=='FILTER_SHOW' and row=='86_0F4F','wrong dispatch site')
            b.local_pair(-41)
            b.call(0,0x8c3,14,0xffe)
    elif op=='SLOW_SHOW' and row=='86_185B':
        args(b,q)
        b.call(0,0x8c3,14,0x18d1)
    elif op=='HEAL_EFFECT' and row=='86_185B':
        args(b,q,refs=('MEMBER',),key=255,first=255)
        b.byte_arg(q.key.value)
        b.push_ref(q.object,'MEMBER')
        b.pair(0)
        b.high=0
        b.byte_arg(q.first.value)
        b.call(0xb0,0x25,12,0x18e8)
    elif op in ('CURSE_TEXT','CURSE_SHOW') and row=='86_2540':
        need(label in ('CURSE','ITEM_CURSE'),'bad curse label')
        if op=='CURSE_TEXT':
            args(b,q,refs=('MEMBER',),key=255)
            b.push_ref(q.object,'MEMBER')
            b.byte_arg(q.key.value)
            literal(b,*((-18,0x251e,0x2574) if label=='CURSE' else (-26,0x252b,0x25ea)))
        else:
            args(b,q)
            b.call(0xba,0x1feb,10,0x2579 if label=='CURSE' else 0x25ef)
    elif op in ('ADVANCE_TIME','ADVANCE_OTHER') and row=='7D_0BB2':
        args(b,q,refs=('MEMBER',))
        b.push_ref(q.object,'MEMBER')
        b.local_pair(-7)
        return low(b.call(0,0x9e7 if op=='ADVANCE_TIME' else 0x925,8,
                          0xc18 if op=='ADVANCE_TIME' else 0xc30))
    elif row=='86_059C':
        args(b,q,key=255)
        off,ret = (0x51c,0x6ac if q.key.value else 0x69f) if op=='SPELLS' else CHOICE[op]
        b.byte_arg(q.key.value)
        b.call(0,off,2,ret)
    elif op=='SELECT_RESET' and row=='86_0A91':
        args(b,q)
        b.call(0xba,0x27d9,0,0xae7)
    elif op=='SELECT_TEXT' and row=='86_0A91':
        args(b,q)
        literal(b,-23,0xa7e,0xaf6)
    elif op=='SELECT_TARGET' and row=='86_0A91':
        args(b,q,key=255)
        b.byte_arg(q.key.value)
        b.pair((b.ds<<16)|0x6db5)
        b.call(0xba,0x2c48,10,0xb03)
    elif op=='COPY_TITLE' and row=='86_0F4F':
        args(b,q,refs=('TEXT',),amount=65535)
        b.push_ref(q.object,'TEXT',loaded=True)
        b.local_pair(-41)
        b.word_arg(q.amount.value)
        b.call(0xaf8,0xb25,10,0xf68)
    elif op=='TEST_TARGET' and row=='86_0F4F':
        args(b,q,refs=('MEMBER',),key=255)
        b.push_ref(q.object,'MEMBER')
        b.byte_arg(q.key.value)
        return low(b.call(0xba,0x2433,6,0xfc4))
    elif op=='INSTALL' and row=='86_3413':
        k=q.key.value
        if k in (0,68):
            args(b,q,key=68)
            slot,code,site=(0x6b84,0x34,0x341a) if not k else (0x6988,0x15b,0x37a5)
        else:
            args(b,q,key=67,amount=53)
            slot,code,site=0x6b88+4*(k-1),0x4d+5*q.amount.value,0x343e+13*(k-1)
        b.store(b.ds,slot,4,b.fetch(b.cs,site,2)<<16 | code)
    else:
        need(False,'ungranted service')
    return Value()
