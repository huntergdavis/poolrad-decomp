#ifndef POOLRAD_RECOVERED_RESIDENT_0802_SELECTOR_RESTORE_095D_CPU_H
#define POOLRAD_RECOVERED_RESIDENT_0802_SELECTOR_RESTORE_095D_CPU_H

#include "poolrad/recovered/system_runtime_leaves_cpu.h"

/* Enter loaded 0802:095D after a far call. The stack has a return IP and CS
 * with no arguments. Flat A20-off RAM, immutable code, and SP in
 * [0002,FFFB] keep the save and return frame within stack offsets.
 * Aliases between RAM operands and the frame remain live. FLAGS and AH
 * survive unchanged. Invalid arguments leave CPU and RAM unchanged.
 */
pr_system_leaf_status pr_res_0802_selector_restore_095d_cpu(
    uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu);

#endif
