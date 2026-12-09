/* GAME.OVR U31 [0F4F,0FAE); docs/re/U31_DECISION_0F4F_CPU.md. */
#include "poolrad/recovered/overlay_u31_decision_0f4f_cpu.h"
#include "poolrad/recovered/resident_00ba_link_check_2e03_cpu.h"
#include "poolrad/recovered/resident_00ba_target_reset_2637_cpu.h"

#include <string.h>

#define MASK (PR_RES_2199_RAM_SIZE - 1u)

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & MASK;
}

static uint16_t read_word(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8u));
}

static void push(uint8_t *ram, pr_res_2199_cpu *cpu, uint16_t value)
{
    cpu->sp = (uint16_t)(cpu->sp - 2u);
    const size_t at = physical(cpu->ss, cpu->sp);
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static void set_al(pr_res_2199_cpu *cpu, uint8_t value)
{
    cpu->ax = (uint16_t)((cpu->ax & 0xff00u) | value);
}

static void arithmetic_flags(pr_res_2199_cpu *cpu, uint16_t a, uint16_t b,
                          uint16_t mask, uint16_t sign, int subtract)
{
    const uint16_t result = (uint16_t)(subtract ? (a - b) & mask : a);
    uint8_t parity = (uint8_t)result;
    uint16_t flags = (uint16_t)(cpu->flags & ~0x08d5u);

    parity ^= (uint8_t)(parity >> 4u);
    parity ^= (uint8_t)(parity >> 2u);
    parity ^= (uint8_t)(parity >> 1u);
    if ((parity & 1u) == 0u) flags |= 0x0004u;
    if (subtract && a < b) flags |= 0x0001u;
    if (subtract && ((a ^ b ^ result) & 0x10u) != 0u) flags |= 0x0010u;
    if (result == 0u) flags |= 0x0040u;
    if ((result & sign) != 0u) flags |= 0x0080u;
    if (subtract && ((a ^ b) & (a ^ result) & sign) != 0u) flags |= 0x0800u;
    cpu->flags = flags;
}

static void push_character(uint8_t *ram, pr_res_2199_cpu *cpu)
{
    push(ram, cpu, read_word(ram, physical(cpu->ss, (uint16_t)(cpu->bp + 8u))));
    push(ram, cpu, read_word(ram, physical(cpu->ss, (uint16_t)(cpu->bp + 6u))));
}

static pr_u31_0f4f_status run_callee(
    uint8_t *ram, size_t size, pr_res_2199_cpu *cpu, unsigned lookup_cap,
    pr_u31_0f4f_host host, void *context)
{
    switch (cpu->ip) {
    case 0x0b73u: {
        const pr_res_0b73_status result = pr_res_00ba_helpless_0b73_cpu(ram, size, cpu, lookup_cap);
        if (result == PR_RES_0B73_TRANSFER) return PR_U31_0F4F_TRANSFER;
        return result == PR_RES_0B73_RETURNED ? PR_U31_0F4F_RETURNED : PR_U31_0F4F_STOP;
    }
    case 0x2e03u: {
        pr_res_2e03_cpu state;
        _Static_assert(sizeof state == sizeof *cpu, "CPU state size");
        memcpy(&state, cpu, sizeof state);
        const pr_res_2e03_status result = pr_res_00ba_link_check_2e03_cpu(ram, size, &state);
        memcpy(cpu, &state, sizeof state);
        if (result == PR_RES_2E03_TRANSFER) return PR_U31_0F4F_TRANSFER;
        return result == PR_RES_2E03_RETURNED ? PR_U31_0F4F_RETURNED : PR_U31_0F4F_STOP;
    }
    case 0x2637u: {
        pr_res_2637_cpu state;
        _Static_assert(sizeof state == sizeof *cpu, "CPU state size");
        memcpy(&state, cpu, sizeof state);
        const pr_res_2637_status result = pr_res_00ba_target_reset_2637_cpu(ram, size, &state);
        memcpy(cpu, &state, sizeof state);
        return result == PR_RES_2637_OK ? PR_U31_0F4F_RETURNED : PR_U31_0F4F_STOP;
    }
    default:
        return host && host(context, ram, cpu) == 0 ? PR_U31_0F4F_RETURNED : PR_U31_0F4F_STOP;
    }
}

static pr_u31_0f4f_status call(
    uint8_t *ram, size_t size, pr_res_2199_cpu *cpu, unsigned cap,
    pr_u31_0f4f_host host, void *context, uint16_t site, uint16_t target)
{
    const uint16_t caller_cs = cpu->cs;
    const uint16_t resume = (uint16_t)(site + 5u);
    const size_t at = physical(caller_cs, site);
    cpu->ip = site;
    if (ram[at] != 0x9au || read_word(ram, (at + 1u) & MASK) != target)
        return PR_U31_0F4F_CODE;
    const uint16_t segment = read_word(ram, (at + 3u) & MASK);
    push(ram, cpu, caller_cs);
    push(ram, cpu, resume);
    cpu->cs = segment;
    cpu->ip = target;
    const pr_u31_0f4f_status status = run_callee(ram, size, cpu, cap, host, context);
    if (status != PR_U31_0F4F_RETURNED) return status;
    return cpu->cs == caller_cs && cpu->ip == resume ? PR_U31_0F4F_RETURNED : PR_U31_0F4F_TRANSFER;
}

static void load_pointer(const uint8_t *ram, pr_res_2199_cpu *cpu, size_t at)
{
    cpu->di = read_word(ram, at);
    cpu->es = read_word(ram, (at + 2u) & MASK);
}

pr_u31_0f4f_status pr_u31_decision_0f4f_cpu(
    uint8_t *ram, size_t size, pr_res_2199_cpu *cpu, unsigned cap,
    pr_u31_0f4f_host host, void *context)
{
    int guard = 0;
    size_t frame, result_slot;

    if (!ram || !cpu || size != PR_RES_2199_RAM_SIZE || cpu->ip != 0x0f4fu ||
        cpu->sp < 0x30u || cpu->sp > 0xfff8u)
        return PR_U31_0F4F_ARGUMENT;

    push(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    arithmetic_flags(cpu, cpu->sp, 2u, 0xffffu, 0x8000u, 1);
    cpu->sp = (uint16_t)(cpu->sp - 2u);
    pr_u31_0f4f_status status = call(ram, size, cpu, cap, host, context, 0x0f55u, 0x17e3u);
    if (status != PR_U31_0F4F_RETURNED) return status;

    push_character(ram, cpu);
    status = call(ram, size, cpu, cap, host, context, 0x0f60u, 0x0b73u);
    if (status != PR_U31_0F4F_RETURNED) return status;
    arithmetic_flags(cpu, (uint8_t)cpu->ax, 0u, 0xffu, 0x80u, 0);
    if ((uint8_t)cpu->ax == 0u) {
        push_character(ram, cpu);
        status = call(ram, size, cpu, cap, host, context, 0x0f6fu, 0x2e03u);
        if (status != PR_U31_0F4F_RETURNED) return status;
        arithmetic_flags(cpu, (uint8_t)cpu->ax, 0u, 0xffu, 0x80u, 0);
        if ((uint8_t)cpu->ax == 0u) {
            load_pointer(ram, cpu, physical(cpu->ss, (uint16_t)(cpu->bp + 6u)));
            load_pointer(ram, cpu, physical(cpu->es, (uint16_t)(cpu->di + 0x108u)));
            const uint8_t action = ram[physical(cpu->es, (uint16_t)(cpu->di + 3u))];
            arithmetic_flags(cpu, action, 0u, 0xffu, 0x80u, 1);
            guard = action != 0u;
        }
    }

    push_character(ram, cpu);
    status = call(ram, size, cpu, cap, host, context,
                  guard ? 0x0f9du : 0x0f8du, guard ? 0x2686u : 0x2637u);
    if (status != PR_U31_0F4F_RETURNED) return status;

    result_slot = physical(cpu->ss, (uint16_t)(cpu->bp - 1u));
    ram[result_slot] = (uint8_t)cpu->ax;
    set_al(cpu, ram[result_slot]);
    cpu->sp = cpu->bp;
    cpu->bp = read_word(ram, physical(cpu->ss, cpu->sp));
    cpu->sp = (uint16_t)(cpu->sp + 2u);
    frame = physical(cpu->ss, cpu->sp);
    cpu->ip = read_word(ram, frame);
    cpu->cs = read_word(ram, (frame + 2u) & MASK);
    cpu->sp = (uint16_t)(cpu->sp + 8u);
    return PR_U31_0F4F_RETURNED;
}

typedef struct {
    pr_bus *bus;
    const pr_u31_0f4f_limits *limits;
    pr_u31_0f4f_diagnostic *diagnostic;
} bus_context;

_Static_assert(sizeof(pr_r00ba_clear_cpu) == sizeof(pr_res_2199_cpu), "CPU layout (17E3)");
_Static_assert(sizeof(pr_system_leaf_cpu) == sizeof(pr_res_2199_cpu), "CPU layout (2686)");

/* Fixed private host: the two former host interfaces run their real models. */
static int bus_host(void *opaque, uint8_t *ram, pr_res_2199_cpu *cpu)
{
    bus_context *context = opaque;
    const size_t frame = physical(cpu->ss, cpu->sp);
    int status;

    context->diagnostic->site = (int)(uint16_t)(read_word(ram, frame) - 5u);
    if (cpu->ip == 0x17e3u) {
        pr_r00ba_clear_cpu state;
        memcpy(&state, cpu, sizeof state);
        status = (int)pr_r00ba_clear_17e3_cpu(context->bus, PR_RES_2199_RAM_SIZE, &state,
                                              context->limits->clear_loopbacks,
                                              context->limits->rect_loopbacks,
                                              &context->diagnostic->clear);
        memcpy(cpu, &state, sizeof state);
        context->diagnostic->status = status;
        return status != PR_R00BA_CLEAR_CPU_OK;
    }
    if (cpu->ip == 0x2686u) {
        pr_system_leaf_cpu state;
        memcpy(&state, cpu, sizeof state);
        status = (int)pr_res_00ba_guard_2686_composed(context->bus, PR_RES_2199_RAM_SIZE, &state);
        memcpy(cpu, &state, sizeof state);
        context->diagnostic->status = status;
        return status != PR_RES_2686_RETURNED;
    }
    return 1;
}

static int window_clear(uint16_t segment)
{
    const size_t base = (size_t)segment << 4u;

    return base + 0xffffu < 0xa0000u || base > 0xaffffu;
}

pr_u31_0f4f_status pr_u31_decision_0f4f_bus_cpu(
    pr_bus *bus, size_t size, pr_res_2199_cpu *cpu,
    const pr_u31_0f4f_limits *limits, pr_u31_0f4f_diagnostic *diagnostic)
{
    pr_u31_0f4f_diagnostic ignored;
    bus_context context;

    if (!diagnostic)
        diagnostic = &ignored;
    memset(diagnostic, 0, sizeof *diagnostic);
    diagnostic->site = -1;
    diagnostic->status = -1;
    if (!bus || !bus->ram || !bus->ega || !cpu || !limits || size != PR_RES_2199_RAM_SIZE ||
        cpu->ip != 0x0f4fu || cpu->sp < 0x018au || cpu->sp > 0xfff8u ||
        !window_clear(cpu->cs) || !window_clear(cpu->ds) || !window_clear(cpu->ss))
        return PR_U31_0F4F_ARGUMENT;
    context = (bus_context){.bus = bus, .limits = limits, .diagnostic = diagnostic};
    return pr_u31_decision_0f4f_cpu(bus->ram, size, cpu, limits->lookup_cap, bus_host, &context);
}
