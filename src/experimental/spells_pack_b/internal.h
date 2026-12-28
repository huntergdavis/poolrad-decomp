#ifndef POOLRAD_EXPERIMENTAL_SPELLS_PACK_B_INTERNAL_H
#define POOLRAD_EXPERIMENTAL_SPELLS_PACK_B_INTERNAL_H
#include "spells.h"

static inline BRef nil(void) { return (BRef){0}; }
static inline bool empty(BRef r) { return r.identity == 0; }
static inline bool good(BContext *c) { return c->status == B_OK; }
static inline int sb(uint8_t v) { return v < 128 ? v : (int)v - 256; }
static inline BCell read_cell(BContext *c, BField f, BRef subject, int32_t i)
{
    BCell value = {0};
    if (good(c) && !c->access(c->user, (BPlace){subject, i, f}, &value, false))
        c->status = B_UNSUPPORTED;
    return value;
}
static inline bool write_cell(BContext *c, BField f, BRef subject, int32_t i, BCell v)
{
    if (good(c) && !c->access(c->user, (BPlace){subject, i, f}, &v, true))
        c->status = B_UNSUPPORTED;
    return good(c);
}
static inline uint8_t field(BContext *c, BField f, BRef r)
{ return read_cell(c, f, r, 0).byte; }
static inline uint8_t state(BContext *c, BField f)
{ return field(c, f, nil()); }
static inline bool put(BContext *c, BField f, BRef r, uint8_t v)
{ return write_cell(c, f, r, 0, (BCell){.byte=v}); }
static inline bool set(BContext *c, BField f, uint8_t v)
{ return put(c, f, nil(), v); }
static inline BRef field_ref(BContext *c, BField f, BRef r)
{ return read_cell(c, f, r, 0).ref; }
static inline BRef binding(BContext *c, BField f)
{ return field_ref(c, f, nil()); }
static inline bool bind(BContext *c, BField f, BRef r)
{ return write_cell(c, f, nil(), 0, (BCell){.ref=r}); }
static inline uint16_t word(BContext *c, BField f, BRef r, int32_t i)
{ return read_cell(c, f, r, i).word; }
static inline bool set_word(BContext *c, BField f, int32_t i, uint16_t v)
{ return write_cell(c, f, nil(), i, (BCell){.word=v}); }
static inline bool invoke(BContext *c, BService op, BRequest args, BReply *out)
{
    BReply ignored = {0};
    if (good(c))
        c->status = c->invoke(c->user, op, &args, out ? out : &ignored);
    return good(c);
}
static inline bool walk(BContext *c)
{
    if (good(c) && !c->continue_walk(c->user))
        c->status = B_UNSUPPORTED;
    return good(c);
}
static inline bool simple(BContext *c, BService op)
{ return invoke(c, op, (BRequest){0}, 0); }
static inline bool label(BContext *c, BService op, BLabel name)
{ return invoke(c, op, (BRequest){.label=name}, 0); }
static inline bool dice(BContext *c, uint8_t count, uint8_t sides, BReply *r)
{ return invoke(c, B_ROLL, (BRequest){.a=count, .b=sides}, r); }
static inline bool append(BContext *c, BRef record, uint8_t key, uint16_t v, uint8_t a, uint8_t b)
{ return invoke(c, B_APPEND_EFFECT, (BRequest){.subject=record,.key=key,.value=v,.a=a,.b=b}, 0); }
static inline bool probe(BContext *c, BRef record, uint8_t key, BReply *reply)
{ return invoke(c, B_PROBE_EFFECT, (BRequest){.subject=record,.key=key}, reply); }
static inline bool notice(BContext *c, BRef record, BLabel name)
{
    BReply ready;
    BRequest request = {.subject=record,.label=name,.a=10,.b=1};
    return invoke(c, B_LOAD_NOTICE, request, &ready) &&
           invoke(c, B_DISPLAY_STANDARD, ready.carried, 0);
}
#endif
