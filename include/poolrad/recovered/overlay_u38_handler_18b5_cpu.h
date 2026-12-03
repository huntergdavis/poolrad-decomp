#ifndef POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_18B5_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_18B5_CPU_H

#include "poolrad/recovered/overlay_u38_gated_append_001f_cpu.h"
#include "poolrad/recovered/overlay_u3c6_1298_cpu.h"
#include "poolrad/recovered/overlay_u9e_dispatch_0000_cpu.h"
#include "poolrad/recovered/overlay_u9e_list_release_0026_cpu.h"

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

/* Receives the reached callee and its original far frame. Return zero
 * after applying the callee's effects, return and stack cleanup. */
typedef int (*pr_u38_18b5_host_call)(void *context, uint16_t site,
                                     uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu);

typedef struct {
    size_t slot_visits;
    unsigned lookup_loopbacks;
    size_t list_visits;
    void *context;
    pr_u38_18b5_host_call call;
} pr_u38_1cad_io;

/* Enter +1CAD with five argument words, flat 1 MiB A20-off RAM, separate
 * state and immutable relocated code/literals. Reached return IP/CS pairs
 * fit in their stack segment. Raw getters require actual reached entry
 * SP 0020h..FFF8h, including after host frame changes. The list limit
 * stops at +1D77 before inspecting the next eligible node. */
pr_u38_18b5_status pr_u38_handler_1cad_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, const pr_u38_1cad_io *io);

typedef struct {
    size_t slot_visits;
    unsigned lookup_loopbacks;
    size_t line_iterations;
    void *context;
    pr_u38_18b5_host_call call;
} pr_u38_1e77_io;

/* Enter +1E77 with five argument words under the same memory and reached
 * return-frame contract as +1CAD. The raw getters require actual entry
 * SP 0020h..FFF8h and the U3C2 line check requires 0054h..FFE8h with its
 * stack/code-alias constraints, including after host frame changes.
 * Getter, line and lookup limits apply at their inherited boundaries.
 * U5E :0048, resident :16EC/:19DE/:1A29 and U9E :0043/:0084/:0025
 * receive their original host frames. */
pr_u38_18b5_status pr_u38_handler_1e77_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, const pr_u38_1e77_io *io);

typedef struct {
    unsigned lookup_loopbacks;
    unsigned heap_steps;
    size_t links;
    unsigned roll_system_calls;
    void *context;
    pr_u38_1935_window window;
} pr_u38_23ec_io;

/* Enter +23EC with five argument words, flat 1 MiB A20-off RAM,
 * immutable relocated code/literal and distinct CPU, RAM and IO.
 * Reached return IP/CS pairs fit in the stack segment, including
 * after the window callback. Lookup, two appends and dice use their
 * existing raw limits. The host gets the original resident :16EC
 * frame and applies its effects and RETF 0Ch. */
pr_u38_18b5_status pr_u38_handler_23ec_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, const pr_u38_23ec_io *io);

/* Enter +2556 with five argument words, separate CPU/RAM and flat
 * 1 MiB A20-off memory. Uses immutable relocated code/literal and
 * stack-contained reached return IP/CS pairs, including after host
 * changes. The +0000 helper and StrLoad are raw models. The host
 * receives the resident :16EC window frame on the text path. */
pr_u38_18b5_status pr_u38_handler_2556_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
    pr_u38_1935_window window, void *context);

/* Enter +2610 with five argument words: an unused word and two far
 * pointers (offset then segment). Uses flat 1 MiB A20-off RAM, separate
 * CPU/RAM, immutable relocated code/literal and stack-contained reached
 * return IP/CS pairs, including after host changes. The gated notice
 * uses raw StrLoad, then presents +0058 with its original five-word
 * frame at site +2642. The host applies its effects and RETF 0Ah. */
pr_u38_18b5_status pr_u38_handler_2610_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
    pr_u38_18b5_host_call notice, void *context);

typedef struct {
    unsigned roll_system_calls;
    unsigned heap_steps;
    size_t links;
    pr_u9e_0026_limits release;
    void *context;
    pr_u38_18b5_host_call probe;
} pr_u38_2730_io;

/* Enter +2730 with the same five-word argument and memory profile as
 * +2610. IO is separate from CPU/RAM. The host receives U9E :008E at
 * call site +278B and applies its effects and RETF 6. Dice, append and
 * removal compose the existing raw models with their inherited limits.
 * Actual reached +0026 entry SP is 0040h..FFF2h, including after host
 * changes. The removal's dynamic-dispatch boundary stops with reached
 * state. All reached return IP/CS pairs fit in their stack segment. */
pr_u38_18b5_status pr_u38_handler_2730_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, const pr_u38_2730_io *io);

typedef struct {
    unsigned heap_steps;
    size_t links;
    void *context;
    pr_u38_18b5_host_call probe;
} pr_u38_2866_io;

/* Enter +2866 with the same five-word argument and memory profile as
 * +2610. IO is separate from CPU/RAM. The host receives U9E :008E at
 * +287A and applies its effects and RETF 6. When AL is zero, raw U38
 * +001F uses its existing heap/link limits and actual reached entry SP
 * 0040h..FFF2h, including after host changes. Reached return IP/CS
 * pairs fit in their stack segment. */
pr_u38_18b5_status pr_u38_handler_2866_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, const pr_u38_2866_io *io);

typedef struct {
    pr_u3c6_1298_cpu_hooks record;
    void *context;
    pr_u38_18b5_host_call display;
} pr_u38_28bf_io;

/* Enter +28BF with the same five-word argument and memory profile as
 * +2610. Raw U3C6 +1298 uses its own code/LES profile, contiguous RETF
 * and the supplied +0996 hook. Raw StrLoad copies the literal at
 * +28A5. The display host receives U9E :0057 at site +28F6 and applies
 * its effects and RETF 0Ah. Reached return IP/CS pairs fit in their
 * stack segment, including after host changes. CPU/RAM/IO are separate. */
pr_u38_18b5_status pr_u38_handler_28bf_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, const pr_u38_28bf_io *io);

/* Enter +2901 with five argument words, separate CPU/RAM, immutable
 * relocated code and flat 1 MiB A20-off RAM. The host receives +0FAC
 * at call site +290E with its original frame and applies the effects
 * and RETF 6. The epilogue pops from the reached SS:SP. Reached return
 * IP/CS pairs fit in their stack segment, including after host changes. */
pr_u38_18b5_status pr_u38_handler_2901_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
    pr_u38_18b5_host_call linked_effect, void *context);

typedef struct {
    unsigned roll_system_calls;
    size_t slot_visits;
    pr_u9e_0026_limits release;
    void *context;
    pr_u38_18b5_host_call call;
} pr_u38_2c1c_io;

/* Enter +2C1C with five argument words and the memory profile of +2730.
 * The host applies effects and returns for resident :255B/:16EC/:19DE/
 * :1A29 and U9E :0043/:007F. Raw limits apply at each reached entry,
 * including after host changes: :2637 SP 0004h..FFF8h, getters
 * 0020h..FFF8h, +0E2E 0020h..FFFCh, and both +0026 calls
 * 0040h..FFF2h. Reached return pairs are stack-contained. */
pr_u38_18b5_status pr_u38_handler_2c1c_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, const pr_u38_2c1c_io *io);

typedef struct {
    size_t dispatch_steps;
    pr_u9e_0000_limits dispatch;
    pr_u9e_0026_limits release;
} pr_u38_2eda_io;

/* Enter +2EDA under the same memory and return-frame profile as +2730.
 * The first of five argument words supplies the mode byte. Append uses
 * dispatch.heap_steps and dispatch.links. Removal uses its actual
 * entry SP 0040h..FFF2h and retains its pending dispatch stop. The
 * dispatcher uses a per-call copy of dispatch_steps and its existing
 * slot (1..139), live binding, alias and actual entry SP (0200h..FFEEh)
 * contract. Outside-domain entries and unresolved slots retain their
 * reached stops. No dynamic callback is invoked. */
pr_u38_18b5_status pr_u38_handler_2eda_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, const pr_u38_2eda_io *io);

typedef struct {
    size_t scan_visits, pair_steps;
    unsigned heap_steps;
    size_t links;
    pr_u9e_0026_limits release;
    void *context;
    pr_u38_18b5_host_call window;
} pr_u38_2f57_io;

/* Enter +2F57 with five argument words and the memory profile of +2730.
 * A nonzero mode byte scans at most scan_visits nodes, stopping at +2FA8
 * before examining another eligible node. Raw removal requires actual
 * entry SP 0040h..FFF2h and preserves pending dispatch. Zero mode uses
 * the raw pair replacement with pair_steps, and supplies resident
 * :16EC at the reached site if the pair changes. The window callback
 * applies RETF 0Ch. Reached return pairs remain stack-contained. */
pr_u38_18b5_status pr_u38_handler_2f57_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, const pr_u38_2f57_io *io);

typedef struct {
    void *context;
    pr_u38_18b5_host_call call;
} pr_u38_30a5_io;

/* Enter +30A5 with five argument words, flat 1 MiB A20-off RAM and
 * stack-contained return pairs at each reached call or return.
 * The host receives +30F6 at resident :2B88 with a RETF frame, and
 * +310B at the U9E :007F stub for +1344 with a RETF 0Ah frame.
 * A missing, refusing or transferring host leaves the reached state. */
pr_u38_18b5_status pr_u38_handler_30a5_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, const pr_u38_30a5_io *io);

/* Enter +317A with five argument words, flat 1 MiB A20-off RAM,
 * immutable relocated code and stack-contained return pairs.
 * Nonzero low mode composes raw +0026 with the supplied limits.
 * Its actual entry SP must be 0040h..FFF2h. The pending-dispatch
 * stop leaves the reached CPU and RAM for the caller to inspect. */
pr_u38_18b5_status pr_u38_handler_317a_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, const pr_u9e_0026_limits *limits);

#endif
