#ifndef POOLRAD_RECOVERED_OVERLAY_U86_DISEASE_REMOVAL_228A_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U86_DISEASE_REMOVAL_228A_CPU_H

#include "poolrad/recovered/system_string_leaves_cpu.h"

typedef pr_system_leaf_cpu pr_u86_228a_cpu;

typedef enum {
    PR_U86_228A_RETURNED = 0,
    PR_U86_228A_ARGUMENT,
    PR_U86_228A_CODE,
    PR_U86_228A_HOST_STOP,
    PR_U86_228A_TRANSFER,
    PR_U86_228A_FRAME
} pr_u86_228a_status;

typedef enum {
    PR_U86_228A_LOOKUP,
    PR_U86_228A_RELEASE
} pr_u86_228a_boundary;

/* Supply the reached far-call effects and RETF 6/0Ah respectively.
 * A nonzero host result stops with the current CPU and RAM. */
typedef int (*pr_u86_228a_host)(void *context, pr_u86_228a_boundary boundary,
                                uint8_t *ram, size_t size, pr_u86_228a_cpu *cpu);

/* Post-far-CALL CPU14, no explicit args. Flat 1 MiB A20-off RAM,
 * immutable loaded code, initial SP 0012h..FFFCh. Reached lookup and
 * release need SP >= 10 and >= 14 respectively. The outer return needs
 * BP <= FFFAh. Host returns use live DS and SS:BP. Lookup and release
 * effects and native activation are external. */
pr_u86_228a_status pr_u86_disease_removal_228a_cpu(
    uint8_t *ram, size_t size, pr_u86_228a_cpu *cpu, pr_u86_228a_host host, void *context);

#endif
