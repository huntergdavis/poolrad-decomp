#ifndef POOLRAD_EXPERIMENTAL_SPELLS_PILOT2_INTERNAL_H
#define POOLRAD_EXPERIMENTAL_SPELLS_PILOT2_INTERNAL_H
#include "spells.h"

static inline bool p2_ok(P2Context *c) { return c->status == P2_OK; }
static inline P2Ref p2_none(void) { return (P2Ref){0}; }
static inline bool p2_nil(P2Ref ref) { return ref.identity == 0; }
static inline int32_t p2_signed_byte(uint8_t v) { return v < 128 ? v : (int32_t)v - 256; }

static inline P2Cell p2_read(P2Context *c, P2Field field, P2Ref object, int32_t index)
{
    P2Cell value = {0};
    if (p2_ok(c) && !c->access(c->user, (P2Place){object, index, field}, &value, false))
        c->status = P2_UNSUPPORTED;
    return value;
}
static inline bool p2_write(P2Context *c, P2Field field, P2Ref object, int32_t index,
                            P2Cell value)
{
    if (p2_ok(c) && !c->access(c->user, (P2Place){object, index, field}, &value, true))
        c->status = P2_UNSUPPORTED;
    return p2_ok(c);
}
static inline uint8_t p2_byte(P2Context *c, P2Field f, P2Ref o, int32_t i)
{ return p2_read(c, f, o, i).byte; }
static inline uint16_t p2_word(P2Context *c, P2Field f)
{ return p2_read(c, f, p2_none(), 0).word; }
static inline P2Ref p2_ref(P2Context *c, P2Field f, P2Ref o)
{ return p2_read(c, f, o, 0).ref; }
static inline uint8_t p2_state(P2Context *c, P2Field f)
{ return p2_byte(c, f, p2_none(), 0); }
static inline P2Ref p2_binding(P2Context *c, P2Field f)
{ return p2_ref(c, f, p2_none()); }
static inline bool p2_put_byte(P2Context *c, P2Field f, P2Ref o, int32_t i, uint8_t v)
{ return p2_write(c, f, o, i, (P2Cell){.byte = v}); }
static inline bool p2_set(P2Context *c, P2Field f, uint8_t v)
{ return p2_put_byte(c, f, p2_none(), 0, v); }
static inline bool p2_set_word(P2Context *c, P2Field f, uint16_t v)
{ return p2_write(c, f, p2_none(), 0, (P2Cell){.word = v}); }
static inline bool p2_put_ref(P2Context *c, P2Field f, P2Ref o, P2Ref ref)
{ return p2_write(c, f, o, 0, (P2Cell){.ref = ref}); }
static inline bool p2_bind(P2Context *c, P2Field f, P2Ref ref)
{ return p2_put_ref(c, f, p2_none(), ref); }

static inline bool p2_service(P2Context *c, P2Service s, P2Request req, P2Reply *reply)
{
    P2Reply unused = {0};
    if (p2_ok(c))
        c->status = c->invoke(c->user, s, &req, reply ? reply : &unused);
    return p2_ok(c);
}
static inline bool p2_notice(P2Context *c, P2Label label)
{ return p2_service(c, P2_LOAD_NOTICE, (P2Request){.label = label}, 0); }
static inline bool p2_walk(P2Context *c)
{
    if (p2_ok(c) && !c->continue_walk(c->user))
        c->status = P2_UNSUPPORTED;
    return p2_ok(c);
}
#endif
