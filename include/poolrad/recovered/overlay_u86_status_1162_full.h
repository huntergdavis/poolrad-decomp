#ifndef POOLRAD_RECOVERED_OVERLAY_U86_STATUS_1162_FULL_H
#define POOLRAD_RECOVERED_OVERLAY_U86_STATUS_1162_FULL_H

#include <stddef.h>
#include <stdint.h>

/* GAME.OVR unit 0x86 + 0x1162 (public entry slot 17), the complete 45-byte
 * body [1162,118F), 25 instructions, as a full-state model: registers, FLAGS
 * and 1 MiB of real-mode RAM, in source order. Its CS literal pool
 * [1150,1162) is the Pascal string "is cold-resistant".
 * Evidence: docs/re/U86_STATUS_1162_FULL.md.
 *
 * Body: push bp; mov bp,sp; sub sp,0x12; push the byte DS:[0x681B] and four
 * zero bytes (AL loads, AH carried); the runtime string load 0xAF8:0x0B0B of
 * CS:0x1150 into SS:[bp-0x12] (its pointer stays pushed); push cs; call +08C3
 * (a unit-local routine ending in retf 0xE); mov sp,bp; pop bp; retf.
 *
 * Entry: CS:IP at +1162 (IP set by the model), SS:SP at the far return
 * address; no arguments. */

#define PR_U86_1162_FULL_RAM_SIZE (1u << 20)

typedef struct {
    uint16_t ax, bx, cx, dx, si, di;
    uint16_t bp, sp, cs, ip, ds, es, ss, flags;
} pr_u86_1162_full_cpu;

typedef enum {
    PR_U86_1162_FULL_0B0B = 0,           /* lcall 0xAF8:0x0B0B at +1182; the callee ends in retf 4 */
    PR_U86_1162_FULL_08C3                /* push cs; call +08C3 at +1187/+1188; the callee ends in retf 0xE */
} pr_u86_1162_full_call;

/* Call hook. The lcall is raw: the model pushes the caller CS and the return
 * IP (+1187) and enters 0xAF8:0x0B0B as stored in the instruction (the
 * loader's relocation is outside this body); the hook sees that entry state
 * and runs the callee including its own retf 4; the model then requires
 * caller CS:+1187. The near-far call: the model executes `push cs` and the
 * near `call`, the hook sees IP = +08C3 with SS:SP = return IP +118B, CS,
 * the arguments, supplies the callee's effects except its return, and the
 * model performs its retf 0xE from the live stack. A foreign return is
 * TRANSFER; returning 0 aborts with the CPU as the hook left it. */
typedef int (*pr_u86_1162_full_external)(void *context, uint8_t *ram, size_t ram_size,
                                         pr_u86_1162_full_cpu *cpu, pr_u86_1162_full_call call);

typedef enum {
    PR_U86_1162_FULL_OK = 0,
    PR_U86_1162_FULL_ARGUMENT,           /* null RAM or CPU, RAM under 1 MiB, or a null hook */
    PR_U86_1162_FULL_CALL_ABORT,         /* a hook returned 0; the CPU is as that hook left it (entered at the callee) */
    PR_U86_1162_FULL_TRANSFER            /* a callee returned somewhere other than its caller CS:return IP */
} pr_u86_1162_full_status;

pr_u86_1162_full_status pr_u86_status_1162_full(
    uint8_t *ram, size_t ram_size, pr_u86_1162_full_cpu *cpu,
    pr_u86_1162_full_external external, void *context);

#endif
