#ifndef POOLRAD_RECOVERED_OVERLAY_U86_INVISIBILITY_1A16_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U86_INVISIBILITY_1A16_CPU_H

#include "poolrad/recovered/system_string_leaves_cpu.h"

typedef pr_system_leaf_cpu pr_u86_1a16_cpu;

typedef enum {
    PR_U86_1A16_RETURNED = 0,
    PR_U86_1A16_ARGUMENT,
    PR_U86_1A16_CODE,
    PR_U86_1A16_HOST_STOP,
    PR_U86_1A16_TRANSFER,
    PR_U86_1A16_CALLEE_STOP
} pr_u86_1a16_status;

/* Called at +08C3 with the pushed +1A3F return pair, local string
 * pointer, four zero low bytes and the saved spell ID. The host supplies
 * the reached effects and RETF 0Eh. Zero resumes only at the expected
 * CS:IP. Other outcomes preserve reached state. */
typedef int (*pr_u86_1a16_host)(void *context, uint8_t *ram, size_t ram_size,
                                pr_u86_1a16_cpu *cpu);

/* U86:1A16 post-far-CALL CPU14, no arguments. Exactly 1 MiB flat
 * A20-off RAM, initial SP 0026h..FFFCh, immutable code and literal,
 * non-wrapping reached stack frames. CPU and context live outside RAM.
 * Reads live DS:681B and composes raw StrLoad. Native dispatch,
 * target application, interrupts and device state are outside the model. */
pr_u86_1a16_status pr_u86_invisibility_1a16_cpu(
    uint8_t *ram, size_t ram_size, pr_u86_1a16_cpu *cpu,
    pr_u86_1a16_host host, void *context);

#endif
