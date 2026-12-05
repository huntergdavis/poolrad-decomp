#ifndef POOLRAD_RECOVERED_OVERLAY_U5E_ALLY_ATTACK_2998_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U5E_ALLY_ATTACK_2998_CPU_H

#include "poolrad/recovered/system_runtime_leaves_cpu.h"

typedef enum {
    PR_U5E_2998_RETURNED = 0,
    PR_U5E_2998_ARGUMENT,
    PR_U5E_2998_CODE,
    PR_U5E_2998_CALLEE_STOP,
    PR_U5E_2998_TRANSFER,
    PR_U5E_2998_LIMIT,
    PR_U5E_2998_FRAME
} pr_u5e_2998_status;

typedef int (*pr_u5e_2998_select)(void *context, uint8_t *ram, size_t size,
                                 pr_system_leaf_cpu *cpu);

typedef struct {
    size_t max_members;
    size_t count_budget;
    pr_u5e_2998_select select;
    void *context;
} pr_u5e_2998_io;

/* Loaded +2998, two far-pointer arguments, RETF 8. Flat 1 MiB A20-off RAM,
 * immutable code, nonwrapping reached stack frames and entry SP [0022,FFF3].
 * Reached far pointer operands must have effective offsets at most FFFC.
 * The selector receives the relocated :0039 frame and returns zero after
 * its effects and RETF 0Ah. A missing/refusing selector stops at ingress.
 * Budgets stop at the next member or count instruction with reached state.
 * RAM, CPU and IO storage must be disjoint. */
pr_u5e_2998_status pr_u5e_ally_attack_2998_cpu(
    uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu, const pr_u5e_2998_io *io);

#endif
