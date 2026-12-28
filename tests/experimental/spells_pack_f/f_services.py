"""Fixed Pack F helper grants. The typed routine owns every gameplay branch."""
from f_bridge import NOTICE, ROLES, Value, encode, lookup, need, present


SCALARS = ('key','amount','first','second','third','fourth')
REFS = ('object','other','output')


def args(b,q,roles,scalars):
    for k in SCALARS:
        v=getattr(q,k)
        need((v.present == 1 and v.value <= scalars[k]) if k in scalars else
             not (v.value or v.present), 'missing, extra or out-of-range F scalar '+k)
    for k in REFS:
        v=getattr(q,k)
        if k not in roles:
            need(not v.role and not v.token,'extra F reference '+k)
        else:
            role,explicit=roles[k]
            b.lease(v,role.split(),nil=True,explicit=explicit)


def emit(b,q,recipe='',*,extra=None,refs=None):
    # Order is source push order, not formal argument order. Tokens describe
    # only this pack's fixed ABI; no body or comparison is synthesized here.
    tokens=[t.split(':') for t in recipe.split()]
    roles=dict(refs or {})
    scalars=dict(extra or {})
    for t in tokens:
        k=t[0]
        if k in ('p','l','n'):
            roles[t[1]]=(t[2],k=='n')
        if k in ('b','u','w','s') and t[1] in SCALARS:
            scalars[t[1]]=65535 if k in ('w','s') else 255
    args(b,q,roles,scalars)
    for t in tokens:
        k=t[0]
        if k in ('p','l','n'):
            b.push_ref(getattr(q,t[1]),t[2].split(),loaded=k!='p',explicit=k=='n')
        elif k in ('b','u','w','s'):
            v=getattr(q,t[1]).value if t[1] in SCALARS else int(t[1],0)
            (b.byte_arg if k=='b' else b.push if k=='s' else b.word_arg)(v)
        elif k=='z':
            b.word_arg(0)
            b.word_arg(0)
        elif k=='clear':
            b.high=0
        else:
            need(False,'unrecognized F transport token')


def invoke(b,q,site,recipe='',kind='none'):
    emit(b,q,recipe)
    return call(b,site,kind)


def call(b,site,kind='none'):
    reply=b.call(*site)
    if reply is None or kind=='none':
        return Value()
    if kind=='word':
        return present(reply['ax'])
    if kind=='byte':
        return present(reply['ax']&255)
    need(kind=='node','unknown F return channel')
    return Value(ref=b.mint(encode(reply['dx'],reply['ax']),'NODE'))


def literal(b,source,ret):
    b.pair(encode(b.cs,source))
    return call(b,(0xaf8,0xb0b,4,ret))


def set_stage(b,label):
    need(b.staged is None,'overlapping F staged calls')
    b.staged=label


def take_stage(b,label):
    need(b.staged==label,'wrong F pending stage')
    b.staged=None


def transport(b,name,index,raw,write):
    # Update only AH transport where the retained source changes it. Field
    # values themselves are never inferred from register transport.
    row=b.row
    if name in ('CURSOR_LOCAL','SCAN_LOCAL','TARGET_TABLE','CURRENT_TARGET','SELECTOR_ARG'):
        b.cache[name]=raw
    if write and name=='CURRENT_TARGET' and row in ('38_18B5','38_1935'):
        b.high=(raw&65535)>>8
    if write and name=='RECORD_LOCAL' and row in ('5E_2414','86_1F41'):
        # The source copies the offset through AX, the segment through DX.
        b.high=(raw>>8)&255
    if row=='86_1B11' and not write and name=='SPECIAL_HEAD':
        b.cache['special_head']=bool(raw)
    if row=='38_2730' and not write and name=='FIELDS_COUNT':
        if 'count_first' in b.cache:
            b.high=((6-raw)&65535)>>8
        b.cache['count_first']=raw
    if row=='38_1BA8' and not write and name=='BONUS_TABLE':
        b.high=255 if index>=128 else 0
    if row=='38_2F57' and write and name=='GAME_MODE' and raw==2:
        b.cache['mode_five']=True
    if row=='5E_2414' and write and name=='DIVISOR_LOCAL':
        b.high=0
    if row=='5E_2414' and not write and name in ('SELECTION_ENTRY','SELECTION_COST'):
        b.high=0
    if row=='86_08C3' and not write and name in ('TARGET_BONUS_GATE','TARGET_EFFECT','TARGET_BONUS_TYPE','BASE_RANGE','TARGET_TABLE'):
        b.high=0
    if row=='86_206F' and not write and name=='INDEX_LOCAL':
        b.high=0
    if row=='86_2764' and not write and name=='TARGET_TABLE':
        b.high=((raw|raw>>16)&65535)>>8 if b.cache.get('after_targets') else 0
    if row=='86_1B11' and not write and name in ('DIRECTION_TABLE','CELL_TYPE_TABLE','IDS_LOCAL','TRIGGER_TABLE'):
        b.high=0
    if row=='86_1F41' and write and name=='LIMIT_LOCAL' and 'threshold' not in b.cache:
        b.cache['threshold']=True
        b.high=(b.cache.get('threshold_sum',raw))>>8
    if row=='86_1F41' and not write and name in ('ROLL_LOCAL','RECORD_MATCH_FIRST','LIMIT_LOCAL','RECORD_MATCH_SECOND'):
        b.cache[name]=raw
        if name=='RECORD_MATCH_FIRST':
            b.cache['threshold_sum']=b.cache.get('ROLL_LOCAL',0)+raw
        elif name=='RECORD_MATCH_SECOND':
            # The retained full bonus arithmetic replaces AH; the later low
            # byte clamps are stores to the frame and leave that AH intact.
            b.high=((10*(b.cache['LIMIT_LOCAL']-0x12)+raw)&65535)>>8


def step_transport(b):
    if b.row in ('38_1BA8','38_2F57','86_206F'):
        raw=b.cache.get('CURSOR_LOCAL',0)
        b.high=((raw|raw>>16)&65535)>>8


# The three literal/callback pairs in each record remain separate calls,
# because a fixture can prescribe a stop at either boundary.
NOTICES = {
    ('38_0233','NOTICE_0233'):(0x228,0x24e,0x259),
    ('38_09C0','NOTICE_09C0'):(0x9b2,0xa07,0xa12),
    ('38_0A65','NOTICE_0A65'):(0xa59,0xa8f,0xa9a),
    ('38_0B1B','NOTICE_0B1B'):(0xb11,0xb48,0xb4c),
    ('38_2F57','NOTICE_2F57'):(0x2f4b,0x3077,0x3082),
    ('5E_2414','NOTICE_INVALID_INDEX'):(0x23f5,0x2482,0x2487),
    ('5E_2414','NOTICE_2414'):(0x2405,0x251f,0x252a),
    ('86_1F41','NOTICE_1F41'):(0x1f35,0x2036,0x2041),
    ('86_1B11','NOTICE_1B11'):(0x1af9,0x1ece,0x1ed9),
}


def notice_service(b,op,q):
    if op=='STAGE_NOTICE':
        label=lookup(NOTICE,q.key.value)
        spec=NOTICES.get((b.row,label))
        need(spec is not None,'wrong F notice binding')
        src,load,show=spec
        if b.row=='38_2F57' and b.cache.get('mode_five'):
            load,show=0x3050,0x305b
        set_stage(b,(label,show))
        recipe='p:object:RECORD l:other:LOCAL_TEXT'
        if label=='NOTICE_0B1B':
            recipe='p:object:RECORD b:first l:other:LOCAL_TEXT'
        elif label=='NOTICE_INVALID_INDEX':
            recipe='l:other:LOCAL_TEXT'
        emit(b,q,recipe,extra={'key':255})
        return literal(b,src,load)
    need(b.staged is not None,'missing F notice stage')
    label,ret=b.staged
    take_stage(b,(label,ret))
    if op=='SHOW_INVALID_INDEX':
        need(label=='NOTICE_INVALID_INDEX','wrong F invalid-index notice')
        return invoke(b,q,(0xba,0x1693,4,ret))
    if op=='APPLY_PREPARED_TEXT':
        need(label=='NOTICE_0B1B','wrong F prepared notice')
        return invoke(b,q,(0,0x58,10,ret))
    need(op=='SHOW_NOTICE' and label not in ('NOTICE_INVALID_INDEX','NOTICE_0B1B'),'wrong F notice opcode')
    return invoke(b,q,(0xba,0x16ec,12,ret),'b:first b:second')


# (fixture segment, helper, cleanup bytes, retained return PC), followed by
# the fixed wire recipe and the actually consumed result lane.
FIXED = {
    ('38_0233','APPEND_EFFECT'):((0xb0,0x52,12,0x282),'p:object:RECORD b:key w:amount b:first b:second','none'),
    ('38_05EB','TEST_PAYLOAD'):((0,0x1f,10,0x607),'p:object:RECORD b:key b:first w:second','byte'),
    ('38_05EB','NOTIFY_RECORD'):((0xb0,0x7f,10,0x62f),'p:object:RECORD b:first b:second b:third','none'),
    ('38_05EB','NOTIFY_LIVE_MEMBER'):((0xba,0x767,4,0x643),'p:object:MEMBER','none'),
    ('38_09C0','READ_DICE'):((0xb0,0x48,4,0x9d9),'w:second','byte'),
    ('38_09C0','RESET_SPELL_STATE'):((0,0,2,0x9f2),'b:first','none'),
    ('38_09C0','ROUTE_PAYLOAD_EFFECT'):((0xb0,0x2a,10,0xa37),'p:object:RECORD b:key z','none'),
    ('38_0A65','UPDATE_RECORD'):((0xba,0xbb8,4,0xabf),'p:object:RECORD','none'),
    ('38_0A65','REFRESH_SELECTED'):((0xba,0x9e3,4,0xb0b),'p:object:RECORD','none'),
    ('38_14EB','TEST_PAYLOAD'):((0,0x1f,10,0x1507),'p:object:RECORD b:key b:first w:second','byte'),
    ('38_14EB','APPLY_HEALING'):((0xb0,0x89,8,0x151c),'p:object:RECORD b:first b:second','byte'),
    ('38_14EB','NOTIFY_HEALED'):((0xba,0x234a,4,0x152b),'p:object:RECORD','none'),
    ('38_18B5','LOOKUP_CURRENT_TARGET'):((0x3e0,0x6b,4,0x18e9),'p:object:TARGET','word'),
    ('38_18B5','APPLY_LOOKUP_EFFECT'):((0xb0,0x52,12,0x18f2),'w:amount b:first','none'),
    ('38_18B5','APPLY_CURRENT_TARGET_EFFECT'):((0xb0,0x52,12,0x190b),'p:object:TARGET b:key w:first b:second b:third','none'),
    ('38_1935','LOOKUP_CURRENT_TARGET'):((0x3e0,0x6b,4,0x1976),'p:object:TARGET','word'),
    ('38_1935','APPLY_LOOKUP_EFFECT'):((0xb0,0x52,12,0x197f),'w:amount b:first','none'),
    ('38_1935','APPLY_CURRENT_TARGET_EFFECT'):((0xb0,0x52,12,0x1998),'p:object:TARGET b:key w:first b:second b:third','none'),
    ('38_1935','SHOW_LINKED_TEXT'):((0xba,0x16ec,12,0x19d3),'b:first b:second','none'),
    ('38_1A19','LOOKUP_FIELD_TARGET'):((0xb0,0x4d,4,0x1a3c),'p:object:TARGET b:first b:second','word'),
    ('38_1A19','NOTIFY_LOOKUP_RESULT'):((0xb0,0x7f,10,0x1a48),'w:amount b:first b:second','none'),
    ('38_1BA8','QUERY_RECORD_KEY'):((0xba,0x23b7,4,0x1bf3),'p:object:RECORD','byte'),
    ('38_1BA8','COMPUTE_NODE_BONUS'):((0xb0,0x43,8,0x1c36),'p:object:NODE b:first b:amount','byte'),
    ('38_1BA8','READ_DICE'):((0xb0,0x48,4,0x1c4d),'b:first b:second','byte'),
    ('38_1BA8','APPLY_NODE_EFFECT'):((0xb0,0x84,20,0x1c71),'','none'),
    ('38_23A4','DRAIN_POINTS'):((0,0x2122,6,0x23be),'p:object:TARGET b:key','none'),
    ('38_23C2','DRAIN_POINTS'):((0,0x2122,6,0x23dc),'p:object:TARGET b:key','none'),
    ('38_2730','SET_RECORD_EFFECT'):((0xb0,0x8e,6,0x2790),'p:object:RECORD b:amount','byte'),
    ('38_2730','READ_DICE'):((0xb0,0x48,4,0x27a8),'b:first b:second','byte'),
    ('38_2730','APPLY_STAGED_RECORD_EFFECT'):((0xb0,0x52,12,0x27b7),'w:amount b:first b:second','none'),
    ('38_2730','ROUTE_PAYLOAD_EFFECT'):((0xb0,0x2a,10,0x27d3),'p:object:RECORD b:key p:other:PAYLOAD','none'),
    ('38_2901','APPLY_FIXED_RECORD_EFFECT'):((0,0xfac,6,0x2911),'p:object:RECORD b:key','none'),
    ('38_2F57','READ_NODE_TRAITS'):((0xb0,0x75,12,0x2fc6),'p:object:NODE l:other:LOCAL_OUTPUT l:output:LOCAL_OUTPUT','none'),
    ('38_2F57','REMOVE_RECORD_NODE'):((0xb0,0x2a,10,0x2ffb),'p:object:RECORD b:key p:other:NODE','none'),
    ('38_2F57','LOOKUP_RECORD_PAIR'):((0xb0,0x7a,12,0x302b),'p:object:RECORD b:first b:second l:other:LOCAL_OUTPUT','byte'),
    ('38_2F57','APPEND_EFFECT'):((0xb0,0x52,12,0x309f),'p:object:RECORD b:key w:amount b:first b:second','none'),
}


def u38(b,op,q):
    row=b.row
    key=(row,op)
    if key in FIXED:
        site,recipe,kind=FIXED[key]
        if op=='APPLY_LOOKUP_EFFECT' or op=='APPLY_STAGED_RECORD_EFFECT':
            take_stage(b,'record-effect')
        if op=='APPLY_NODE_EFFECT':
            take_stage(b,'node-effect')
        if op=='SHOW_LINKED_TEXT':
            take_stage(b,'linked-text')
        if key==('38_09C0','READ_DICE'):
            take_stage(b,'dice-input')
        if key==('38_09C0','ROUTE_PAYLOAD_EFFECT'):
            emit(b,q,'p:object:RECORD b:key z',refs={'other':('PAYLOAD',True)})
            need(not q.other.token,'non-nil F route')
            return call(b,site)
        return invoke(b,q,site,recipe,kind)
    if op=='APPLY_TAG' and row=='38_0BCF':
        i=b.opcount.get(op,0)
        need(i<2 and q.key.value==0x2b+i,'wrong F paired tag')
        return invoke(b,q,(0xb0,0x25,12,(0xbea,0xc02)[i]),
                      'b:key s:first s:second s:third s:fourth b:amount')
    if op=='STAGE_DICE_INPUT' and row=='38_09C0':
        set_stage(b,'dice-input')
        emit(b,q,'b:first')
        return Value()
    if op=='STAGE_RECORD_EFFECT' and row in ('38_18B5','38_1935','38_2730'):
        set_stage(b,'record-effect')
        emit(b,q,'p:object:RECORD b:key' + ('' if row=='38_2730' else ' w:amount'))
        return Value()
    if op=='TAG_CURRENT_TARGET' and row in ('38_18B5','38_1935'):
        need(not q.other.token,'non-nil F dispatch argument')
        recipe='b:key p:object:TARGET z b:first'
        emit(b,q,recipe,refs={'other':('TARGET',True)})
        return call(b,(0xb0,0x25,12,0x1924 if row=='38_18B5' else 0x19b1))
    if op=='COPY_LINKED_TEXT' and row=='38_1935':
        set_stage(b,'linked-text')
        emit(b,q,'p:object:TARGET l:other:LOCAL_TEXT')
        return literal(b,0x1928,0x19c8)
    if op=='REMOVE_NODE_EFFECT' and row=='38_1BA8':
        need(not q.other.token,'non-nil F removal wildcard')
        emit(b,q,'p:object:NODE b:key z',refs={'other':('NODE',True)})
        # Both original words are zero; XOR does not precede the helper's key.
        return call(b,(0xb0,0x2a,10,0x1bda))
    if op=='STAGE_NODE_EFFECT' and row=='38_1BA8':
        set_stage(b,'node-effect')
        emit(b,q,'p:object:NODE b:key')
        return Value()
    if op=='STAGE_NODE_TEXT' and row=='38_1BA8':
        need(b.staged=='node-effect' and lookup(NOTICE,q.key.value)=='NOTICE_1BA8','wrong F node effect stage')
        emit(b,q,'u:amount b:first b:second b:third b:fourth l:object:LOCAL_TEXT',extra={'key':255})
        return literal(b,0x1b91,0x1c6c)
    need(False,f'{row}: ungranted F service {op}')


AREA = {
    ('5E_2414','CHOOSE_INDEX'):((0x85,0x5c,12,0x2458),'b:first b:second l:object:LOCAL_OUTPUT l:other:LOCAL_OUTPUT','byte'),
    ('5E_2414','PREPARE_SELECTION'):((0xba,0x2b88,0,0x2496),'','none'),
    ('5E_2414','COMMIT_SELECTION'):((0x3e0,0x7f,8,0x24a7),'p:object:RECORD b:first b:second','none'),
    ('5E_2414','REFRESH_SELECTED'):((0xba,0x9e3,4,0x24b2),'p:object:RECORD','none'),
    ('5E_2414','DISPATCH_SELECTION'):((0x96,0x39,10,0x24f0),'b:key b:first b:second l:object:LOCAL_OUTPUT','none'),
    ('5E_2414','QUERY_SELECTION_RESULT'):((0xba,0x2637,4,0x24fb),'p:object:RECORD','byte'),
    ('86_08C3','COPY_TEXT_BLOCK'):((0xaf8,0xb25,10,0x8dc),'l:object:TEXT l:other:LOCAL_TEXT w:amount','none'),
    ('86_08C3','SPELL_TARGET_COUNT'):((0xba,0x26c2,2,0x908),'b:key','byte'),
    ('86_08C3','COMPUTE_NODE_BONUS'):((0xb0,0x43,8,0x992),'p:object:NODE b:first b:amount','byte'),
    ('86_08C3','UPDATE_RECORD'):((0xba,0xbb8,4,0x9b2),'p:object:NODE','none'),
    ('86_08C3','NOTIFY_TABLE_TARGET'):((0xb0,0x2f,6,0x9c0),'b:key p:object:NODE','none'),
    ('86_08C3','ACCEPT_SELECTED_TARGET'):((0xb0,0x3e,10,0x9dc),'p:object:RECORD p:other:NODE b:key','byte'),
    ('86_08C3','NOTIFY_TARGET'):((0xb0,0x7f,10,0xa11),'b:second b:third','none'),
    ('86_08C3','QUERY_SPELL_AMOUNT'):((0,0x7d6,2,0xa41),'b:first b:key','word'),
    ('86_08C3','APPLY_TARGET_TEXT'):((0xb0,0x84,20,0xa68),'w:amount b:first b:second b:third b:fourth l:object:LOCAL_TEXT','none'),
    ('86_1B11','SPELL_TARGET_COUNT'):((0xba,0x26c2,2,0x1b25),'b:key','byte'),
    ('86_1B11','CLEAR_NODE'):((0xaf8,0x16a8,8,0x1bd0),'l:object:NODE w:amount b:first','none'),
    ('86_1B11','APPEND_EFFECT'):((0xb0,0x52,12,0x1bfc),'p:object:RECORD b:key w:amount w:first b:second','none'),
    ('86_1B11','LOOKUP_TILE'):((0x3e0,0x3e,12,0x1c82),'w:first w:second l:object:LOCAL_OUTPUT l:other:LOCAL_OUTPUT','none'),
    ('86_1B11','SHOW_AREA'):((0x3e0,0x52,8,0x1eec),'b:first b:second b:third b:fourth','none'),
    ('86_1B11','ADVANCE_AREA'):((0x709,0xdbe,0,0x1ef1),'','none'),
    ('86_1B11','REFRESH_AREA'):((0xba,0x17e3,0,0x1ef6),'','none'),
    ('86_1B11','TRIGGER_ENTRY'):((0xb0,0x34,4,0x1f2b),'p:object:RECORD','none'),
    ('86_1F41','LOOKUP_RECORD_PAIR'):((0xb0,0x7a,12,0x201d),'p:object:RECORD b:first b:second l:other:LOCAL_OUTPUT','byte'),
    ('86_1F41','QUERY_SPELL_AMOUNT'):((0,0x7d6,2,0x2052),'b:key','word'),
    ('86_1F41','FINISH_SPELL_APPEND'):((0xb0,0x52,12,0x205f),'w:amount b:first b:second','none'),
    ('86_206F','NODE_CHECK_FIRST'):((0x3e0,0x5c,4,0x20d9),'p:object:NODE','word'),
    ('86_206F','NODE_CHECK_SECOND'):((0x3e0,0x61,4,0x20e5),'w:amount p:object:NODE','word'),
    ('86_206F','NODE_CHECK_FINAL'):((0x3e0,0x7a,10,0x20ee),'w:amount b:first','byte'),
    ('86_206F','NODE_EFFECT_GATE'):((0xb0,0x8e,6,0x21bb),'p:object:NODE b:amount','byte'),
    ('86_206F','APPLY_NODE_EFFECT'):((0xb0,0x84,20,0x21ec),'','none'),
    ('86_2764','COPY_TEXT_BLOCK'):((0xaf8,0xb25,10,0x277d),'l:object:TEXT l:other:LOCAL_TEXT w:amount','none'),
    ('86_2764','SPELL_TARGET_COUNT'):((0xba,0x26c2,2,0x278b),'b:key','byte'),
    ('86_2764','TEST_TARGET_KEY'):((0xb0,0x6b,6,0x27e4),'p:object:RECORD b:key','byte'),
    ('86_2764','APPLY_TARGETS'):((0,0x8c3,14,0x2835),'b:key b:first b:second b:third b:fourth l:object:LOCAL_TEXT','none'),
    ('86_2764','NOTIFY_TABLE_TARGET'):((0xb0,0x2f,6,0x287a),'b:key p:object:RECORD','none'),
    ('86_2C09','QUERY_SELECTED_EFFECT'):((0xba,0x23b7,4,0x2c1f),'b:key p:object:RECORD','word'),
    ('86_2C09','USE_SELECTED_TEXT'):((0,0x2764,8,0x2c33),'','none'),
    ('86_2E4D','TEST_RECORD_EFFECT'):((0xb0,0x6b,6,0x2e63),'p:object:RECORD b:key','byte'),
    ('86_2E4D','TEST_EXISTING_EFFECT'):((0,0x228a,0,0x2e8d),'','byte'),
    ('86_2E4D','READ_DICE'):((0xb0,0x48,4,0x2ea4),'b:first b:second','byte'),
    ('86_2E4D','APPLY_STAGED_HEALING'):((0xb0,0x89,8,0x2eb2),'w:amount b:first','byte'),
    ('86_2E4D','SHOW_HEALED_TEXT'):((0xba,0x1feb,10,0x2ed5),'','none'),
    ('9E_0026','NOTIFY_UNLINK'):((0,0,12,0xa4),'b:key p:object:RECORD p:other:NODE b:first','none'),
    ('9E_0026','DISPOSE_NODE'):((0xaf8,0x254,6,0x13a),'p:object:NODE w:amount','none'),
    ('9E_1081','FIND_OUTPUT_TARGET'):((0xba,0x2199,10,0x109f),'p:object:TARGET b:key l:other:LOCAL_OUTPUT','byte'),
    ('9E_1081','SHOW_EDIT_TEXT'):((0xba,0x16ec,12,0x10c3),'b:first b:second','none'),
    ('9E_1081','SEND_EDIT_TARGET'):((0,0x26,10,0x10d7),'p:object:TARGET b:key p:other:TARGET','none'),
}

SELECTOR_STARTS = (0x314,0x328,0x363,0x3e2,0x478,0x4a9,0x569,0x640,0x67b,0x6d3,
                   0x75c,0x7d8,0x83d,0x907,0x94f,0x98a,0x9d2,0xa27,0xa54,0xa81)
SELECTOR_COUNTS = (1,4,9,11,3,14,16,4,6,10,9,7,15,5,4,5,6,3,3,5)


def area(b,op,q):
    row=b.row
    key=row,op
    if key in AREA:
        site,recipe,kind=AREA[key]
        ends={'FINISH_SPELL_APPEND':'spell-append','APPLY_TARGET_TEXT':'target-text',
              'NOTIFY_TARGET':'target-mode',
              'NODE_CHECK_FINAL':'target-check','APPLY_NODE_EFFECT':'area-node-effect',
              'USE_SELECTED_TEXT':'selected-text','APPLY_STAGED_HEALING':'healing',
              'SHOW_HEALED_TEXT':'healed-text','SHOW_EDIT_TEXT':'edit-text'}
        if op in ends:
            take_stage(b,ends[op])
        if key==('86_2764','APPLY_TARGETS'):
            b.cache['after_targets']=True
        if key==('9E_0026','NOTIFY_UNLINK'):
            v=b.cache['CURSOR_LOCAL']
            b.high=((v|v>>16)&65535)>>8
        if key==('86_08C3','APPLY_TARGET_TEXT'):
            # The saved word is pushed verbatim; the subsequent spell table
            # index explicitly clears AH before the last two byte operands.
            recipe='w:amount b:first b:second clear b:third b:fourth l:object:LOCAL_TEXT'
        return invoke(b,q,site,recipe,kind)
    if op=='READ_DICE' and row=='86_1F41':
        ret={4:0x1f6e,6:0x1f92,8:0x1fab}.get(q.second.value)
        need(ret is not None,'unknown F strength roll size')
        return invoke(b,q,(0xb0,0x48,4,ret),'b:first b:second','byte')
    if op=='STAGE_SPELL_APPEND' and row=='86_1F41':
        set_stage(b,'spell-append')
        emit(b,q,'p:object:RECORD b:key')
        return Value()
    if op=='STAGE_TARGET_MODE' and row=='86_08C3':
        set_stage(b,'target-mode')
        emit(b,q,'p:object:NODE b:first')
        return Value()
    if op=='STAGE_TARGET_INPUT' and row=='86_08C3':
        set_stage(b,'target-text')
        emit(b,q,'p:object:NODE')
        return Value()
    if op=='ALLOCATE_NODE' and row=='86_1B11':
        need(not b.opcount.get('ALLOCATE_NODE',0),'extra F allocation')
        # Both branch sites allocate exactly one node. The current (reloaded)
        # first head test, recorded by the field projection, selects the site.
        ret=0x1ba3 if b.cache['special_head'] else 0x1b4b
        return invoke(b,q,(0xaf8,0x23f,2,ret),'w:amount','node')
    if op=='SPELL_TARGET_COUNT' and row=='86_206F':
        ret=0x2083 if not b.opcount.get(op,0) else 0x20fe
        return invoke(b,q,(0xba,0x26c2,2,ret),'b:key','byte')
    if op=='STAGE_NODE_CHECK' and row=='86_206F':
        set_stage(b,'target-check')
        emit(b,q,'p:object:NODE')
        return Value()
    if op=='STAGE_NODE_TEXT' and row=='86_206F':
        need(lookup(NOTICE,q.key.value)=='NOTICE_206F','wrong F 206F notice')
        set_stage(b,'area-node-effect')
        emit(b,q,'p:object:NODE b:first w:0 b:amount b:second b:third b:fourth l:other:LOCAL_TEXT',extra={'key':255})
        return literal(b,0x2063,0x21e7)
    if op=='STAGE_SELECTED_TEXT' and row=='86_2C09':
        set_stage(b,'selected-text')
        emit(b,q,'w:amount l:object:LOCAL_TEXT')
        return literal(b,0x2bff,0x2c2f)
    if op=='ROUTE_PAYLOAD_EFFECT' and row=='86_2E4D':
        need(not q.other.token,'non-nil F healing route')
        emit(b,q,'p:object:RECORD b:key z',refs={'other':('PAYLOAD',True)})
        return call(b,(0xb0,0x2a,10,0x2e82))
    if op=='STAGE_HEALING' and row=='86_2E4D':
        set_stage(b,'healing')
        emit(b,q,'p:object:RECORD')
        return Value()
    if op=='STAGE_HEALED_TEXT' and row=='86_2E4D':
        set_stage(b,'healed-text')
        emit(b,q,'p:object:RECORD b:key l:other:LOCAL_TEXT')
        return literal(b,0x2e43,0x2ed0)
    if op=='STAGE_EDIT_TEXT' and row=='9E_1081':
        set_stage(b,'edit-text')
        emit(b,q,'p:object:TARGET l:other:LOCAL_TEXT')
        return literal(b,0x1078,0x10b8)
    if op=='APPLY_SELECTOR_ENTRY' and row=='9E_02FA':
        sel,j=b.cache['SELECTOR_ARG'],b.opcount.get(op,0)
        need(sel<len(SELECTOR_STARTS) and j<SELECTOR_COUNTS[sel],'F selector outside its retained call sites')
        return invoke(b,q,(0,0x160,6,SELECTOR_STARTS[sel]+13*j),'p:object:TARGET b:key')
    need(False,f'{row}: ungranted F service {op}')


def service(b,op,q):
    if op=='SAME_REFERENCE':
        role={'38_0A65':'RECORD','86_1B11':'RECORD NODE','9E_0026':'NODE'}.get(b.row)
        need(role is not None,'F row lacks reference comparison')
        emit(b,q,refs={'object':(role,False),'other':(role,False)})
        a=b.lease(q.object,role.split(),nil=True)
        z=b.lease(q.other,role.split(),nil=True)
        need(a.role==z.role,'F comparison mixed roles')
        return present(int(a.reference==z.reference))
    if op in ('STAGE_NOTICE','SHOW_NOTICE','SHOW_INVALID_INDEX','APPLY_PREPARED_TEXT'):
        return notice_service(b,op,q)
    return u38(b,op,q) if b.row.startswith('38_') else area(b,op,q)
