#ifndef POOLRAD_RECOVERED_OVERLAY_U3BD_VIEW_BANDS_0174_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U3BD_VIEW_BANDS_0174_CPU_H

#include "poolrad/recovered/system_string_leaves_cpu.h"

typedef pr_system_leaf_cpu pr_u3bd_0174_cpu;

typedef enum {
    PR_U3BD_0174_RETURNED = 0,
    PR_U3BD_0174_ARGUMENT,
    PR_U3BD_0174_CODE,
    PR_U3BD_0174_HOST_STOP,
    PR_U3BD_0174_TRANSFER,
    PR_U3BD_0174_FRAME
} pr_u3bd_0174_status;

/* Supply the reached :2632 effects and RETF 12h. A nonzero result
 * stops with the reached CPU and RAM. */
typedef int (*pr_u3bd_0174_host)(void *context, uint8_t *ram, size_t size,
                                 pr_u3bd_0174_cpu *cpu);

/* Post-far-CALL CPU14, no explicit arguments. Flat 1 MiB A20-off RAM,
 * immutable loaded code, and initial SP 0018h..FFFCh. Each reached
 * band needs SP >= 22 before pushes. The outer POP BP and RETF
 * use live SS:SP, with SP <= FFFAh. */
pr_u3bd_0174_status pr_u3bd_view_bands_0174_cpu(
    uint8_t *ram, size_t size, pr_u3bd_0174_cpu *cpu, pr_u3bd_0174_host host, void *context);

#endif
