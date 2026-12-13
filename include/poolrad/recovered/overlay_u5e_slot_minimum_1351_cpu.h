#ifndef POOLRAD_RECOVERED_OVERLAY_U5E_SLOT_MINIMUM_1351_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U5E_SLOT_MINIMUM_1351_CPU_H
#include <stddef.h>
#include <stdint.h>
#include "poolrad/recovered/resident_00ba_target_filter_2433_cpu.h"

/* GAME.OVR U5E [1351,1406), slot minimum after the resident target filter. Public entry 10 (far) and a near caller at
 * +120A; enter with return IP and CS, then the out far pointer [BP+6] and the filter's far argument [BP+0Ah], at SS:SP.
 * Original immutable code, 1 MiB flat A20-off RAM. No EGA aperture access (A0000..AFFFF), including the slot records,
 * their +108 targets and the callee. CS, DS and SS outside 9001h..AFFFh.
 * Entry SP in [00C6h, FFF4h]: RES_00BA:2433's 00B0h entry floor plus saved BP, 0Ah local bytes, three argument words and
 * the far frame (16h); the twelve-byte entry frame must not wrap. See docs/re/OVL_005E_1351_CPU.md. */
typedef pr_u3c2_0909_cpu pr_u5e_1351_cpu;

typedef struct {
    uint16_t pair_cs;      /* the loaded U3C6 segment RES_00BA:2433 composes */
    size_t budget_2433;    /* RES_00BA:2433's host budget (LIMIT -> CALLEE) */
    size_t max_loopbacks;  /* bound on this body's one backward jump (LIMIT) */
} pr_u5e_1351_env;

typedef enum {
    PR_U5E_1351_OK = 0,    /* RETF 8 executed */
    PR_U5E_1351_ARGUMENT,  /* null pointers, RAM size, IP, SP or segment window; nothing changed */
    PR_U5E_1351_CALLEE,    /* RES_00BA:2433 stopped (budget or callee), or its argument check refused */
    PR_U5E_1351_TRANSFER,  /* nested transfer or unexpected return CS:IP */
    PR_U5E_1351_LIMIT      /* this body's back-edge budget exhausted */
} pr_u5e_1351_status;

typedef struct {
    uint16_t site_cs, site;  /* continuation CS:IP of the stopping call (0:0 when none) */
    int status;              /* that callee's own status, -1 when none */
    unsigned calls;          /* calls entered */
} pr_u5e_1351_diagnostic;

pr_u5e_1351_status pr_u5e_slot_minimum_1351_cpu(uint8_t *ram, size_t ram_size, pr_u5e_1351_cpu *cpu,
                                                const pr_u5e_1351_env *env, pr_u5e_1351_diagnostic *diagnostic);
#endif
