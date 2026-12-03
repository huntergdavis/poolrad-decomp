#ifndef POOLRAD_RECOVERED_OVERLAY_U1E_CURE_PAYMENT_00BF_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U1E_CURE_PAYMENT_00BF_CPU_H

#include "poolrad/recovered/system_runtime_leaves_cpu.h"

typedef enum {
    PR_U1E_PAYMENT_RETURNED = 0,
    PR_U1E_PAYMENT_ARGUMENT,
    PR_U1E_PAYMENT_CODE,
    PR_U1E_PAYMENT_HOST_STOP,
    PR_U1E_PAYMENT_TRANSFER,
    PR_U1E_PAYMENT_CALLEE_STOP,
    PR_U1E_PAYMENT_LIMIT
} pr_u1e_payment_status;

typedef int (*pr_u1e_payment_host)(void *context, uint16_t site,
                                  uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu);

typedef struct {
    size_t setter_steps;
    pr_u1e_payment_host host;
    void *context;
} pr_u1e_payment_io;

/* Enter +00BF after PUSH CS / CALL with a price word at SP+4 and a
 * far Pascal service name at SP+6. Use flat 1 MiB A20-off RAM,
 * immutable code/literals, and stack-contained return pairs.
 * The local bus adapters use no EGA aperture.
 * Loaded U77/U7F JMP bindings are checked only when reached. The
 * formatter and money setters retain their entry stack and profile
 * bounds. The setter budget stops at the next unexecuted instruction.
 * The host receives +0139 (RETF 10h), +0157 (RETF 0Ah and result AL),
 * +01E3 (RETF 4), +01F4 (RETF), and +0217 (RETF 0Ch). Return zero
 * after effect and return; the host may relocate the live frame.
 * Stops preserve reached CPU and RAM. The outer return is RETF 6. */
pr_u1e_payment_status pr_u1e_cure_payment_00bf_cpu(
    uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu, const pr_u1e_payment_io *io);

#endif
