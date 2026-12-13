#ifndef POOLRAD_RECOVERED_OVERLAY_U1C_PARTY_STATS_1435_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U1C_PARTY_STATS_1435_CPU_H
#include <stddef.h>
#include <stdint.h>
#include "poolrad/recovered/overlay_u25_loader_0000.h"
#include "poolrad/recovered/overlay_u25_slot_value_0136.h"
#include "poolrad/recovered/overlay_u25_store_word_0c77_cpu.h"
#include "poolrad/recovered/overlay_u1c_store_frame_13d7_cpu.h"
#include "poolrad/recovered/resident_00ba_sidecar_lookup_2199_cpu.h"

/* GAME.OVR U1C [1435,1629), ECL party statistics (sidecar count, minimum, maximum, average). Enter at +1435 from
 * PUSH CS / CALL at +3043 with return IP and CS at SS:SP. Loaded EA stubs only.
 * Original immutable code, 1 MiB flat A20-off RAM. No EGA aperture access (A0000..AFFFF), including
 * indirect windows and callees. CS, DS and SS outside 9001h..AFFFh.
 * Entry SP in [PR_U1C_1435_SP_MIN, FFFCh]. The deepest store is on the nested 13D7 path: saved BP, 1Ah local
 * bytes, PUSH BP / PUSH CS / return IP, 13D7's saved BP, two 0C77 arguments and its far frame (2Ch) above the
 * 0C77 floor 0C50h, which also meets 13D7's own 0C5Ah entry minimum.
 * See docs/re/OVL_001C_1435_CPU.md for fixture scope and callees. */
#ifndef PR_U1C_1435_SP_MIN
#define PR_U1C_1435_SP_MIN 0x0C7Cu
#endif

typedef pr_u25_0c77_cpu pr_u1c_1435_cpu;

typedef struct {
    uint16_t system_cs;            /* SYSTEM segment for U25:0000's string calls */
    size_t max_operands;           /* U25:0000 operand-header budget (OPERAND_LIMIT -> CALLEE) */
    size_t max_string_iterations;  /* U25:0000 string-core budget (STRING_LIMIT -> CALLEE) */
    pr_u25_0c77_env store;         /* max_loopbacks also bounds outer back-edges separately */
} pr_u1c_1435_env;

typedef enum {
    PR_U1C_1435_OK = 0,        /* RETF executed */
    PR_U1C_1435_ARGUMENT,      /* null pointers, RAM size, IP, SP or segment window; nothing changed */
    PR_U1C_1435_CALLEE,        /* a callee stopped (including a budget stop), or a stub is not the expected far JMP */
    PR_U1C_1435_TRANSFER,      /* nested transfer or unexpected return CS:IP */
    PR_U1C_1435_EXIT,          /* exit-class stop in the store chain: Halt reached or Ctrl-Break */
    PR_U1C_1435_RUNERROR,      /* RunError entered inside 0C77's LoadWallSet path */
    PR_U1C_1435_LIMIT,         /* outer back-edge budget exhausted */
    PR_U1C_1435_PORT,          /* reserved: the generated body has no OUT */
    PR_U1C_1435_DIVIDE         /* DIV #DE at the DIV (original INT 0, runtime error 200); nothing delivered */
} pr_u1c_1435_status;

typedef struct {
    uint16_t site_cs, site;    /* continuation CS:IP of the stopping call (0:0 when none) */
    int status;                /* that callee's own status, -1 when none */
    unsigned calls;            /* calls entered */
    pr_u25_0c77_diagnostic store;
} pr_u1c_1435_diagnostic;

pr_u1c_1435_status pr_u1c_party_stats_1435_cpu(uint8_t *ram, size_t ram_size, pr_u1c_1435_cpu *cpu,
                                             const pr_u1c_1435_env *env, pr_u1c_1435_diagnostic *diagnostic);
#endif
