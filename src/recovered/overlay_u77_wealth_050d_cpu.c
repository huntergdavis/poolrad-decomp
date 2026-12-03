/* GAME.OVR U77 [050D,05BE); docs/re/U77_WEALTH_050D_CPU.md. */
#include "poolrad/recovered/overlay_u77_wealth_050d_cpu.h"
#include "poolrad/recovered/system_strstore_fullstate_0b25.h"

#include <string.h>

#define MASK (PR_RES_1037_RAM_SIZE - 1u)

typedef struct {
    uint8_t *ram;
    size_t size;
    pr_res_1073_cpu *cpu;
    pr_u77_050d_host host;
    void *context;
} wealth_frame;

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & MASK;
}

static uint16_t word_at(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8u));
}

static size_t local(const pr_res_1073_cpu *cpu, int offset)
{
    return physical(cpu->ss, (uint16_t)(cpu->bp + offset));
}

static uint16_t subtract_flags(pr_res_1073_cpu *cpu, uint16_t left, uint16_t right,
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

static uint16_t add_flags(pr_res_1073_cpu *cpu, uint16_t left, uint16_t right)
{
    const uint32_t wide = (uint32_t)left + right;
    const uint16_t result = (uint16_t)wide;

    (void)subtract_flags(cpu, result, 0u, 0xFFFFu, 0x8000u);
    if (wide > 0xFFFFu) cpu->flags |= 0x0001u;
    if (((left ^ right ^ result) & 0x10u) != 0u) cpu->flags |= 0x0010u;
    if (((left ^ result) & (right ^ result) & 0x8000u) != 0u) cpu->flags |= 0x0800u;
    return result;
}

static void push_word(wealth_frame *frame, uint16_t value)
{
    pr_res_1073_cpu *cpu = frame->cpu;
    size_t at;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    frame->ram[at] = (uint8_t)value;
    frame->ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static void push_byte(wealth_frame *frame, uint8_t value)
{
    pr_res_1073_cpu *cpu = frame->cpu;

    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | value);
    push_word(frame, cpu->ax);
}

static void push_local(wealth_frame *frame, unsigned bytes)
{
    pr_res_1073_cpu *cpu = frame->cpu;

    cpu->di = (uint16_t)(cpu->bp - bytes);
    push_word(frame, cpu->ss);
    push_word(frame, cpu->di);
}

static pr_u77_050d_status call_far(wealth_frame *frame, uint16_t site, uint16_t target)
{
    pr_res_1073_cpu *cpu = frame->cpu;
    const uint16_t caller = cpu->cs;
    const uint16_t next = (uint16_t)(site + 5u);
    const size_t at = physical(caller, site);
    uint16_t segment;

    cpu->ip = site;
    if (frame->ram[at] != 0x9Au || word_at(frame->ram, (at + 1u) & MASK) != target)
        return PR_U77_050D_CODE;
    segment = word_at(frame->ram, (at + 3u) & MASK);

    push_word(frame, caller);
    push_word(frame, next);
    cpu->cs = segment;
    cpu->ip = target;

    if (target == 0x0B25u) {
        pr_system_0b25_cpu inner;
        pr_system_0b25_status status;

        _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (StrStore)");
        memcpy(&inner, cpu, sizeof inner);
        status = pr_system_strstore_0b25(frame->ram, frame->size, &inner);
        memcpy(cpu, &inner, sizeof inner);
        if (status != PR_SYSTEM_0B25_RETURNED)
            return PR_U77_050D_CALLEE_STOP;
    } else if (target == 0x1073u) {
        pr_bus bus = {.ram = frame->ram};
        const pr_res_1073_status status = pr_res_00ba_1073_cpu(&bus, frame->size, cpu, NULL, NULL);

        if (status == PR_RES_1073_CODE)
            return PR_U77_050D_CODE;
        if (status == PR_RES_1073_TRANSFER)
            return PR_U77_050D_TRANSFER;
        if (status != PR_RES_1073_OK)
            return PR_U77_050D_CALLEE_STOP;
    } else if (!frame->host || frame->host(frame->context, site, frame->ram, frame->size, cpu)) {
        return PR_U77_050D_HOST_STOP;
    }
    return cpu->cs == caller && cpu->ip == next ? PR_U77_050D_RETURNED : PR_U77_050D_TRANSFER;
}

static uint16_t index_word(const wealth_frame *frame)
{
    const uint8_t index = frame->ram[local(frame->cpu, -2)];

    return (uint16_t)(index | ((index & 0x80u) != 0u ? 0xFF00u : 0u));
}

static uint16_t wealth_word(wealth_frame *frame)
{
    pr_res_1073_cpu *cpu = frame->cpu;
    const size_t at = physical(cpu->ds, 0x5D92u);

    cpu->ax = (uint16_t)(index_word(frame) * 2u);
    cpu->di = word_at(frame->ram, at);
    cpu->es = word_at(frame->ram, (at + 2u) & MASK);
    cpu->di = add_flags(cpu, cpu->di, cpu->ax);
    return word_at(frame->ram, physical(cpu->es, (uint16_t)(cpu->di + 0x88u)));
}

static pr_u77_050d_status print_row(wealth_frame *frame)
{
    pr_res_1073_cpu *cpu = frame->cpu;
    const uint32_t label = (uint32_t)index_word(frame) * 11u;
    pr_u77_050d_status status;

    cpu->ax = (uint16_t)label;
    cpu->dx = (uint16_t)(label >> 16u);
    cpu->di = add_flags(cpu, cpu->ax, 0x0FFAu);
    push_word(frame, cpu->ds);
    push_word(frame, cpu->di);
    push_local(frame, 0x2Bu);
    cpu->ax = 0x28u;
    push_word(frame, cpu->ax);
    status = call_far(frame, 0x0560u, 0x0B25u);
    if (status != PR_U77_050D_RETURNED)
        return status;

    cpu->dx = frame->ram[local(cpu, -0x2B)];
    cpu->ax = subtract_flags(cpu, 20u, cpu->dx, 0xFFFFu, 0x8000u);
    push_word(frame, cpu->ax);
    push_byte(frame, frame->ram[local(cpu, -1)]);
    push_byte(frame, 10u);
    push_local(frame, 0x2Bu);
    status = call_far(frame, 0x057Eu, 0x0626u);
    if (status != PR_U77_050D_RETURNED)
        return status;

    push_byte(frame, 21u);
    push_byte(frame, frame->ram[local(cpu, -1)]);
    push_byte(frame, 10u);
    push_local(frame, 0x12Bu);
    push_word(frame, wealth_word(frame));
    status = call_far(frame, 0x05A4u, 0x1073u);
    if (status != PR_U77_050D_RETURNED)
        return status;
    return call_far(frame, 0x05A9u, 0x0626u);
}

pr_u77_050d_status pr_u77_wealth_050d_cpu(
    uint8_t *ram, size_t size, pr_res_1073_cpu *cpu,
    size_t row_visits, pr_u77_050d_host host, void *context)
{
    wealth_frame frame = {ram, size, cpu, host, context};
    pr_u77_050d_status status;
    size_t at;

    if (!ram || size != PR_RES_1037_RAM_SIZE || !cpu || cpu->ip != 0x050Du)
        return PR_U77_050D_ARGUMENT;

    push_word(&frame, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = subtract_flags(cpu, cpu->sp, 0x12Cu, 0xFFFFu, 0x8000u);
    push_byte(&frame, 12u);
    push_byte(&frame, 7u);
    push_byte(&frame, 26u);
    push_byte(&frame, 14u);
    status = call_far(&frame, 0x0520u, 0x0137u);
    if (status != PR_U77_050D_RETURNED)
        return status;

    ram[local(cpu, -1)] = 7u;
    ram[local(cpu, -2)] = 6u;
    for (;;) {
        uint8_t index;

        if (row_visits == 0u) {
            cpu->ip = 0x0532u;
            return PR_U77_050D_LIMIT;
        }
        --row_visits;
        if (subtract_flags(cpu, wealth_word(&frame), 0u, 0xFFFFu, 0x8000u) != 0u) {
            status = print_row(&frame);
            if (status != PR_U77_050D_RETURNED)
                return status;
            ++ram[local(cpu, -1)];
        }

        index = ram[local(cpu, -2)];
        if (subtract_flags(cpu, index, 0u, 0xFFu, 0x80u) == 0u)
            break;
        /* The preceding CMP clears CF and the decremented byte is nonzero. */
        ram[local(cpu, -2)] = (uint8_t)subtract_flags(cpu, index, 1u, 0xFFu, 0x80u);
    }

    cpu->sp = cpu->bp;
    cpu->bp = word_at(ram, physical(cpu->ss, cpu->sp));
    cpu->sp = (uint16_t)(cpu->sp + 2u);
    at = physical(cpu->ss, cpu->sp);
    cpu->ip = word_at(ram, at);
    cpu->cs = word_at(ram, (at + 2u) & MASK);
    cpu->sp = (uint16_t)(cpu->sp + 4u);
    return PR_U77_050D_RETURNED;
}
