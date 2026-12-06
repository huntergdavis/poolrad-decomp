#ifndef POOLRAD_RECOVERED_RESIDENT_00BA_TARGET_FILTER_2433_CPU_H
#define POOLRAD_RECOVERED_RESIDENT_00BA_TARGET_FILTER_2433_CPU_H

#include "poolrad/recovered/overlay_u3c2_caller_0909.h"

typedef enum {
    PR_RES_2433_OK, PR_RES_2433_ARGUMENT, PR_RES_2433_LIMIT,
    PR_RES_2433_CALLEE, PR_RES_2433_TRANSFER
} pr_res_2433_status;

/* Loaded-entry, A20-off, ordinary RAM, immutable code/bindings. Entry SP
 * [00B0,FFF6], with IP=2433, far return and all three argument words present.
 * The three getter stubs and candidate-builder stub must already be bound.
 * pair_cs binds U3C6:+0000. A positive budget caps outer back-edges and is
 * also supplied independently to each reached recovered callee. */
pr_res_2433_status pr_res_00ba_target_filter_2433_cpu(
    uint8_t *ram, size_t size, pr_u3c2_0909_cpu *cpu, uint16_t pair_cs,
    size_t budget);

#endif
