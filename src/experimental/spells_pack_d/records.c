#include "internal.h"

static bool record_entry(PdHost *h, PdField cursor, PdRole kind, PdField entry, PdField index,
                         bool write, uint8_t *value)
{
    PdRef r;
    uint8_t i;
    if (!get(h,index,&i) || !ref(h,cursor,kind,false,&r)) return false;
    return write ? write_byte(h,entry,r,i,*value) : read_byte(h,entry,r,i,value);
}

static bool bump(PdHost *h, PdField field, uint8_t last, bool *done)
{
    uint8_t i;
    if (!get(h,field,&i)) return false;
    *done=i==last;
    return *done || set(h,field,(uint8_t)(i+1));
}

static bool mask_tags(PdHost *h)
{
    bool done=false;
    uint8_t tag;
    if (!set(h,PD_INDEX,1)) return false;
    while (!done) {
        if (!advance(h) || !record_entry(h,PD_NODE_CURSOR,PD_NODE,PD_NODE_TAG,PD_INDEX,false,&tag)) return false;
        tag &= 127;
        if (!record_entry(h,PD_NODE_CURSOR,PD_NODE,PD_NODE_TAG,PD_INDEX,true,&tag) ||
            !bump(h,PD_INDEX,3,&done)) return false;
    }
    return true;
}

static bool accumulate(PdHost *h, bool node, uint8_t tag)
{
    PdField maximum=node ? PD_NODE_MAX : PD_RECORD_MAX;
    PdField sum=node ? PD_NODE_SUM : PD_RECORD_SUM;
    uint8_t v, old;
    if (!read_byte(h,PD_DESCRIPTOR,global(),(uint8_t)(tag&127),&v) ||
        !set(h,PD_LOOKUP,v) || !get(h,PD_LOOKUP,&v) || !get(h,maximum,&old)) return false;
    if (v>old && (!get(h,PD_LOOKUP,&v) || !set(h,maximum,v))) return false;
    return get(h,PD_LOOKUP,&v) && get(h,sum,&old) && set(h,sum,(uint8_t)(old+v));
}

static bool scan_weights(PdHost *h, bool node)
{
    PdField cursor=node ? PD_NODE_CURSOR : PD_CALL_RECORD;
    PdRole role_for_entry=node ? PD_NODE : PD_RECORD;
    PdField field=node ? PD_NODE_TAG : PD_RECORD_TAG;
    bool done=false;
    uint8_t tag;
    if (!set(h,PD_INDEX,(uint8_t)node)) return false;
    while (!done) {
        if (!advance(h) || !record_entry(h,cursor,role_for_entry,field,PD_INDEX,false,&tag)) return false;
        if (tag>127 && (!record_entry(h,cursor,role_for_entry,field,PD_INDEX,false,&tag) ||
                        !accumulate(h,node,tag))) return false;
        if (!bump(h,PD_INDEX,node?3:20,&done)) return false;
    }
    return true;
}

static bool walk_nodes(PdHost *h, bool weigh)
{
    PdRef r,n;
    uint8_t chosen;
    if (!ref(h,PD_CALL_RECORD,PD_RECORD,false,&r) ||
        !read_ref(h,PD_NODE_HEAD,r,0,PD_NODE,true,&n) || !write_ref(h,PD_NODE_CURSOR,n)) return false;
    for (;;) {
        if (!advance(h) || !ref(h,PD_NODE_CURSOR,PD_NODE,true,&n)) return false;
        if (!n.token) return true;
        if (!service_byte(h,PD_TEST_NODE,(PdRequest){.object=n},&chosen) ||
            (chosen && !(weigh?scan_weights(h,true):mask_tags(h))) ||
            !ref(h,PD_NODE_CURSOR,PD_NODE,false,&n) || !read_ref(h,PD_NODE_NEXT,n,0,PD_NODE,true,&n) ||
            !write_ref(h,PD_NODE_CURSOR,n)) return false;
    }
}

static bool either_above(PdHost *h,PdField a,PdField b,uint8_t limit,bool *above)
{
    uint8_t v;
    if (!get(h,a,&v)) return false;
    if (v<=limit && !get(h,b,&v)) return false;
    *above=v>limit;
    return true;
}

static bool weigh(PdHost *h,PdScalar *result)
{
    PdRef r;
    bool some,large;
    uint8_t a,b,tier;
    uint16_t weight;
    if (!set(h,PD_RECORD_MAX,0) || !set(h,PD_NODE_MAX,0) || !set(h,PD_RECORD_SUM,0) || !set(h,PD_NODE_SUM,0) ||
        !scan_weights(h,false) || !walk_nodes(h,true) || !set(h,PD_TIER,0) ||
        !either_above(h,PD_RECORD_SUM,PD_NODE_SUM,0,&some) || (some && !set(h,PD_TIER,4)) ||
        !either_above(h,PD_RECORD_MAX,PD_NODE_MAX,2,&large) || (large && !set(h,PD_TIER,6)) ||
        !get(h,PD_TIER,&tier) || !ref(h,PD_CALL_RECORD,PD_RECORD,false,&r) ||
        !write_byte(h,PD_RECORD_TIER,r,0,tier) || !get(h,PD_NODE_SUM,&b) || !get(h,PD_RECORD_SUM,&a) ||
        !get(h,PD_TIER,&tier) || !write_word(h,PD_WEIGHT,global(),0,(uint16_t)(60*tier+15*(a+b))) ||
        !read_word(h,PD_WEIGHT,global(),0,&weight)) return false;
    *result=scalar(weight);
    return true;
}

static bool clear_party(PdHost *h)
{
    PdRef m;
    if (!ref(h,PD_PARTY_HEAD,PD_MEMBER,true,&m) || !write_ref(h,PD_MEMBER_CURSOR,m)) return false;
    for (;;) {
        if (!advance(h) || !ref(h,PD_MEMBER_CURSOR,PD_MEMBER,true,&m)) return false;
        if (!m.token) return true;
        if (!effect(h,PD_CLEAR_MEMBER_TAGS,(PdRequest){.object=m}) ||
            !ref(h,PD_MEMBER_CURSOR,PD_MEMBER,true,&m) || !effect(h,PD_CLEAR_MEMBER_NODE_TAGS,(PdRequest){.object=m}) ||
            !ref(h,PD_MEMBER_CURSOR,PD_MEMBER,false,&m) || !read_ref(h,PD_PARTY_NEXT,m,0,PD_MEMBER,true,&m) ||
            !write_ref(h,PD_MEMBER_CURSOR,m)) return false;
    }
}

static bool write_output(PdHost *h, bool first, uint8_t x)
{
    PdRef r;
    PdRole k=first ? PD_OUT_A : PD_OUT_B;
    return ref(h,first?PD_CALL_FLAG:PD_CALL_OTHER,k,false,&r) &&
           write_byte(h,first?PD_OUTPUT_A:PD_OUTPUT_B,r,0,x);
}

static bool decode_byte(PdHost *h)
{
    PdRef k,b;
    uint8_t tag, gate, value;
    if (!write_output(h,true,0) || !ref(h,PD_CALL_RECORD,PD_RECORD,false,&k) ||
        !read_byte(h,PD_TAG_SOURCE,k,0,&tag) || !write_output(h,false,(uint8_t)(tag&127)) ||
        !ref(h,PD_CALL_OTHER,PD_OUT_B,false,&b) || !read_byte(h,PD_OUTPUT_B,b,0,&gate) ||
        !ref(h,PD_CALL_OTHER,PD_OUT_B,false,&b) || !read_byte(h,PD_OUTPUT_B,b,0,&value)) return false;
    if (gate<=0x65) return write_output(h,true,(uint8_t)(value-1)) && write_output(h,false,0x12);
    return write_output(h,false,(uint8_t)(value-0x64));
}

static bool sort_entries(PdHost *h)
{
    uint8_t n, a, b;
    bool complete=false;
    if (!set(h,PD_INDEX,0)) return false;
    while (!complete) {
        if (!advance(h) || !get(h,PD_INDEX,&n)) return false;
        if (n<=20) {
            bool sorted=false;
            if (!set(h,PD_SUBINDEX,n)) return false;
            while (!sorted) {
                if (!advance(h) || !record_entry(h,PD_ACTIVE,PD_MEMBER,PD_RECORD_TAG,PD_SUBINDEX,false,&b) ||
                    !record_entry(h,PD_ACTIVE,PD_MEMBER,PD_RECORD_TAG,PD_INDEX,false,&a)) return false;
                if ((a&127)>(b&127)) {
                    if (!record_entry(h,PD_ACTIVE,PD_MEMBER,PD_RECORD_TAG,PD_INDEX,false,&a) || !set(h,PD_SAVED_BYTE,a) ||
                        !record_entry(h,PD_ACTIVE,PD_MEMBER,PD_RECORD_TAG,PD_SUBINDEX,false,&b) ||
                        !record_entry(h,PD_ACTIVE,PD_MEMBER,PD_RECORD_TAG,PD_INDEX,true,&b) || !get(h,PD_SAVED_BYTE,&a) ||
                        !record_entry(h,PD_ACTIVE,PD_MEMBER,PD_RECORD_TAG,PD_SUBINDEX,true,&a)) return false;
                }
                if (!bump(h,PD_SUBINDEX,20,&sorted)) return false;
            }
        }
        if (!bump(h,PD_INDEX,19,&complete)) return false;
    }
    return true;
}

bool pd_records(PdHost *h,PdRoutine routine,PdScalar *result)
{
    switch (routine) {
    case PD_6A_019C: return walk_nodes(h,false);
    case PD_6A_0000: return weigh(h,result);
    case PD_6A_0214: return clear_party(h);
    case PD_9E_110D: return decode_byte(h);
    case PD_6A_0824: return sort_entries(h);
    default: return reject(h);
    }
}
