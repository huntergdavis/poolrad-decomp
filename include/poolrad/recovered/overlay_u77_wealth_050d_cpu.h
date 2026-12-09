#ifndef POOLRAD_RECOVERED_OVERLAY_U77_WEALTH_050D_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U77_WEALTH_050D_CPU_H

#include "poolrad/recovered/resident_00ba_word_string_1073_cpu.h"

typedef enum {
    PR_U77_050D_RETURNED = 0,
    PR_U77_050D_ARGUMENT,
    PR_U77_050D_CODE,
    PR_U77_050D_HOST_STOP,
    PR_U77_050D_TRANSFER,
    PR_U77_050D_CALLEE_STOP,
    PR_U77_050D_LIMIT
} pr_u77_050d_status;

typedef int (*pr_u77_050d_host)(void *context, uint16_t site,
                                uint8_t *ram, size_t size, pr_res_1073_cpu *cpu);

/* Enter at U77 +050D with the original far return frame and no arguments.
 * The host receives the reached +0137 clear (site +0520, RETF 8) and
 * +0626 prints (sites +057E and +05A9, RETF 0Ah). It returns zero after
 * effects and return, or nonzero to keep reached state and stop.
 * StrStore +0B25 and unsigned word formatter +1073 use their raw models.
 * Inherit the latter's reached SP 0200h..FFF0h and ordinary segments.
 * Each visit consumes one from row_visits, with LIMIT at +0532 before
 * reading the next row. Flat 1 MiB A20-off RAM with EGA absent, immutable
 * code, physically contiguous far operands and stack-contained return
 * pairs apply. EGA aperture behavior is outside this flat profile.
 * Ordinary RETF and stops preserve live CPU/RAM. */
pr_u77_050d_status pr_u77_wealth_050d_cpu(
    uint8_t *ram, size_t size, pr_res_1073_cpu *cpu,
    size_t row_visits, pr_u77_050d_host host, void *context);

typedef struct {
    size_t row_visits, clear_loopbacks, rect_loopbacks;
    size_t printer_loopbacks, glyph_loopbacks;
} pr_u77_050d_limits;

typedef struct { int site, callee_status; } pr_u77_050d_diagnostic;

/* Raw 050D with real clear and both real prints. Exactly 1 MiB A20-off
 * RAM, attached EGA, IP050D, SP[033E,FFFB], mode1 and matching initialized
 * active/draw pages 0..7. Ordinary CS/DS/SS segment windows. Inherit the
 * callee contracts: valid loaded immutable code, valid active record/font
 * and string operands, ordinary data, and frame/data/code disjointness
 * from each other and the aperture; these are caller obligations.
 * The 40-byte capped label and at most five decimal digits stay below
 * the live row/index. Callbacks are bus observers only, not guest effects.
 * Limits are refusal boundaries, never substitutes for original return.
 * ARGUMENT leaves CPU/RAM/EGA unchanged; optional diagnostics initialize
 * to -1/-1, then identify the latest reached call and its raw status.
 * State is retained at CODE, TRANSFER, CALLEE_STOP and LIMIT. */
pr_u77_050d_status pr_u77_wealth_050d_bus_cpu(
    pr_bus *bus, size_t size, pr_res_1073_cpu *cpu,
    const pr_u77_050d_limits *limits, pr_u77_050d_diagnostic *diagnostic);

#endif
