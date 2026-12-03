#ifndef POOLRAD_RECOVERED_OVERLAY_U5E_ATTACK_MODIFIER_1B1E_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U5E_ATTACK_MODIFIER_1B1E_CPU_H

#include "poolrad/recovered/resident_00ba_link_check_2e03_cpu.h"

typedef enum {
    PR_U5E_1B1E_RETURNED = 0,
    PR_U5E_1B1E_ARGUMENT,
    PR_U5E_1B1E_CODE,
    PR_U5E_1B1E_HOST_STOP,
    PR_U5E_1B1E_TRANSFER,
    PR_U5E_1B1E_CALLEE_STOP,
    PR_U5E_1B1E_DIVIDE_ERROR
} pr_u5e_1b1e_status;

typedef int (*pr_u5e_1b1e_roll)(void *context, uint8_t *ram, size_t size,
                                pr_res_2e03_cpu *cpu);

/* Enter at U5E +1B1E with far pointers to the attack byte (SP+4),
 * defender (SP+8) and attacker (SP+12). Ordinary return is RETF 0Ch.
 * The host at resident +255B receives its real call frame and returns
 * zero after effects and RETF 8, supplying the roll in AL. A null host
 * stops at that frame. The live +2E03 entry, including after host frame
 * changes, inherits SP 0004h..FFF8h and its loaded code contract.
 * Flat 1 MiB A20-off RAM, immutable code, stack-contained return pairs
 * and the pinned DOSBox-X LES offset rules apply. Stops preserve the
 * CPU and RAM at the reached boundary. DIVIDE_ERROR stops at
 * the faulting DIV at +1B66, before exception-vector delivery. */
pr_u5e_1b1e_status pr_u5e_attack_modifier_1b1e_cpu(
    uint8_t *ram, size_t size, pr_res_2e03_cpu *cpu,
    pr_u5e_1b1e_roll roll, void *context);

#endif
