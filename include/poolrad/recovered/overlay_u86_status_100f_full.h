#ifndef POOLRAD_RECOVERED_OVERLAY_U86_STATUS_100F_FULL_H
#define POOLRAD_RECOVERED_OVERLAY_U86_STATUS_100F_FULL_H

#include <stddef.h>
#include <stdint.h>

/* GAME.OVR unit 0x86 + 0x100F (public entry slot 11), the complete 39-byte
 * body [100F,1036), 18 instructions, as a full-state model: registers, FLAGS
 * and 1 MiB of real-mode RAM, in source order. Its CS literal pool
 * [1004,100F) supplies the Pascal string; [1036,1040) is following data.
 * Evidence: docs/re/U86_STATUS_100F_FULL.md.
 *
 * Body: push bp; mov bp,sp; sub sp,0xC; les di,DS:[0x5D92]; push the byte
 * ES:[di+0x10E] (AH carried); the runtime string load 0xAF8:0x0B0B of
 * CS:0x1004 into SS:[bp-0xB] (its pointer stays pushed); push cs; call
 * +0F4F (a unit-local routine ending in retf 6); mov sp,bp; pop bp; retf.
 *
 * Entry: CS:IP at +100F, SS:SP at the far return pair, no arguments.
 * The verified profile uses flat A20-off RAM, initial SP 001Ch..FFFCh,
 * intact instructions and literal, and nonwrapping reached SS frames
 * including any frame supplied by a hook. */

#define PR_U86_100F_FULL_RAM_SIZE (1u << 20)

typedef struct {
    uint16_t ax, bx, cx, dx, si, di;
    uint16_t bp, sp, cs, ip, ds, es, ss, flags;
} pr_u86_100f_full_cpu;

typedef enum {
    PR_U86_100F_FULL_0B0B = 0,           /* lcall 0xAF8:0x0B0B at +1029; the callee ends in retf 4 */
    PR_U86_100F_FULL_0F4F                /* push cs; call +0F4F at +102E/+102F; the callee ends in retf 6 */
} pr_u86_100f_full_call;

/* Call hook. The call operands are read live from RAM at CS, in source
 * order, so code the earlier pushes alias or a host patches is honoured. The
 * lcall is raw: the model reads the far target from CS:+102A (offset) and
 * CS:+102C (segment) (originally 0x0B0B and 0x0AF8, a loader fixup), pushes
 * the caller CS and the return IP (+102E) and enters that target; the hook
 * sees that entry state and runs the callee including its own retf 4; the
 * model then requires caller CS:+102E. The near-far call: after `push cs`
 * the model reads the displacement at CS:+1030 (originally 0xFF1D) and adds
 * it to the return IP +1032 (16-bit), pushes that return IP and enters the
 * target (originally +0F4F); the hook sees SS:SP = return IP, CS, the
 * arguments, supplies the callee's effects except its return, and the model
 * performs its retf 6 from the live stack. A foreign return is TRANSFER;
 * returning 0 aborts with the CPU as the hook left it. */
typedef int (*pr_u86_100f_full_external)(void *context, uint8_t *ram, size_t ram_size,
                                         pr_u86_100f_full_cpu *cpu, pr_u86_100f_full_call call);

typedef enum {
    PR_U86_100F_FULL_OK = 0,
    PR_U86_100F_FULL_ARGUMENT,           /* null RAM or CPU, RAM under 1 MiB, or a null hook */
    PR_U86_100F_FULL_CALL_ABORT,         /* a hook returned 0; the CPU is as that hook left it (entered at the callee) */
    PR_U86_100F_FULL_TRANSFER            /* a callee returned somewhere other than its caller CS:return IP */
} pr_u86_100f_full_status;

pr_u86_100f_full_status pr_u86_status_100f_full(
    uint8_t *ram, size_t ram_size, pr_u86_100f_full_cpu *cpu,
    pr_u86_100f_full_external external, void *context);

#endif
