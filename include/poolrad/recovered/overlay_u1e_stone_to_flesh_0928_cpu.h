#ifndef POOLRAD_RECOVERED_OVERLAY_U1E_STONE_TO_FLESH_0928_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U1E_STONE_TO_FLESH_0928_CPU_H

#include "poolrad/recovered/system_runtime_leaves_cpu.h"

typedef enum {
    PR_U1E_0928_RETURNED = 0,
    PR_U1E_0928_ARGUMENT,
    PR_U1E_0928_CODE,
    PR_U1E_0928_CALLEE_STOP,
    PR_U1E_0928_TRANSFER,
    PR_U1E_083A_LIMIT
} pr_u1e_0928_status;

typedef int (*pr_u1e_0928_host_call)(void *context, uint16_t site,
                                    uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu);

/* Enter +0928 after PUSH CS / CALL with no arguments. Use flat 1 MiB
 * A20-off RAM, immutable relocated code/literals, and stack-contained
 * return pairs in each reached frame. The host receives +0956 at +0013
 * or +0979 at +00BF. Return zero after applying the effect, result AL,
 * and RETF 4 or RETF 6 respectively. The host may relocate the frame.
 * Missing/refusing hosts and changed returns preserve reached state. */
pr_u1e_0928_status pr_u1e_stone_to_flesh_0928_cpu(
    uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu,
    pr_u1e_0928_host_call host, void *context);

typedef struct {
    size_t inventory_visits;
    unsigned sidecar_loopbacks;
    pr_u1e_0928_host_call host;
    void *context;
} pr_u1e_083a_io;

/* Enter +083A after PUSH CS / CALL with no arguments and the +0928
 * memory profile. The inventory cap stops at +0871 before the next
 * eligible node. The raw :2199 lookup keeps its own loopback limit.
 * The host receives +08C2 at +0013, +08E5 at +00BF, or +0901 at
 * the relocated U86 :004D stub for +2540. Apply RETF 4, RETF 6,
 * or RETF respectively. Both UI calls return their response in AL. */
pr_u1e_0928_status pr_u1e_remove_curse_083a_cpu(
    uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu, const pr_u1e_083a_io *io);

#endif
