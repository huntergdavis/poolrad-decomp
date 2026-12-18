#ifndef POOLRAD_RECOVERED_OVERLAY_U25_ENTRY24_20CC_H
#define POOLRAD_RECOVERED_OVERLAY_U25_ENTRY24_20CC_H

#include "poolrad/vm.h"

/* U25 entry 24 (+20CC). SS:SP holds return IP/CS, a far record pointer
 * (offset first), and one word. On return, RETF 6 consumes the arguments.
 * Requires a RAM-backed VM bus and the live literals at CS:207E..20CB.
 *
 * Uses the lift's dispatch keys. External callee status propagates without
 * synthetic unwind. Not a per-instruction step or budget replacement. */
pr_vm_status pr_u25_entry24_20cc(pr_vm *vm);

#endif
