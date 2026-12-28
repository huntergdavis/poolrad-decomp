#include "internal.h"

static bool saved(PdHost *h,bool nullable,PdRef *r) { return ref(h,PD_SAVED_TARGET,PD_TARGET,nullable,r); }

static bool scalar_cell(PdHost *h,PdField f,bool write,uint8_t *v)
{
    PdRef r;
    if (!saved(h,false,&r)) return false;
    return write ? write_byte(h,f,r,0,*v) : read_byte(h,f,r,0,v);
}

static bool distribution(PdHost *h)
{
    static const PdField up[]={PD_HP_CAP,PD_HP_CURRENT,PD_HP_RESERVE,PD_RESTORE_POINTS};
    uint8_t denom,points,q,v;
    if (!scalar_cell(h,PD_RESTORE_COUNT,false,&denom) || !scalar_cell(h,PD_RESTORE_POINTS,false,&points) ||
        !denom || !set(h,PD_RESTORE_QUOTIENT,(uint8_t)(points/denom))) return reject(h);
    for (unsigned i=0;i<sizeof up/sizeof *up;i++) {
        if (!get(h,PD_RESTORE_QUOTIENT,&q) || !scalar_cell(h,up[i],false,&v)) return false;
        v=(uint8_t)(i==3 ? v-q : v+q);
        if (!scalar_cell(h,up[i],true,&v)) return false;
    }
    if (!scalar_cell(h,PD_RESTORE_COUNT,false,&v)) return false;
    --v;
    return scalar_cell(h,PD_RESTORE_COUNT,true,&v);
}

static bool table(PdHost *h,uint16_t *lo,uint16_t *hi)
{
    uint8_t level,index;
    if (!get(h,PD_RESTORE_LEVEL,&level) || !get(h,PD_INDEX,&index)) return false;
    uint16_t key=(uint16_t)((uint16_t)index<<8 | level);
    return read_word(h,PD_TABLE_LOW,global(),key,lo) && read_word(h,PD_TABLE_HIGH,global(),key,hi);
}

static bool smaller(uint16_t a,uint16_t ah,uint16_t b,uint16_t bh)
{
    /* Flipping the high sign bit puts an unsigned comparison in signed order. */
    return ah==bh ? a<b : (ah^0x8000u)<(bh^0x8000u);
}

static bool choose_slot(PdHost *h)
{
    PdRef r;
    uint8_t i=0,level,best,blocked;
    uint16_t lo,hi,bl,bh;
    if (!set(h,PD_RESTORE_MAX,13) || !write_word(h,PD_BEST_LOW,global(),0,0x9680) ||
        !write_word(h,PD_BEST_HIGH,global(),0,0x98)) return false;
    for (;;) {
        if (!advance(h) || !set(h,PD_INDEX,i) || !saved(h,false,&r) ||
            !read_byte(h,PD_RESTORE_SLOT,r,i,&level) || !set(h,PD_RESTORE_LEVEL,level)) return false;
        if (signed_byte(level)>0) {
            if (!get(h,PD_RESTORE_MAX,&best)) return false;
            if (signed_byte(level)<=signed_byte(best)) {
                if (!table(h,&lo,&hi)) return false;
                if (smaller(0,0,lo,hi)) {
                    if (!table(h,&lo,&hi) || !read_word(h,PD_BEST_LOW,global(),0,&bl) ||
                        !read_word(h,PD_BEST_HIGH,global(),0,&bh)) return false;
                    if (smaller(lo,hi,bl,bh)) {
                        if (!saved(h,true,&r) || !get(h,PD_INDEX,&i) ||
                            !service_byte(h,PD_LEVEL_TEST,(PdRequest){.object=r,.key=scalar(i)},&blocked)) return false;
                        if (!blocked && (!get(h,PD_RESTORE_LEVEL,&level) || !set(h,PD_RESTORE_MAX,level) ||
                                         !get(h,PD_INDEX,&i) || !set(h,PD_RESTORE_STEP,i) || !table(h,&lo,&hi) ||
                                         !write_word(h,PD_BEST_LOW,global(),0,lo) || !write_word(h,PD_BEST_HIGH,global(),0,hi))) return false;
                    }
                }
            }
        }
        if (!get(h,PD_INDEX,&i)) return false;
        if (i==7) return true;
        ++i;
    }
}

bool pd_restoration(PdHost *h,PdRoutine routine,PdScalar *result)
{
    (void)result;
    PdRef r;
    uint8_t v,i;
    uint16_t lo,hi,bl,bh;
    if (routine!=PD_86_2C43) return reject(h);
    if (!ref(h,PD_FIRST_TARGET,PD_TARGET,true,&r) || !write_ref(h,PD_SAVED_TARGET,r) ||
        !scalar_cell(h,PD_RESTORE_COUNT,false,&v)) return false;
    if (!v) return true;
    if (!distribution(h) || !choose_slot(h) || !get(h,PD_RESTORE_STEP,&i) || !saved(h,false,&r) ||
        !read_byte(h,PD_RESTORE_SLOT,r,i,&v) || !write_byte(h,PD_RESTORE_SLOT,r,i,(uint8_t)(v+1)) ||
        !saved(h,false,&r) || !read_word(h,PD_RECORD_POINTS_LOW,r,0,&lo) || !read_word(h,PD_RECORD_POINTS_HIGH,r,0,&hi) ||
        !read_word(h,PD_BEST_LOW,global(),0,&bl) || !read_word(h,PD_BEST_HIGH,global(),0,&bh)) return false;
    /* The retained pair store loads its owner once, then writes both words. */
    if (smaller(lo,hi,bl,bh) && (!saved(h,false,&r) ||
        !effect(h,PD_STORE_RESTORE_POINTS,(PdRequest){.object=r,.first=scalar(bl),.second=scalar(bh)}))) return false;
    return saved(h,true,&r) && effect(h,PD_RESTORE_UPDATE,(PdRequest){.object=r}) && saved(h,true,&r) &&
           effect(h,PD_COPY_NOTICE,(PdRequest){.object=r}) &&
           effect(h,PD_PRESENT_TEXT,(PdRequest){.first=scalar(10),.second=scalar(1)});
}
