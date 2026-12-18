#ifndef POOLRAD_RECOVERED_OVERLAY_U25_ENTRY18_1A6F_H
#define POOLRAD_RECOVERED_OVERLAY_U25_ENTRY18_1A6F_H

#include "poolrad/vm.h"

/* U25 entry 18 (+1A6F). SS:SP points to return IP, return CS, and
 * one word whose low byte is the mode. Returns with RETF 2.
 * Requires a RAM-backed VM bus and the original live CS data.
 *
 * Uses the lift's dispatch keys and standard VM callee contract. Call
 * errors propagate without unwinding. A nonzero VM budget also checks
 * each list-loop header; this is not instruction-step/budget parity. */
pr_vm_status pr_u25_entry18_1a6f(pr_vm *vm);

#endif
