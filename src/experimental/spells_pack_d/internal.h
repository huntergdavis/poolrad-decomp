#ifndef POOLRAD_EXPERIMENTAL_SPELLS_PACK_D_INTERNAL_H
#define POOLRAD_EXPERIMENTAL_SPELLS_PACK_D_INTERNAL_H
#include "spells.h"
#include <stdbool.h>

static inline PdScalar scalar(uint16_t value) { return (PdScalar){value, 1}; }
static inline PdRef global(void) { return (PdRef){0, PD_SCALAR}; }
static inline bool reject(PdHost *h)
{
    if (h->status == PD_OK)
        h->status = PD_REFUSED;
    return false;
}
static inline bool status(PdHost *h, PdStatus s)
{
    if (h->status == PD_OK)
        h->status = (s == PD_OK || s == PD_STOP) ? s : PD_REFUSED;
    return h->status == PD_OK;
}
static inline bool fits(PdHost *h, PdScalar s, uint16_t max)
{
    return (s.present == 1 && s.value <= max) || reject(h);
}
static inline bool role(PdHost *h, PdRef r, PdRole expected, bool nullable)
{
    return (r.role == expected && (nullable || r.token != 0)) || reject(h);
}
static inline bool read_value(PdHost *h, PdField f, PdRef owner, uint16_t i, PdValue *v)
{
    *v = (PdValue){0};
    return h->status == PD_OK && status(h, h->read(h->user, f, owner, i, v));
}
static inline bool read_byte(PdHost *h, PdField f, PdRef owner, uint16_t i, uint8_t *out)
{
    PdValue v;
    if (!read_value(h, f, owner, i, &v) ||
        v.ref.token || v.ref.role != PD_SCALAR || !fits(h, v.scalar, UINT8_MAX))
        return reject(h);
    *out = (uint8_t)v.scalar.value;
    return true;
}
static inline bool read_ref(PdHost *h, PdField f, PdRef owner, uint16_t i,
                            PdRole kind, bool nullable, PdRef *out)
{
    PdValue v;
    if (!read_value(h, f, owner, i, &v) || v.scalar.present || v.scalar.value ||
        !role(h, v.ref, kind, nullable))
        return reject(h);
    *out = v.ref;
    return true;
}
static inline bool write_value(PdHost *h, PdField f, PdRef owner, uint16_t i, PdValue value)
{
    return h->status == PD_OK && status(h, h->write(h->user, f, owner, i, &value));
}
static inline bool write_byte(PdHost *h, PdField f, PdRef owner, uint16_t i, uint8_t x)
{
    return write_value(h, f, owner, i, (PdValue){.scalar = scalar(x)});
}
static inline bool write_ref(PdHost *h, PdField f, PdRef r)
{
    return write_value(h, f, global(), 0, (PdValue){.ref = r});
}
static inline bool invoke(PdHost *h, PdService s, PdRequest q, PdValue *v)
{
    *v = (PdValue){0};
    return h->status == PD_OK && status(h, h->service(h->user, s, &q, v));
}
static inline bool effect(PdHost *h, PdService s, PdRequest q)
{
    PdValue v;
    if (!invoke(h, s, q, &v))
        return false;
    return (!v.ref.token && v.ref.role == PD_SCALAR && !v.scalar.present && !v.scalar.value) || reject(h);
}
static inline bool service_byte(PdHost *h, PdService s, PdRequest q, uint8_t *out)
{
    PdValue v;
    if (!invoke(h, s, q, &v) || v.ref.token || v.ref.role != PD_SCALAR ||
        !fits(h, v.scalar, UINT8_MAX))
        return reject(h);
    *out = (uint8_t)v.scalar.value;
    return true;
}
static inline bool service_word(PdHost *h, PdService s, PdRequest q, uint16_t *out)
{
    PdValue v;
    if (!invoke(h, s, q, &v) || v.ref.token || v.ref.role != PD_SCALAR ||
        !fits(h, v.scalar, UINT16_MAX))
        return reject(h);
    *out = v.scalar.value;
    return true;
}
static inline bool read_word(PdHost *h, PdField f, PdRef owner, uint16_t i, uint16_t *out)
{
    PdValue v;
    if (!read_value(h, f, owner, i, &v) || v.ref.token || v.ref.role != PD_SCALAR ||
        !fits(h, v.scalar, UINT16_MAX))
        return reject(h);
    *out = v.scalar.value;
    return true;
}
static inline bool write_word(PdHost *h, PdField f, PdRef owner, uint16_t i, uint16_t x)
{
    return write_value(h, f, owner, i, (PdValue){.scalar = scalar(x)});
}
static inline bool service_ref(PdHost *h, PdService s, PdRequest q, PdRole kind,
                               bool nullable, PdRef *out)
{
    PdValue v;
    if (!invoke(h, s, q, &v) || v.scalar.present || v.scalar.value ||
        !role(h, v.ref, kind, nullable))
        return reject(h);
    *out = v.ref;
    return true;
}
static inline bool get(PdHost *h, PdField f, uint8_t *out)
{
    return read_byte(h, f, global(), 0, out);
}
static inline bool set(PdHost *h, PdField f, uint8_t x)
{
    return write_byte(h, f, global(), 0, x);
}
static inline bool ref(PdHost *h, PdField f, PdRole kind, bool nullable, PdRef *out)
{
    return read_ref(h, f, global(), 0, kind, nullable, out);
}
static inline bool advance(PdHost *h)
{
    return h->status == PD_OK && status(h, h->step(h->user));
}

static inline int signed_byte(uint8_t x) { return x<128 ? x : (int)x-256; }
bool pd_publish_target(PdHost *);
bool pd_core(PdHost *, PdRoutine, PdScalar *);
bool pd_records(PdHost *, PdRoutine, PdScalar *);
bool pd_treatment(PdHost *, PdRoutine, PdScalar *);
bool pd_combat(PdHost *, PdRoutine, PdScalar *);
bool pd_restoration(PdHost *, PdRoutine, PdScalar *);
bool pd_choice(PdHost *, PdScalar *);
bool pd_remove_nodes(PdHost *);
bool pd_drain(PdHost *);
#endif
