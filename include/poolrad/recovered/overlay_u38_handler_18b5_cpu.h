#ifndef POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_18B5_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_18B5_CPU_H

#include "poolrad/recovered/overlay_u38_gated_append_001f_cpu.h"

typedef struct {
    size_t slot_visits;
    unsigned heap_steps;
    size_t links;
    void *context;
    /* Entered at the relocated U9E dispatcher stub :0025 with the
     * original frame. Return zero after applying effects and RETF 0Ch. */
    int (*dispatch)(void *context, uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu);
} pr_u38_18b5_io;

typedef enum {
    PR_U38_18B5_RETURNED = 0,
    PR_U38_18B5_ARGUMENT,
    PR_U38_18B5_CODE,
    PR_U38_18B5_CALLEE_STOP,
    PR_U38_18B5_TRANSFER,
    PR_U38_18B5_LIMIT
} pr_u38_18b5_status;

/* Enter at +18B5 after a far call with five argument words, SP within
 * [0040,FFF2]. Flat 1 MiB A20-off RAM, separate CPU/RAM and immutable
 * relocated code/stubs. Both appends use heap_steps and links per call.
 * Reached far-return frames must stay nonwrapping. Invalid bindings stop
 * before the far return pair is pushed. All stops preserve reached state. */
pr_u38_18b5_status pr_u38_handler_18b5_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, const pr_u38_18b5_io *io);

/* The +1935 sibling uses the same bounds and dispatcher. It loads the
 * literal at CS:1928 and passes the original resident :16EC window frame
 * to the host with io->context. Zero means effects and RETF 0Ch applied. */
typedef int (*pr_u38_1935_window)(void *context, uint8_t *ram, size_t size,
                                pr_u38_001f_cpu *cpu);

pr_u38_18b5_status pr_u38_handler_1935_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
    const pr_u38_18b5_io *io, pr_u38_1935_window window);

typedef struct {
    size_t slot_visits;
    unsigned lookup_loopbacks;
    size_t list_visits;
    void *context;
    /* Receives a reached display or U9E :0043 call at its original far
     * frame. Zero means effects and the callee's return were applied. */
    int (*call)(void *context, uint16_t site, uint8_t *ram, size_t size,
                pr_u38_001f_cpu *cpu);
} pr_u38_1cad_io;

/* Enter +1CAD with five argument words, flat 1 MiB A20-off RAM, separate
 * state and immutable relocated code/literals. Reached return IP/CS pairs
 * fit in their stack segment. Raw getters require actual reached entry
 * SP 0020h..FFF8h, including after host frame changes. The list limit
 * stops at +1D77 before inspecting the next eligible node. */
pr_u38_18b5_status pr_u38_handler_1cad_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, const pr_u38_1cad_io *io);

#endif
