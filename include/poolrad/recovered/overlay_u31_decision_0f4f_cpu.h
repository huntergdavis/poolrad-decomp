#ifndef POOLRAD_RECOVERED_OVERLAY_U31_DECISION_0F4F_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U31_DECISION_0F4F_CPU_H

#include "poolrad/recovered/resident_00ba_helpless_0b73_cpu.h"
#include "poolrad/recovered/resident_00ba_clear_17e3_cpu.h"
#include "poolrad/recovered/resident_00ba_guard_2686_cpu.h"

typedef enum {
    PR_U31_0F4F_RETURNED = 0,
    PR_U31_0F4F_ARGUMENT,
    PR_U31_0F4F_CODE,
    PR_U31_0F4F_STOP,
    PR_U31_0F4F_TRANSFER
} pr_u31_0f4f_status;

/* The host executes the reached +17E3 screen clear or +2686 Guard
 * closure. Return zero with the reached CPU state, or nonzero to stop. */
typedef int (*pr_u31_0f4f_host)(void *context, uint8_t *ram,
                               pr_res_2199_cpu *cpu);

/* Entry +0F4F, one far character pointer, RETF 4. Flat 1 MiB A20-off
 * RAM, immutable loaded code and nonwrapping stack at entry and after
 * callbacks. Initial SP 0030h..FFF8h. Far data operands must fit
 * within their segment. The lookup cap applies to each +2199 lookup.
 * The host and CPU objects must live outside guest RAM. */
pr_u31_0f4f_status pr_u31_decision_0f4f_cpu(
    uint8_t *ram, size_t size, pr_res_2199_cpu *cpu, unsigned lookup_cap,
    pr_u31_0f4f_host host, void *context);

typedef struct {
    unsigned lookup_cap;                 /* each +2199 lookup, as above */
    size_t clear_loopbacks, rect_loopbacks;  /* 17E3's 03F1 +0137 budgets */
} pr_u31_0f4f_limits;

typedef struct {
    int site;                            /* far-call site of the last reached callee, -1 before any */
    int status;                          /* that callee's own status, -1 before any */
    pr_r00ba_clear_cpu_diagnostic clear;
} pr_u31_0f4f_diagnostic;

/* The same body with every callee real on one EGA bus and no caller
 * callback: 0B73/2199, 2E03 and 2637 through their raw models on the
 * bus RAM, the +17E3 screen clear through pr_r00ba_clear_17e3_cpu and the
 * +2686 Guard through pr_res_00ba_guard_2686_composed (reset, StrLoad and
 * timed display). Exactly 1 MiB A20-off RAM with an attached EGA; entry
 * SP 018Ah..FFF8h (2686's composed floor 017Eh at SP-0Ch; 17E3 at SP-8);
 * the whole CS, DS and SS segment windows avoid A0000..AFFFF; otherwise
 * ARGUMENT with nothing changed. All callee contracts apply unchanged
 * (immutable code and bindings, nonwrapping frames, ordinary operands,
 * 1693's display profile, 03F1 +0137's EGA limits). Inherited from +2199's
 * credit: the character's sidecar list (X+7Fh, links +5/+7) is finite; a
 * cyclic list without the key does not terminate in the original either.
 * Budgets are refusal boundaries (STOP), never returns. */
pr_u31_0f4f_status pr_u31_decision_0f4f_bus_cpu(
    pr_bus *bus, size_t size, pr_res_2199_cpu *cpu,
    const pr_u31_0f4f_limits *limits, pr_u31_0f4f_diagnostic *diagnostic);

#endif
