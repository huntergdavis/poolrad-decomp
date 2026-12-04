#ifndef POOLRAD_RECOVERED_OVERLAY_U86_SPEEDY_2E02_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U86_SPEEDY_2E02_CPU_H

#include "poolrad/recovered/system_string_leaves_cpu.h"

typedef pr_system_leaf_cpu pr_u86_2e02_cpu;

typedef enum {
    PR_U86_2E02_RETURNED = 0,
    PR_U86_2E02_ARGUMENT,
    PR_U86_2E02_CODE,
    PR_U86_2E02_HOST_STOP,
    PR_U86_2E02_TRANSFER,
    PR_U86_2E02_CALLEE_STOP
} pr_u86_2e02_status;

typedef enum { PR_U86_2E02_LOOKUP, PR_U86_2E02_WORKER } pr_u86_2e02_call;

/* Receives the actual far frame at the relocated lookup stub or same-segment worker
 * entry. The host owns callee effects and cleanup. Return zero to allow
 * continuation if CS:IP matches the expected return. */
typedef int (*pr_u86_2e02_host)(void *context, pr_u86_2e02_call call,
                               uint8_t *ram, size_t size, pr_u86_2e02_cpu *cpu);

/* Flat 1 MiB A20-off profile, initial SP 0022h..FFFCh. Loaded code
 * and literal stay immutable. Reached frames, including after host
 * relocation, must fit within their SS offset range. The +2E36
 * binding names raw StrLoad. Lookup/removal and worker are hosted. */
pr_u86_2e02_status pr_u86_speedy_2e02_cpu(
    uint8_t *ram, size_t size, pr_u86_2e02_cpu *cpu, pr_u86_2e02_host host, void *context);

#endif
