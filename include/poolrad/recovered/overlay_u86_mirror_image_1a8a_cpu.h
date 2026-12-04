#ifndef POOLRAD_RECOVERED_OVERLAY_U86_MIRROR_IMAGE_1A8A_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U86_MIRROR_IMAGE_1A8A_CPU_H

#include "poolrad/recovered/system_string_leaves_cpu.h"

typedef pr_system_leaf_cpu pr_u86_1a8a_cpu;

typedef enum {
    PR_U86_1A8A_RETURNED = 0,
    PR_U86_1A8A_ARGUMENT,
    PR_U86_1A8A_CODE,
    PR_U86_1A8A_HOST_STOP,
    PR_U86_1A8A_TRANSFER,
    PR_U86_1A8A_CALLEE_STOP,
    PR_U86_1A8A_ROLL_LIMIT,
    PR_U86_1A8A_DISPATCH_STOP
} pr_u86_1a8a_status;

/* Called at +08C3 with the pushed +1ABC return pair, local string pointer,
 * three zero low bytes, the roll word and saved spell ID. The host supplies
 * the effects and RETF 0Eh. The caller resumes only when the host returns
 * zero at the expected CS:IP. Stops preserve the reached state. */
typedef int (*pr_u86_1a8a_host)(void *context, uint8_t *ram, size_t ram_size,
                                pr_u86_1a8a_cpu *cpu);

/* U86:1A8A post-far-CALL CPU14, no arguments. Exactly 1 MiB flat
 * A20-off RAM, initial SP 0028h..FFFCh, immutable loaded code and literal.
 * Reached stack frames, including any host relocation, must fit within
 * their SS offset range. CPU and context live outside RAM.
 * Reads live DS:681B. Relocated calls bind the loaded U9E entry 8 and
 * SYSTEM Random chain and raw StrLoad. An unresolved 0048 stub stops with
 * its incoming frame. The Random call cap stops at the reached U9E
 * +0E0E boundary. Native loader, activation, target effects and devices
 * are outside the model. */
pr_u86_1a8a_status pr_u86_mirror_image_1a8a_cpu(
    uint8_t *ram, size_t ram_size, pr_u86_1a8a_cpu *cpu, unsigned max_random_calls,
    pr_u86_1a8a_host host, void *context);

#endif
