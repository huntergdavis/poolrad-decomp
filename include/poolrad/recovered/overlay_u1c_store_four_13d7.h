#ifndef POOLRAD_RECOVERED_OVERLAY_U1C_STORE_FOUR_13D7_H
#define POOLRAD_RECOVERED_OVERLAY_U1C_STORE_FOUR_13D7_H

#include "poolrad/recovered/overlay_u25_store_word_0c77.h"

/* Enter at U1C:13D7 after PUSH CS / CALL, with the caller's frame offset
 * at SS:[SP+4]. store_cs is the loaded U25 body segment after resolving
 * stub 002B:0052. The body and relocated code are immutable.
 *
 * Uses the store-word model's flat A20-off RAM and status contract.
 * A store dependency or transfer leaves CPU and RAM at that boundary.
 * OK means all four stores and the outer RETF 2 completed. */
pr_u25_store_word_status pr_u1c_store_four_13d7(
    uint8_t *ram, size_t ram_size, pr_u25_store_word_cpu *cpu, uint16_t store_cs);

#endif
