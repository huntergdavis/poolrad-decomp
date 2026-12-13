#ifndef POOLRAD_RECOVERED_OVERLAY_U1C_PARTY_SURPRISE_1629_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U1C_PARTY_SURPRISE_1629_CPU_H
#include <stddef.h>
#include <stdint.h>
#include "poolrad/recovered/overlay_u25_loader_0000.h"
#include "poolrad/recovered/overlay_u25_slot_value_0136.h"
#include "poolrad/recovered/overlay_u25_store_word_0c77_cpu.h"

/* GAME.OVR U1C [1629,16C9), party traversal and two stores. Enter at +1629 from
 * PUSH CS / CALL at +3068 with return IP and CS at SS:SP. Loaded EA stubs only.
 * Original immutable code, 1 MiB flat A20-off RAM. No EGA aperture access (A0000..AFFFF), including
 * indirect windows and callees. CS, DS and SS outside 9001h..AFFFh.
 * Entry SP in [PR_U1C_1629_SP_MIN, FFFCh]. The 0C77 floor plus saved BP,
 * 12 local bytes, two arguments and the far return frame sets the minimum.
 * The party chain must terminate for the call to return. Cycles loop as in the original.
 * See docs/re/OVL_001C_1629_CPU.md for fixture scope and callees. */
#ifndef PR_U1C_1629_SP_MIN
#define PR_U1C_1629_SP_MIN 0x0C66u
#endif

typedef pr_u25_0c77_cpu pr_u1c_1629_cpu;

typedef struct {
    uint16_t system_cs;            /* SYSTEM segment for U25:0000's string calls */
    size_t max_operands;           /* U25:0000 operand-header budget (OPERAND_LIMIT -> CALLEE) */
    size_t max_string_iterations;  /* U25:0000 string-core budget (STRING_LIMIT -> CALLEE) */
    pr_u25_0c77_env store;         /* the 0C77 / 0A74 / 0E08 environment */
} pr_u1c_1629_env;

typedef enum {
    PR_U1C_1629_OK = 0,        /* RETF executed */
    PR_U1C_1629_ARGUMENT,      /* null pointers, RAM size, IP, SP or segment window; nothing changed */
    PR_U1C_1629_CALLEE,        /* a callee stopped (including a budget stop), or a stub is not the expected far JMP */
    PR_U1C_1629_TRANSFER,      /* nested transfer or unexpected return CS:IP */
    PR_U1C_1629_EXIT,          /* exit-class stop in the store chain: Halt reached or Ctrl-Break */
    PR_U1C_1629_RUNERROR,      /* RunError entered inside 0C77's LoadWallSet path */
    PR_U1C_1629_LIMIT,         /* reserved, no outer budget */
    PR_U1C_1629_PORT           /* reserved: the generated body has no OUT */
} pr_u1c_1629_status;

typedef struct {
    uint16_t site_cs, site;    /* continuation CS:IP of the stopping call (0:0 when none) */
    int status;                /* that callee's own status, -1 when none */
    unsigned calls;            /* calls entered */
    pr_u25_0c77_diagnostic store;
} pr_u1c_1629_diagnostic;

pr_u1c_1629_status pr_u1c_party_surprise_1629_cpu(uint8_t *ram, size_t ram_size, pr_u1c_1629_cpu *cpu,
                                             const pr_u1c_1629_env *env, pr_u1c_1629_diagnostic *diagnostic);
#endif
