#ifndef POOLRAD_RECOVERED_OVERLAY_U7D_HEAL_0871_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U7D_HEAL_0871_CPU_H

#include "poolrad/recovered/resident_0709_delay_wrapper_0dbe_cpu.h"

typedef pr_r0709_delay_cpu pr_u7d_0871_cpu;

typedef enum {
    PR_U7D_0871_RETURNED = 0,
    PR_U7D_0871_ARGUMENT,
    PR_U7D_0871_CODE,
    PR_U7D_0871_HOST_STOP,
    PR_U7D_0871_TRANSFER,
    PR_U7D_0871_CALLEE_STOP,
    PR_U7D_0871_LIMIT
} pr_u7d_0871_status;

/* Called with the reached CPU and the original pushed far frame:
 * 08AB -> U9E +175D (heal, RETF 8); 08D1 -> U7D +05F0 (rest display,
 * RETF 2); 08EC -> +0626 (print, RETF 0Ah); 08FF -> +0767 (refresh
 * active character, RETF 4); 0909 -> +17E3 (clear, RETF).
 * Zero resumes only at the expected CS:IP. Other outcomes preserve
 * the reached CPU/RAM. The healed flag uses the returned AL. */
typedef int (*pr_u7d_0871_host)(void *context, uint16_t site, uint8_t *ram,
                               size_t ram_size, pr_u7d_0871_cpu *cpu);

/* Private U7D:0871 entry, post-call CPU and exactly 1 MiB of flat
 * A20-off RAM. SP is initially 0080h..FFFCh. Loaded code and literals
 * are immutable, reached stack frames do not wrap their segments, and
 * CPU and host context storage are outside RAM. Host changes to frame
 * and data state are live. The member limit stops at 089F before the
 * next healing call's argument pushes. delay_loopbacks bounds the
 * composed raw +0DBE CRT delay chain. StrLoad is composed directly.
 * Interrupts and device behavior are outside this profile. */
pr_u7d_0871_status pr_u7d_heal_0871_cpu(uint8_t *ram, size_t ram_size,
                                       pr_u7d_0871_cpu *cpu, size_t member_limit,
                                       uint64_t delay_loopbacks,
                                       pr_u7d_0871_host host, void *context);

#endif
