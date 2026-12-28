#ifndef POOLRAD_EXPERIMENTAL_SPELLS_PACK_E_INTERNAL_H
#define POOLRAD_EXPERIMENTAL_SPELLS_PACK_E_INTERNAL_H
#include "spells.h"
#include <stdbool.h>

static inline PeScalar scalar(uint16_t value) { return (PeScalar){value, 1}; }
static inline PeRef global(void) { return (PeRef){0, PE_SCALAR}; }
static inline bool reject(PeHost *h)
{
    if (h->status == PE_OK)
        h->status = PE_REFUSED;
    return false;
}
static inline bool status(PeHost *h, PeStatus s)
{
    if (h->status == PE_OK)
        h->status = (s == PE_OK || s == PE_STOP) ? s : PE_REFUSED;
    return h->status == PE_OK;
}
static inline bool fits(PeHost *h, PeScalar s, uint16_t max)
{
    return (s.present == 1 && s.value <= max) || reject(h);
}
static inline bool role(PeHost *h, PeRef r, PeRole expected, bool nullable)
{
    return (r.role == expected && (nullable || r.token != 0)) || reject(h);
}
static inline bool read_value(PeHost *h, PeField f, PeRef owner, uint16_t i, PeValue *v)
{
    *v = (PeValue){0};
    return h->status == PE_OK && status(h, h->read(h->user, f, owner, i, v));
}
static inline bool read_byte(PeHost *h, PeField f, PeRef owner, uint16_t i, uint8_t *out)
{
    PeValue v;
    if (!read_value(h, f, owner, i, &v) ||
        v.ref.token || v.ref.role != PE_SCALAR || !fits(h, v.scalar, UINT8_MAX))
        return reject(h);
    *out = (uint8_t)v.scalar.value;
    return true;
}
static inline bool read_ref(PeHost *h, PeField f, PeRef owner, uint16_t i,
                            PeRole kind, bool nullable, PeRef *out)
{
    PeValue v;
    if (!read_value(h, f, owner, i, &v) || v.scalar.present || v.scalar.value ||
        !role(h, v.ref, kind, nullable))
        return reject(h);
    *out = v.ref;
    return true;
}
static inline bool write_value(PeHost *h, PeField f, PeRef owner, uint16_t i, PeValue value)
{
    return h->status == PE_OK && status(h, h->write(h->user, f, owner, i, &value));
}
static inline bool write_byte(PeHost *h, PeField f, PeRef owner, uint16_t i, uint8_t x)
{
    return write_value(h, f, owner, i, (PeValue){.scalar = scalar(x)});
}
static inline bool write_ref(PeHost *h, PeField f, PeRef r)
{
    return write_value(h, f, global(), 0, (PeValue){.ref = r});
}
static inline bool invoke(PeHost *h, PeService s, PeRequest q, PeValue *v)
{
    *v = (PeValue){0};
    return h->status == PE_OK && status(h, h->service(h->user, s, &q, v));
}
static inline bool effect(PeHost *h, PeService s, PeRequest q)
{
    PeValue v;
    if (!invoke(h, s, q, &v))
        return false;
    return (!v.ref.token && v.ref.role == PE_SCALAR && !v.scalar.present && !v.scalar.value) || reject(h);
}
static inline bool service_byte(PeHost *h, PeService s, PeRequest q, uint8_t *out)
{
    PeValue v;
    if (!invoke(h, s, q, &v) || v.ref.token || v.ref.role != PE_SCALAR ||
        !fits(h, v.scalar, UINT8_MAX))
        return reject(h);
    *out = (uint8_t)v.scalar.value;
    return true;
}
static inline bool service_word(PeHost *h, PeService s, PeRequest q, uint16_t *out)
{
    PeValue v;
    if (!invoke(h, s, q, &v) || v.ref.token || v.ref.role != PE_SCALAR ||
        !fits(h, v.scalar, UINT16_MAX))
        return reject(h);
    *out = v.scalar.value;
    return true;
}
static inline bool read_word(PeHost *h, PeField f, PeRef owner, uint16_t i, uint16_t *out)
{
    PeValue v;
    if (!read_value(h, f, owner, i, &v) || v.ref.token || v.ref.role != PE_SCALAR ||
        !fits(h, v.scalar, UINT16_MAX))
        return reject(h);
    *out = v.scalar.value;
    return true;
}
static inline bool write_word(PeHost *h, PeField f, PeRef owner, uint16_t i, uint16_t x)
{
    return write_value(h, f, owner, i, (PeValue){.scalar = scalar(x)});
}
static inline bool same_ref(PeHost *h, PeRef a, PeRef b, uint8_t *same)
{
    if (a.role != b.role)
        return reject(h);
    return service_byte(h, PE_SAME_REFERENCE, (PeRequest){.object = a, .other = b}, same);
}
static inline bool service_ref(PeHost *h, PeService s, PeRequest q, PeRole kind,
                               bool nullable, PeRef *out)
{
    PeValue v;
    if (!invoke(h, s, q, &v) || v.scalar.present || v.scalar.value ||
        !role(h, v.ref, kind, nullable))
        return reject(h);
    *out = v.ref;
    return true;
}
static inline bool get(PeHost *h, PeField f, uint8_t *out)
{
    return read_byte(h, f, global(), 0, out);
}
static inline bool set(PeHost *h, PeField f, uint8_t x)
{
    return write_byte(h, f, global(), 0, x);
}
static inline bool ref(PeHost *h, PeField f, PeRole kind, bool nullable, PeRef *out)
{
    return read_ref(h, f, global(), 0, kind, nullable, out);
}
static inline bool advance(PeHost *h)
{
    return h->status == PE_OK && status(h, h->step(h->user));
}

static inline bool put_target(PeHost *h, uint16_t index, PeRef member)
{
    return role(h, member, PE_MEMBER, true) &&
           write_value(h, PE_TARGETS, global(), index, (PeValue){.ref = member});
}
static inline bool target_at(PeHost *h, uint8_t index, bool nullable, PeRef *member)
{
    return read_ref(h, PE_TARGETS, global(), index, PE_MEMBER, nullable, member);
}
static inline bool result_byte(PeHost *h, PeScalar *result)
{
    uint8_t value;
    if (!get(h, PE_RESULT, &value)) return false;
    *result = scalar(value);
    return true;
}
bool pe_spell(PeHost *, PeRoutine, PeScalar *);
bool pe_party(PeHost *, PeRoutine, PeScalar *);
bool pe_collect(PeHost *);
bool pe_choose(PeHost *);
bool pe_filter(PeHost *);
bool pe_notice(PeHost *, PeLabel, uint8_t, uint16_t, uint8_t, uint16_t, uint8_t);
#endif
