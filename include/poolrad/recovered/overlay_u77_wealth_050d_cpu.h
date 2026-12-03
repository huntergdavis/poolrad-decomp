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

#endif
