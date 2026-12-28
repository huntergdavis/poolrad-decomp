#include "internal.h"

static bool character(PdHost *h,bool nullable,PdRef *r)
{
    return ref(h,PD_CALL_RECORD,PD_RECORD,nullable,r);
}

static bool read_char(PdHost *h,PdField f,uint8_t i,uint8_t *v)
{
    PdRef r;
    return character(h,false,&r) && read_byte(h,f,r,i,v);
}

static bool write_char(PdHost *h,PdField f,uint8_t i,uint8_t v)
{
    PdRef r;
    return character(h,false,&r) && write_byte(h,f,r,i,v);
}

static bool adjust(PdHost *h,PdField f,uint8_t i,int amount,bool only_above_zero)
{
    uint8_t value;
    if (!read_char(h,f,i,&value)) return false;
    return (only_above_zero && !value) || write_char(h,f,i,(uint8_t)(value+amount));
}

static bool announce(PdHost *h)
{
    PdRef r;
    uint8_t levels;
    if (!get(h,PD_CALL_AMOUNT,&levels)) return false;
    if (levels>1) {
        if (!get(h,PD_CALL_AMOUNT,&levels) || !effect(h,PD_DRAIN_ACTION,(PdRequest){.label=PD_PRIMARY,.key=scalar(levels)}) ||
            !effect(h,PD_DRAIN_ACTION,(PdRequest){.label=PD_SECONDARY}) ||
            !effect(h,PD_DRAIN_ACTION,(PdRequest){.label=PD_TERTIARY})) return false;
    } else if (!effect(h,PD_DRAIN_ACTION,(PdRequest){.label=PD_QUATERNARY})) return false;
    return character(h,true,&r) && effect(h,PD_COPY_NOTICE,(PdRequest){.label=PD_PRIMARY,.object=r}) &&
           effect(h,PD_DRAIN_ACTION,(PdRequest){.label=PD_FIFTH}) &&
           effect(h,PD_PRESENT_TEXT,(PdRequest){.first=scalar(10),.second=scalar(1)});
}

static bool status_notice(PdHost *h,PdLabel phase,uint8_t status)
{
    PdRef r;
    return character(h,true,&r) && effect(h,PD_COPY_NOTICE,(PdRequest){.label=phase,.object=r,.key=scalar(status)}) &&
           effect(h,PD_DRAIN_UPDATE,(PdRequest){.label=phase});
}

static bool sum_slots(PdHost *h,uint8_t *total)
{
    uint8_t index,val,sum;
    if (!set(h,PD_DRAIN_SUM,0) || !set(h,PD_SUBINDEX,0)) return false;
    for (;;) {
        if (!advance(h) || !get(h,PD_SUBINDEX,&index) || !read_char(h,PD_RESTORE_SLOT,index,&val) ||
            !get(h,PD_DRAIN_SUM,&sum) || !set(h,PD_DRAIN_SUM,(uint8_t)(sum+val)) || !get(h,PD_SUBINDEX,&index)) return false;
        if (index==7) return get(h,PD_DRAIN_SUM,total);
        if (!set(h,PD_SUBINDEX,(uint8_t)(index+1))) return false;
    }
}

static bool apply_loss(PdHost *h)
{
    uint8_t cap,current,points,denom,index,last;
    if (!adjust(h,PD_RESTORE_COUNT,0,1,false) || !sum_slots(h,&denom) || !read_char(h,PD_HP_CAP,0,&cap)) return false;
    if (!denom) return reject(h);
    if (!set(h,PD_DRAIN_QUOTIENT,(uint8_t)(cap/denom)) ||
        !effect(h,PD_COPY_NOTICE,(PdRequest){.label=PD_TERTIARY}) || !read_char(h,PD_HP_CAP,0,&cap) ||
        !read_char(h,PD_HP_CURRENT,0,&current) || !read_char(h,PD_RESTORE_POINTS,0,&points) ||
        !effect(h,PD_DRAIN_ACTION,(PdRequest){.label=PD_SIXTH,.first=scalar(cap),.second=scalar(current),.third=scalar(points)}) ||
        !get(h,PD_DRAIN_QUOTIENT,&last) || !set(h,PD_DRAIN_INNER_LIMIT,last) || !get(h,PD_DRAIN_INNER_LIMIT,&last)) return false;
    if (!last) return true;
    if (!set(h,PD_DRAIN_INNER,1)) return false;
    for (;;) {
        if (!advance(h) || !adjust(h,PD_HP_CAP,0,-1,true) || !adjust(h,PD_HP_RESERVE,0,-1,true) ||
            !adjust(h,PD_HP_CURRENT,0,-1,true) || !adjust(h,PD_RESTORE_POINTS,0,1,false) ||
            !get(h,PD_DRAIN_INNER,&index) || !get(h,PD_DRAIN_INNER_LIMIT,&last)) return false;
        if (index==last) return true;
        if (!set(h,PD_DRAIN_INNER,(uint8_t)(index+1))) return false;
    }
}

static bool select_level(PdHost *h,PdLabel phase,uint8_t *out)
{
    return service_byte(h,PD_DRAIN_CHECK,(PdRequest){.label=phase},out);
}

static bool drain_slot(PdHost *h)
{
    PdRef r;
    uint8_t level,index,current,status,amount;
    if (!read_char(h,PD_LEVEL,0,&level)) return false;
    if (signed_byte(level)<2) {
        if (!status_notice(h,PD_QUATERNARY,8) || !write_char(h,PD_HP_CAP,0,0) || !select_level(h,PD_PRIMARY,&index) ||
            !read_char(h,PD_RESTORE_SLOT,index,&current)) return false;
        if (signed_byte(current)>0) {
            if (!get(h,PD_CALL_AMOUNT,&amount)) return false;
            if (amount==2 && (!select_level(h,PD_SECONDARY,&index) || !write_char(h,PD_RESTORE_SLOT,index,0))) return false;
        }
    } else {
        if (!select_level(h,PD_TERTIARY,&index) || !adjust(h,PD_RESTORE_SLOT,index,-1,false) ||
            !read_char(h,PD_HP_CURRENT,0,&current)) return false;
        if (!current) {
            if (!read_char(h,PD_STATUS_BYTE,0,&status)) return false;
            if (status!=6 && !status_notice(h,PD_FIFTH,6)) return false;
        }
        if (!character(h,true,&r) || !effect(h,PD_RESTORE_UPDATE,(PdRequest){.object=r})) return false;
    }
    return true;
}

static bool finish_drain(PdHost *h)
{
    PdRef r;
    uint8_t index,value;
    uint16_t lo,hi;
    return select_level(h,PD_QUATERNARY,&index) && read_char(h,PD_RESTORE_SLOT,index,&value) &&
           write_char(h,PD_LEVEL,0,value) && read_word(h,PD_DRAIN_SAVED_LOW,global(),0,&lo) &&
           read_word(h,PD_DRAIN_SAVED_HIGH,global(),0,&hi) && character(h,false,&r) &&
           write_word(h,PD_RECORD_POINTS_LOW,r,0,lo) && write_word(h,PD_RECORD_POINTS_HIGH,r,0,hi) &&
           character(h,true,&r) && effect(h,PD_DRAIN_FINISH,(PdRequest){.object=r});
}

bool pd_drain(PdHost *h)
{
    uint8_t status,limit,index;
    if (!announce(h) || !read_char(h,PD_STATUS_BYTE,0,&status)) return false;
    if (status==1) return status_notice(h,PD_SECONDARY,8) && write_char(h,PD_HP_CAP,0,0);
    if (!get(h,PD_CALL_AMOUNT,&limit) || !set(h,PD_DRAIN_LIMIT,limit) || !get(h,PD_DRAIN_LIMIT,&limit)) return false;
    if (!limit) return true;
    if (!set(h,PD_DRAIN_OUTER,1)) return false;
    for (;;) {
        if (!advance(h) || !read_char(h,PD_STATUS_BYTE,0,&status)) return false;
        if (status!=8 && (!apply_loss(h) || !drain_slot(h) || !finish_drain(h))) return false;
        if (!get(h,PD_DRAIN_OUTER,&index) || !get(h,PD_DRAIN_LIMIT,&limit)) return false;
        if (index==limit) return true;
        if (!set(h,PD_DRAIN_OUTER,(uint8_t)(index+1))) return false;
    }
}
