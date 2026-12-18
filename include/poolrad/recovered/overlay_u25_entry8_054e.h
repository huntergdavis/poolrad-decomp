#ifndef POOLRAD_RECOVERED_OVERLAY_U25_ENTRY8_054E_H
#define POOLRAD_RECOVERED_OVERLAY_U25_ENTRY8_054E_H

#include "poolrad/vm.h"

/* GAME.OVR U25 entry 8, +054E. Set CS:IP to the entry; SS:SP points
 * to return IP/CS, a far pointer (off, seg) to two state bytes, then
 * three word slots whose low bytes the caller consumes. Returns with
 * RETF 0Ah; all CPU and memory effects, including dead stack, are live.
 * Requires a VM with a RAM-backed bus.
 *
 * Uses the same VM bindings, dispatch keys and unmapped-call contract as
 * the Batch 16a lift. See docs/re/U25_ENTRY8_054E.md for the boundaries.
 * Propagates call errors without unwinding. Not an instruction-step or
 * per-instruction budget replacement for the original lift. */
pr_vm_status pr_u25_entry8_054e(pr_vm *vm);

#endif
