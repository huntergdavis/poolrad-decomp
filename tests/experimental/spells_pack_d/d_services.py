"""Pack D helper wire bindings. Gameplay branch decisions stay in C."""
from d_bridge import Value, need, present, signed


SCALARS=('key','amount','first','second','third','fourth')


def args(b,q,*,refs=(),**scalars):
    for k,maximum in scalars.items():
        v=getattr(q,k)
        need(v.present==1 and v.value<=maximum,'required service scalar missing or out of range')
    for k in set(SCALARS)-scalars.keys():
        v=getattr(q,k)
        need(not v.present and not v.value,'undeclared service scalar')
    for i,r in enumerate((q.object,q.other)):
        if i<len(refs): b.lease(r,(refs[i],),True)
        else: need(not r.token and not r.role,'undeclared service reference')


def bytes_args(b,*values):
    for v in values: b.byte_arg(v.value if hasattr(v,'value') else v)


def cs(b,off): b.pair((b.cs<<16)|(off&65535))
def ds(b,off): b.pair((b.ds<<16)|(off&65535))
def low(r): return present(r['ax']&255) if r is not None else Value()
def word(r): return present(r['ax']) if r is not None else Value()
def flag(r): return present(int(bool(r['flags']&0x40))) if r is not None else Value()


def direct(b,seg,off,pop,ret):
    b.call(seg,off,pop,ret)
    return Value()


def literal(b,local,source,ret):
    b.local_pair(local)
    cs(b,source)
    return direct(b,0xaf8,0xb0b,4,ret)


def zero_pair(b):
    b.push(0)
    b.word_arg(0)


def effect_lookup(b,label,q):
    role,offset,ret={('38_2814','PRIMARY'):('RECORD',-4,0x282d),('38_2814','SECONDARY'):('RECORD',-4,0x2844),
                     ('1E_02ED','NO_LABEL'):('MEMBER',-4,0x032d),('38_1E77','NO_LABEL'):('TARGET',-6,0x1fdf),
                     ('9E_175D','NO_LABEL'):('MEMBER',-5,0x17a9)}[b.row,label]
    args(b,q,refs=(role,),key=255)
    b.push_ref(q.object,role)
    bytes_args(b,q.key)
    b.local_pair(offset)
    return low(b.call(0xba,0x2199,10,ret))


def remove(b,label,q):
    row=b.row
    if row=='86_2385':
        args(b,q,refs=('TARGET','NODE'),key=255)
        b.push_ref(q.object,'TARGET')
        bytes_args(b,q.key)
        b.push_ref(q.other,'NODE')
        return direct(b,0xb0,0x2a,10,0x2486)
    role,seg,off,ret={('38_317A','NO_LABEL'):('RECORD',0xb0,0x2a,0x3197),
                      ('1E_02ED','NO_LABEL'):('MEMBER',0xb0,0x2a,0x03b6),
                      ('9E_100A','NO_LABEL'):('RECORD',0,0x26,0x1035),
                      ('86_228A','PRIMARY'):('TARGET',0xb0,0x2a,0x22df),
                      ('86_228A','SECONDARY'):('TARGET',0xb0,0x2a,0x22f5),
                      ('86_228A','TERTIARY'):('TARGET',0xb0,0x2a,0x2323)}[row,label]
    args(b,q,refs=(role,),key=255)
    b.push_ref(q.object,role)
    bytes_args(b,q.key)
    zero_pair(b)
    return direct(b,seg,off,10,ret)


NOTICES={'86_17E9':(-18,0x17d7,0x180e,0x1812), '86_263D':(-12,0x2631,0x2662,0x2666),
         '86_1499':(-12,0x148d,0x14be,0x14c2), '86_24D6':(-11,0x24cb,0x2516,0x251a)}


def notice(b,op,label,q):
    row=b.row
    if row in NOTICES:
        local,text,copy,show=NOTICES[row]
        need(label=='NO_LABEL','label outside wrapper')
        if op=='DISPATCH_NOTICE':
            args(b,q)
            return direct(b,0,0x8c3,14,show)
        if row=='86_24D6':
            args(b,q,amount=65535,first=255,second=255,third=255)
            b.word_arg(q.amount.value)
            bytes_args(b,q.first,q.second,q.third)
        else:
            args(b,q,key=255,first=255,second=255,third=255,fourth=255)
            bytes_args(b,q.key,q.first,q.second,q.third,q.fourth)
        return literal(b,local,text,copy)
    need(op=='COPY_NOTICE','notice dispatch outside wrapper')
    if row=='1E_02ED':
        args(b,q)
        payload={'PRIMARY':(-0x118,0x02cf,0x0354),'SECONDARY':(-0x114,0x02e0,0x0373)}[label]
        return literal(b,*payload)
    if row=='38_1E77':
        if label=='PRIMARY':
            args(b,q,refs=('RECORD',))
            b.push_ref(q.object,'RECORD')
            return literal(b,-0x11,0x1e63,0x1f1e)
        need(label=='SECONDARY','gaze notice label')
        args(b,q,amount=65535)
        b.word_arg(q.amount.value)
        return literal(b,-0x13,0x1e6c,0x1fc5)
    if row=='86_2C43':
        args(b,q,refs=('TARGET',))
        b.push_ref(q.object,'TARGET')
        return literal(b,-0x19,0x2c37,0x2de9)
    if row=='86_2385':
        args(b,q,refs=('TARGET',),first=255)
        b.push_ref(q.object,'TARGET')
        bytes_args(b,q.first)
        return literal(b,-0x1c,0x2379,0x24b7)
    from d_combat_services import extra
    return extra(b,op,label,q)


def choice(b,op,label,q):
    need(b.row=='86_028D','choice helper outside selected row')
    if op=='CHOICE_BUFFER':
        args(b,q,amount=65535)
        ret={'PRIMARY':0x02b3,'SECONDARY':0x0324,'TERTIARY':0x03a1}[label]
        b.word_arg(q.amount.value)
        r=b.call(0xaf8,0x23f,2,ret)
        return Value() if r is None else Value(ref=b.mint((r['dx']<<16)|r['ax'],'NODE',zero_view=True))
    if op=='CHOICE_COPY':
        ret={'PRIMARY':0x0390,'SECONDARY':0x03e3,'TERTIARY':0x03f8,'QUATERNARY':0x042f}[label]
        if label=='PRIMARY':
            args(b,q,refs=('NODE',),key=255)
            ds(b,0x0a79+41*signed(q.key.value))
        else:
            args(b,q,refs=('NODE',))
            if label!='QUATERNARY': cs(b,0x0287 if label=='SECONDARY' else 0x028a)
        b.push_ref(q.object,'NODE',loaded=True)
        b.word_arg(40)
        return direct(b,0xaf8,0xb25,10,ret)
    need(op=='CHOICE_APPEND','invalid choice operation')
    if label=='PRIMARY':
        args(b,q,refs=('NODE',))
        b.local_pair(-0x106)
        b.push_ref(q.object,'NODE',loaded=True)
        return direct(b,0xaf8,0xb0b,4,0x0408)
    need(label=='SECONDARY','item append label')
    args(b,q,key=127)
    ds(b,0x28e9+41*q.key.value)
    return direct(b,0xaf8,0xb98,4,0x0421)


def service(b,op,label,q):
    row=b.row
    if op=='COMPARE_TEXT':
        base,ret={'38_0679':(0x0332,0x06d2),'38_11F9':(0x03f2,0x1255)}[row]
        args(b,q,refs=('TARGET',),key=255)
        b.push_ref(q.object,'TARGET',loaded=True)
        ds(b,base+16*q.key.value)
        return flag(b.call(0xaf8,0xc10,8,ret))
    if op=='REMOVE_KEY': return remove(b,label,q)
    if op=='LOOKUP_EFFECT': return effect_lookup(b,label,q)
    if op=='CLEAR_LATCH':
        need(row=='38_2E08','clear-latch helper outside row')
        ret={'PRIMARY':0x2e12,'SECONDARY':0x2e19,'TERTIARY':0x2e20,'QUATERNARY':0x2e27}[label]
        args(b,q,key=255)
        bytes_args(b,q.key)
        return direct(b,0,0,2,ret)
    if op=='APPEND_EFFECT':
        ret={'38_2814':0x2860,'38_001F':0x004f}[row]
        args(b,q,refs=('RECORD',),key=255,amount=65535,first=255,second=255)
        b.push_ref(q.object,'RECORD')
        bytes_args(b,q.key)
        if row=='38_001F': b.push(q.amount.value)  # PUSH memory does not change AH.
        else: b.word_arg(q.amount.value)
        bytes_args(b,q.first,q.second)
        return direct(b,0xb0,0x52,12,ret)
    if op=='TEST_NODE':
        ret={'6A_019C':0x01c8,'6A_0000':0x008f}[row]
        args(b,q,refs=('NODE',))
        b.push_ref(q.object,'NODE')
        return low(b.call(0x96,0x3e,4,ret))
    if op in ('COPY_NOTICE','DISPATCH_NOTICE'): return notice(b,op,label,q)
    if op=='SPELL_SCALE':
        ret={'86_24D6':0x24e9,'86_2385':0x2399,'86_2BB7':0x2bc6}[row]
        if row=='86_24D6':
            args(b,q,first=255,second=255)
            bytes_args(b,q.first,q.second)
        else:
            args(b,q,first=255)
            bytes_args(b,q.first)
        reply=b.call(0xba,0x26c2,2,ret)
        return word(reply) if row=='86_2BB7' else low(reply)
    if op in ('CLEAR_MEMBER_TAGS','CLEAR_MEMBER_NODE_TAGS'):
        need(row=='6A_0214','party helper outside row')
        args(b,q,refs=('MEMBER',))
        b.push_ref(q.object,'MEMBER')
        return direct(b,0,0x159 if op=='CLEAR_MEMBER_TAGS' else 0x19c,4,0x0239 if op=='CLEAR_MEMBER_TAGS' else 0x0243)
    if op=='REMOVE_DISEASE':
        if row=='86_232F':
            args(b,q)
            return low(b.call(0,0x228a,0,0x2339))
        need(row=='86_228A','disease removal outside row')
        args(b,q,refs=('TARGET',),key=255)
        b.push_ref(q.object,'TARGET')
        bytes_args(b,q.key)
        return low(b.call(0xb0,0x6b,6,{'PRIMARY':0x22a9,'SECONDARY':0x22c1,'TERTIARY':0x2305}[label]))
    if op=='DISPATCH_EFFECT':
        need(row=='9E_0000','dispatch helper outside row')
        args(b,q,key=255,amount=255,first=65535,second=65535,third=65535,fourth=65535)
        for scalar in (q.first,q.second,q.third,q.fourth): b.push(scalar.value)
        bytes_args(b,q.amount)
        b.high=0
        b.indirect(0x001e,0x6828+4*q.key.value,10,0x0022)
        return Value()
    if op in ('TREAT_PROMPT','TREAT_CONFIRM'):
        need(row=='1E_02ED','temple helper outside row')
        if op=='TREAT_PROMPT':
            args(b,q)
            return low(b.call(0,0x13,4,0x0358))
        args(b,q,amount=65535)
        b.word_arg(q.amount.value)
        return low(b.call(0,0xbf,6,0x037b))
    if op=='MEMBER_OF_SET':
        need(row=='9E_175D','healing membership outside row')
        args(b,q,key=255)
        bytes_args(b,q.key)
        cs(b,0x173d)
        return flag(b.call(0xaf8,0xdc0,6,0x177a))
    if op=='HEAL_NOTIFY':
        need(row=='9E_175D','healing notification outside row')
        args(b,q,refs=('MEMBER',),key=255,first=255)
        bytes_args(b,q.key)
        b.push_ref(q.object,'MEMBER')
        zero_pair(b)
        bytes_args(b,q.first)
        return direct(b,0,0,12,0x183b)
    if op=='LEVEL_TEST':
        need(row=='86_2C43','restoration check outside row')
        args(b,q,refs=('TARGET',),key=255)
        b.push_ref(q.object,'TARGET')
        bytes_args(b,q.key)
        return low(b.call(0xba,0x2f57,6,0x2d4f))
    if op=='STORE_RESTORE_POINTS':
        need(row=='86_2C43','restoration point-pair outside row')
        args(b,q,refs=('TARGET',),first=65535,second=65535)
        destinations=[b.field_address(f,q.object,0,True) for f in ('RECORD_POINTS_LOW','RECORD_POINTS_HIGH')]
        need(all(spec.width==2 for spec,_,_ in destinations),'invalid point-pair destinations')
        # Both addresses are resolved against one source-validated owner,
        # even if the low store aliases the source of that owner.
        for (spec,seg,off),v in zip(destinations,(q.first,q.second),strict=True):
            b.store(seg,off,spec.width,v.value)
        b.high=q.first.value>>8
        return Value()
    if op=='RESTORE_UPDATE':
        ret={'86_2C43':0x2dd4,'38_2122':0x235e}[row]
        role='TARGET' if row=='86_2C43' else 'RECORD'
        args(b,q,refs=(role,))
        b.push_ref(q.object,role)
        return direct(b,0xac,0x25,4,ret)
    if op.startswith('CHOICE_'): return choice(b,op,label,q)
    from d_combat_services import extra
    return extra(b,op,label,q)
