#ifndef POOLRAD_RECOVERED_RESIDENT_00BA_SPELL_SLOT_CLEAR_148B_CPU_H
#define POOLRAD_RECOVERED_RESIDENT_00BA_SPELL_SLOT_CLEAR_148B_CPU_H

#include "poolrad/recovered/system_runtime_leaves_cpu.h"

/* Loaded +148B after a far call with one spell ID word, low byte used.
 * Flat 1 MiB A20-off RAM, immutable code and SP in [0004,FFF9].
 * Reads the active character at DS:5D92 and clears the first matching
 * slot in +17h..+2Bh. Stack/data aliases remain live. Returns with RETF 2.
 * Invalid host arguments leave CPU and RAM unchanged.
 */
pr_system_leaf_status pr_res_00ba_spell_slot_clear_148b_cpu(
    uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu);

#endif
