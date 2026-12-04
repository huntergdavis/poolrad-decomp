#ifndef POOLRAD_RECOVERED_OVERLAY_U86_COORDINATE_EFFECT_2F4D_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U86_COORDINATE_EFFECT_2F4D_CPU_H

#include "poolrad/recovered/system_string_leaves_cpu.h"

typedef pr_system_leaf_cpu pr_u86_2f4d_cpu;

typedef enum {
    PR_U86_2F4D_RETURNED = 0,
    PR_U86_2F4D_ARGUMENT,
    PR_U86_2F4D_CODE,
    PR_U86_2F4D_HOST_STOP,
    PR_U86_2F4D_TRANSFER,
    PR_U86_2F4D_CALLEE_STOP,
    PR_U86_2F4D_ROLL_LIMIT,
    PR_U86_2F4D_DISPATCH_STOP,
    PR_U86_2F4D_FRAME
} pr_u86_2f4d_status;

/* Same-CS worker hooks at +28BC and +295B supply effects and RETF 0Ch
 * and RETF 8 respectively. Resume at the expected return CS:IP only.
 * A nonzero host result preserves the reached state and stops. */
typedef int (*pr_u86_2f4d_host)(void *context, uint8_t *ram, size_t ram_size,
                                pr_u86_2f4d_cpu *cpu);

/* U86:2F4D post-far-CALL CPU14, no explicit arguments. Flat 1 MiB A20-off
 * RAM, immutable code, initial SP 0030h..FFFCh. CPU and context are outside
 * RAM. Composes the live relocated U9E dice stub. Reached frames, including
 * those after host changes, must fit in their SS offset range.
 * Native loading, activation, both worker effects and EGA are unverified. */
pr_u86_2f4d_status pr_u86_coordinate_effect_2f4d_cpu(
    uint8_t *ram, size_t ram_size, pr_u86_2f4d_cpu *cpu, unsigned max_random_calls,
    pr_u86_2f4d_host host, void *context);

#endif
