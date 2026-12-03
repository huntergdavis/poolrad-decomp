#ifndef POOLRAD_RECOVERED_OVERLAY_U5E_EFFECT_PREDICATE_1085_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U5E_EFFECT_PREDICATE_1085_CPU_H

#include "poolrad/recovered/overlay_u9e_sidecar_0160_cpu.h"

/* Enter U5E +1085 after a far call. Target far pointer is at SP+4 and
 * actor far pointer at SP+8. Ordinary RETF 8 returns the predicate in AL.
 * Flat 1 MiB A20-off RAM, immutable loaded code and stack-contained
 * return pairs apply. Each reached +02FA frame inherits its layout,
 * loaded bindings, limits and SP range 0196h..FFF6h. CODE marks a bad
 * outer binding at the reached CALL site before its return pair is pushed.
 * PENDING preserves state immediately before the indirect handler call,
 * including any temporary child link. Other stops keep reached CPU/RAM.
 * Diagnostic is optional and reports the latest reached group call. */
pr_u9e_0160_status pr_u5e_effect_predicate_1085_cpu(
    uint8_t *ram, size_t size, pr_u9e_0160_cpu *cpu,
    const pr_u9e_0160_layout *layout, const pr_u9e_0160_limits *limits,
    pr_u9e_0160_diagnostic *diagnostic);

#endif
