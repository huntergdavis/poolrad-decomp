#ifndef POOLRAD_RECOVERED_OVERLAY_U1C_ECL_COMPARE_0126_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U1C_ECL_COMPARE_0126_CPU_H
#include <stddef.h>
#include <stdint.h>
#include "poolrad/recovered/overlay_u25_loader_0000.h"
#include "poolrad/recovered/overlay_u25_slot_value_0136.h"
#include "poolrad/recovered/overlay_u25_compare_strings_1815_cpu.h"
#include "poolrad/recovered/overlay_u25_compare_words_18eb_cpu.h"
#include "poolrad/recovered/system_strstore_fullstate_0b25.h"
#include "poolrad/recovered/overlay_u25_store_word_0c77_cpu.h"

/* GAME.OVR U1C [0126,01A3), ECL COMPARE. Enter at +0126 from
 * PUSH CS / CALL at +2F59 with return IP and CS at SS:SP. Loaded EA stubs only.
 * Original immutable code, 1 MiB flat A20-off RAM. No EGA aperture access (A0000..AFFFF), including
 * indirect windows and callees. CS, DS and SS outside 9001h..AFFFh.
 * Entry SP in [PR_U1C_0126_SP_MIN, FFFCh]. U25:0000's 022Ah entry floor plus saved BP,
 * 204h local bytes, one argument word and the far return frame sets the minimum.
 * See docs/re/OVL_001C_0126_CPU.md for fixture scope and callees. */
#ifndef PR_U1C_0126_SP_MIN
#define PR_U1C_0126_SP_MIN 0x0436u
#endif

typedef pr_u25_0c77_cpu pr_u1c_0126_cpu;

typedef struct {
    uint16_t system_cs;            /* SYSTEM segment for U25:0000's string calls */
    size_t max_operands;           /* U25:0000 operand-header budget (OPERAND_LIMIT -> CALLEE) */
    size_t max_string_iterations;  /* U25:0000 string-core budget (STRING_LIMIT -> CALLEE) */
    pr_u25_0c77_env store;         /* max_loopbacks also bounds outer back-edges separately */
} pr_u1c_0126_env;

typedef enum {
    PR_U1C_0126_OK = 0,        /* RETF executed */
    PR_U1C_0126_ARGUMENT,      /* null pointers, RAM size, IP, SP or segment window; nothing changed */
    PR_U1C_0126_CALLEE,        /* a callee stopped (including a budget stop), or a stub is not the expected far JMP */
    PR_U1C_0126_TRANSFER,      /* nested transfer or unexpected return CS:IP */
    PR_U1C_0126_EXIT,          /* exit-class stop in the store chain: Halt reached or Ctrl-Break */
    PR_U1C_0126_RUNERROR,      /* RunError entered inside 0C77's LoadWallSet path */
    PR_U1C_0126_LIMIT,         /* outer back-edge budget exhausted */
    PR_U1C_0126_PORT           /* reserved: the generated body has no OUT */
} pr_u1c_0126_status;

typedef struct {
    uint16_t site_cs, site;    /* continuation CS:IP of the stopping call (0:0 when none) */
    int status;                /* that callee's own status, -1 when none */
    unsigned calls;            /* calls entered */
    pr_u25_0c77_diagnostic store;
} pr_u1c_0126_diagnostic;

pr_u1c_0126_status pr_u1c_ecl_compare_0126_cpu(uint8_t *ram, size_t ram_size, pr_u1c_0126_cpu *cpu,
                                             const pr_u1c_0126_env *env, pr_u1c_0126_diagnostic *diagnostic);
#endif
