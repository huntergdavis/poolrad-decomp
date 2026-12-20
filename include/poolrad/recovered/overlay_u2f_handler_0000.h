#ifndef POOLRAD_RECOVERED_OVERLAY_U2F_HANDLER_0000_H
#define POOLRAD_RECOVERED_OVERLAY_U2F_HANDLER_0000_H
#include <stddef.h>
#include <stdint.h>

#define PR_U2F_0000_RAM_SIZE (1u << 20)

typedef struct {
    uint16_t ax, bx, cx, dx, si, di;
    uint16_t bp, sp, cs, ip, ds, es, ss, flags;
} pr_u2f_0000_cpu;

typedef enum {
    /* FAR call to 0AF8:0254, callee RETF 0x0006 (3 arg words). */
    PR_U2F_0000_TARGET_0AF8_0254 = 0,
    /* FAR call to 0464:2595, callee RETF 0x0004 (1 far-ptr arg). */
    PR_U2F_0000_TARGET_0464_2595 = 1,
    /* FAR call to 03E0:002F (stub -> 03C6:0105), callee RETF 0x0000. */
    PR_U2F_0000_TARGET_03E0_002F = 2
} pr_u2f_0000_target;

typedef enum {
    PR_U2F_0000_OK = 0,
    PR_U2F_0000_ARGUMENT,
    PR_U2F_0000_CALL_ABORT,
    PR_U2F_0000_TRANSFER
} pr_u2f_0000_status;

typedef int (*pr_u2f_0000_call)(void *context, pr_u2f_0000_target target,
                                uint8_t *ram, size_t ram_size,
                                pr_u2f_0000_cpu *cpu);

/* GAME.OVR U2F: readable translation of [0000,007A).
 *
 * Far proc (RETF 0x0000, no argument cleanup). Allocates 6 local bytes
 * (SUB SP,0x0006). One conditional branch (JZ at 000Dh, both directions
 * covered by the focused test). Four far calls:
 *   1) FAR 0AF8:0254 (RETF 0x0006) - 3 arg words.
 *   2) FAR 0AF8:0254 (RETF 0x0006) - 3 arg words.
 *   3) FAR 0464:2595 (RETF 0x0004) - 1 far-ptr arg (2 words).
 *   4) FAR 03E0:002F (RETF 0x0000) - no args (stub -> 03C6:0105).
 *
 * load_base is the relocated-load immediate addend used at 006Ch
 * (DX = 0x0096 + load_base), matching pr_vm_body_ovl_002f_0000.
 *
 * Callee cleanup (evidence in docs/re/U2F_HANDLER_0000.md):
 *   0AF8:0254  FAR  RETF 0x0006
 *   0464:2595  FAR  RETF 0x0004
 *   03E0:002F  FAR  RETF 0x0000 (stub -> 03C6:0105 RETF 0x0000)
 */
pr_u2f_0000_status pr_u2f_handler_0000(
    uint8_t *ram, size_t ram_size, pr_u2f_0000_cpu *cpu,
    uint16_t load_base, pr_u2f_0000_call call, void *context);

#endif
