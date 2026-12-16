#ifndef POOLRAD_VM_HARNESS_H
#define POOLRAD_VM_HARNESS_H

#include "poolrad/vm.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef pr_vm_seg_binding pr_vm_harness_binding;

/* Ordered device effect kinds */
#define PR_VM_DEV_PORT_IN    0u
#define PR_VM_DEV_PORT_OUT   1u
#define PR_VM_DEV_VRAM_WRITE 2u

typedef struct {
    uint16_t addr;  /* I/O port or 16-bit A0000..AFFFF aperture offset */
    uint16_t value;
    uint8_t size;
    uint8_t kind;   /* PR_VM_DEV_* */
    uint16_t cs;
    uint16_t ip;
} pr_vm_io_event;


typedef struct {
    pr_vm_io_event *events;
    size_t capacity;
    size_t count;
    size_t overflow;
    /* Pre-seeded IN values consumed FIFO when guest executes IN */
    const uint16_t *in_fifo;
    size_t in_count;
    size_t in_cursor;
} pr_vm_io_trace;

typedef struct {
    uint16_t site_cs;
    uint16_t site_ip;
    uint16_t callee_seg;
    uint16_t callee_off;
    uint8_t is_return;
    uint8_t reserved;
} pr_vm_call_event;

typedef struct {
    pr_vm_call_event *events;
    size_t capacity;
    size_t count;
    size_t overflow;
} pr_vm_call_trace;

/* Optional software-interrupt environment service for INT nn reached by a lifted body. intno is the vector;
 * cpu_inout is the CPU at the INT (IP past the 2-byte instruction, SP unchanged, as Unicorn's UC_HOOK_INTR
 * sees it). The service returns 0 after completing the interrupt, nonzero to refuse it. */
typedef int (*pr_vm_int_service_fn)(struct pr_vm *vm, uint8_t intno, pr_cpu *cpu_inout, void *user_ctx);

/* Execute one registered pr_vm routine against 1 MiB RAM + optional EGA +
 * optional ordered device I/O+VRAM trace + optional runtime call/return trace.
 * Returns PR_VM_OK (0) on normal return, or nonzero pr_vm_status on error/unmapped call. */
int pr_vm_harness_exec(
    uint16_t canonical_seg,
    uint16_t entry_offset,
    uint16_t load_base,
    const pr_vm_harness_binding *bindings,
    size_t binding_count,
    pr_cpu *cpu_inout,
    uint8_t *ram,
    pr_ega *ega_opt,
    pr_vm_io_trace *io_opt,
    pr_vm_call_trace *calls_opt,
    uint64_t step_budget,
    pr_vm_fallback_fn fallback_opt,
    void *fallback_ctx,
    pr_vm_int_service_fn int_service_opt,
    void *int_service_ctx,
    uint16_t *out_callee_seg,
    uint16_t *out_callee_off);

#ifdef __cplusplus
}
#endif

#endif /* POOLRAD_VM_HARNESS_H */
