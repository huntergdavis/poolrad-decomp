#ifndef POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_176F_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_176F_CPU_H

#include "poolrad/recovered/overlay_u38_gated_append_001f_cpu.h"
#include "poolrad/recovered/overlay_u9e_list_release_0026_cpu.h"

typedef enum {
    PR_U38_176F_RETURNED = 0,
    PR_U38_176F_ARGUMENT,
    PR_U38_176F_CALLEE_STOP,
    PR_U38_176F_TRANSFER,
    PR_U38_176F_CODE,
    PR_U38_176F_LIMIT
} pr_u38_176f_status;

/* Receives the original far-call entry and return frame. Return zero
 * after applying the callee, including its far return and cleanup. */
typedef int (*pr_u38_176f_call)(void *context, uint16_t call_site,
                               uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu);

/* Enter at +176F with the far return and five argument words stacked.
 * Flat 1 MiB A20-off RAM, immutable relocated call sites and literal,
 * nonwrapping far-return frames, and separate CPU/RAM storage. StrLoad
 * and resident +2637 execute through their raw C models. Other callees
 * enter the host or stop at the original frame. Stops preserve effects. */
pr_u38_176f_status pr_u38_handler_176f_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
    pr_u38_176f_call call, void *context);

/* Enter at +1A19 with five argument words and SP in [0040h,FFF2h].
 * The existing +0E2E roll chain uses max_system_calls and its immutable
 * loaded bindings. A malformed roll call or stub stops at +1A37.
 * The host receives the relocated effect stub :007F and its original
 * far frame. All reached return IP/CS pairs fit in SS:0000..FFFF,
 * including after host frame changes. A20-off RAM and stops as above. */
pr_u38_176f_status pr_u38_handler_1a19_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
    unsigned max_system_calls, pr_u38_176f_call effect, void *context);

/* Enter at +1A4C under the same frame and callback contract. The
 * roll binding guard is at +1A6A and the effect call is at +1A76. */
pr_u38_176f_status pr_u38_handler_1a4c_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
    unsigned max_system_calls, pr_u38_176f_call effect, void *context);

/* Enter at +1AAA with five argument words. The limit counts non-null
 * records and stops at +1AC8 before examining the next record. Resident
 * +23B7 and SYSTEM StrLoad use their existing raw models. At every
 * reached +23B7 entry, actual SP must be in 0004h..FFF8h, including
 * after host frame changes. A rejected resident frame stops at +23B7.
 * The host gets the original frames for U9E stubs :0043 and :0084.
 * Uses flat A20-off RAM and immutable relocated code and literals.
 * Reached return IP/CS pairs fit in SS:0000..FFFF, including after
 * host frame changes. */
pr_u38_176f_status pr_u38_handler_1aaa_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
    size_t max_records, pr_u38_176f_call call, void *context);

typedef struct {
    size_t max_records;
    pr_u9e_0026_limits release;
    unsigned max_roll_system_calls;
} pr_u38_1ba8_limits;

/* Enter at +1BA8 with five argument words. Flat 1 MiB A20-off RAM,
 * immutable relocated code and literals, nonwrapping reached return
 * IP/CS pairs, and separate CPU, RAM and limits storage. The outer record
 * limit stops at +1BC6. Release +0026 (entry SP 0040h..FFF2h), resident +23B7
 * (0004h..FFF8h), and the +0DE3 dice/SYSTEM chain use their existing
 * bounds at the actual reached frames, including after host changes.
 * Invalid release/dice stub bindings stop at the original call site.
 * The host receives the original frames for U9E :0043 and :0084. */
pr_u38_176f_status pr_u38_handler_1ba8_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
    const pr_u38_1ba8_limits *limits, pr_u38_176f_call call, void *context);

#endif
