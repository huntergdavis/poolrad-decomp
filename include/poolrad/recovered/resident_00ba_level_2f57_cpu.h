#ifndef POOLRAD_RECOVERED_RESIDENT_00BA_LEVEL_2F57_CPU_H
#define POOLRAD_RECOVERED_RESIDENT_00BA_LEVEL_2F57_CPU_H

#include "poolrad/recovered/system_runtime_leaves_cpu.h"

/* Enter at +2F57 after a far call. The stack holds IP, CS, a signed low-byte
 * level index (in a word), and a far character pointer. The original returns
 * the result in AL and consumes six argument bytes. Flat 1 MiB, A20 off,
 * immutable code and nonwrapping stack (SP 0008h..FFF6h). */
pr_system_leaf_status pr_res_00ba_level_2f57_cpu(
    uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu);

#endif
