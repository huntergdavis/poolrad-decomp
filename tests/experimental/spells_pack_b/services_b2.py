"""Remaining source-derived bindings; used only by the isolated B matrix."""
from bridge import Refused, encode, need
from services import accept, bytes_args, call, carry, copy, pair_arg, pair_ds, pair_local

DISPATCH_NOTICE={
 'DETECTION':('0086_10E9',-12,0x10dd,0x110e),
 'PARALYSIS':('0086_2F99',-13,0x2f8c,0x2fbe),
 'RESULT_NOTICE':('0086_1190',-1,0x118f,0x11bc),
 'FIREBALL_NOTICE':('0086_266B',-3,0x266a,0x275c),
 'SLEEP_NOTICE':('0086_151B',-18,0x150e,0x1648),
}

# Translation of logical slots to the retained stub offsets only. Each
# segment still comes from its own pinned relocation, not a guessed unit.
HANDLER_OFFSETS=tuple(int(x,16) for x in '''
0000
002a 002f 0034 0039 0264 003e 0043 0048
004d 0052 0057 005c 0264 0061 0066 006b
0070 0075 0264 007a 007f 0084 0089 0264
008e 0093 0264 0098 009d 00a2 00f7 00a7
00ac 00b1 00b6 00bb 00c0 005c 00c5 00ca
00cf 00d4 00d9 00de 0048 004d 00e3 00e8
00ed 00f2 00f7 00f7 00f7 00fc 0101 0106
010b 0110 0115 0264 011a 011f 0264 0124
0129 012e 0133 0138 013d 0142 0147 014c
008e 0093 0151 0156 015b 0160 0165 016a
016f 0174 0179 017e 0183 0188 018d 0000
0192 0197 019c 0264 01a1 01a6 01ab 01b0
01b5 01ba 01bf 01c4 01c9 01ce 01d3 01d8
01dd 01e2 01e7 01ec 01f1 01f6 01fb 0200
0205 020a 020f 0214 0219 021e 0223 0228
022d 0232 0237 023c 0241 0246 0264 024b
024b 024b 0250 0255 024b 024b 025a 024b
025f 024b 024b
'''.split())


def notice_worker(b,op,label,q,out):
    row,buf,_,_=DISPATCH_NOTICE[label]
    need(row==b.row,'ungranted notice worker')
    if op=='LOAD_DISPATCH_NOTICE':
        if label in ('RESULT_NOTICE','FIREBALL_NOTICE'):
            accept(b,'SPELL_PREFIX',q,('label','key','a','b'))
            b.word_arg(q.value)
            b.byte_arg(q.d)
            layout=('key:low','a:low','b:low','value','d:low')
        else:
            bytes_args(b,q.key,q.a,q.b,q.c,q.d)
            layout=('key:low','a:low','b:low','c:low','d:low')
        copy(b,label,DISPATCH_NOTICE,out)
        return carry(b,'WORKER_NOTICE',q,out,layout,buffer=buf)
    accept(b,'WORKER_NOTICE',q)
    ret={'DETECTION':0x1112,'PARALYSIS':0x2fc2,'RESULT_NOTICE':0x11c0,
         'FIREBALL_NOTICE':0x2760,'SLEEP_NOTICE':0x164c}[label]
    return call(b,0,0x08c3,14,ret,out)


def staged_roll(b,op,label,q,out):
    if op=='SPELL_MULTIPLIER':
        ret={'0086_1190':0x11a9,'0086_12A5':0x12b9,'0086_266B':0x269b}[b.row]
        if b.row=='0086_1190':
            bytes_args(b,q.key,q.a,q.b,b.fetch(b.ds,0x681b))
        else:
            b.byte_arg(q.key)
        call(b,0x00ba,0x26c2,2,ret,out)
        if b.row=='0086_1190':
            carry(b,'SPELL_PREFIX',q,out,('key:low','a:low','b:low'))
        return
    if op=='ROLL_SPELL_NOTICE':
        need(b.row=='0086_266B','ungranted spell notice roll')
        bytes_args(b,q.key,q.a,q.b)
        need(q.c==b.local(-1),'fireball roll power rebound')
        bytes_args(b,q.c,q.d)
        call(b,0x00b0,0x004d,4,0x2749,out)
        return carry(b,'SPELL_PREFIX',q,out,('key:low','a:low','b:low'))
    need(b.row=='0086_12A5','ungranted append value')
    pair_ds(b,q.subject,0x6c95,'target')
    b.byte_arg(q.key)
    need(q.a==b.fetch(b.ds,0x681b),'late append spell key rebound')
    b.byte_arg(q.a)
    call(b,0,0x07d6,2,0x134c,out)
    return carry(b,'APPEND',q,out,('key:low',),pair=True)


def ray(b,op,label,q,out):
    need(b.row=='0086_295B','ungranted line service')
    if op=='BEGIN_LINE':
        b.byte_arg(q.key)
        return call(b,0x00ba,0x19de,2,0x2969,out)
    if op=='SAMPLE_CELL':
        first,second=b.fetch(b.ds,0x6db9),lambda:b.fetch(b.ds,0x6dba)
        if label=='OUTBOUND':
            first,second=b.local(-6),lambda:b.local(-4)
        else:
            need(label=='ORIGIN','ungranted sample stage')
        need(q.a==first,'first sample ordinate rebound')
        b.byte_arg(q.a)
        need(q.b==second(),'second sample ordinate rebound')
        b.byte_arg(q.b)
        b.local_pair(-61 if label=='ORIGIN' else -62);b.local_pair(-63)
        return call(b,0x03e0,0x003e,12,0x2980 if label=='ORIGIN' else 0x2a90,out)
    if op in ('CASTING_X','CASTING_Y'):
        pair_ds(b,q.subject,0x5d92,'active')
        return call(b,0x03e0,0x005c if op=='CASTING_X' else 0x0061,4,0x2991 if op=='CASTING_X' else 0x29a1,out)
    if op in ('CLEAR_LINE','OPEN_LINE','ADVANCE_LINE'):
        need(label in ('OUTBOUND','INBOUND'),'ungranted line exchange')
        outbound=label=='OUTBOUND'
        b.local_pair(-26 if outbound else -52)
        if op=='CLEAR_LINE':
            b.word_arg(q.amount);b.byte_arg(q.key)
            return call(b,0x0af8,0x16a8,8,0x29e8 if outbound else 0x2b2b,out)
        if op=='OPEN_LINE':
            return call(b,0x03db,0x002a,4,0x2a50 if outbound else 0x2b51,out)
        return call(b,0x03db,0x002f,4,0x2a76 if outbound else 0x2b5b,out)
    if op=='SHOW_LINE':
        for v,slot in zip((q.a,q.b,q.c,q.d),(-55,-56,-6,-4),strict=True):
            need(v==b.local(slot),'line endpoint rebound')
            b.byte_arg(v)
        bytes_args(b,q.key,q.value)
        return call(b,0x00ba,0x1a29,12,0x2aef,out)
    if op=='APPLY_LINE':
        for v,slot in zip((q.a,q.b,q.c,q.d),(-6,-4,10,8),strict=True):
            need(v==b.argument(slot),'line application operand rebound')
            b.byte_arg(v)
        b.local_pair(-58)
        return call(b,0,0x28bc,12,0x2b08,out)
    raise Refused('ungranted line operation')


def target_scan(b,op,q,out):
    need(b.row=='0086_266B','ungranted fireball path')
    need(q.a==b.fetch(b.ds,0x6db9),'first coordinate rebound')
    b.byte_arg(q.a)
    need(q.b==b.fetch(b.ds,0x6dba),'second coordinate rebound')
    b.byte_arg(q.b)
    if op=='FIND_FIREBALL_TARGETS':
        b.word_arg(q.value)
        bytes_args(b,q.key,q.c)
        b.pair_from(b.ds,0x6716)
        return call(b,0x03db,0x003e,14,0x26c9,out)
    bytes_args(b,q.c,q.d)
    return call(b,0x03e0,0x0052,8,0x2733,out)


def attachment(b,op,q,out):
    need(b.row=='009E_1656','ungranted attachment operation')
    if op=='COPY_ATTACH_TEXT':
        b.pair(b.physical(q.subject,'message'))
        b.local_pair(-41);b.word_arg(q.amount)
        return call(b,0x0af8,0x0b25,10,0x166f,out)
    if op=='PREPARE_ATTACHMENT':
        b.byte_arg(q.key);pair_arg(b,q.subject,22)
        return call(b,0,0x02fa,6,0x1682,out)
    if op=='REMOVE_EFFECT':
        pair_arg(b,q.subject,22)
        need(q.key==b.argument(20),'removal key rebound')
        b.byte_arg(q.key);pair_local(b,q.other,-45,'effect-node')
        return call(b,0,0x0026,10,0x1700,out)
    if op=='REPORT_ATTACHMENT':
        pair_arg(b,q.subject,22);b.byte_arg(q.key);b.local_pair(-41)
        return call(b,0x00ba,0x1feb,10,0x1732,out)
    return call(b,0x00ba,0x17e3,0,0x1737,out)


def encoding(b,op,label,q,out):
    need(b.row=='009E_115C','ungranted pair update')
    if op=='ENCODE_PAIR':
        if label=='ENCODE_DISPLACED':
            saved=b.local(-9,4)
            b.high=((saved>>16)|(saved&65535))>>8
        source,ret={'ENCODE_REJECT':((12,10),0x119c),'ENCODE_DISPLACED':((-10,-11),0x1223),
                    'ENCODE_OUTPUT':((-10,-11),0x1274)}[label]
        need(q.a==b.argument(source[0]),'encoded selector rebound')
        b.byte_arg(q.a)
        need(q.b==b.argument(source[1]),'encoded alternate rebound')
        b.byte_arg(q.b)
        return call(b,0,0x10e4,4,ret,out)
    if op=='RESTORE_PAIR':
        pair_local(b,q.subject,-9,'found-node')
        b.local_pair(-10);b.local_pair(-11)
        return call(b,0,0x110d,12,0x123a,out)
    pair_arg(b,q.subject,14)
    return call(b,0x00ba,0x0bb8,4,0x1268,out)


def complex_service(b,op,label,q,out):
    if op in ('LOAD_DISPATCH_NOTICE','DISPATCH_NOTICE'):
        return notice_worker(b,op,label,q,out)
    if op in ('SPELL_MULTIPLIER','ROLL_SPELL_NOTICE','SPELL_VALUE_FOR_APPEND'):
        return staged_roll(b,op,label,q,out)
    if op in ('BEGIN_LINE','SAMPLE_CELL','CASTING_X','CASTING_Y','CLEAR_LINE','OPEN_LINE','ADVANCE_LINE','SHOW_LINE','APPLY_LINE'):
        return ray(b,op,label,q,out)
    if op in ('FIND_FIREBALL_TARGETS','SHOW_AREA'):
        return target_scan(b,op,q,out)
    if op in ('COPY_ATTACH_TEXT','PREPARE_ATTACHMENT','REMOVE_EFFECT','REPORT_ATTACHMENT','FINISH_ATTACHMENT'):
        return attachment(b,op,q,out)
    if op in ('ENCODE_PAIR','RESTORE_PAIR','REFRESH_CHARACTER'):
        return encoding(b,op,label,q,out)
    if op=='FINISH_TREATMENT':
        need(b.row=='001E_083A','ungranted treatment finish')
        return call(b,0x0096,0x004d,0,0x0906,out)
    if op=='INSTALL_HANDLER':
        need(b.row=='0038_31A2' and len(HANDLER_OFFSETS)==140,'ungranted dispatch layout')
        order=b.opcount[op]
        n=q.value
        need(n==order+int(order>=88) and 1<=n<=139 and n!=88,'dispatcher install order or slot differs')
        reloc=b.fetch(b.cs,0x31a9+13*(order-1),2)
        b.store(b.ds,0x6828+4*n,2,HANDLER_OFFSETS[n])
        b.store(b.ds,0x682a+4*n,2,reloc)
        return
    if op=='APPLY_PAIR':
        need(b.row=='0086_12A5','ungranted pair application')
        pair_ds(b,q.subject,0x6c95,'target')
        need(q.a==b.fetch(b.ds,0x4844),'first pair byte rebound')
        b.byte_arg(q.a)
        need(q.b==b.fetch(b.ds,0x4845),'second pair byte rebound')
        b.byte_arg(q.b);b.local_pair(-1)
        return call(b,0x00b0,0x007a,12,0x1313,out)
    if op=='APPEND_ITEM':
        need(b.row=='0086_044E','ungranted item append')
        b.high=0;b.byte_arg(q.key)
        return call(b,0,0x028d,2,0x04f1,out)
    if op=='DISPATCH_PAIR_EFFECTS':
        need(b.row=='005E_0123','ungranted character byte dispatch')
        b.high=0;b.byte_arg(q.key);pair_arg(b,q.subject,6)
        return call(b,0x00b0,0x002f,6,0x017d,out)
    if op in ('SCRIBE_NEXT','MEMORIZE_NEXT'):
        need(b.row=='007D_0B0A','ungranted delay service')
        pair_local(b,q.subject,-6,'party');b.local_pair(-7)
        return call(b,0,0x09e7 if op=='SCRIBE_NEXT' else 0x0925,8,0x0b62 if op=='SCRIBE_NEXT' else 0x0b7a,out)
    raise Refused('ungranted pack service')
