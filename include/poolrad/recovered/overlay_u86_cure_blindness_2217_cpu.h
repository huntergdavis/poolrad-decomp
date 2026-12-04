#ifndef POOLRAD_RECOVERED_OVERLAY_U86_CURE_BLINDNESS_2217_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U86_CURE_BLINDNESS_2217_CPU_H

#include "poolrad/recovered/system_string_leaves_cpu.h"

typedef pr_system_leaf_cpu pr_u86_2217_cpu;

typedef enum {
    PR_U86_2217_RETURNED = 0,
    PR_U86_2217_ARGUMENT,
    PR_U86_2217_CODE,
    PR_U86_2217_HOST_STOP,
    PR_U86_2217_TRANSFER,
    PR_U86_2217_CALLEE_STOP
} pr_u86_2217_status;

typedef enum { PR_U86_2217_LOOKUP, PR_U86_2217_DISPLAY } pr_u86_2217_call;

/* Receives the actual far frame at the relocated lookup stub or display
 * entry. The host owns callee effects and cleanup. Return zero to allow
 * continuation if CS:IP matches the expected return. */
typedef int (*pr_u86_2217_host)(void *context, pr_u86_2217_call call,
                               uint8_t *ram, size_t size, pr_u86_2217_cpu *cpu);

/* Flat 1 MiB A20-off profile, initial SP 001Ch..FFFCh. Loaded code
 * and literal stay immutable. Reached frames, including after host
 * relocation, must fit within their SS offset range. The +2246
 * binding names raw StrLoad. Lookup/removal and display are hosted. */
pr_u86_2217_status pr_u86_cure_blindness_2217_cpu(
    uint8_t *ram, size_t size, pr_u86_2217_cpu *cpu, pr_u86_2217_host host, void *context);

#endif
