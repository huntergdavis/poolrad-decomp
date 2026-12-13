#ifndef POOLRAD_RECOVERED_OVERLAY_U1C_STORE_FRAME_13D7_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U1C_STORE_FRAME_13D7_CPU_H
#include <stddef.h>
#include <stdint.h>
#include "poolrad/recovered/overlay_u25_loader_0000.h"
#include "poolrad/recovered/overlay_u25_slot_value_0136.h"
#include "poolrad/recovered/overlay_u25_store_word_0c77_cpu.h"

/* GAME.OVR U1C [13D7,1435), four stores from the caller frame. A nested procedure of +1435: entered from
 * PUSH BP / PUSH CS / CALL at +1532, +15A8 or +1622 with return IP, CS and the caller's BP (static link) at SS:SP.
 * Loaded EA stubs only. Original immutable code, 1 MiB flat A20-off RAM. No EGA aperture access (A0000..AFFFF),
 * including indirect windows and callees. CS, DS and SS outside 9001h..AFFFh.
 * Entry SP in [PR_U1C_13D7_SP_MIN, FFFCh]. The 0C77 floor plus saved BP, the two 0C77 arguments and its
 * far return frame sets the minimum. RETF 2 drops the static link.
 * See docs/re/OVL_001C_13D7_CPU.md for fixture scope and callees. */
#ifndef PR_U1C_13D7_SP_MIN
#define PR_U1C_13D7_SP_MIN 0x0C5Au
#endif

typedef pr_u25_0c77_cpu pr_u1c_13d7_cpu;

typedef struct {
    uint16_t system_cs;            /* SYSTEM segment for U25:0000's string calls */
    size_t max_operands;           /* U25:0000 operand-header budget (OPERAND_LIMIT -> CALLEE) */
    size_t max_string_iterations;  /* U25:0000 string-core budget (STRING_LIMIT -> CALLEE) */
    pr_u25_0c77_env store;         /* max_loopbacks also bounds outer back-edges separately */
} pr_u1c_13d7_env;

typedef enum {
    PR_U1C_13D7_OK = 0,        /* RETF executed */
    PR_U1C_13D7_ARGUMENT,      /* null pointers, RAM size, IP, SP or segment window; nothing changed */
    PR_U1C_13D7_CALLEE,        /* a callee stopped (including a budget stop), or a stub is not the expected far JMP */
    PR_U1C_13D7_TRANSFER,      /* nested transfer or unexpected return CS:IP */
    PR_U1C_13D7_EXIT,          /* exit-class stop in the store chain: Halt reached or Ctrl-Break */
    PR_U1C_13D7_RUNERROR,      /* RunError entered inside 0C77's LoadWallSet path */
    PR_U1C_13D7_LIMIT,         /* outer back-edge budget exhausted */
    PR_U1C_13D7_PORT           /* reserved: the generated body has no OUT */
} pr_u1c_13d7_status;

typedef struct {
    uint16_t site_cs, site;    /* continuation CS:IP of the stopping call (0:0 when none) */
    int status;                /* that callee's own status, -1 when none */
    unsigned calls;            /* calls entered */
    pr_u25_0c77_diagnostic store;
} pr_u1c_13d7_diagnostic;

pr_u1c_13d7_status pr_u1c_store_frame_13d7_cpu(uint8_t *ram, size_t ram_size, pr_u1c_13d7_cpu *cpu,
                                             const pr_u1c_13d7_env *env, pr_u1c_13d7_diagnostic *diagnostic);
#endif
