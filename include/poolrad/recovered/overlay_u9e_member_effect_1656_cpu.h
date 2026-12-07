#ifndef POOLRAD_RECOVERED_OVERLAY_U9E_MEMBER_EFFECT_1656_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U9E_MEMBER_EFFECT_1656_CPU_H

#include "poolrad/recovered/overlay_u9e_sidecar_0160_cpu.h"
#include "poolrad/recovered/overlay_u9e_list_release_0026_cpu.h"

typedef struct {
    pr_u9e_0160_layout group_layout;
    pr_u9e_0160_limits group;
    pr_u9e_0026_limits release;
    unsigned lookup_loopbacks;
    unsigned append_heap_steps;
    size_t append_links;
} pr_u9e_1656_limits;

typedef enum {
    PR_U9E_1656_RETURNED = 0,
    PR_U9E_1656_ARGUMENT,
    PR_U9E_1656_CODE,
    PR_U9E_1656_CALLEE,
    PR_U9E_1656_TRANSFER,
    PR_U9E_1656_PENDING
} pr_u9e_1656_status;

typedef struct {
    uint16_t site;
    int callee_status;
} pr_u9e_1656_diagnostic;

/* Loaded U009E:+1656, immutable code and ordinary flat 1 MiB A20-off RAM.
 * Far entry: return IP and CS, message offset and segment, six scalar
 * words at BP+0A..+14 including the effect type at BP+14 (after PUSH BP),
 * then the member pointer at BP+16/+18. RETF 14h on return.
 * Inherits the loaded bindings, limits and flags contracts of the callees.
 * PENDING retains the actual group/release handler stop or the entered
 * display frame at +16B0/+172D. No external result is synthesized.
 * See docs/re/U9E_MEMBER_EFFECT_1656_CPU.md. */
pr_u9e_1656_status pr_u9e_member_effect_1656_cpu(uint8_t *ram, size_t size, pr_u9e_0160_cpu *cpu,
                                                const pr_u9e_1656_limits *limits,
                                                pr_u9e_1656_diagnostic *diagnostic);
#endif
