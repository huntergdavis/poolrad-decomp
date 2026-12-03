#ifndef POOLRAD_RECOVERED_OVERLAY_U1E_STONE_TO_FLESH_0928_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U1E_STONE_TO_FLESH_0928_CPU_H

#include "poolrad/recovered/overlay_u9e_list_release_0026_cpu.h"
#include "poolrad/recovered/system_runtime_leaves_cpu.h"

typedef enum {
    PR_U1E_0928_RETURNED = 0,
    PR_U1E_0928_ARGUMENT,
    PR_U1E_0928_CODE,
    PR_U1E_0928_CALLEE_STOP,
    PR_U1E_0928_TRANSFER,
    PR_U1E_SERVICE_LIMIT,
    PR_U1E_083A_LIMIT = PR_U1E_SERVICE_LIMIT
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

typedef struct {
    unsigned sidecar_loopbacks;
    pr_u9e_0026_limits release;
    pr_u1e_0928_host_call host;
    void *context;
} pr_u1e_sidecar_service_io;

typedef pr_u1e_sidecar_service_io pr_u1e_0751_io;

/* Enter +0751 after PUSH CS / CALL with no arguments and the +0928
 * memory profile. The UI host receives +079D at +0013 and +07C0 at
 * +00BF, with RETF 4 and RETF 6 frames and response in AL.
 * Each raw +0026 call requires actual entry SP 0040h..FFF2h,
 * including after host frame changes. Stops preserve the reached
 * state and the pending dispatch frame. Lookup and list budgets
 * return PR_U1E_SERVICE_LIMIT. A nested FreeMem stop reports
 * PR_U1E_0928_CALLEE_STOP. */
pr_u1e_0928_status pr_u1e_neutralize_poison_0751_cpu(
    uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu, const pr_u1e_0751_io *io);

/* Enter +0249 after PUSH CS / CALL with no arguments and the +0928
 * memory profile. The UI host receives +0284 at +0013 and +02A7 at
 * +00BF, with RETF 4 and RETF 6 frames and response in AL.
 * The raw +0026 call requires actual reached SP 0040h..FFF2h,
 * including after host frame changes. Lookup and release limits and
 * pending-dispatch stops follow the sidecar service contract above. */
pr_u1e_0928_status pr_u1e_cure_blindness_0249_cpu(
    uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu, const pr_u1e_sidecar_service_io *io);

typedef struct {
    size_t lookup_visits;
    size_t release_visits;
    pr_u1e_sidecar_service_io sidecars;
} pr_u1e_02ed_io;

/* Enter +02ED after PUSH CS / CALL with no arguments and the +0928
 * memory profile. Each pass uses the live member and a key indexed
 * by the live byte at BP-0106h into DS:[0113h+index]. Visit caps stop
 * before the first key at +030E/+0396 or a later INC at +030A/+0392.
 * The UI host receives +0355 at +0013 (RETF 4) and +0378 at +00BF
 * (RETF 6), returning its response in AL. The actual +0026 entry SP
 * must be 0040h..FFF2h, including after host frame changes. Sidecar
 * limits, FreeMem and pending dispatch preserve reached state. */
pr_u1e_0928_status pr_u1e_cure_disease_02ed_cpu(
    uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu, const pr_u1e_02ed_io *io);

typedef struct {
    unsigned roll_system_calls;
    pr_u1e_0928_host_call host;
    void *context;
} pr_u1e_0401_io;

/* Enter +0401 after PUSH CS / CALL with one selector word, using the
 * +0928 memory profile. The low byte selects treatment. Payment
 * enters same-CS +00BF with RETF 6; healing enters the relocated
 * U9E :0089 stub for +175D with RETF 8. The host supplies AL and the
 * reached return frame. The raw dice SYSTEM-call limit preserves
 * the reached frame; the outer caller returns with RETF 2. */
pr_u1e_0928_status pr_u1e_treat_wounds_0401_cpu(
    uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu, const pr_u1e_0401_io *io);

typedef struct {
    pr_u9e_0026_limits release;
    pr_u1e_0928_host_call host;
    void *context;
} pr_u1e_0510_io;

/* Enter +0510 after PUSH CS / CALL with no arguments and the +0928
 * memory profile. The notice host receives +056A at +0013 (RETF 4)
 * and payment receives +0590 at +00BF (RETF 6), with response in AL.
 * Revival uses the member and eligibility saved in the live frame.
 * Both raw +0026 calls require actual entry SP 0040h..FFF2h after
 * any host frame change. Release limits, FreeMem stops and pending
 * dispatch follow the +0751 contract. */
pr_u1e_0928_status pr_u1e_raise_dead_0510_cpu(
    uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu, const pr_u1e_0510_io *io);

#endif
