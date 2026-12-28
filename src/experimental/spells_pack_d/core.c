#include "internal.h"

static bool lookup(PdHost *h, PdLabel site, uint8_t key, uint8_t *v)
{
    PdRef r;
    return ref(h, PD_CALL_RECORD, PD_RECORD, true, &r) &&
           service_byte(h, PD_LOOKUP_EFFECT, (PdRequest){.object=r, .key=scalar(key), .label=site}, v);
}

static bool append_when_absent(PdHost *h)
{
    PdRef r;
    uint8_t match;
    if (!lookup(h, PD_PRIMARY, 0x62, &match)) return false;
    if (match) return true;
    if (!lookup(h, PD_SECONDARY, 0x3b, &match)) return false;
    return match || (ref(h, PD_CALL_RECORD, PD_RECORD, true, &r) &&
                     effect(h, PD_APPEND_EFFECT, (PdRequest){.object=r, .key=scalar(0x3b),
                                        .amount=scalar(3), .first=scalar(0xff), .second=scalar(1)}));
}

static bool append_payload(PdHost *h, PdScalar *result)
{
    PdRef r;
    uint8_t busy, key, duration;
    uint16_t word;
    if (!get(h, PD_BUSY, &busy) || !set(h, PD_MARK, (uint8_t)!busy)) return false;
    if (!busy && (!ref(h, PD_CALL_RECORD, PD_RECORD, true, &r) || !get(h, PD_CALL_KEY, &key) ||
                  !get(h, PD_CALL_SECOND, &duration) || !read_word(h, PD_CALL_AMOUNT, global(), 0, &word) ||
                  !effect(h, PD_APPEND_EFFECT, (PdRequest){.object=r, .key=scalar(key), .amount=scalar(word),
                                               .first=scalar(duration), .second=scalar(1)}))) return false;
    if (!get(h, PD_MARK, &busy)) return false;
    *result=scalar(busy);
    return true;
}

static bool pending_clear(PdHost *h)
{
    uint8_t key, pending;
    if (!get(h, PD_CALL_KEY, &key)) return false;
    if (key) {
        if (!get(h, PD_PENDING_KEY, &pending) || !get(h, PD_CALL_KEY, &key)) return false;
        if (key != pending) return true;
    }
    return set(h, PD_PENDING_DAMAGE, 0) && set(h, PD_PENDING_KEY, 0);
}

static bool save_override(PdHost *h)
{
    static const uint8_t keys[]={0x0b,0x35,0x34,0x37};
    static const PdLabel sites[]={PD_PRIMARY,PD_SECONDARY,PD_TERTIARY,PD_QUATERNARY};
    uint8_t category;
    for (unsigned i=0;i<sizeof keys;i++)
        if (!effect(h,PD_CLEAR_LATCH,(PdRequest){.key=scalar(keys[i]),.label=sites[i]})) return false;
    return get(h, PD_SAVE_CATEGORY, &category) && (category || set(h,PD_SAVE_ROLL,100));
}

static bool hammer_remove(PdHost *h)
{
    PdRef r;
    uint8_t enable;
    return get(h, PD_CALL_FLAG, &enable) &&
           (!enable || (ref(h, PD_CALL_RECORD, PD_RECORD, true, &r) &&
                        effect(h, PD_REMOVE_KEY, (PdRequest){.object=r,.key=scalar(0x17)})));
}

/* The two variants publish the same pointer but test different owners. */
bool pd_publish_target(PdHost *h)
{
    PdRef record, link, target;
    return ref(h,PD_CALL_RECORD,PD_RECORD,false,&record) &&
           read_ref(h,PD_LINK_FIELD,record,0,PD_LINK,false,&link) &&
           read_ref(h,PD_LINK_TARGET,link,0,PD_TARGET,true,&target) &&
           write_ref(h,PD_SAVED_TARGET,target);
}

static bool count_text(PdHost *h, bool subtract)
{
    PdRef target, subject;
    uint8_t a,b,index,equal,n;
    PdField source=subtract ? PD_ACTIVE : PD_SAVED_TARGET;
    PdRole role_for_gate=subtract ? PD_MEMBER : PD_TARGET;
    if (!pd_publish_target(h) || !ref(h,source,role_for_gate,false,&subject) ||
        !read_byte(h,PD_GATE_A,subject,0,&a)) return false;
    if (a!=1) return true;
    if (!ref(h,source,role_for_gate,false,&subject) || !read_byte(h,PD_GATE_B,subject,0,&b)) return false;
    if (subtract ? (b&127)!=2 : b!=1) return true;
    if (!set(h,PD_INDEX,1)) return false;
    for (;;) {
        if (!advance(h) || !ref(h,PD_SAVED_TARGET,PD_TARGET,true,&target) || !get(h,PD_INDEX,&index) ||
            !service_byte(h,PD_COMPARE_TEXT,(PdRequest){.object=target,.key=scalar(index)},&equal)) return false;
        if (equal && (!get(h,PD_CHECK,&n) || !set(h,PD_CHECK,(uint8_t)(subtract ? n-4 : n+1)))) return false;
        if (!get(h,PD_INDEX,&index)) return false;
        if (index==(subtract ? 8 : 4)) return true;
        if (!set(h,PD_INDEX,(uint8_t)(index+1))) return false;
    }
}

static bool notice(PdHost *h)
{
    uint8_t spell;
    return get(h,PD_SPELL,&spell) &&
           effect(h,PD_COPY_NOTICE,(PdRequest){.key=scalar(spell),.first=scalar(0),.second=scalar(0),
                                             .third=scalar(0),.fourth=scalar(0)}) &&
           effect(h,PD_DISPATCH_NOTICE,(PdRequest){0});
}

static bool prayer(PdHost *h)
{
    PdRef member;
    uint8_t first,second,base,level;
    if (!get(h,PD_SPELL,&first) || !get(h,PD_SPELL,&second) ||
        !service_byte(h,PD_SPELL_SCALE,(PdRequest){.first=scalar(first),.second=scalar(second)},&base) ||
        !ref(h,PD_ACTIVE,PD_MEMBER,false,&member) || !read_byte(h,PD_LEVEL,member,0,&level)) return false;
    int signed_level=level<128 ? level : (int)level-256;
    return effect(h,PD_COPY_NOTICE,(PdRequest){.amount=scalar((uint16_t)(signed_level*16+base)),
                  .first=scalar(0),.second=scalar(0),.third=scalar(0)}) && effect(h,PD_DISPATCH_NOTICE,(PdRequest){0});
}

static bool remove_sixteen(PdHost *h)
{
    PdRef record;
    uint8_t i,key;
    if (!set(h,PD_INDEX,1)) return false;
    for (;;) {
        if (!advance(h) || !ref(h,PD_CALL_RECORD,PD_RECORD,true,&record) || !get(h,PD_INDEX,&i) ||
            !read_byte(h,PD_KEY_TABLE,global(),i,&key) ||
            !effect(h,PD_REMOVE_KEY,(PdRequest){.object=record,.key=scalar(key)}) || !get(h,PD_INDEX,&i)) return false;
        if (i==16) return true;
        if (!set(h,PD_INDEX,(uint8_t)(i+1))) return false;
    }
}

static bool forward_effect(PdHost *h)
{
    uint16_t a,b,c,d;
    uint8_t low,index;
    return read_word(h,PD_WORD_A,global(),0,&a) && read_word(h,PD_WORD_B,global(),0,&b) &&
           read_word(h,PD_WORD_C,global(),0,&c) && read_word(h,PD_WORD_D,global(),0,&d) &&
           get(h,PD_CALL_KEY,&low) && get(h,PD_SELECTOR,&index) &&
           effect(h,PD_DISPATCH_EFFECT,(PdRequest){.amount=scalar(low),.key=scalar(index),.first=scalar(a),
                                                  .second=scalar(b),.third=scalar(c),.fourth=scalar(d)});
}

bool pd_core(PdHost *h, PdRoutine routine, PdScalar *result)
{
    switch (routine) {
    case PD_38_0679: return count_text(h,false);
    case PD_38_317A: return hammer_remove(h);
    case PD_38_2E08: return save_override(h);
    case PD_38_11F9: return count_text(h,true);
    case PD_38_2814: return append_when_absent(h);
    case PD_38_1355: return true;
    case PD_86_17E9: case PD_86_263D: case PD_86_1499: return notice(h);
    case PD_86_24D6: return prayer(h);
    case PD_9E_0000: return forward_effect(h);
    case PD_38_001F: return append_payload(h,result);
    case PD_38_0000: return pending_clear(h);
    case PD_9E_100A: return remove_sixteen(h);
    default: return reject(h);
    }
}
