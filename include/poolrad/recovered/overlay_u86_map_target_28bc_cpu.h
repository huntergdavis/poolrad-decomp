#ifndef POOLRAD_RECOVERED_OVERLAY_U86_MAP_TARGET_28BC_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U86_MAP_TARGET_28BC_CPU_H

#include "poolrad/recovered/system_string_leaves_cpu.h"

typedef pr_system_leaf_cpu pr_u86_28bc_cpu;
typedef enum {
    PR_U86_28BC_RETURNED = 0,
    PR_U86_28BC_ARGUMENT,
    PR_U86_28BC_CODE,
    PR_U86_28BC_HOST_STOP,
    PR_U86_28BC_TRANSFER,
    PR_U86_28BC_FRAME
} pr_u86_28bc_status;

typedef enum {
    PR_U86_28BC_MAP,
    PR_U86_28BC_SAVE,
    PR_U86_28BC_EFFECT,
    PR_U86_28BC_RESIDENT
} pr_u86_28bc_boundary;

/* Supply effects and the original far returns at the four boundaries. */
typedef int (*pr_u86_28bc_host)(void *context, pr_u86_28bc_boundary boundary,
                                uint8_t *ram, size_t size, pr_u86_28bc_cpu *cpu);

/* Post-far-CALL CPU14, flat 1 MiB A20-off RAM and immutable loaded code.
 * Initial SP 001Eh..FFF0h. After the map call BP must be 0006h..FFEFh.
 * Reached occupant setup needs SP >= 20, and each later push/call needs
 * SP >= 6. The outer RETF 0Ch uses live BP <= FFFAh. */
pr_u86_28bc_status pr_u86_map_target_28bc_cpu(
    uint8_t *ram, size_t size, pr_u86_28bc_cpu *cpu, pr_u86_28bc_host host, void *context);

#endif
