#include "internal.h"

static bool node_at(PdHost *h,bool nullable,PdRef *r)
{
    return ref(h,PD_NODE_CURSOR,PD_NODE,nullable,r);
}

static bool mark_node(PdHost *h,uint8_t v)
{
    PdRef node;
    return node_at(h,false,&node) && write_byte(h,PD_NODE_HEADING,node,0,v);
}

static bool set_next(PdHost *h,PdRef node,PdRef next)
{
    return write_value(h,PD_NODE_NEXT,node,0,(PdValue){.ref=next});
}

static bool make_node(PdHost *h,PdLabel site)
{
    PdRef node,new_node;
    if (!service_ref(h,PD_CHOICE_BUFFER,(PdRequest){.amount=scalar(46),.label=site},PD_NODE,false,&new_node)) return false;
    if (site==PD_PRIMARY) {
        if (!write_ref(h,PD_NODE_CURSOR,new_node) || !node_at(h,false,&node) || !write_ref(h,PD_NODE_HEAD,node) ||
            !set(h,PD_CHOICE_STATE,0) || !set(h,PD_CHOICE_GROUP,0)) return false;
    } else {
        if (!node_at(h,false,&node) || !set_next(h,node,new_node) || !node_at(h,false,&node) ||
            !read_ref(h,PD_NODE_NEXT,node,0,PD_NODE,false,&new_node) || !write_ref(h,PD_NODE_CURSOR,new_node)) return false;
    }
    return node_at(h,false,&node) && set_next(h,node,(PdRef){0,PD_NODE});
}

static bool start_choice(PdHost *h)
{
    PdRef node,next;
    uint8_t heading,count,item,group;
    if (!ref(h,PD_NODE_HEAD,PD_NODE,true,&node) || !write_ref(h,PD_NODE_CURSOR,node) ||
        !ref(h,PD_NODE_HEAD,PD_NODE,true,&node)) return false;
    if (!node.token) return make_node(h,PD_PRIMARY);
    if (!set(h,PD_CHOICE_GROUP,1)) return false;
    for (;;) {
        if (!advance(h) || !node_at(h,false,&node) || !read_ref(h,PD_NODE_NEXT,node,0,PD_NODE,true,&next)) return false;
        if (!next.token) break;
        if (!node_at(h,false,&node) || !read_byte(h,PD_NODE_HEADING,node,0,&heading)) return false;
        if (!heading && (!get(h,PD_CHOICE_GROUP,&count) || !set(h,PD_CHOICE_GROUP,(uint8_t)(count+1)))) return false;
        if (!node_at(h,false,&node) || !read_ref(h,PD_NODE_NEXT,node,0,PD_NODE,true,&next) ||
            !write_ref(h,PD_NODE_CURSOR,next)) return false;
    }
    return get(h,PD_CHOICE_GROUP,&count) && read_byte(h,PD_CHOICE_PREVIOUS_ITEM,global(),count,&item) &&
           read_byte(h,PD_DESCRIPTOR,global(),item,&group) && set(h,PD_CHOICE_STATE,group) && make_node(h,PD_SECONDARY);
}

static bool group_heading(PdHost *h)
{
    PdRef node;
    uint8_t code,group,previous;
    if (!get(h,PD_CHOICE_CODE,&code) || !read_byte(h,PD_DESCRIPTOR,global(),code&127u,&group) ||
        !get(h,PD_CHOICE_STATE,&previous)) return false;
    if (group==previous) return true;
    return get(h,PD_CHOICE_CODE,&code) && read_byte(h,PD_DESCRIPTOR,global(),code&127u,&group) &&
           node_at(h,false,&node) && effect(h,PD_CHOICE_COPY,(PdRequest){.label=PD_PRIMARY,.object=node,.key=scalar(group)}) &&
           mark_node(h,1) && make_node(h,PD_TERTIARY);
}

bool pd_choice(PdHost *h,PdScalar *result)
{
    (void)result;
    PdRef node;
    uint8_t code,count;
    return start_choice(h) && group_heading(h) && get(h,PD_CHOICE_CODE,&code) && node_at(h,false,&node) &&
           effect(h,PD_CHOICE_COPY,(PdRequest){.object=node,.label=code>127?PD_SECONDARY:PD_TERTIARY}) &&
           node_at(h,false,&node) && effect(h,PD_CHOICE_APPEND,(PdRequest){.object=node,.label=PD_PRIMARY}) &&
           get(h,PD_CHOICE_CODE,&code) && effect(h,PD_CHOICE_APPEND,(PdRequest){.key=scalar(code&127u),.label=PD_SECONDARY}) &&
           node_at(h,false,&node) && effect(h,PD_CHOICE_COPY,(PdRequest){.object=node,.label=PD_QUATERNARY}) &&
           mark_node(h,0) && get(h,PD_CHOICE_CODE,&code) && get(h,PD_CHOICE_GROUP,&count) &&
           write_byte(h,PD_CHOICE_HISTORY,global(),count,(uint8_t)(code&127));
}

static bool dispel_node(PdHost *h)
{
    PdRef node,member;
    uint8_t tag,power,low,roll,threshold,key;
    if (!node_at(h,false,&node) || !read_byte(h,PD_EFFECT_WORD,node,0,&tag)) return false;
    if (tag==255) return true;
    if (!node_at(h,false,&node) || !read_byte(h,PD_EFFECT_WORD,node,0,&tag) ||
        !set(h,PD_RESTORE_LEVEL,(uint8_t)(tag&15)) || !get(h,PD_LEVEL,&power)) return false;
    low=(uint8_t)(tag&15);
    int chance;
    if (power>low) {
        if (!get(h,PD_RESTORE_LEVEL,&low) || !get(h,PD_LEVEL,&power)) return false;
        chance=50+5*((int)power-low);
    } else {
        if (!get(h,PD_LEVEL,&power) || !get(h,PD_RESTORE_LEVEL,&low)) return false;
        if (power<low) {
            if (!get(h,PD_LEVEL,&power) || !get(h,PD_RESTORE_LEVEL,&low)) return false;
            chance=50-2*((int)low-power);
        } else chance=50;
    }
    if (!set(h,PD_ROLL_GATE,(uint8_t)chance) ||
        !service_byte(h,PD_ROLL,(PdRequest){.first=scalar(1),.second=scalar(100)},&roll) ||
        !get(h,PD_ROLL_GATE,&threshold)) return false;
    if (roll>threshold) return true;
    return ref(h,PD_SAVED_TARGET,PD_TARGET,true,&member) &&
           ref(h,PD_DISPEL_REMOVAL_NODE,PD_NODE,false,&node) && read_byte(h,PD_EFFECT_KEY,node,0,&key) && effect(h,PD_REMOVE_KEY,(PdRequest){.object=member,.other=node,.key=scalar(key)}) &&
           set(h,PD_MARK,1);
}

static bool dispel_target(PdHost *h)
{
    PdRef member,node,next;
    uint8_t found;
    if (!set(h,PD_MARK,0) || !ref(h,PD_FIRST_TARGET,PD_TARGET,true,&member) || !write_ref(h,PD_SAVED_TARGET,member) ||
        !ref(h,PD_SAVED_TARGET,PD_TARGET,false,&member) || !read_ref(h,PD_EFFECT_HEAD,member,0,PD_NODE,true,&node) ||
        !write_ref(h,PD_NODE_CURSOR,node)) return false;
    for (;;) {
        if (!advance(h) || !ref(h,PD_DISPEL_CURSOR_TEST,PD_NODE,true,&node)) return false;
        if (!node.token) break;
        if (!read_ref(h,PD_EFFECT_NEXT,node,0,PD_NODE,true,&next) || !write_ref(h,PD_SAVED_NEXT,next) ||
            !dispel_node(h) || !ref(h,PD_SAVED_NEXT,PD_NODE,true,&next) || !write_ref(h,PD_NODE_CURSOR,next)) return false;
    }
    if (!get(h,PD_MARK,&found)) return false;
    return !found || (ref(h,PD_SAVED_TARGET,PD_TARGET,true,&member) &&
                     effect(h,PD_COPY_NOTICE,(PdRequest){.object=member,.first=scalar(1)}) &&
                     effect(h,PD_PRESENT_TEXT,(PdRequest){0}));
}

bool pd_remove_nodes(PdHost *h)
{
    uint8_t spell,level,count,i;
    if (!set(h,PD_BUSY,1) || !get(h,PD_SPELL,&spell) ||
        !service_byte(h,PD_SPELL_SCALE,(PdRequest){.first=scalar(spell)},&level) || !set(h,PD_LEVEL,level) ||
        !get(h,PD_RESTORE_COUNT,&count) || !set(h,PD_RESTORE_MAX,count)) return false;
    if (!count) return true;
    if (!set(h,PD_INDEX,1)) return false;
    for (;;) {
        if (!advance(h) || !dispel_target(h) || !get(h,PD_INDEX,&i) || !get(h,PD_RESTORE_MAX,&count)) return false;
        if (i==count) return true;
        if (!set(h,PD_INDEX,(uint8_t)(i+1))) return false;
    }
}
