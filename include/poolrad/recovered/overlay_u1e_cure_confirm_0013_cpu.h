#ifndef POOLRAD_RECOVERED_OVERLAY_U1E_CURE_CONFIRM_0013_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U1E_CURE_CONFIRM_0013_CPU_H

#include "poolrad/recovered/system_runtime_leaves_cpu.h"

typedef enum {
    PR_U1E_CONFIRM_RETURNED = 0,
    PR_U1E_CONFIRM_ARGUMENT,
    PR_U1E_CONFIRM_CODE,
    PR_U1E_CONFIRM_HOST_STOP,
    PR_U1E_CONFIRM_TRANSFER
} pr_u1e_confirm_status;

typedef int (*pr_u1e_confirm_host)(void *context, uint16_t site,
                                  uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu);

/* Enter +0013 after PUSH CS / CALL with one far Pascal message pointer.
 * Use flat 1 MiB A20-off RAM, immutable loaded code and literals, and
 * stack-contained return pairs. At +0042 the host receives relocated
 * :16EC (RETF 0Ch), at +0060 U3B0 :0039 (RETF 0Ah and response AL),
 * and at +0068 relocated :17E3 (RETF). A successful host applies the
 * effect and pops the reached frame, then returns zero. Each callback
 * may relocate the frame. Stop/transfer retains reached CPU and RAM.
 * The caller reloads its saved response into AL and returns by RETF 4. */
pr_u1e_confirm_status pr_u1e_cure_confirm_0013_cpu(
    uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu,
    pr_u1e_confirm_host host, void *context);

#endif
