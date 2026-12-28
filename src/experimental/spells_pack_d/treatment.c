#include "internal.h"

static bool remove_target_key(PdHost *h, PdLabel site, uint8_t key)
{
    PdRef target;
    return ref(h,PD_FIRST_TARGET,PD_TARGET,true,&target) &&
           effect(h,PD_REMOVE_KEY,(PdRequest){.object=target,.key=scalar(key),.label=site});
}

static bool disease(PdHost *h,PdScalar *result)
{
    static const PdLabel labels[]={PD_PRIMARY,PD_SECONDARY,PD_TERTIARY};
    static const uint8_t keys[]={0x22,0x2b,0x32};
    PdRef target;
    uint8_t hit;
    if (!set(h,PD_MARK,0) || !set(h,PD_BUSY,1)) return false;
    for (unsigned i=0;i<sizeof keys;i++) {
        if (!ref(h,PD_FIRST_TARGET,PD_TARGET,true,&target) ||
            !service_byte(h,PD_REMOVE_DISEASE,(PdRequest){.label=labels[i],.object=target,.key=scalar(keys[i])},&hit)) return false;
        if (!hit) continue;
        if (!set(h,PD_MARK,1)) return false;
        if (i==1 && (!remove_target_key(h,PD_PRIMARY,0x2c) || !remove_target_key(h,PD_SECONDARY,0x1f))) return false;
        if (i==2 && !remove_target_key(h,PD_TERTIARY,0x39)) return false;
    }
    if (!set(h,PD_BUSY,0) || !get(h,PD_MARK,&hit)) return false;
    *result=scalar(hit);
    return true;
}

static bool temple_sweep(PdHost *h, bool remove)
{
    PdRef member;
    uint8_t i,key,hit;
    if (!set(h,PD_INDEX,1)) return false;
    for (;;) {
        if (!advance(h) || !ref(h,PD_ACTIVE,PD_MEMBER,true,&member) || !get(h,PD_INDEX,&i) ||
            !read_byte(h,PD_KEY_TABLE,global(),i,&key)) return false;
        PdRequest q={.object=member,.key=scalar(key)};
        if (remove) {
            if (!effect(h,PD_REMOVE_KEY,q)) return false;
        } else if (!service_byte(h,PD_LOOKUP_EFFECT,q,&hit) || (hit && !set(h,PD_MARK,1))) return false;
        if (!get(h,PD_INDEX,&i)) return false;
        if (i==6) return true;
        if (!set(h,PD_INDEX,(uint8_t)(i+1))) return false;
    }
}

static bool temple(PdHost *h)
{
    uint8_t value;
    if (!set(h,PD_MARK,0) || !set(h,PD_AUXILIARY,0) || !set(h,PD_ANSWER,'Y') ||
        !temple_sweep(h,false) || !get(h,PD_MARK,&value)) return false;
    if (!value && (!effect(h,PD_COPY_NOTICE,(PdRequest){.label=PD_PRIMARY}) ||
                   !service_byte(h,PD_TREAT_PROMPT,(PdRequest){0},&value) || !set(h,PD_ANSWER,value))) return false;
    if (!get(h,PD_ANSWER,&value)) return false;
    if (value!='Y') return true;
    if (!effect(h,PD_COPY_NOTICE,(PdRequest){.label=PD_SECONDARY}) ||
        !service_byte(h,PD_TREAT_CONFIRM,(PdRequest){.amount=scalar(1000)},&value) || !set(h,PD_ANSWER,value) ||
        !get(h,PD_ANSWER,&value)) return false;
    return value!='Y' || (set(h,PD_BUSY,1) && temple_sweep(h,true) && set(h,PD_BUSY,0));
}

static bool character_byte(PdHost *h,PdField field,bool write,uint8_t *v)
{
    PdRef member;
    if (!ref(h,PD_CALL_RECORD,PD_MEMBER,false,&member)) return false;
    return write ? write_byte(h,field,member,0,*v) : read_byte(h,field,member,0,v);
}

static bool eligible(PdHost *h,bool *apply)
{
    PdRef member;
    uint8_t current,cap,request,found;
    if (!character_byte(h,PD_HEAL_VALUE,false,&current) || !character_byte(h,PD_HEAL_CAP,false,&cap)) return false;
    if (current<cap) {
        if (!get(h,PD_CALL_FLAG,&request)) return false;
        if (request) { *apply=true; return true; }
    }
    if (!ref(h,PD_CALL_RECORD,PD_MEMBER,true,&member) ||
        !service_byte(h,PD_LOOKUP_EFFECT,(PdRequest){.object=member,.key=scalar(0x32)},&found)) return false;
    if (found) { *apply=false; return true; }
    if (!get(h,PD_CALL_FLAG,&request)) return false;
    *apply=request==0;
    return true;
}

static bool finish_heal(PdHost *h)
{
    uint8_t guard,status,mode;
    PdRef member;
    if (!character_byte(h,PD_STATUS_GUARD,false,&guard)) return false;
    if (guard) return true;
    if (!character_byte(h,PD_STATUS_BYTE,false,&status)) return false;
    if (status==5) { status=4; if (!character_byte(h,PD_STATUS_BYTE,true,&status)) return false; }
    if (!character_byte(h,PD_STATUS_BYTE,false,&status)) return false;
    if (status!=4) return true;
    if (!get(h,PD_GAME_MODE,&mode)) return false;
    return mode==5 || (ref(h,PD_CALL_RECORD,PD_MEMBER,true,&member) &&
           effect(h,PD_HEAL_NOTIFY,(PdRequest){.object=member,.key=scalar(0x4e),.first=scalar(1)}));
}

static bool heal(PdHost *h,PdScalar *result)
{
    uint8_t v,in_set,amount,cap;
    bool apply;
    if (!set(h,PD_MARK,0) || !character_byte(h,PD_STATUS_BYTE,false,&v) ||
        !service_byte(h,PD_MEMBER_OF_SET,(PdRequest){.key=scalar(v)},&in_set)) return false;
    if (!in_set) {
        if (!eligible(h,&apply)) return false;
        if (apply) {
            if (!get(h,PD_CALL_AMOUNT,&amount) || !character_byte(h,PD_HEAL_VALUE,false,&v)) return false;
            v=(uint8_t)(v+amount);
            if (!character_byte(h,PD_HEAL_VALUE,true,&v) || !character_byte(h,PD_HEAL_VALUE,false,&v) ||
                !character_byte(h,PD_HEAL_CAP,false,&cap)) return false;
            if (v>cap && (!character_byte(h,PD_HEAL_CAP,false,&cap) || !character_byte(h,PD_HEAL_VALUE,true,&cap))) return false;
            if (!finish_heal(h) || !set(h,PD_MARK,1)) return false;
        }
    }
    if (!get(h,PD_MARK,&v)) return false;
    *result=scalar(v);
    return true;
}

bool pd_treatment(PdHost *h,PdRoutine routine,PdScalar *result)
{
    uint8_t v;
    switch(routine) {
    case PD_1E_02ED: return temple(h);
    case PD_86_228A: return disease(h,result);
    case PD_86_232F: return service_byte(h,PD_REMOVE_DISEASE,(PdRequest){0},&v) && set(h,PD_MARK,v);
    case PD_9E_175D: return heal(h,result);
    default: return reject(h);
    }
}
