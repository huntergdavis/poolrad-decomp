#ifndef POOLRAD_RECOVERED_OVERLAY_U86_SPELL_WORKER_08C3_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U86_SPELL_WORKER_08C3_CPU_H

#include <stddef.h>
#include <stdint.h>
#include "poolrad/recovered/overlay_u86_roll_value_07d6.h"

typedef pr_u86_07d6_cpu pr_u86_08c3_cpu;

typedef enum {
    PR_U86_08C3_RETURNED = 0,
    PR_U86_08C3_ARGUMENT,
    PR_U86_08C3_CODE,
    PR_U86_08C3_PENDING,
    PR_U86_08C3_CALLEE,
    PR_U86_08C3_TRANSFER,
    PR_U86_08C3_LIMIT
} pr_u86_08c3_status;

typedef struct {
    uint16_t site;                 /* Original call or loop site on a stop. */
    int callee_status;             /* Roll-helper status, or -1. */
} pr_u86_08c3_diagnostic;

/* Loaded U0086:+08C3, flat 1 MiB A20-off RAM, immutable code and ordinary stack/data.
 * Far frame: return IP:CS, string offset:segment, four option words, spell ID
 * word, each in ascending stack order. A normal return consumes 14 argument
 * bytes. The target count is latched after the optional class-value lookup;
 * each target and the reached spell-table bytes are read from live RAM.
 *
 * StrStore, the class lookup and the roll helper execute their recovered
 * models. PENDING leaves CS:IP and the real far frame at an uncomposed
 * destination or at the unloaded dice stub, before its INT 3F. No callback
 * result or overlay-manager effects are synthesized. LIMIT stops before the
 * 256th target visit. See docs/re/U86_SPELL_WORKER_08C3_CPU.md. */
pr_u86_08c3_status pr_u86_spell_worker_08c3_cpu(uint8_t *ram, size_t ram_size, pr_u86_08c3_cpu *cpu,
                                               unsigned max_system_calls, pr_u86_08c3_diagnostic *diagnostic);
#endif
