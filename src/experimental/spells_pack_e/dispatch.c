#include "internal.h"

PeStatus pe_run(PeHost *h, PeRoutine routine, PeScalar *result)
{
    if (!result) return PE_REFUSED;
    *result = (PeScalar){0};
    if (!h) return PE_REFUSED;
    if (h->status != PE_OK) return h->status == PE_STOP ? PE_STOP : PE_REFUSED;
    if (!h->read || !h->write || !h->service || !h->step)
        return (void)reject(h), h->status;
    bool ok;
    switch (routine) {
    case PE_86_0A91: ok = pe_choose(h); break;
    case PE_86_0F4F: ok = pe_filter(h); break;
    case PE_5E_20C3: ok = pe_collect(h); break;
    case PE_86_059C: case PE_7D_0BB2: case PE_86_190F: case PE_86_2540:
    case PE_86_185B: case PE_86_3413:
        ok = pe_party(h, routine, result);
        break;
    default: ok = pe_spell(h, routine, result);
    }
    if (!ok || h->status != PE_OK) {
        *result = (PeScalar){0};
        reject(h);
    }
    return h->status;
}
