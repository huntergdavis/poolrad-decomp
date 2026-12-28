"""Exact retained call sites and carry validation for larger Pack D rows."""
from d_bridge import Value,need
from d_services import args,bytes_args,cs,direct,literal,low,word,zero_pair


def gaze_point(b,op,label,q):
    need(b.row=='38_1E77','coordinate binding outside gaze')
    is_x=op=='COORDINATE_X'
    role,at_x,at_y={'PRIMARY':('TARGET',0x1ea1,0x1eb1),'SECONDARY':('RECORD',0x1ed9,0x1ee5),
                    'TERTIARY':('RECORD',0x1f3c,0x1f48),'QUATERNARY':('TARGET',0x1f56,0x1f64)}[label]
    args(b,q,refs=(role,))
    if label=='QUATERNARY' or (label!='PRIMARY' and not is_x):
        need(b.last_result is not None,'coordinate service without preceding reply')
        b.word_arg(b.last_result['ax'])
    b.push_ref(q.object,role)
    return word(b.call(0x3e0,0x5c if is_x else 0x61,4,at_x if is_x else at_y))


def carried(b,*words):
    need([b.fetch(b.ss, off, 2) for off in b.pending]==[x.value for x in words[:-1]] and
         b.last_result is not None and b.last_result['ax']==words[-1].value,'unbound coordinate carry')
    b.word_arg(words[-1].value)


def gaze(b,op,label,q):
    need(b.row=='38_1E77','gaze helper outside row')
    if op=='GAZE_RANGE':
        args(b,q,refs=('RECORD','TARGET'))
        b.push_ref(q.object,'RECORD')
        b.push_ref(q.other,'TARGET')
        return low(b.call(0x68,0x48,8,0x1ec7))
    if op=='GAZE_CELL':
        args(b,q,first=65535,second=65535)
        carried(b,q.first,q.second)
        b.local_pair(-7); b.local_pair(-8); b.local_pair(-2)
        b.pair_from(b.ds,0x6716)
        return low(b.call(0x3db,0x39,20,0x1f02))
    if op=='GAZE_SAVE':
        args(b,q,refs=('TARGET','TARGET'),key=255,amount=65535,first=255,second=255,third=255,fourth=255)
        b.push_ref(q.object,'TARGET')
        bytes_args(b,q.key)
        b.word_arg(0)
        b.word_arg(q.amount.value)
        bytes_args(b,q.first,q.second)
        b.push_ref(q.other,'TARGET')
        bytes_args(b,q.third,q.fourth)
        return word(b.call(0xb0,0x43,8,0x1fb5))
    if op=='GAZE_APPLY':
        args(b,q)
        return direct(b,0xb0,0x84,20,0x1fca)
    if op=='GAZE_FINISH':
        args(b,q,refs=('TARGET','NODE'),key=255,first=255)
        bytes_args(b,q.key)
        b.push_ref(q.object,'TARGET')
        b.push_ref(q.other,'NODE')
        bytes_args(b,q.first)
        return direct(b,0xb0,0x25,12,0x1ffc)
    raise RuntimeError('unbound gaze helper')


def drain(b,op,label,q):
    need(b.row=='38_2122','level drain helper outside row')
    if op=='DRAIN_ACTION':
        if label=='PRIMARY':
            args(b,q,key=255)
            b.local_pair(-0x136); bytes_args(b,q.key)
            return direct(b,0xba,0x1037,2,0x213e)
        if label=='SECONDARY':
            args(b,q)
            cs(b,0x20df)
            return direct(b,0xaf8,0xb98,4,0x2148)
        if label in ('TERTIARY','QUATERNARY'):
            args(b,q)
            if label=='QUATERNARY': cs(b,0x20e7)
            b.local_pair(-0x29); b.word_arg(40)
            return direct(b,0xaf8,0xb25,10,0x2156 if label=='TERTIARY' else 0x216b)
        if label=='FIFTH':
            args(b,q)
            b.local_pair(-0x29)
            return direct(b,0xaf8,0xb98,4,0x218b)
        need(label=='SIXTH','unbound drain label')
        args(b,q,first=255,second=255,third=255)
        bytes_args(b,q.first,q.second,q.third)
        return direct(b,0x3ee,0x25,10,0x225c)
    if op=='COPY_NOTICE':
        if label=='PRIMARY':
            args(b,q,refs=('RECORD',))
            b.push_ref(q.object,'RECORD')
            return literal(b,-0x136,0x20ef,0x2181)
        if label=='TERTIARY':
            args(b,q)
            return literal(b,-0x44,0x210b,0x223e)
        local,src,ret={'SECONDARY':(-0x46,0x20fb,0x21b9),'QUATERNARY':(-0x47,0x20fb,0x22d9),
                       'FIFTH':(-0x41,0x2118,0x234f)}[label]
        args(b,q,refs=('RECORD',),key=255)
        b.push_ref(q.object,'RECORD'); bytes_args(b,q.key)
        return literal(b,local,src,ret)
    if op=='DRAIN_UPDATE':
        args(b,q)
        return direct(b,0,0x58,10,{'SECONDARY':0x21bd,'QUATERNARY':0x22dd,'FIFTH':0x2353}[label])
    if op=='DRAIN_CHECK':
        args(b,q)
        b.push(b.bp)
        r=b.call(0,0x2002,2,{'PRIMARY':0x22ea,'SECONDARY':0x2303,'TERTIARY':0x2316,'QUATERNARY':0x2363}[label])
        if r is not None: b.high=255 if r['ax']&128 else 0
        return low(r)
    if op=='DRAIN_FINISH':
        args(b,q,refs=('RECORD',))
        b.push_ref(q.object,'RECORD')
        return direct(b,0xba,0xbb8,4,0x2393)
    raise RuntimeError('unbound drain helper')


def extra(b,op,label,q):
    row=b.row
    if op in ('COORDINATE_X','COORDINATE_Y'): return gaze_point(b,op,label,q)
    if op.startswith('GAZE_'): return gaze(b,op,label,q)
    if op in ('COPY_NOTICE','DRAIN_ACTION','DRAIN_CHECK','DRAIN_UPDATE','DRAIN_FINISH'): return drain(b,op,label,q)
    if op=='PRESENT_TEXT':
        if row=='86_2385':
            args(b,q)
            return direct(b,0xba,0x1feb,10,0x24bc)
        ret={'38_1E77':0x1f29,'86_2C43':0x2df4,'38_2122':0x2196}[row]
        args(b,q,first=255,second=255)
        bytes_args(b,q.first,q.second)
        return direct(b,0xba,0x16ec,12,ret)
    if op=='ANIMATION':
        ret={'38_1E77':0x1f31,'86_28BC':0x2950}[row]
        args(b,q,key=255)
        bytes_args(b,q.key)
        return direct(b,0xba,0x19de,2,ret)
    if op=='DRAW':
        need(row=='38_1E77','draw outside gaze')
        args(b,q,first=65535,second=65535,third=65535,fourth=65535,key=255,amount=255)
        carried(b,q.first,q.second,q.third,q.fourth)
        bytes_args(b,q.key,q.amount)
        return direct(b,0xba,0x1a29,12,0x1f70)
    if op=='FIND_CELLS':
        need(row=='86_28BC','cell lookup outside square damage')
        args(b,q,first=255,second=255)
        bytes_args(b,q.first,q.second)
        b.local_pair(-5); b.local_pair(-6)
        return direct(b,0x3e0,0x3e,12,0x28e0)
    if op=='SQUARE_SAVE':
        need(row=='86_28BC','save outside square damage')
        args(b,q,refs=('TARGET',),first=255,second=255,third=255,fourth=255)
        b.push_ref(q.object,'TARGET')
        bytes_args(b,q.first,q.third)
        # The inner operand is reread from its saved frame pair at this site.
        b.pair_from(b.ss,b.bp-4)
        bytes_args(b,q.second,q.fourth)
        return word(b.call(0xb0,0x43,8,0x2942))
    if op=='SQUARE_APPLY':
        need(row=='86_28BC','apply outside square damage')
        args(b,q,amount=65535)
        b.word_arg(q.amount.value)
        return direct(b,0xb0,0x7f,10,0x2948)
    if op=='ROLL':
        if row=='86_2BB7':
            args(b,q,amount=65535,second=255)
            b.word_arg(q.amount.value)
            bytes_args(b,q.second)
            return low(b.call(0xb0,0x48,4,0x2bcf))
        need(row=='86_2385','roll outside selected rows')
        args(b,q,first=255,second=255)
        bytes_args(b,q.first,q.second)
        return low(b.call(0xb0,0x48,4,0x2468))
    if op in ('APPLY_SQUARE','APPLY_SECONDARY'):
        need(row=='86_2BB7','lightning helper outside row')
        args(b,q,first=255,second=255,third=255,fourth=255)
        bytes_args(b,q.first,q.second,q.third,q.fourth)
        if op=='APPLY_SQUARE':
            b.local_pair(-2)
            return direct(b,0,0x28bc,12,0x2bea)
        return direct(b,0,0x295b,8,0x2bfb)
    raise RuntimeError('unbound typed service')
