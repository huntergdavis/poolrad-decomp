#ifndef POOLRAD_RECOVERED_RESIDENT_00BA_DAMAGE_2228_CPU_H
#define POOLRAD_RECOVERED_RESIDENT_00BA_DAMAGE_2228_CPU_H

#include "poolrad/recovered/system_runtime_leaves_cpu.h"

/* Loaded entry +2228, with the original CS:2208 set and relocated CALL
 * segment word at CS:22DA. SS:SP holds a far return, a damage word (low
 * byte used), and a far member pointer. Returns through RETF 6.
 * Flat A20-off RAM, immutable code, and valid disjoint stack/data outside
 * the EGA aperture. CPU and RAM are compared at outer return. */
pr_system_leaf_status pr_res00ba_damage_2228_cpu(uint8_t *ram, size_t size,
                                              pr_system_leaf_cpu *cpu);

#endif
