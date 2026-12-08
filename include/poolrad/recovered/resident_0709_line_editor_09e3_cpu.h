#ifndef POOLRAD_RECOVERED_RESIDENT_0709_LINE_EDITOR_09E3_CPU_H
#define POOLRAD_RECOVERED_RESIDENT_0709_LINE_EDITOR_09E3_CPU_H

#include "poolrad/recovered/resident_0709_msgbox_0bf5_cpu.h"

/* The editor shares the message-line CPU and service interfaces. Its input
 * frame holds return IP/CS, limit, color, prompt pointer, and output pointer.
 * A normal RETF 8 leaves the output pointer on the stack. The loaded code,
 * nonwrapping stack, and argument strings must exclude A0000..AFFFF. */
pr_r0709_0bf5_status pr_r0709_line_editor_09e3(pr_bus *bus, size_t ram_size,
    pr_r0709_0bf5_cpu *cpu, const pr_r0709_0bf5_env *env, pr_r0709_0bf5_diagnostic *diagnostic);

#endif
