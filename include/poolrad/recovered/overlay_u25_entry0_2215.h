#ifndef POOLRAD_RECOVERED_OVERLAY_U25_ENTRY0_2215_H
#define POOLRAD_RECOVERED_OVERLAY_U25_ENTRY0_2215_H

#include "poolrad/vm.h"

/* U25 entry 0 (+2215). SS:SP points to a far return pair; no arguments
 * are consumed. BP is preserved but remains written at SS:[SP-2] using
 * the entry SP. Requires a RAM-backed VM bus. This is a whole leaf,
 * not a per-instruction step or budget replacement for the VM lift. */
pr_vm_status pr_u25_entry0_2215(pr_vm *vm);

#endif
