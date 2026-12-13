#ifndef POOLRAD_RECOVERED_OVERLAY_U31_CANDIDATE_ANY_02EB_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U31_CANDIDATE_ANY_02EB_CPU_H
#include <stddef.h>
#include <stdint.h>
#include "poolrad/recovered/overlay_u31_candidate_check_0255_cpu.h"
#include "poolrad/recovered/overlay_u5e_neighbor_1bf8.h"
#include "poolrad/recovered/overlay_u86_entry3_0729.h"
#include "poolrad/recovered/resident_00ba_target_filter_2433_cpu.h"

/* GAME.OVR U31 [02EB,03E4), candidate check over a target row. Enter from PUSH CS / CALL at +04EB or +062F with return
 * IP and CS, then [BP+6] (level byte), [BP+8] (row byte) and the far record argument [BP+0Ah], at SS:SP. Loaded EA stubs
 * only (0068:0061 -> U5E +1BF8, 0096:002F -> U86 +0729); the resident 00BA:2433 is a direct far call; +0255 is composed
 * at its near CALL. Original immutable code, 1 MiB flat A20-off RAM. No EGA aperture access (A0000..AFFFF), including
 * callees. CS, DS and SS outside 9001h..AFFFh. Entry SP in [00C4h, FFF4h]: RES_00BA:2433's 00B0h entry floor 14h below
 * entry is the binding minimum (U31 +0255 needs 00BCh, U5E +1BF8 0040h); the twelve-byte entry frame must not wrap.
 * See docs/re/OVL_0031_02EB_CPU.md. */
typedef pr_u31_0255_cpu pr_u31_02eb_cpu;

typedef struct {
    uint16_t pair_cs;                 /* loaded U3C6 segment (2433, +0255, +1BF8's slot getters) */
    uint16_t system_cs;               /* loaded SYSTEM segment (+1BF8's set IN) */
    size_t budget_2433;               /* RES_00BA:2433 host budget */
    size_t max_iterations_1bf8;       /* U5E +1BF8 host budget */
    size_t max_caller_iterations_0255, max_line_iterations_0255;  /* U31 +0255's U3C2 budgets */
    unsigned max_sort_loopbacks_0255;
    size_t max_loopbacks;             /* this body's one backward jump (LIMIT) */
} pr_u31_02eb_env;

typedef enum {
    PR_U31_02EB_OK = 0,    /* RETF 8 executed */
    PR_U31_02EB_ARGUMENT,  /* null pointers, RAM size, IP, SP or segment window; nothing changed */
    PR_U31_02EB_CALLEE,    /* a callee stopped (budget, CODE or CALLEE), or a loaded stub is not the expected far JMP */
    PR_U31_02EB_TRANSFER,  /* nested transfer or unexpected return CS:IP */
    PR_U31_02EB_LIMIT      /* this body's back-edge budget exhausted */
} pr_u31_02eb_status;

typedef struct {
    uint16_t site_cs, site;  /* continuation CS:IP of the stopping call (0:0 when none) */
    int status;              /* that callee's own status, -1 when none */
    unsigned calls;          /* calls entered (far and the near +0255) */
} pr_u31_02eb_diagnostic;

pr_u31_02eb_status pr_u31_candidate_any_02eb_cpu(uint8_t *ram, size_t ram_size, pr_u31_02eb_cpu *cpu,
                                                 const pr_u31_02eb_env *env, pr_u31_02eb_diagnostic *diagnostic);
#endif
