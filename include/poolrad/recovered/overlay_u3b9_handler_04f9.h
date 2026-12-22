#ifndef POOLRAD_RECOVERED_OVERLAY_U3B9_HANDLER_04F9_H
#define POOLRAD_RECOVERED_OVERLAY_U3B9_HANDLER_04F9_H

#include <stddef.h>
#include <stdint.h>

#define PR_U3B9_04F9_RAM_SIZE (1u << 20)

/* Canonical 14-word 8086 CPU layout (matches poolrad/vm.h pr_cpu field order). */
typedef struct {
    uint16_t ax, bx, cx, dx, si, di, bp, sp, cs, ip, ds, es, ss, flags;
} pr_u3b9_04f9_cpu;

typedef enum {
    /* Far call to 0AF8:0B0B (SYSTEM string load); RETF 4 (2 arg words). */
    PR_U3B9_04F9_TARGET_0AF8_0B0B = 0,
    /* Far call to 03F1:02E8 (resident selector); RETF 10h (8 arg words). */
    PR_U3B9_04F9_TARGET_03F1_02E8 = 1,
    /* Far call to 0AF8:1366 (SYSTEM string build); RETF 0Ch (6 arg words). */
    PR_U3B9_04F9_TARGET_0AF8_1366 = 2,
    /* Near call to 03B9:05D9 with far frame (caller pushed CS); RETF 4 (2 arg words). */
    PR_U3B9_04F9_TARGET_03B9_05D9 = 3,
    /* Near call to 03B9:0697 with far frame (caller pushed CS); RETF 6 (3 arg words). */
    PR_U3B9_04F9_TARGET_03B9_0697 = 4
} pr_u3b9_04f9_target;

typedef enum {
    PR_U3B9_04F9_OK = 0,
    PR_U3B9_04F9_ARGUMENT,
    PR_U3B9_04F9_CALL_ABORT,
    PR_U3B9_04F9_TRANSFER
} pr_u3b9_04f9_status;

/* Host-supplied callee boundary. The host records the call and applies the
 * callee's complete return (pop return IP + CS + the callee's arg cleanup).
 * Returning 0 aborts; returning nonzero continues, with CPU CS:IP expected at
 * the call's return address. */
typedef int (*pr_u3b9_04f9_call)(void *context, pr_u3b9_04f9_target target,
                                 uint8_t *ram, size_t ram_size,
                                 pr_u3b9_04f9_cpu *cpu);

pr_u3b9_04f9_status pr_overlay_u3b9_handler_04f9(
    uint8_t *ram, size_t ram_size, pr_u3b9_04f9_cpu *cpu,
    pr_u3b9_04f9_call call, void *context);

#endif
