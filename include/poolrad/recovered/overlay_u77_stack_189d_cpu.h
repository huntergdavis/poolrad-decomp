#ifndef POOLRAD_RECOVERED_OVERLAY_U77_STACK_189D_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U77_STACK_189D_CPU_H

#include "poolrad/recovered/overlay_u77_stack_189d.h"
#include "poolrad/recovered/resident_00ba_sidecar_remove_1509_cpu.h"

#define PR_U77_189D_SP_MIN 0x021Cu
#define PR_U77_189D_SP_MAX 0xFFF7u

typedef struct {
    size_t max_nodes;
    size_t removal_budget;     /* fresh instruction budget per BA:1509 call */
    pr_res_1509_env removal;
} pr_u77_189d_env;

typedef enum {
    PR_U77_189D_RAW_RETURNED = 0,
    PR_U77_189D_RAW_ARGUMENT,
    PR_U77_189D_RAW_LIMIT,
    PR_U77_189D_RAW_CODE,
    PR_U77_189D_RAW_CALLEE,
    PR_U77_189D_RAW_TRANSFER
} pr_u77_189d_raw_status;

typedef struct {
    int removal_status;           /* -1 until BA:1509 executes */
    pr_res_1509_diagnostic removal;
} pr_u77_189d_diagnostic;

/* Original loaded +189D, exactly 1 MiB of A20-off flat RAM (no attached
 * aperture), immutable relocated code, distinct working storage. Supported
 * returns use a valid finite sidecar list and TP heap, non-overlapping
 * code/data/live stack, and sufficient budgets. SP includes the outer
 * RETF 4 frame. At +1A13 enter the raw BA:1509 model with the live far
 * frame and supply its actual result; never substitute a host removal. */
pr_u77_189d_raw_status pr_u77_stack_189d_cpu(
    uint8_t *ram, size_t ram_size, pr_u77_189d_cpu *cpu,
    const pr_u77_189d_env *env, pr_u77_189d_diagnostic *diagnostic);

#endif
