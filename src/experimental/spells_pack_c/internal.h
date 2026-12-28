#ifndef POOLRAD_EXPERIMENTAL_SPELLS_PACK_C_INTERNAL_H
#define POOLRAD_EXPERIMENTAL_SPELLS_PACK_C_INTERNAL_H
#include "spells.h"
#include <stdbool.h>

static inline PcScalar scalar(uint16_t value) { return (PcScalar){value, 1}; }
static inline PcRef global(void) { return (PcRef){0, PC_SCALAR}; }
static inline bool reject(PcHost *h)
{
    if (h->status == PC_OK)
        h->status = PC_REFUSED;
    return false;
}
static inline bool status(PcHost *h, PcStatus s)
{
    if (h->status == PC_OK)
        h->status = (s == PC_OK || s == PC_STOP) ? s : PC_REFUSED;
    return h->status == PC_OK;
}
static inline bool fits(PcHost *h, PcScalar s, uint16_t max)
{
    return (s.present == 1 && s.value <= max) || reject(h);
}
static inline bool role(PcHost *h, PcRef r, PcRole expected, bool nullable)
{
    return (r.role == expected && (nullable || r.token != 0)) || reject(h);
}
static inline bool read_value(PcHost *h, PcField f, PcRef owner, uint8_t i, PcValue *v)
{
    *v = (PcValue){0};
    return h->status == PC_OK && status(h, h->read(h->user, f, owner, i, v));
}
static inline bool read_byte(PcHost *h, PcField f, PcRef owner, uint8_t i, uint8_t *out)
{
    PcValue v;
    if (!read_value(h, f, owner, i, &v) ||
        v.ref.token || v.ref.role != PC_SCALAR || !fits(h, v.scalar, UINT8_MAX))
        return reject(h);
    *out = (uint8_t)v.scalar.value;
    return true;
}
static inline bool read_ref(PcHost *h, PcField f, PcRef owner, uint8_t i,
                            PcRole kind, bool nullable, PcRef *out)
{
    PcValue v;
    if (!read_value(h, f, owner, i, &v) || v.scalar.present || v.scalar.value ||
        !role(h, v.ref, kind, nullable))
        return reject(h);
    *out = v.ref;
    return true;
}
static inline bool write_value(PcHost *h, PcField f, PcRef owner, uint8_t i, PcValue value)
{
    return h->status == PC_OK && status(h, h->write(h->user, f, owner, i, &value));
}
static inline bool write_byte(PcHost *h, PcField f, PcRef owner, uint8_t i, uint8_t x)
{
    return write_value(h, f, owner, i, (PcValue){.scalar = scalar(x)});
}
static inline bool write_ref(PcHost *h, PcField f, PcRef r)
{
    return write_value(h, f, global(), 0, (PcValue){.ref = r});
}
static inline bool invoke(PcHost *h, PcService s, PcRequest q, PcValue *v)
{
    *v = (PcValue){0};
    return h->status == PC_OK && status(h, h->service(h->user, s, &q, v));
}
static inline bool effect(PcHost *h, PcService s, PcRequest q)
{
    PcValue v;
    if (!invoke(h, s, q, &v))
        return false;
    return (!v.ref.token && v.ref.role == PC_SCALAR && !v.scalar.present && !v.scalar.value) || reject(h);
}
static inline bool service_byte(PcHost *h, PcService s, PcRequest q, uint8_t *out)
{
    PcValue v;
    if (!invoke(h, s, q, &v) || v.ref.token || v.ref.role != PC_SCALAR ||
        !fits(h, v.scalar, UINT8_MAX))
        return reject(h);
    *out = (uint8_t)v.scalar.value;
    return true;
}
static inline bool service_word(PcHost *h, PcService s, PcRequest q, uint16_t *out)
{
    PcValue v;
    if (!invoke(h, s, q, &v) || v.ref.token || v.ref.role != PC_SCALAR ||
        !fits(h, v.scalar, UINT16_MAX))
        return reject(h);
    *out = v.scalar.value;
    return true;
}
static inline bool read_word(PcHost *h, PcField f, PcRef owner, uint8_t i, uint16_t *out)
{
    PcValue v;
    if (!read_value(h, f, owner, i, &v) || v.ref.token || v.ref.role != PC_SCALAR ||
        !fits(h, v.scalar, UINT16_MAX))
        return reject(h);
    *out = v.scalar.value;
    return true;
}
static inline bool write_word(PcHost *h, PcField f, PcRef owner, uint8_t i, uint16_t x)
{
    return write_value(h, f, owner, i, (PcValue){.scalar = scalar(x)});
}
static inline bool same_ref(PcHost *h, PcRef a, PcRef b, uint8_t *same)
{
    if (a.role != b.role)
        return reject(h);
    return service_byte(h, PC_SAME_REFERENCE, (PcRequest){.object = a, .other = b}, same);
}
static inline bool service_ref(PcHost *h, PcService s, PcRequest q, PcRole kind,
                               bool nullable, PcRef *out)
{
    PcValue v;
    if (!invoke(h, s, q, &v) || v.scalar.present || v.scalar.value ||
        !role(h, v.ref, kind, nullable))
        return reject(h);
    *out = v.ref;
    return true;
}
static inline bool get(PcHost *h, PcField f, uint8_t *out)
{
    return read_byte(h, f, global(), 0, out);
}
static inline bool set(PcHost *h, PcField f, uint8_t x)
{
    return write_byte(h, f, global(), 0, x);
}
static inline bool ref(PcHost *h, PcField f, PcRole kind, bool nullable, PcRef *out)
{
    return read_ref(h, f, global(), 0, kind, nullable, out);
}
static inline bool advance(PcHost *h)
{
    return h->status == PC_OK && status(h, h->step(h->user));
}

bool pc_callbacks(PcHost *, PcRoutine);
bool pc_casting(PcHost *, PcRoutine, PcScalar *);
bool pc_slot_dispatch(PcHost *);
bool pc_zero_tags(PcHost *);
bool pc_clear_item_slot(PcHost *);
bool pc_level_rule(PcHost *, PcScalar *);
bool pc_acid(PcHost *);
bool pc_scribe(PcHost *, PcScalar *);
bool pc_memorized(PcHost *);
bool pc_menu(PcHost *);
bool pc_choice(PcHost *, PcScalar *);
bool pc_countdown(PcHost *);
bool pc_selected(PcHost *);
#endif
