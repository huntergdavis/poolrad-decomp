#ifndef POOLRAD_VM_H
#define POOLRAD_VM_H

#include <stddef.h>
#include <stdint.h>

#include "poolrad/recovered/memory_bus.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Architectural 8086 FLAGS bit masks */
#define PR_FLAG_CF 0x0001u
#define PR_FLAG_R1 0x0002u /* Always 1 on 8086 */
#define PR_FLAG_PF 0x0004u
#define PR_FLAG_AF 0x0010u
#define PR_FLAG_ZF 0x0040u
#define PR_FLAG_SF 0x0080u
#define PR_FLAG_TF 0x0100u
#define PR_FLAG_IF 0x0200u
#define PR_FLAG_DF 0x0400u
#define PR_FLAG_OF 0x0800u


/* Canonical 16-bit 8086 CPU state shared by every recovered routine,
 * differential Unicorn harness, and DOSBox-X hybrid route adapter.
 * Field order matches the 14-word ctypes Cpu layout in verification scripts. */
typedef struct {
    uint16_t ax;
    uint16_t bx;
    uint16_t cx;
    uint16_t dx;
    uint16_t si;
    uint16_t di;
    uint16_t bp;
    uint16_t sp;
    uint16_t cs;
    uint16_t ip;
    uint16_t ds;
    uint16_t es;
    uint16_t ss;
    uint16_t flags;
} pr_cpu;

typedef enum {
    PR_VM_OK = 0,
    PR_VM_ERR_ARG = 1,
    PR_VM_ERR_BUDGET = 2,
    PR_VM_ERR_UNMAPPED_CALL = 3,
    PR_VM_ERR_PORT = 4,
    PR_VM_ERR_CODE_GUARD = 5,
    PR_VM_ERR_DIV_ZERO = 6,
    PR_VM_ERR_UNSUPPORTED = 7,
    PR_VM_STOP_BOUNDARY = 8
} pr_vm_status;

struct pr_vm;
typedef pr_vm_status (*pr_vm_fn)(struct pr_vm *vm);

/* Optional fallback invoked when a far/near call targets an address without
 * a registered C implementation (used by Unicorn co-execution & DOSBox-X handback). */
typedef pr_vm_status (*pr_vm_fallback_fn)(
    struct pr_vm *vm,
    uint16_t canonical_seg,
    uint16_t target_cs,
    uint16_t target_ip,
    int is_far,
    void *user_ctx);

/* Optional environment service for software interrupts (INT nn) reached by a
 * lifted body. No handler runs in this VM: the service supplies the external
 * environment (the same stub the Unicorn oracle hooks), exactly like the
 * boundary's pr_port_env does for IN/OUT. intno is the vector, and cpu_inout is
 * the state AT the INT (IP already past the 2-byte instruction, SP unchanged).
 * The service returns 0 after completing the interrupt (normally by writing
 * flags/AX and IRET-ing the frame itself), or nonzero to refuse the request. */
typedef int (*pr_vm_int_fn)(struct pr_vm *vm, uint8_t intno, pr_cpu *cpu_inout, void *user_ctx);

/* Optional observer invoked at every registered callee entry (is_return=0)
 * and completion return (is_return=1) for differential call-graph auditing. */
typedef void (*pr_vm_call_trace_fn)(
    struct pr_vm *vm,
    uint16_t site_cs,
    uint16_t site_ip,
    uint16_t callee_canonical_seg,
    uint16_t callee_offset,
    int is_return,
    void *user_ctx);

typedef struct {
    const char *id;
    uint16_t canonical_seg;
    uint16_t offset;
    uint16_t body_bytes;
    uint16_t retf_pop;
    pr_vm_fn fn;
} pr_vm_entry;

typedef struct {
    uint16_t runtime_cs;
    uint16_t canonical_seg;
} pr_vm_seg_binding;

typedef struct pr_vm {
    pr_cpu cpu;
    pr_bus *bus;
    uint64_t step_budget;
    uint64_t steps;
    uint16_t load_base;

    /* Diagnostic fields populated on error or stop */
    uint16_t fault_cs;
    uint16_t fault_ip;
    uint16_t callee_seg;
    uint16_t callee_off;

    /* Runtime CS -> canonical unit/resident segment map (for relocated runs) */
    size_t seg_binding_count;
    const pr_vm_seg_binding *seg_bindings;

    /* Optional external call hook (Unicorn / DOSBox-X hybrid route fallback) */
    pr_vm_fallback_fn on_unmapped_call;
    void *fallback_ctx;

    /* Optional call/return trace observer for differential verification */
    pr_vm_call_trace_fn on_call_trace;
    void *call_trace_ctx;

    /* Optional software-interrupt environment service (INT nn) */
    pr_vm_int_fn on_int;
    void *int_ctx;
} pr_vm;

/* Lifecycle & global dispatch registry */
void pr_vm_init(pr_vm *vm, pr_bus *bus, uint64_t step_budget);
void pr_vm_registry_clear(void);
int pr_vm_register(const pr_vm_entry *entry);
const pr_vm_entry *pr_vm_lookup(uint16_t canonical_seg, uint16_t offset);
size_t pr_vm_registered_count(void);
const pr_vm_entry *pr_vm_registered_at(size_t index);

/* Segment relocation binding (maps live relocated CS to canonical unit/resident ID) */
uint16_t pr_vm_canonical_seg(const pr_vm *vm, uint16_t runtime_cs);
uint16_t pr_vm_runtime_cs(const pr_vm *vm, uint16_t canonical_seg);

/* Step accounting */
static inline pr_vm_status pr_vm_tick(pr_vm *vm, uint16_t count)
{
    if (vm->step_budget && count > vm->step_budget - vm->steps) {
        vm->fault_cs = vm->cpu.cs;
        vm->fault_ip = vm->cpu.ip;
        return PR_VM_ERR_BUDGET;
    }
    vm->steps += count;
    return PR_VM_OK;
}

/* 8-bit register accessors */
static inline uint8_t pr_cpu_al(const pr_cpu *c) { return (uint8_t)(c->ax & 0xFFu); }
static inline uint8_t pr_cpu_ah(const pr_cpu *c) { return (uint8_t)(c->ax >> 8u); }
static inline uint8_t pr_cpu_bl(const pr_cpu *c) { return (uint8_t)(c->bx & 0xFFu); }
static inline uint8_t pr_cpu_bh(const pr_cpu *c) { return (uint8_t)(c->bx >> 8u); }
static inline uint8_t pr_cpu_cl(const pr_cpu *c) { return (uint8_t)(c->cx & 0xFFu); }
static inline uint8_t pr_cpu_ch(const pr_cpu *c) { return (uint8_t)(c->cx >> 8u); }
static inline uint8_t pr_cpu_dl(const pr_cpu *c) { return (uint8_t)(c->dx & 0xFFu); }
static inline uint8_t pr_cpu_dh(const pr_cpu *c) { return (uint8_t)(c->dx >> 8u); }

static inline void pr_cpu_set_al(pr_cpu *c, uint8_t v) { c->ax = (uint16_t)((c->ax & 0xFF00u) | v); }
static inline void pr_cpu_set_ah(pr_cpu *c, uint8_t v) { c->ax = (uint16_t)((c->ax & 0x00FFu) | ((uint16_t)v << 8u)); }
static inline void pr_cpu_set_bl(pr_cpu *c, uint8_t v) { c->bx = (uint16_t)((c->bx & 0xFF00u) | v); }
static inline void pr_cpu_set_bh(pr_cpu *c, uint8_t v) { c->bx = (uint16_t)((c->bx & 0x00FFu) | ((uint16_t)v << 8u)); }
static inline void pr_cpu_set_cl(pr_cpu *c, uint8_t v) { c->cx = (uint16_t)((c->cx & 0xFF00u) | v); }
static inline void pr_cpu_set_ch(pr_cpu *c, uint8_t v) { c->cx = (uint16_t)((c->cx & 0x00FFu) | ((uint16_t)v << 8u)); }
static inline void pr_cpu_set_dl(pr_cpu *c, uint8_t v) { c->dx = (uint16_t)((c->dx & 0xFF00u) | v); }
static inline void pr_cpu_set_dh(pr_cpu *c, uint8_t v) { c->dx = (uint16_t)((c->dx & 0x00FFu) | ((uint16_t)v << 8u)); }

/* Flag condition helpers */
static inline int pr_cc_e(const pr_cpu *c)  { return (c->flags & PR_FLAG_ZF) != 0u; }
static inline int pr_cc_ne(const pr_cpu *c) { return (c->flags & PR_FLAG_ZF) == 0u; }
static inline int pr_cc_b(const pr_cpu *c)  { return (c->flags & PR_FLAG_CF) != 0u; }
static inline int pr_cc_ae(const pr_cpu *c) { return (c->flags & PR_FLAG_CF) == 0u; }
static inline int pr_cc_be(const pr_cpu *c) { return (c->flags & (PR_FLAG_CF | PR_FLAG_ZF)) != 0u; }
static inline int pr_cc_a(const pr_cpu *c)  { return (c->flags & (PR_FLAG_CF | PR_FLAG_ZF)) == 0u; }
static inline int pr_cc_s(const pr_cpu *c)  { return (c->flags & PR_FLAG_SF) != 0u; }
static inline int pr_cc_ns(const pr_cpu *c) { return (c->flags & PR_FLAG_SF) == 0u; }
static inline int pr_cc_o(const pr_cpu *c)  { return (c->flags & PR_FLAG_OF) != 0u; }
static inline int pr_cc_no(const pr_cpu *c) { return (c->flags & PR_FLAG_OF) == 0u; }
static inline int pr_cc_p(const pr_cpu *c)  { return (c->flags & PR_FLAG_PF) != 0u; }
static inline int pr_cc_np(const pr_cpu *c) { return (c->flags & PR_FLAG_PF) == 0u; }
static inline int pr_cc_l(const pr_cpu *c)  { return (((c->flags >> 7u) ^ (c->flags >> 11u)) & 1u) != 0u; }
static inline int pr_cc_ge(const pr_cpu *c) { return (((c->flags >> 7u) ^ (c->flags >> 11u)) & 1u) == 0u; }
static inline int pr_cc_le(const pr_cpu *c) { return pr_cc_e(c) || pr_cc_l(c); }
static inline int pr_cc_g(const pr_cpu *c)  { return !pr_cc_e(c) && pr_cc_ge(c); }

/* Centralized single-flag instructions (keeps recovered C free of inline flags bit-twiddling) */
void pr_vm_cld(pr_vm *vm);
void pr_vm_std(pr_vm *vm);
void pr_vm_clc(pr_vm *vm);
void pr_vm_stc(pr_vm *vm);
void pr_vm_cmc(pr_vm *vm);

/* Bus-aware 16-bit real-mode memory & stack access */
static inline size_t pr_vm_phys(uint16_t seg, uint16_t off)
{
    return (((size_t)seg << 4u) + (size_t)off) & (PR_BUS_RAM_SIZE - 1u);
}

uint8_t pr_vm_rd8(pr_vm *vm, uint16_t seg, uint16_t off);
uint16_t pr_vm_rd16(pr_vm *vm, uint16_t seg, uint16_t off);
void pr_vm_wr8(pr_vm *vm, uint16_t seg, uint16_t off, uint8_t val);
void pr_vm_wr16(pr_vm *vm, uint16_t seg, uint16_t off, uint16_t val);

void pr_vm_push16(pr_vm *vm, uint16_t val);
uint16_t pr_vm_pop16(pr_vm *vm);
uint16_t pr_vm_les(pr_vm *vm, uint16_t seg, uint16_t off);
uint16_t pr_vm_lds(pr_vm *vm, uint16_t seg, uint16_t off);

/* I/O ports */
pr_vm_status pr_vm_out(pr_vm *vm, uint16_t port, uint16_t val, unsigned size);
pr_vm_status pr_vm_in(pr_vm *vm, uint16_t port, unsigned size, uint16_t *out_val);

/* Software interrupt (INT nn): refuses with PR_VM_ERR_UNSUPPORTED when no
 * environment service is installed, and PR_VM_ERR_ARG when the service refuses. */
pr_vm_status pr_vm_int(pr_vm *vm, uint8_t intno);

/* Centralized 8086 ALU & FLAGS primitives (eliminates per-file flag helpers) */
uint8_t  pr_vm_add8(pr_vm *vm, uint8_t a, uint8_t b);
uint16_t pr_vm_add16(pr_vm *vm, uint16_t a, uint16_t b);
uint8_t  pr_vm_adc8(pr_vm *vm, uint8_t a, uint8_t b);
uint16_t pr_vm_adc16(pr_vm *vm, uint16_t a, uint16_t b);
uint8_t  pr_vm_sub8(pr_vm *vm, uint8_t a, uint8_t b);
uint16_t pr_vm_sub16(pr_vm *vm, uint16_t a, uint16_t b);
uint8_t  pr_vm_sbb8(pr_vm *vm, uint8_t a, uint8_t b);
uint16_t pr_vm_sbb16(pr_vm *vm, uint16_t a, uint16_t b);
void     pr_vm_cmp8(pr_vm *vm, uint8_t a, uint8_t b);
void     pr_vm_cmp16(pr_vm *vm, uint16_t a, uint16_t b);
uint8_t  pr_vm_inc8(pr_vm *vm, uint8_t a);
uint16_t pr_vm_inc16(pr_vm *vm, uint16_t a);
uint8_t  pr_vm_dec8(pr_vm *vm, uint8_t a);
uint16_t pr_vm_dec16(pr_vm *vm, uint16_t a);
uint8_t  pr_vm_neg8(pr_vm *vm, uint8_t a);
uint16_t pr_vm_neg16(pr_vm *vm, uint16_t a);

uint8_t  pr_vm_and8(pr_vm *vm, uint8_t a, uint8_t b);
uint16_t pr_vm_and16(pr_vm *vm, uint16_t a, uint16_t b);
uint8_t  pr_vm_or8(pr_vm *vm, uint8_t a, uint8_t b);
uint16_t pr_vm_or16(pr_vm *vm, uint16_t a, uint16_t b);
uint8_t  pr_vm_xor8(pr_vm *vm, uint8_t a, uint8_t b);
uint16_t pr_vm_xor16(pr_vm *vm, uint16_t a, uint16_t b);
void     pr_vm_test8(pr_vm *vm, uint8_t a, uint8_t b);
void     pr_vm_test16(pr_vm *vm, uint16_t a, uint16_t b);

uint8_t  pr_vm_shl8(pr_vm *vm, uint8_t v, uint8_t count);
uint16_t pr_vm_shl16(pr_vm *vm, uint16_t v, uint8_t count);
uint8_t  pr_vm_shr8(pr_vm *vm, uint8_t v, uint8_t count);
uint16_t pr_vm_shr16(pr_vm *vm, uint16_t v, uint8_t count);
uint8_t  pr_vm_sar8(pr_vm *vm, uint8_t v, uint8_t count);
uint16_t pr_vm_sar16(pr_vm *vm, uint16_t v, uint8_t count);
uint8_t  pr_vm_rol8(pr_vm *vm, uint8_t v, uint8_t count);
uint16_t pr_vm_rol16(pr_vm *vm, uint16_t v, uint16_t count);
uint8_t  pr_vm_ror8(pr_vm *vm, uint8_t v, uint8_t count);
uint16_t pr_vm_ror16(pr_vm *vm, uint16_t v, uint16_t count);
uint8_t  pr_vm_rcl8(pr_vm *vm, uint8_t v, uint8_t count);
uint16_t pr_vm_rcl16(pr_vm *vm, uint16_t v, uint8_t count);
uint8_t  pr_vm_rcr8(pr_vm *vm, uint8_t v, uint8_t count);
uint16_t pr_vm_rcr16(pr_vm *vm, uint16_t v, uint8_t count);

void pr_vm_mul8(pr_vm *vm, uint8_t src);
void pr_vm_mul16(pr_vm *vm, uint16_t src);
void pr_vm_imul8(pr_vm *vm, uint8_t src);
void pr_vm_imul16(pr_vm *vm, uint16_t src);
uint16_t pr_vm_imul16_3(pr_vm *vm, uint16_t src, int16_t imm);
pr_vm_status pr_vm_div8(pr_vm *vm, uint8_t src);
pr_vm_status pr_vm_div16(pr_vm *vm, uint16_t src);
pr_vm_status pr_vm_idiv8(pr_vm *vm, uint8_t src);
pr_vm_status pr_vm_idiv16(pr_vm *vm, uint16_t src);

void pr_vm_cbw(pr_vm *vm);
void pr_vm_cwd(pr_vm *vm);

/* String instructions (respecting DF and segment override; seg_ovr < 0 means DS) */
pr_vm_status pr_vm_movs(pr_vm *vm, unsigned size, int seg_ovr, int rep);
pr_vm_status pr_vm_stos(pr_vm *vm, unsigned size, int rep);
pr_vm_status pr_vm_lods(pr_vm *vm, unsigned size, int seg_ovr, int rep);
pr_vm_status pr_vm_cmps(pr_vm *vm, unsigned size, int seg_ovr, int rep_mode); /* 0=once, 1=repe, 2=repne */
pr_vm_status pr_vm_scas(pr_vm *vm, unsigned size, int rep_mode);

/* Unified Control-Flow & Call Dispatch */
pr_vm_status pr_vm_call_near(pr_vm *vm, uint16_t return_ip, uint16_t target_ip);
pr_vm_status pr_vm_call_far(pr_vm *vm, uint16_t return_ip, uint16_t canonical_seg, uint16_t target_ip);
pr_vm_status pr_vm_call_far_ptr(pr_vm *vm, uint16_t return_ip, uint16_t runtime_cs, uint16_t target_ip);
void pr_vm_retf(pr_vm *vm, uint16_t pop_bytes);
void pr_vm_retn(pr_vm *vm, uint16_t pop_bytes);

/* Turbo Pascal 4.0 / 5.0 ABI helpers for Tier-2 semantic C models */
void pr_tp_enter(pr_vm *vm, uint16_t local_bytes);
void pr_tp_leave_retf(pr_vm *vm, uint16_t pop_bytes);
void pr_tp_leave_retn(pr_vm *vm, uint16_t pop_bytes);
uint16_t pr_tp_arg16(pr_vm *vm, uint16_t bp_offset);
void pr_tp_arg_far(pr_vm *vm, uint16_t bp_offset, uint16_t *out_seg, uint16_t *out_off);
uint8_t pr_tp_read_pstr(pr_vm *vm, uint16_t seg, uint16_t off, char *buf, size_t cap);
void pr_tp_write_pstr(pr_vm *vm, uint16_t seg, uint16_t off, uint8_t max_len, const char *str, size_t len);

#ifdef __cplusplus
}
#endif

#endif /* POOLRAD_VM_H */
