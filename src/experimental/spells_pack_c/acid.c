#include "internal.h"

static bool actor(PcHost *h, PcRef *r) { return ref(h, PC_CALL_ACTOR, PC_ACTOR, true, r); }
static bool target(PcHost *h, PcRef *r) { return ref(h, PC_SAVED_TARGET, PC_TARGET, true, r); }

static bool coordinates(PcHost *h, PcLabel from, uint16_t *x, uint16_t *y)
{
    PcRef r;
    bool member = from == PC_PRIMARY;
    return (member ? actor(h, &r) : target(h, &r)) &&
           service_word(h, PC_POSITION_X, (PcRequest){.object = r, .label = from}, x) &&
           (member ? actor(h, &r) : target(h, &r)) &&
           service_word(h, PC_POSITION_Y, (PcRequest){.object = r, .label = from}, y);
}

bool pc_acid(PcHost *h)
{
    PcRef source, link, victim, item;
    uint8_t value;
    uint16_t x, y, u, v, damage, modifier;
    if (!ref(h, PC_CALL_ACTOR, PC_ACTOR, false, &source) ||
        !read_ref(h, PC_ACTOR_LINK, source, 0, PC_LINK, false, &link) ||
        !read_ref(h, PC_LINK_TARGET, link, 0, PC_TARGET, true, &victim) || !write_ref(h, PC_SAVED_TARGET, victim) ||
        !service_byte(h, PC_ROLL_DIRECT, (PcRequest){.first = scalar(1), .second = scalar(100)}, &value))
        return false;
    if (value > 25)
        return true;
    if (!actor(h, &source) || !target(h, &victim) ||
        !service_byte(h, PC_ACID_RANGE, (PcRequest){.object = source, .other = victim}, &value))
        return false;
    if (value >= 4)
        return true;
    return actor(h, &source) && service_byte(h, PC_ACID_PROBE, (PcRequest){.object = source}, &value) &&
           set(h, PC_PROBE_RESULT, value) && actor(h, &source) &&
           effect(h, PC_ACID_TEXT, (PcRequest){.object = source}) &&
           effect(h, PC_ACID_SHOW, (PcRequest){.first = scalar(10), .second = scalar(1)}) &&
           effect(h, PC_ANIMATION, (PcRequest){.key = scalar(0x17)}) &&
           coordinates(h, PC_PRIMARY, &x, &y) && coordinates(h, PC_SECONDARY, &u, &v) &&
           effect(h, PC_POSITION_DRAW, (PcRequest){.first = scalar(x), .second = scalar(y),
                    .third = scalar(u), .fourth = scalar(v), .key = scalar(1), .amount = scalar(0x1e)}) &&
           target(h, &victim) && service_word(h, PC_DAMAGE_ROLL, (PcRequest){.object = victim,
                    .first = scalar(8), .second = scalar(4)}, &damage) &&
           target(h, &victim) && service_word(h, PC_DAMAGE_PREPARE, (PcRequest){.object = victim,
                    .amount = scalar(damage), .first = scalar(2), .second = scalar(3), .third = scalar(0)}, &modifier) &&
           effect(h, PC_DAMAGE_APPLY, (PcRequest){.amount = scalar(modifier)}) &&
           actor(h, &source) && ref(h, PC_CALL_ITEM, PC_ITEM, true, &item) &&
           effect(h, PC_ACID_FINISH, (PcRequest){.object = source, .other = item, .key = scalar(0x79), .label = PC_PRIMARY}) &&
           actor(h, &source) && effect(h, PC_ACID_FINISH, (PcRequest){.object = source, .key = scalar(0x50), .label = PC_SECONDARY});
}
