/* SUPERSEDED for OVL_001E_0013 by overlay_u1e_handler_0013_dos16.c; kept for its own tests and audits. */ /* GAME.OVR U1E [0013,0076); docs/re/U1E_CURE_CONFIRM_0013_CPU.md. */
#include "poolrad/recovered/overlay_u1e_cure_confirm_0013_cpu.h"
#include "poolrad/recovered/system_string_leaves_cpu.h"
#include "poolrad/recovered/system_strstore_fullstate_0b25.h"

#include <string.h>

#define MASK (PR_SYSTEM_LEAF_RAM_SIZE - 1u)

typedef struct {
    uint8_t *ram;
    size_t size;
    pr_system_leaf_cpu *cpu;
    pr_u1e_confirm_host host;
    void *context;
} confirm_frame;

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & MASK;
}

static uint16_t word_at(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8u));
}

static size_t local(const pr_system_leaf_cpu *cpu, int distance)
{
    return physical(cpu->ss, (uint16_t)(cpu->bp + distance));
}

static void push_word(confirm_frame *frame, uint16_t word)
{
    pr_system_leaf_cpu *cpu = frame->cpu;
    size_t at;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    frame->ram[at] = (uint8_t)word;
    frame->ram[(at + 1u) & MASK] = (uint8_t)(word >> 8u);
}

static void set_al(pr_system_leaf_cpu *cpu, uint8_t byte)
{
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | byte);
}

static void push_byte(confirm_frame *frame, uint8_t byte)
{
    set_al(frame->cpu, byte);
    push_word(frame, frame->cpu->ax);
}

static void push_pointer(confirm_frame *frame, uint16_t segment, uint16_t offset)
{
    frame->cpu->di = offset;
    push_word(frame, segment);
    push_word(frame, offset);
}

static void allocate_locals(pr_system_leaf_cpu *cpu)
{
    const uint16_t old = cpu->sp;
    const uint16_t bytes = 0x114u;
    const uint16_t result = (uint16_t)(old - bytes);
    uint8_t parity = (uint8_t)result;
    uint16_t flags = (uint16_t)(cpu->flags & ~0x08D5u);

    parity ^= (uint8_t)(parity >> 4u);
    parity ^= (uint8_t)(parity >> 2u);
    parity ^= (uint8_t)(parity >> 1u);
    if ((parity & 1u) == 0u) flags |= 0x0004u;
    if (old < bytes) flags |= 0x0001u;
    if (((old ^ bytes ^ result) & 0x10u) != 0u) flags |= 0x0010u;
    if (result == 0u) flags |= 0x0040u;
    if ((result & 0x8000u) != 0u) flags |= 0x0080u;
    if (((old ^ bytes) & (old ^ result) & 0x8000u) != 0u) flags |= 0x0800u;
    cpu->sp = result;
    cpu->flags = flags;
}

static pr_u1e_confirm_status call_target(confirm_frame *frame, uint16_t site,
                                         uint16_t target)
{
    pr_system_leaf_cpu *cpu = frame->cpu;
    const uint16_t caller = cpu->cs;
    const uint16_t next = (uint16_t)(site + 5u);
    const size_t at = physical(caller, site);
    uint16_t segment;

    cpu->ip = site;
    if (frame->ram[at] != 0x9Au || word_at(frame->ram, (at + 1u) & MASK) != target)
        return PR_U1E_CONFIRM_CODE;

    segment = word_at(frame->ram, (at + 3u) & MASK);
    push_word(frame, caller);
    push_word(frame, next);
    cpu->cs = segment;
    cpu->ip = target;

    if (target == 0x0B25u) {
        pr_system_0b25_cpu inner;

        _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (StrStore)");
        memcpy(&inner, cpu, sizeof inner);
        (void)pr_system_strstore_0b25(frame->ram, frame->size, &inner);
        memcpy(cpu, &inner, sizeof inner);
    } else if (target == 0x0B0Bu) {
        (void)pr_system_strload_0b0b(frame->ram, frame->size, cpu);
    } else if (!frame->host || frame->host(frame->context, site, frame->ram, frame->size, cpu)) {
        return PR_U1E_CONFIRM_HOST_STOP;
    }

    return cpu->cs == caller && cpu->ip == next ? PR_U1E_CONFIRM_RETURNED : PR_U1E_CONFIRM_TRANSFER;
}

pr_u1e_confirm_status pr_u1e_cure_confirm_0013_cpu(
    uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu,
    pr_u1e_confirm_host host, void *context)
{
    confirm_frame frame = {ram, size, cpu, host, context};
    pr_u1e_confirm_status status;
    size_t at;

    if (!ram || size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu || cpu->ip != 0x0013u)
        return PR_U1E_CONFIRM_ARGUMENT;

    push_word(&frame, cpu->bp);
    cpu->bp = cpu->sp;
    allocate_locals(cpu);

    at = local(cpu, 6);
    cpu->di = word_at(ram, at);
    cpu->es = word_at(ram, (at + 2u) & MASK);
    push_pointer(&frame, cpu->es, cpu->di);
    push_pointer(&frame, cpu->ss, (uint16_t)(cpu->bp - 0x101u));
    cpu->ax = 0x00FFu;
    push_word(&frame, cpu->ax);
    status = call_target(&frame, 0x0029u, 0x0B25u);
    if (status != PR_U1E_CONFIRM_RETURNED)
        return status;

    push_word(&frame, word_at(ram, physical(cpu->ds, 0x5D94u)));
    push_word(&frame, word_at(ram, physical(cpu->ds, 0x5D92u)));
    push_pointer(&frame, cpu->ss, (uint16_t)(cpu->bp - 0x101u));
    push_byte(&frame, 0u);
    push_byte(&frame, 0u);
    status = call_target(&frame, 0x0042u, 0x16ECu);
    if (status != PR_U1E_CONFIRM_RETURNED)
        return status;

    push_pointer(&frame, cpu->ss, (uint16_t)(cpu->bp - 0x114u));
    push_pointer(&frame, cpu->cs, 0u);
    status = call_target(&frame, 0x0052u, 0x0B0Bu);
    if (status != PR_U1E_CONFIRM_RETURNED)
        return status;
    push_byte(&frame, 0x0Du);
    push_byte(&frame, 0x0Au);
    push_byte(&frame, 0x0Fu);
    status = call_target(&frame, 0x0060u, 0x0039u);
    if (status != PR_U1E_CONFIRM_RETURNED)
        return status;

    ram[local(cpu, -1)] = (uint8_t)cpu->ax;
    status = call_target(&frame, 0x0068u, 0x17E3u);
    if (status != PR_U1E_CONFIRM_RETURNED)
        return status;
    set_al(cpu, ram[local(cpu, -1)]);

    cpu->sp = cpu->bp;
    cpu->bp = word_at(ram, physical(cpu->ss, cpu->sp));
    cpu->sp = (uint16_t)(cpu->sp + 2u);
    at = physical(cpu->ss, cpu->sp);
    cpu->ip = word_at(ram, at);
    cpu->cs = word_at(ram, (at + 2u) & MASK);
    cpu->sp = (uint16_t)(cpu->sp + 8u);
    return PR_U1E_CONFIRM_RETURNED;
}
