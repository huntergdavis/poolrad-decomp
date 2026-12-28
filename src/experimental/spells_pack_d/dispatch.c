#include "internal.h"

PdStatus pd_run(PdHost *h,PdRoutine routine,PdScalar *result)
{
    if (!h || !result) return PD_REFUSED;
    *result=(PdScalar){0};
    if (h->status!=PD_OK) return h->status==PD_STOP ? PD_STOP : PD_REFUSED;
    if (!h->read || !h->write || !h->service || !h->step) {
        reject(h);
        return h->status;
    }
    bool ok;
    switch (routine) {
    case PD_6A_019C: case PD_6A_0000: case PD_6A_0214: case PD_9E_110D: case PD_6A_0824:
        ok=pd_records(h,routine,result); break;
    case PD_1E_02ED: case PD_86_228A: case PD_86_232F: case PD_9E_175D:
        ok=pd_treatment(h,routine,result); break;
    case PD_38_1E77: case PD_86_28BC: case PD_86_2BB7: ok=pd_combat(h,routine,result); break;
    case PD_86_2C43: ok=pd_restoration(h,routine,result); break;
    case PD_86_028D: ok=pd_choice(h,result); break;
    case PD_86_2385: ok=pd_remove_nodes(h); break;
    case PD_38_2122: ok=pd_drain(h); break;
    default: ok=pd_core(h,routine,result); break;
    }
    if (!ok) { *result=(PdScalar){0}; reject(h); }
    return h->status;
}
