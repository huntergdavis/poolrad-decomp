/* SUPERSEDED for OVL_007D_0871 by src/game/party/run_party_heal_pass_at_counter_threshold.c; kept for its own tests and audits. */ /* GAME.OVR U7D [0871,0917); docs/re/U7D_HEAL_0871_CPU.md. */
#include "poolrad/recovered/overlay_u7d_heal_0871_cpu.h"
#include "poolrad/recovered/resident_a40_delay_029c_cpu.h"
#include "poolrad/recovered/system_string_leaves_cpu.h"

#include <string.h>

#define MASK (PR_R0709_DELAY_CPU_RAM_SIZE - 1u)

typedef struct {
    uint8_t *ram;
    size_t size;
    pr_u7d_0871_cpu *cpu;
    uint64_t delay_loopbacks;
    pr_u7d_0871_host host;
    void *context;
} heal_frame;

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & MASK;
}

static uint16_t word_at(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8u));
}

static void put_word(uint8_t *ram, size_t at, uint16_t value)
{
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static size_t local(const pr_u7d_0871_cpu *cpu, int offset)
{
    return physical(cpu->ss, (uint16_t)(cpu->bp + offset));
}

static uint16_t subtract_flags(pr_u7d_0871_cpu *cpu, uint16_t left, uint16_t right,
                               uint16_t mask, uint16_t sign)
{
    const uint16_t result = (uint16_t)((left - right) & mask);
    uint16_t flags = (uint16_t)(cpu->flags & ~0x08D5u);
    uint8_t parity = (uint8_t)result;

    parity ^= (uint8_t)(parity >> 4u);
    parity ^= (uint8_t)(parity >> 2u);
    parity ^= (uint8_t)(parity >> 1u);
    if ((parity & 1u) == 0u) flags |= 0x0004u;
    if (left < right) flags |= 0x0001u;
    if (((left ^ right ^ result) & 0x10u) != 0u) flags |= 0x0010u;
    if (result == 0u) flags |= 0x0040u;
    if ((result & sign) != 0u) flags |= 0x0080u;
    if (((left ^ right) & (left ^ result) & sign) != 0u) flags |= 0x0800u;
    cpu->flags = flags;
    return result;
}

static void push_word(heal_frame *frame, uint16_t value)
{
    pr_u7d_0871_cpu *cpu = frame->cpu;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    put_word(frame->ram, physical(cpu->ss, cpu->sp), value);
}

static void push_byte(heal_frame *frame, uint8_t value)
{
    frame->cpu->ax = (uint16_t)((frame->cpu->ax & 0xFF00u) | value);
    push_word(frame, frame->cpu->ax);
}

static pr_u7d_0871_status call_host(heal_frame *frame, uint16_t site)
{
    if (!frame->host || frame->host(frame->context, site, frame->ram, frame->size, frame->cpu))
        return PR_U7D_0871_HOST_STOP;
    return PR_U7D_0871_RETURNED;
}

static pr_u7d_0871_status call_leaf(heal_frame *frame, uint16_t site, uint16_t target)
{
    pr_u7d_0871_cpu *cpu = frame->cpu;

    if (target == 0x0B0Bu) {
        pr_system_leaf_cpu inner;
        pr_system_leaf_status status;

        _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (StrLoad)");
        memcpy(&inner, cpu, sizeof inner);
        status = pr_system_strload_0b0b(frame->ram, frame->size, &inner);
        memcpy(cpu, &inner, sizeof inner);
        return status == PR_SYSTEM_LEAF_RETURNED ? PR_U7D_0871_RETURNED : PR_U7D_0871_CALLEE_STOP;
    }
    if (target == 0x0DBEu) {
        int inner_status;
        const pr_r0709_delay_cpu_status status =
            pr_r0709_delay_wrapper_0dbe_cpu(frame->ram, frame->size, cpu,
                                           frame->delay_loopbacks, &inner_status);

        if (status == PR_R0709_DELAY_CPU_CODE)
            return PR_U7D_0871_CODE;
        if (status == PR_R0709_DELAY_CPU_TRANSFER)
            return PR_U7D_0871_TRANSFER;
        if (inner_status == PR_A40_DELAY_CPU_LIMIT)
            return PR_U7D_0871_LIMIT;
        return status == PR_R0709_DELAY_CPU_OK ? PR_U7D_0871_RETURNED : PR_U7D_0871_CALLEE_STOP;
    }
    return call_host(frame, site);
}

static pr_u7d_0871_status call_far(heal_frame *frame, uint16_t site, uint16_t target)
{
    pr_u7d_0871_cpu *cpu = frame->cpu;
    const uint16_t caller = cpu->cs;
    const uint16_t next = (uint16_t)(site + 5u);
    const size_t at = physical(caller, site);
    pr_u7d_0871_status status;
    uint16_t segment;

    cpu->ip = site;
    if (frame->ram[at] != 0x9Au || word_at(frame->ram, (at + 1u) & MASK) != target)
        return PR_U7D_0871_CODE;
    segment = word_at(frame->ram, (at + 3u) & MASK);
    push_word(frame, caller);
    push_word(frame, next);
    cpu->cs = segment;
    cpu->ip = target;
    status = call_leaf(frame, site, target);
    if (status != PR_U7D_0871_RETURNED)
        return status;
    return cpu->cs == caller && cpu->ip == next ? PR_U7D_0871_RETURNED : PR_U7D_0871_TRANSFER;
}

static pr_u7d_0871_status redraw_rest_time(heal_frame *frame)
{
    pr_u7d_0871_cpu *cpu = frame->cpu;
    const uint16_t caller = cpu->cs;
    const size_t at = physical(caller, 0x08D1u);
    pr_u7d_0871_status status;

    push_byte(frame, 0);
    push_word(frame, caller);
    cpu->ip = 0x08D1u;
    if (frame->ram[at] != 0xE8u || word_at(frame->ram, (at + 1u) & MASK) != 0xFD1Cu)
        return PR_U7D_0871_CODE;
    push_word(frame, 0x08D4u);
    cpu->ip = 0x05F0u;
    status = call_host(frame, 0x08D1u);
    if (status != PR_U7D_0871_RETURNED)
        return status;
    return cpu->cs == caller && cpu->ip == 0x08D4u ? PR_U7D_0871_RETURNED : PR_U7D_0871_TRANSFER;
}

static pr_u7d_0871_status heal_members(heal_frame *frame, size_t member_limit)
{
    pr_u7d_0871_cpu *cpu = frame->cpu;
    uint8_t *ram = frame->ram;

    ram[local(cpu, -1)] = 0;
    cpu->ax = word_at(ram, physical(cpu->ds, 0x5D96u));
    cpu->dx = word_at(ram, physical(cpu->ds, 0x5D98u));
    for (;;) {
        size_t member;
        pr_u7d_0871_status status;

        put_word(ram, local(cpu, -5), cpu->ax);
        put_word(ram, local(cpu, -3), cpu->dx);
        cpu->ax = (uint16_t)(word_at(ram, local(cpu, -5)) | word_at(ram, local(cpu, -3)));
        (void)subtract_flags(cpu, cpu->ax, 0u, 0xFFFFu, 0x8000u);
        if (cpu->ax == 0u)
            return PR_U7D_0871_RETURNED;
        if (member_limit == 0u) {
            cpu->ip = 0x089Fu;
            return PR_U7D_0871_LIMIT;
        }
        --member_limit;

        push_word(frame, word_at(ram, local(cpu, -3)));
        push_word(frame, word_at(ram, local(cpu, -5)));
        push_byte(frame, 1);
        push_byte(frame, 0);
        status = call_far(frame, 0x08ABu, 0x0089u);
        if (status != PR_U7D_0871_RETURNED)
            return status;

        (void)subtract_flags(cpu, (uint8_t)cpu->ax, 0u, 0xFFu, 0x80u);
        if ((uint8_t)cpu->ax != 0u)
            ram[local(cpu, -1)] = 1;

        member = local(cpu, -5);
        cpu->di = word_at(ram, member);
        cpu->es = word_at(ram, (member + 2u) & MASK);
        cpu->ax = word_at(ram, physical(cpu->es, (uint16_t)(cpu->di + 0x0104u)));
        cpu->dx = word_at(ram, physical(cpu->es, (uint16_t)(cpu->di + 0x0106u)));
    }
}

static pr_u7d_0871_status finish_healing(heal_frame *frame)
{
    pr_u7d_0871_cpu *cpu = frame->cpu;
    pr_u7d_0871_status status = redraw_rest_time(frame);
    uint8_t healed;

    if (status != PR_U7D_0871_RETURNED)
        return status;
    push_byte(frame, 1);
    push_byte(frame, 0x13);
    push_byte(frame, 0x0A);
    cpu->di = (uint16_t)(cpu->bp - 0x1Fu);
    push_word(frame, cpu->ss);
    push_word(frame, cpu->di);
    cpu->di = 0x0857u;
    push_word(frame, cpu->cs);
    push_word(frame, cpu->di);
    status = call_far(frame, 0x08E7u, 0x0B0Bu);
    if (status != PR_U7D_0871_RETURNED)
        return status;
    status = call_far(frame, 0x08ECu, 0x0626u);
    if (status != PR_U7D_0871_RETURNED)
        return status;

    healed = frame->ram[local(cpu, -1)];
    (void)subtract_flags(cpu, healed, 0u, 0xFFu, 0x80u);
    if (healed != 0u) {
        push_word(frame, word_at(frame->ram, physical(cpu->ds, 0x5D94u)));
        push_word(frame, word_at(frame->ram, physical(cpu->ds, 0x5D92u)));
        status = call_far(frame, 0x08FFu, 0x0767u);
        if (status != PR_U7D_0871_RETURNED)
            return status;
    }

    status = call_far(frame, 0x0904u, 0x0DBEu);
    if (status != PR_U7D_0871_RETURNED)
        return status;
    status = call_far(frame, 0x0909u, 0x17E3u);
    if (status != PR_U7D_0871_RETURNED)
        return status;

    cpu->ax = subtract_flags(cpu, 0u, 0u, 0xFFFFu, 0x8000u);
    put_word(frame->ram, physical(cpu->ds, 0x6DD8u), cpu->ax);
    return PR_U7D_0871_RETURNED;
}

pr_u7d_0871_status pr_u7d_heal_0871_cpu(uint8_t *ram, size_t ram_size,
                                       pr_u7d_0871_cpu *cpu, size_t member_limit,
                                       uint64_t delay_loopbacks,
                                       pr_u7d_0871_host host, void *context)
{
    heal_frame frame = {ram, ram_size, cpu, delay_loopbacks, host, context};
    size_t counter;
    uint16_t ticks, ret_sp;

    if (!ram || ram_size != PR_R0709_DELAY_CPU_RAM_SIZE || !cpu ||
        cpu->ip != 0x0871u || cpu->sp < 0x0080u || cpu->sp > 0xFFFCu)
        return PR_U7D_0871_ARGUMENT;

    push_word(&frame, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = subtract_flags(cpu, cpu->sp, 0x20u, 0xFFFFu, 0x8000u);
    counter = physical(cpu->ds, 0x6DD8u);
    ticks = (uint16_t)(word_at(ram, counter) + 1u);
    put_word(ram, counter, ticks);
    (void)subtract_flags(cpu, ticks, 0x0120u, 0xFFFFu, 0x8000u);
    if (ticks >= 0x0120u) {
        pr_u7d_0871_status status = heal_members(&frame, member_limit);

        if (status != PR_U7D_0871_RETURNED)
            return status;
        status = finish_healing(&frame);
        if (status != PR_U7D_0871_RETURNED)
            return status;
    }

    ret_sp = (uint16_t)(cpu->bp + 2u);
    cpu->bp = word_at(ram, local(cpu, 0));
    cpu->ip = word_at(ram, physical(cpu->ss, ret_sp));
    cpu->cs = word_at(ram, physical(cpu->ss, (uint16_t)(ret_sp + 2u)));
    cpu->sp = (uint16_t)(ret_sp + 4u);
    return PR_U7D_0871_RETURNED;
}
