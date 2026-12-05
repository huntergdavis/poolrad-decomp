#ifndef POOLRAD_RECOVERED_RESIDENT_00BA_HELPLESS_0B73_CPU_H
#define POOLRAD_RECOVERED_RESIDENT_00BA_HELPLESS_0B73_CPU_H

#include "poolrad/recovered/resident_00ba_sidecar_lookup_2199_cpu.h"

typedef enum {
    PR_RES_0B73_RETURNED = 0,
    PR_RES_0B73_ARGUMENT,
    PR_RES_0B73_CODE,
    PR_RES_0B73_LIMIT,
    PR_RES_0B73_TRANSFER
} pr_res_0b73_status;

/* Loaded +0B73 after far call, one character far pointer, RETF 4.
 * Flat 1 MiB A20-off RAM, immutable code and entry SP [001A,FFF7].
 * Four lookups read the live effect table and character argument each
 * time. Each lookup gets max_lookup_loopbacks independently. LIMIT
 * retains the original reached lookup state. AL reports whether any
 * lookup matched. CPU storage is separate from guest RAM.
 */
pr_res_0b73_status pr_res_00ba_helpless_0b73_cpu(
    uint8_t *ram, size_t size, pr_res_2199_cpu *cpu,
    unsigned max_lookup_loopbacks);

#endif
