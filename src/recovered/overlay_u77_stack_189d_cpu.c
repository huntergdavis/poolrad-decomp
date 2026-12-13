/* Raw composition of U77:+189D with its relocated resident BA:+1509 call. */
/* aperture: ram-only-bus */
#include "poolrad/recovered/overlay_u77_stack_189d_cpu.h"
#include "overlay_u77_stack_189d_internal.h"

#define RAM_MASK (PR_U77_189D_RAM_SIZE - 1u)

typedef struct {
    const pr_u77_189d_env *env;
    pr_u77_189d_diagnostic *diagnostic;
    pr_u77_189d_raw_status stop;
} join_context;

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4) + offset) & RAM_MASK;
}

static uint16_t read16(const uint8_t *ram, size_t address)
{
    return (uint16_t)(ram[address] | ((uint16_t)ram[(address + 1u) & RAM_MASK] << 8));
}

static void push16(uint8_t *ram, pr_u77_189d_cpu *cpu, uint16_t value)
{
    cpu->sp = (uint16_t)(cpu->sp - 2u);
    size_t address = physical(cpu->ss, cpu->sp);
    ram[address] = (uint8_t)value;
    ram[(address + 1u) & RAM_MASK] = (uint8_t)(value >> 8);
}

static int remove_raw(void *context, uint8_t *ram, size_t ram_size,
                      pr_u77_189d_cpu *cpu, uint16_t node_offset,
                      uint16_t node_segment, uint16_t character_offset,
                      uint16_t character_segment)
{
    join_context *join = context;
    const uint16_t caller = cpu->cs;
    const uint16_t return_sp = (uint16_t)(cpu->sp + 8u);
    const size_t call = physical(caller, 0x1A13u);
    (void)node_offset;
    (void)node_segment;
    (void)character_offset;
    (void)character_segment;
    cpu->ip = 0x1A13u;
    if (ram[call] != 0x9Au ||
        read16(ram, (call + 1u) & RAM_MASK) != 0x1509u) {
        join->stop = PR_U77_189D_RAW_CODE;
        return 0;
    }
    const uint16_t callee = read16(ram, (call + 3u) & RAM_MASK);
    push16(ram, cpu, caller);
    push16(ram, cpu, 0x1A18u);
    pr_res_1509_cpu state = {
        cpu->ax, cpu->bx, cpu->cx, cpu->dx, cpu->si, cpu->di,
        cpu->bp, cpu->sp, callee, 0x1509u, cpu->ds, cpu->es, cpu->ss, cpu->flags
    };
    pr_bus bus = {.ram = ram};
    size_t budget = join->env->removal_budget;
    const pr_res_1509_status status = pr_res_00ba_sidecar_remove_1509_cpu(
        &bus, ram_size, &state, &budget, &join->env->removal,
        &join->diagnostic->removal);
    join->diagnostic->removal_status = (int)status;
    *cpu = (pr_u77_189d_cpu){
        state.ax, state.bx, state.cx, state.dx, state.si, state.di,
        state.bp, state.sp, state.cs, state.ip, state.ds, state.es, state.ss, state.flags
    };
    if (status != PR_RES_1509_RETURNED) {
        join->stop = PR_U77_189D_RAW_CALLEE;
        return 0;
    }
    if (cpu->cs != caller || cpu->ip != 0x1A18u || cpu->sp != return_sp) {
        join->stop = PR_U77_189D_RAW_TRANSFER;
        return 0;
    }
    return 1;
}

pr_u77_189d_raw_status pr_u77_stack_189d_cpu(
    uint8_t *ram, size_t ram_size, pr_u77_189d_cpu *cpu,
    const pr_u77_189d_env *env, pr_u77_189d_diagnostic *diagnostic)
{
    if (ram == NULL || ram_size != PR_U77_189D_RAM_SIZE || cpu == NULL ||
        env == NULL || diagnostic == NULL || cpu->ip != 0x189Du ||
        cpu->sp < PR_U77_189D_SP_MIN || cpu->sp > PR_U77_189D_SP_MAX ||
        env->max_nodes == 0u)
        return PR_U77_189D_RAW_ARGUMENT;

    *diagnostic = (pr_u77_189d_diagnostic){.removal_status = -1};
    join_context join = {env, diagnostic, PR_U77_189D_RAW_CALLEE};
    switch (pr_u77_stack_189d_impl(ram, ram_size, cpu, remove_raw, &join, env->max_nodes, 1)) {
    case PR_U77_189D_OK: return PR_U77_189D_RAW_RETURNED;
    case PR_U77_189D_LIMIT: return PR_U77_189D_RAW_LIMIT;
    case PR_U77_189D_REMOVE_ABORT: return join.stop;
    default: return PR_U77_189D_RAW_ARGUMENT;
    }
}
