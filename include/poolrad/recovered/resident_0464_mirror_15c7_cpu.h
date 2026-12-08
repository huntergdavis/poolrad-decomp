#ifndef POOLRAD_RECOVERED_RESIDENT_0464_MIRROR_15C7_CPU_H
#define POOLRAD_RECOVERED_RESIDENT_0464_MIRROR_15C7_CPU_H
#include <stddef.h>
#include <stdint.h>
#include "poolrad/recovered/memory_bus.h"

/* Loaded 0464:15C7 entry on flat A20-off RAM. Far arguments are
 * destination then source pointers in stack order. Returns with RETF 8.
 * The model rejects attached EGA. Aperture effects are outside the contract. */
typedef struct {
    uint16_t ax, bx, cx, dx, si, di;
    uint16_t bp, sp, cs, ip, ds, es, ss, flags;
} pr_r0464_mirror_cpu;

typedef enum {
    PR_R0464_MIRROR_CPU_OK = 0,
    PR_R0464_MIRROR_CPU_ARGUMENT,  /* host arguments or entry state rejected; nothing changed */
    PR_R0464_MIRROR_CPU_CALLEE,    /* a recovered dependency rejected or stopped at its frame */
    PR_R0464_MIRROR_CPU_TRANSFER,  /* control left the supported code or dependency continuation */
    PR_R0464_MIRROR_CPU_LIMIT,     /* max_loopbacks backward jumps taken; stopped before the next */
} pr_r0464_mirror_cpu_status;

typedef struct {
    int move_calls;   /* completed or attempted SYSTEM Move calls */
    int move_status;  /* last Move leaf status, -1 when none */
} pr_r0464_mirror_cpu_diagnostic;

pr_r0464_mirror_cpu_status pr_r0464_mirror_15c7_cpu(pr_bus *bus, size_t ram_size, pr_r0464_mirror_cpu *cpu,
                                                       size_t max_loopbacks, pr_r0464_mirror_cpu_diagnostic *diagnostic);
#endif
