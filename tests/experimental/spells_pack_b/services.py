"""Source-derived semantic service bindings; no decisions from fixture cases."""
from bridge import Ref, Refused, clone, encode, need


def call(b, seg, off, pop, ret, out):
    r=b.call(seg,off,pop,ret)
    if r is not None:
        out.word=r['ax']
        out.byte=r['ax']&255
        out.equal=bool(r['flags']&0x40)
    return r


def bytes_args(b,*v):
    for x in v:
        b.byte_arg(x)


def pair_arg(b,q,offset=12,role='member'):
    return b.pair_from(b.ss,b.bp+offset,b.physical(q,role))


def pair_local(b,q,offset,role):
    return b.pair_from(b.ss,b.bp+offset,b.physical(q,role))


def pair_ds(b,q,offset,role):
    return b.pair_from(b.ds,offset,b.physical(q,role))


def push_active(b):
    return b.pair_from(b.ds,0x5d92)


def pending(b):
    return tuple(b.fetch(b.ss,p,2) for p in b.pending)


def signature(q):
    return (q.subject.identity,q.other.identity,q.value,q.amount,q.key,q.a,q.b,q.c,q.d,q.label)


def carry(b, name, q, out, fields=(), pair=False, buffer=None):
    if b.stop:
        return
    v=clone(q)
    captured=pending(b)
    need(len(captured)==len(fields)+2*int(pair)+2*int(buffer is not None),'carried operand shape differs')
    words=captured
    if pair:
        v.subject=b.mint(encode(words[0],words[1]),'carried:'+name)
        words=words[2:]
    if buffer is not None:
        need(encode(*words[-2:])==encode(b.ss,b.bp+buffer),'carried local output identity changed')
        words=words[:-2]
    for field,word in zip(fields,words,strict=True):
        setattr(v,field.removesuffix(':low'),word&255 if field.endswith(':low') else word)
    b.ticket=name,clone(v),captured,b.generation
    out.carried=v


def accept(b, name, q, fields=None):
    need(b.ticket is not None, 'no staged service ticket')
    tag, expected, words, generation=b.ticket
    need(tag==name and generation==b.generation and pending(b)==words,'stale or rebound staged service')
    if fields is None:
        good=signature(q)==signature(expected)
    else:
        key=lambda obj,k: getattr(obj,k).identity if k in ('subject','other') else getattr(obj,k)
        good=all(key(q,k)==key(expected,k) for k in fields)
    need(good,'wrong typed carried operands')
    b.ticket=None


def copy(b,label,tab,out):
    row,slot,code,ret=tab[label]
    need(row==b.row,'wrong-row notice resource')
    b.local_pair(slot)
    b.pair(encode(b.cs,code))
    call(b,0x0af8,0x0b0b,4,ret,out)
    return slot


NOTICES={
 'TRAINING':('0038_017F',-0x10,0x016f,0x019a),
 'GATED_CLEANUP':('0038_3134',-0x1d,0x311b,0x316f),
 'FALL':('0038_2610',-0x0b,0x2605,0x2641),
 'CURSE_PROMPT':('001E_083A',-0x119,0x081e,0x08c1),
 'CURSE_CONFIRM':('001E_083A',-0x117,0x082d,0x08e0),
 'PAIR_NOTICE':('0086_12A5',-0x0d,0x1299,0x132e),
 'ATTACHED_NOTICE':('009E_1656',-0x3c,0x1648,0x16aa),
}


def messages(b,op,label,q,out):
    row,buf,_,_=NOTICES[label]
    need(row==b.row,'ungranted notice')
    if op=='LOAD_NOTICE':
        has_record=label in ('TRAINING','FALL','PAIR_NOTICE','ATTACHED_NOTICE')
        if label in ('TRAINING','FALL','ATTACHED_NOTICE'):
            pair_arg(b,q.subject,22 if label=='ATTACHED_NOTICE' else 12)
        elif label=='PAIR_NOTICE':
            pair_ds(b,q.subject,0x6c95,'target')
        if label=='FALL':
            b.byte_arg(q.key)
        copy(b,label,NOTICES,out)
        carry(b,label,q,out,('key:low',) if label=='FALL' else (),pair=has_record,buffer=buf)
    elif op=='DISPLAY_STANDARD':
        accept(b,label,q)
        bytes_args(b,q.a,q.b)
        ret={'TRAINING':0x01a5,'PAIR_NOTICE':0x1339,'ATTACHED_NOTICE':0x16b5}[label]
        call(b,0x00ba,0x16ec,12,ret,out)
    elif op=='DISPLAY_NOTICE':
        accept(b,label,q)
        need(label=='GATED_CLEANUP','wrong notice kind')
        call(b,0x00ba,0x1693,4,0x3174,out)
    elif op=='RUN_NOTICE_EFFECT':
        accept(b,label,q)
        need(label=='FALL','wrong notice kind')
        call(b,0,0x0058,10,0x2645,out)
    elif op=='READ_ANSWER':
        accept(b,label,q)
        need(label=='CURSE_PROMPT','wrong treatment prompt')
        call(b,0,0x0013,4,0x08c5,out)
    else:
        accept(b,label,q,('label',))
        need(label=='CURSE_CONFIRM','wrong treatment confirmation')
        b.word_arg(q.amount)
        call(b,0,0x00bf,6,0x08e8,out)


def probe(b,q,out):
    if b.row=='0038_1168':
        pair_arg(b,q.subject)
        local,ret=-4,0x11d8
    elif b.row=='001E_083A':
        b.high=0
        pair_ds(b,q.subject,0x5d92,'active')
        local,ret=-9,0x08ad
    elif b.row=='0086_044E':
        pair_ds(b,q.subject,0x5d92,'active')
        local,ret=-5,0x0469
    elif b.row=='0086_151B':
        b.high=0
        slot=b.local(-1)
        pair_ds(b,q.subject,0x6c91+4*slot,'target')
        local,ret=-5,0x15f3
    else:
        need(b.row=='009E_1656','ungranted probe')
        pair_arg(b,q.subject,22)
        need(q.key==b.argument(20),'effect key changed before probe')
        local,ret=-45,0x16cc
    b.byte_arg(q.key)
    b.local_pair(local)
    call(b,0x00ba,0x2199,10,ret,out)
    if b.row=='009E_1656' and not b.stop and out.byte:
        b.attachment_compare=1


def append(b,q,out):
    if b.row in ('0038_27D9','0086_12A5'):
        accept(b,'APPEND',q,('subject','key'))
    else:
        pair_arg(b,q.subject,22 if b.row=='009E_1656' else 12)
        if b.row=='009E_1656':
            need(q.key==b.argument(20),'attachment key rebound')
        b.byte_arg(q.key)
    if b.row=='009E_1656':
        need(q.value==b.argument(18,2),'attachment word rebound')
        b.push(q.value)  # PUSH word [argument]: does not alter the high byte.
    else:
        b.word_arg(q.value)
    if b.row=='009E_1656':
        need(q.a==b.argument(16),'attachment first byte rebound')
    if b.row=='0086_12A5':
        need(q.a==b.local(-1),'post-value result live byte rebound')
    b.byte_arg(q.a)
    if b.row=='009E_1656':
        need(q.b==b.argument(14),'attachment second byte rebound')
    b.byte_arg(q.b)
    ret={'0038_017F':0x01bd,'0038_1472':0x148c,'0038_27D9':0x2810,'0038_1168':0x11f3,
         '0086_12A5':0x1359,'009E_1656':0x1719}[b.row]
    call(b,0 if b.row=='009E_1656' else 0x00b0,0x0e52 if b.row=='009E_1656' else 0x0052,12,ret,out)


def dice(b,op,q,out):
    if b.row=='0038_27D9':
        need(op=='ROLL_FOR_APPEND','ungranted staged roll')
        pair_arg(b,q.subject)
        b.byte_arg(q.key)
    elif b.row=='0038_1699':
        pair_arg(b,q.subject)
    bytes_args(b,q.a,q.b)
    ret={'0038_2DE4':0x2df2,'0038_2992':0x29a0,'0038_1699':0x16ad,'0038_27D9':0x2802,
         '0086_266B':0x2688,'0086_151B':0x1531}[b.row]
    call(b,0x00b0,0x0048,4,ret,out)
    if b.row=='0038_27D9':
        carry(b,'APPEND',q,out,('key:low',),pair=True)
    elif b.row=='0038_1699':
        carry(b,'PARALYSIS',q,out,pair=True)


def cb(b,op,label,q,out):
    if op=='CLEAR_KEY':
        sites={'0038_2DE4':(0x2dfd,0x2e04),'0038_2992':(0x29ab,0x29b2)}[b.row]
        b.byte_arg(q.key)
        return call(b,0,0,2,sites[b.opcount[op]-1],out)
    if op=='CLASS_ROLL':
        need(b.row=='0038_2976','ungranted roll filter')
        b.byte_arg(q.key)
        return call(b,0,0x2915,2,0x2980,out)
    if op=='SELECT_TARGET':
        push_active(b)
        ret=0x2af8 if b.row=='0038_2AE6' else (0x1095,0x10a5)[b.opcount[op]-1]
        r=call(b,0,0x101d,4,ret,out)
        if r is not None:
            raw=encode(r['dx'],r['ax'])
            if b.row=='0038_2AE6':
                b.store(b.ss,b.bp-4,4,raw)
                out.subject=b.mint(raw,'selected',(b.ss,b.bp-4))
            else:
                need(b.row=='0038_1086','ungranted selected ref')
                out.subject=b.mint(raw,'selected')
        return
    if op=='AVOIDANCE':
        need(b.row=='0038_1086','ungranted avoidance')
        b.physical(q.subject,'selected')
        b.push(b.argument(14,2)); b.push(b.argument(12,2)); b.byte_arg(q.key)
        return call(b,0,0x0fac,6,0x10bd,out)
    if op=='QUERY_GET_UP':
        need(b.row=='0038_2866','ungranted get-up query')
        pair_arg(b,q.subject)
        member=b.argument(12,4)
        need(q.key==b.fetch(member>>16,(member+0x32)&65535),'live get-up selector rebound')
        b.byte_arg(q.key)
        return call(b,0x00b0,0x008e,6,0x287f,out)
    if op=='REQUEST_EFFECT':
        pair_arg(b,q.subject)
        b.byte_arg(q.key)
        item=b.argument(8,4)
        need(q.a==b.fetch(item>>16,(item+3)&65535),'effect payload rebound')
        b.byte_arg(q.a); b.word_arg(q.value)
        return call(b,0,0x001f,10,{'0038_2866':0x289c,'0038_1168':0x1187}[b.row],out)
    if op=='INCREMENT_CHECKS':
        need(b.row=='0038_12B2','ungranted counter update')
        b.high=0
        pair_arg(b,q.subject)
        pair_arg(b,q.other,8,'item')
        need(q.key==b.argument(6),'forwarded counter selector rebound')
        b.byte_arg(q.key)
        return call(b,0,0x0c06,10,0x12eb,out)
    if op=='APPLY_PARALYSIS':
        need(b.row=='0038_1699','ungranted paralysis worker')
        accept(b,'PARALYSIS',q,('subject',))
        b.word_arg(q.value);b.byte_arg(q.key)
        return call(b,0,0x15eb,8,0x16b7,out)
    if op=='CHANGE_LINKED_STATE':
        need(b.row=='0038_1168','ungranted linked state update')
        pair_arg(b,q.subject);bytes_args(b,q.key,q.a,q.b)
        return call(b,0x00b0,0x007f,10,0x11af,out)
    if op=='REFRESH_LINKED_STATE':
        need(b.row=='0038_1168','ungranted linked state refresh')
        push_active(b)
        return call(b,0x00ba,0x0767,4,0x11c3,out)
    if op=='COMPARE_LITERAL':
        need(b.row=='0038_1276','ungranted string compare')
        text,ret={'MATCH_FIRST':(0x1268,0x1295),'MATCH_SECOND':(0x1270,0x12a7)}[label]
        raw=b.physical(q.subject,'active')  # LES gathers both before the pushes.
        b.pair(raw);b.pair(encode(b.cs,text))
        return call(b,0x0af8,0x0c10,8,ret,out)
    raise Refused('unknown callback service')


def service(b,op,label,q,out):
    if op in ('LOAD_NOTICE','DISPLAY_STANDARD','DISPLAY_NOTICE','RUN_NOTICE_EFFECT','READ_ANSWER','CONFIRM_COST'):
        return messages(b,op,label,q,out)
    if op=='PROBE_EFFECT':
        return probe(b,q,out)
    if op=='APPEND_EFFECT':
        return append(b,q,out)
    if op in ('ROLL','ROLL_FOR_APPEND'):
        return dice(b,op,q,out)
    if op in ('CLEAR_KEY','CLASS_ROLL','SELECT_TARGET','AVOIDANCE','QUERY_GET_UP','REQUEST_EFFECT',
              'INCREMENT_CHECKS','APPLY_PARALYSIS','CHANGE_LINKED_STATE','REFRESH_LINKED_STATE','COMPARE_LITERAL'):
        return cb(b,op,label,q,out)
    from services_b2 import complex_service
    return complex_service(b,op,label,q,out)
