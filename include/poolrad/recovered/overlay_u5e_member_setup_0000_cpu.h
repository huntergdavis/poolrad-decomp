#ifndef POOLRAD_RECOVERED_OVERLAY_U5E_MEMBER_SETUP_0000_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U5E_MEMBER_SETUP_0000_CPU_H

#include "poolrad/recovered/overlay_u9e_sidecar_0160_cpu.h"

typedef enum {
    PR_U5E_SETUP_RETURNED = 0,
    PR_U5E_SETUP_ARGUMENT,
    PR_U5E_SETUP_CODE,
    PR_U5E_SETUP_HOST_STOP,
    PR_U5E_SETUP_TRANSFER,
    PR_U5E_SETUP_CALLEE_STOP,
    PR_U5E_SETUP_LIMIT,
    PR_U5E_SETUP_PENDING
} pr_u5e_setup_status;

typedef int (*pr_u5e_setup_host)(void *context, uint8_t *ram, size_t size,
                                pr_u9e_0160_cpu *cpu);

typedef struct {
    size_t modifier_steps;
    unsigned dice_system_calls;
    const pr_u9e_0160_layout *sidecar_layout;
    const pr_u9e_0160_limits *sidecar_limits;
    pr_u5e_setup_host prepare_member;
    void *context;
} pr_u5e_setup_io;

/* Enter U5E +0000 after a far call with one member pointer at SP+4.
 * Flat 1 MiB A20-off RAM, immutable loaded code and data literals,
 * and stack-contained return pairs apply. The host at +0D23 receives
 * the reached frame and returns zero after effects and RETF 4.
 * Each reached +02FA frame must satisfy its entry SP 0196h..FFF6h
 * and inherited loaded bindings. Pending dispatch stops before the
 * indirect call. The original +0123 call site and overlay code must
 * remain loaded. Limits and transfers preserve reached CPU and RAM.
 * The ordinary outer return is RETF 4. */
pr_u5e_setup_status pr_u5e_member_setup_0000_cpu(
    uint8_t *ram, size_t size, pr_u9e_0160_cpu *cpu, const pr_u5e_setup_io *io);

#endif
