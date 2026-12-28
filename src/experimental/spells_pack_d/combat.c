#include "internal.h"

static bool source_ref(PdHost *h,PdRef *r) { return ref(h,PD_CALL_RECORD,PD_RECORD,true,r); }
static bool target_ref(PdHost *h,PdRef *r) { return ref(h,PD_SAVED_TARGET,PD_TARGET,true,r); }

static bool point(PdHost *h,bool member,PdLabel phase,uint16_t *x,uint16_t *y)
{
    PdRef r;
    return (member?source_ref(h,&r):target_ref(h,&r)) &&
           service_word(h,PD_COORDINATE_X,(PdRequest){.object=r,.label=phase},x) &&
           (member?source_ref(h,&r):target_ref(h,&r)) &&
           service_word(h,PD_COORDINATE_Y,(PdRequest){.object=r,.label=phase},y);
}

static bool gaze_start(PdHost *h,uint8_t *accepted)
{
    PdRef a,t;
    uint16_t x,y;
    if (!pd_publish_target(h) || !target_ref(h,&t) ||
        !service_word(h,PD_COORDINATE_X,(PdRequest){.object=t,.label=PD_PRIMARY},&x) ||
        !set(h,PD_LOCAL_X,(uint8_t)x) || !target_ref(h,&t) ||
        !service_word(h,PD_COORDINATE_Y,(PdRequest){.object=t,.label=PD_PRIMARY},&y) ||
        !set(h,PD_LOCAL_Y,(uint8_t)y) || !source_ref(h,&a) || !target_ref(h,&t) ||
        !service_byte(h,PD_GAZE_RANGE,(PdRequest){.object=a,.other=t},accepted)) return false;
    return !*accepted || (point(h,true,PD_SECONDARY,&x,&y) &&
           service_byte(h,PD_GAZE_CELL,(PdRequest){.first=scalar(x),.second=scalar(y)},accepted));
}

static bool gaze_finish(PdHost *h)
{
    PdRef a,t,link,n;
    uint16_t modifier;
    uint8_t level,hit;
    if (!set(h,PD_SPELL,0x0a) || !target_ref(h,&t) || !ref(h,PD_CALL_RECORD,PD_RECORD,false,&a) ||
        !read_byte(h,PD_LEVEL,a,0,&level) || !ref(h,PD_CALL_RECORD,PD_RECORD,false,&a) ||
        !read_ref(h,PD_LINK_FIELD,a,0,PD_LINK,false,&link) || !read_ref(h,PD_LINK_TARGET,link,0,PD_TARGET,true,&n) ||
        !service_word(h,PD_GAZE_SAVE,(PdRequest){.object=t,.other=n,.key=scalar(0x0b),
                  .amount=scalar((uint16_t)(128*signed_byte(level)+12)),.first=scalar(1),.second=scalar(1),
                  .third=scalar(4),.fourth=scalar(0xfe)},&modifier) ||
        !effect(h,PD_COPY_NOTICE,(PdRequest){.label=PD_SECONDARY,.amount=scalar(modifier)}) ||
        !effect(h,PD_GAZE_APPLY,(PdRequest){0}) || !target_ref(h,&t) ||
        !service_byte(h,PD_LOOKUP_EFFECT,(PdRequest){.object=t,.key=scalar(0x0b)},&hit)) return false;
    return !hit || (target_ref(h,&t) && ref(h,PD_EFFECT_CURSOR,PD_NODE,true,&n) &&
                   effect(h,PD_GAZE_FINISH,(PdRequest){.object=t,.other=n,.key=scalar(0x0b),.first=scalar(0)}));
}

static bool gaze(PdHost *h)
{
    PdRef source;
    uint8_t accepted;
    uint16_t x,y,tx,ty;
    if (!gaze_start(h,&accepted)) return false;
    if (!accepted) return true;
    return source_ref(h,&source) && effect(h,PD_COPY_NOTICE,(PdRequest){.label=PD_PRIMARY,.object=source}) &&
           effect(h,PD_PRESENT_TEXT,(PdRequest){.first=scalar(10),.second=scalar(0)}) &&
           effect(h,PD_ANIMATION,(PdRequest){.key=scalar(0x12)}) &&
           point(h,true,PD_TERTIARY,&x,&y) && point(h,false,PD_QUATERNARY,&tx,&ty) &&
           effect(h,PD_DRAW,(PdRequest){.first=scalar(x),.second=scalar(y),.third=scalar(tx),.fourth=scalar(ty),
                                      .key=scalar(4),.amount=scalar(0x2d)}) && gaze_finish(h);
}

static bool flag_cell(PdHost *h,uint8_t v)
{
    PdRef flag;
    return ref(h,PD_CALL_FLAG,PD_FLAG,false,&flag) && write_byte(h,PD_FLAG_VALUE,flag,0,v);
}

static bool square(PdHost *h)
{
    PdRef target;
    uint8_t a,b,cell,mark;
    uint16_t damage;
    if (!flag_cell(h,0) || !get(h,PD_CALL_X,&a) || !get(h,PD_CALL_Y,&b) ||
        !effect(h,PD_FIND_CELLS,(PdRequest){.first=scalar(a),.second=scalar(b)}) || !get(h,PD_CELL_B,&cell)) return false;
    if (cell && (!get(h,PD_CELL_B,&cell) || !read_byte(h,PD_CELL_GATE,global(),cell,&mark) ||
                 (mark==255 && !flag_cell(h,1)))) return false;
    if (!get(h,PD_CELL_A,&cell)) return false;
    if (!cell) return true;
    return get(h,PD_CELL_A,&cell) && read_ref(h,PD_MEMBER_TABLE,global(),cell,PD_TARGET,true,&target) &&
           write_ref(h,PD_SAVED_TARGET,target) && set(h,PD_DAMAGE_FLAGS,12) && target_ref(h,&target) &&
           get(h,PD_CALL_AMOUNT,&a) && get(h,PD_CALL_SECOND,&b) &&
           service_word(h,PD_SQUARE_SAVE,(PdRequest){.object=target,.first=scalar(a),.second=scalar(b),
                                                  .third=scalar(2),.fourth=scalar(0)},&damage) &&
           effect(h,PD_SQUARE_APPLY,(PdRequest){.amount=scalar(damage)}) &&
           effect(h,PD_ANIMATION,(PdRequest){.key=scalar(0x13)}) && set(h,PD_DAMAGE_FLAGS,0);
}

static bool lightning(PdHost *h)
{
    uint8_t spell,roll,x,y;
    uint16_t amount;
    return get(h,PD_SPELL,&spell) && service_word(h,PD_SPELL_SCALE,(PdRequest){.first=scalar(spell)},&amount) &&
           service_byte(h,PD_ROLL,(PdRequest){.amount=scalar(amount),.second=scalar(6)},&roll) &&
           set(h,PD_MARK,roll) && get(h,PD_GLOBAL_X,&x) && get(h,PD_GLOBAL_Y,&y) && get(h,PD_MARK,&roll) &&
           effect(h,PD_APPLY_SQUARE,(PdRequest){.first=scalar(x),.second=scalar(y),.third=scalar(roll),.fourth=scalar(4)}) &&
           get(h,PD_MARK,&roll) && effect(h,PD_APPLY_SECONDARY,(PdRequest){.first=scalar(8),.second=scalar(roll),
                                                                         .third=scalar(4),.fourth=scalar(1)});
}

bool pd_combat(PdHost *h,PdRoutine routine,PdScalar *result)
{
    (void)result;
    switch(routine) {
    case PD_38_1E77: return gaze(h);
    case PD_86_28BC: return square(h);
    case PD_86_2BB7: return lightning(h);
    default: return reject(h);
    }
}
