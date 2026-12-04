#ifndef POOLRAD_RECOVERED_OVERLAY_U86_ITEM_SPELL_CLEAR_328A_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U86_ITEM_SPELL_CLEAR_328A_CPU_H

#include "poolrad/recovered/system_string_leaves_cpu.h"

typedef pr_system_leaf_cpu pr_u86_328a_cpu;

typedef enum {
    PR_U86_328A_RETURNED = 0,
    PR_U86_328A_ARGUMENT,
    PR_U86_328A_CODE,
    PR_U86_328A_HOST_STOP,
    PR_U86_328A_TRANSFER,
    PR_U86_328A_FRAME
} pr_u86_328a_status;

/* At relocated :1509, supply the release effects and RETF 8. A nonzero
 * result stops with the reached CPU and RAM. */
typedef int (*pr_u86_328a_host)(void *context, uint8_t *ram, size_t size,
                                pr_u86_328a_cpu *cpu);

/* Post-far-CALL CPU14, with spell word, item and member far pointers on
 * the stack. Flat 1 MiB A20-off RAM and immutable loaded code. Initial
 * SP 0012h..FFF2h, live BP <= FFFAh for the outer RETF 0Ah frame. */
pr_u86_328a_status pr_u86_item_spell_clear_328a_cpu(
    uint8_t *ram, size_t size, pr_u86_328a_cpu *cpu, pr_u86_328a_host host, void *context);

#endif
