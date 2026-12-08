#ifndef POOLRAD_RECOVERED_RESIDENT_0464_SPRITE_0D71_CPU_H
#define POOLRAD_RECOVERED_RESIDENT_0464_SPRITE_0D71_CPU_H
#include <stddef.h>
#include <stdint.h>

/* Resident sprite compositor, 0464:[0D71,1484), entered with the
 * original far frame and six arguments, returning with RETF 10h.
 * Flat A20-off backing RAM only. Stack, source, destination and any
 * reached Move buffers must lie outside the EGA aperture. */
typedef struct {
    uint16_t ax, bx, cx, dx, si, di;
    uint16_t bp, sp, cs, ip, ds, es, ss, flags;
} pr_r0464_sprite_cpu;

typedef enum {
    PR_R0464_SPRITE_CPU_OK = 0,
    PR_R0464_SPRITE_CPU_ARGUMENT,  /* host arguments or entry state rejected; nothing changed */
    PR_R0464_SPRITE_CPU_CALLEE,    /* SYSTEM Move returned a non-RETURNED status; state as it left it */
    PR_R0464_SPRITE_CPU_PORT,      /* never produced: the body has no OUT (kept for the shared emitter) */
    PR_R0464_SPRITE_CPU_TRANSFER,  /* Move returned somewhere other than the call's next IP */
    PR_R0464_SPRITE_CPU_LIMIT      /* max_loopbacks backward jumps taken; stopped before the next */
} pr_r0464_sprite_cpu_status;

typedef struct {
    int multiply_calls;
    int move_calls;   /* completed or attempted SYSTEM Move calls */
    int move_status;  /* last Move leaf status, -1 when none */
} pr_r0464_sprite_cpu_diagnostic;

pr_r0464_sprite_cpu_status pr_r0464_sprite_0d71_cpu(uint8_t *ram, size_t ram_size, pr_r0464_sprite_cpu *cpu,
                                                       size_t max_loopbacks, pr_r0464_sprite_cpu_diagnostic *diagnostic);
#endif
