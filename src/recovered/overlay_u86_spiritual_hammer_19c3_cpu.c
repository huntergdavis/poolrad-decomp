/* SUPERSEDED for OVL_0086_19C3 by src/game/spells/spiritual_hammer_spell_wrapper.c; kept for its own tests and audits. */ /* GAME.OVR U86 [19C3,1A09); docs/re/U86_SPIRITUAL_HAMMER_19C3_CPU.md. */
#include "poolrad/recovered/overlay_u86_spiritual_hammer_19c3_cpu.h"

#define MASK (PR_SYSTEM_LEAF_RAM_SIZE - 1u)

typedef struct {
    uint8_t *ram;
    size_t size;
    pr_u86_19c3_cpu *cpu;
    pr_u86_19c3_host host;
    void *context;
} hammer_frame;

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & MASK;
}

static uint16_t word_at(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8u));
}

static uint16_t subtract_flags(pr_u86_19c3_cpu *cpu, uint16_t left, uint16_t right,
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

static void push_word(hammer_frame *frame, uint16_t value)
{
    pr_u86_19c3_cpu *cpu = frame->cpu;
    size_t at;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    frame->ram[at] = (uint8_t)value;
    frame->ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static uint16_t pop_word(hammer_frame *frame)
{
    pr_u86_19c3_cpu *cpu = frame->cpu;
    const uint16_t value = word_at(frame->ram, physical(cpu->ss, cpu->sp));

    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}

static void push_byte(hammer_frame *frame, uint8_t value)
{
    pr_u86_19c3_cpu *cpu = frame->cpu;

    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | value);
    push_word(frame, cpu->ax);
}

static pr_u86_19c3_status call_host(hammer_frame *frame, uint16_t site,
                                     uint16_t caller, uint16_t next)
{
    pr_u86_19c3_cpu *cpu = frame->cpu;

    if (!frame->host || frame->host(frame->context, site, frame->ram, frame->size, cpu))
        return PR_U86_19C3_HOST_STOP;
    return cpu->cs == caller && cpu->ip == next ? PR_U86_19C3_RETURNED : PR_U86_19C3_TRANSFER;
}

static pr_u86_19c3_status call_far(hammer_frame *frame, uint16_t site, uint16_t target)
{
    pr_u86_19c3_cpu *cpu = frame->cpu;
    const uint16_t caller = cpu->cs;
    const uint16_t next = (uint16_t)(site + 5u);
    const size_t at = physical(caller, site);
    uint16_t segment;

    cpu->ip = site;
    if (frame->ram[at] != 0x9Au || word_at(frame->ram, (at + 1u) & MASK) != target)
        return PR_U86_19C3_CODE;
    segment = word_at(frame->ram, (at + 3u) & MASK);
    push_word(frame, caller);
    push_word(frame, next);
    cpu->cs = segment;
    cpu->ip = target;
    if (target != 0x0B0Bu)
        return call_host(frame, site, caller, next);

    if (pr_system_strload_0b0b(frame->ram, frame->size, cpu) != PR_SYSTEM_LEAF_RETURNED)
        return PR_U86_19C3_CALLEE_STOP;
    return cpu->cs == caller && cpu->ip == next ? PR_U86_19C3_RETURNED : PR_U86_19C3_TRANSFER;
}

static pr_u86_19c3_status select_targets(hammer_frame *frame)
{
    pr_u86_19c3_cpu *cpu = frame->cpu;
    const uint16_t caller = cpu->cs;
    size_t at;
    pr_u86_19c3_status status;

    push_byte(frame, frame->ram[physical(cpu->ds, 0x681Bu)]);
    push_byte(frame, 0);
    push_byte(frame, 1);
    push_byte(frame, 0);
    push_byte(frame, 0);
    cpu->di = (uint16_t)(cpu->bp - 1u);
    push_word(frame, cpu->ss);
    push_word(frame, cpu->di);
    cpu->di = 0x19C2u;
    push_word(frame, cpu->cs);
    push_word(frame, cpu->di);

    status = call_far(frame, 0x19E3u, 0x0B0Bu);
    if (status != PR_U86_19C3_RETURNED)
        return status;

    push_word(frame, caller);
    cpu->ip = 0x19E9u;
    at = physical(caller, cpu->ip);
    if (frame->ram[at] != 0xE8u || word_at(frame->ram, (at + 1u) & MASK) != 0xEED7u)
        return PR_U86_19C3_CODE;
    push_word(frame, 0x19ECu);
    cpu->ip = 0x08C3u;
    return call_host(frame, 0x19E9u, caller, 0x19ECu);
}

static pr_u86_19c3_status dispatch_effect(hammer_frame *frame)
{
    pr_u86_19c3_cpu *cpu = frame->cpu;

    push_byte(frame, 0x17u);
    push_word(frame, word_at(frame->ram, physical(cpu->ds, 0x6C97u)));
    push_word(frame, word_at(frame->ram, physical(cpu->ds, 0x6C95u)));
    cpu->ax = 0;
    cpu->dx = subtract_flags(cpu, 0u, 0u, 0xFFFFu, 0x8000u);
    push_word(frame, cpu->dx);
    push_word(frame, cpu->ax);
    push_byte(frame, 0);
    return call_far(frame, 0x1A00u, 0x0025u);
}

pr_u86_19c3_status pr_u86_spiritual_hammer_19c3_cpu(
    uint8_t *ram, size_t ram_size, pr_u86_19c3_cpu *cpu,
    pr_u86_19c3_host host, void *context)
{
    hammer_frame frame = {ram, ram_size, cpu, host, context};
    pr_u86_19c3_status status;
    uint16_t ret_ip, ret_cs;

    if (!ram || ram_size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu ||
        cpu->ip != 0x19C3u || cpu->sp < 0x001Au || cpu->sp > 0xFFFCu)
        return PR_U86_19C3_ARGUMENT;

    push_word(&frame, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = subtract_flags(cpu, cpu->sp, 2u, 0xFFFFu, 0x8000u);
    status = select_targets(&frame);
    if (status != PR_U86_19C3_RETURNED)
        return status;
    status = dispatch_effect(&frame);
    if (status != PR_U86_19C3_RETURNED)
        return status;

    cpu->sp = cpu->bp;
    cpu->bp = pop_word(&frame);
    ret_ip = pop_word(&frame);
    ret_cs = pop_word(&frame);
    cpu->ip = ret_ip;
    cpu->cs = ret_cs;
    return PR_U86_19C3_RETURNED;
}
