#include "internal.h"

PcStatus pc_run(PcHost *h, PcRoutine routine, PcScalar *result)
{
    if (!h || !result)
        return PC_REFUSED;
    *result = (PcScalar){0};
    if (h->status != PC_OK)
        return h->status == PC_STOP ? PC_STOP : PC_REFUSED;
    if (!h->read || !h->write || !h->service || !h->step)
        return (void)reject(h), h->status;
    bool completed = routine <= PC_38_2556 ? pc_callbacks(h, routine) : pc_casting(h, routine, result);
    if (!completed) {
        *result = (PcScalar){0};
        reject(h);
    }
    return h->status;
}
