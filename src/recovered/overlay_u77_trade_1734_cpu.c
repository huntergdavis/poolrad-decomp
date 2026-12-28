/* SUPERSEDED for OVL_0077_1734 by src/game/economy/trade_character_item.c; kept for its own tests and audits. */ /* GAME.OVR U77 [1734,17DC); docs/re/U77_TRADE_1734_CPU.md. */
#include "poolrad/recovered/overlay_u77_trade_1734_cpu.h"
#include "poolrad/recovered/overlay_0077_275b_cpu.h"
#include "poolrad/recovered/system_string_leaves_cpu.h"

#include <string.h>

#define MASK (PR_U9E_10E4_RAM_SIZE - 1u)

typedef struct {
    uint8_t *ram;
    size_t size;
    pr_res00ba_cpu *cpu;
    size_t resident_steps;
    pr_u77_1734_host host;
    void *context;
} trade_frame;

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

static size_t local(const pr_res00ba_cpu *cpu, int offset)
{
    return physical(cpu->ss, (uint16_t)(cpu->bp + offset));
}

static uint16_t subtract_flags(pr_res00ba_cpu *cpu, uint16_t left, uint16_t right,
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

static void push_word(trade_frame *frame, uint16_t value)
{
    pr_res00ba_cpu *cpu = frame->cpu;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    put_word(frame->ram, physical(cpu->ss, cpu->sp), value);
}

static void push_local(trade_frame *frame, unsigned bytes)
{
    pr_res00ba_cpu *cpu = frame->cpu;

    cpu->di = (uint16_t)(cpu->bp - bytes);
    push_word(frame, cpu->ss);
    push_word(frame, cpu->di);
}

static void push_pair(trade_frame *frame, int offset)
{
    push_word(frame, word_at(frame->ram, local(frame->cpu, offset + 2)));
    push_word(frame, word_at(frame->ram, local(frame->cpu, offset)));
}

static pr_u77_1734_status call_far(trade_frame *frame, uint16_t site, uint16_t target)
{
    pr_res00ba_cpu *cpu = frame->cpu;
    const uint16_t caller = cpu->cs;
    const uint16_t next = (uint16_t)(site + 5u);
    const size_t at = physical(caller, site);
    uint16_t segment;

    cpu->ip = site;
    if (frame->ram[at] != 0x9Au || word_at(frame->ram, (at + 1u) & MASK) != target)
        return PR_U77_1734_CODE;
    segment = word_at(frame->ram, (at + 3u) & MASK);
    push_word(frame, caller);
    push_word(frame, next);
    cpu->cs = segment;
    cpu->ip = target;

    if (target == 0x0B0Bu) {
        pr_system_leaf_cpu inner;
        pr_system_leaf_status status;

        _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (StrLoad)");
        memcpy(&inner, cpu, sizeof inner);
        status = pr_system_strload_0b0b(frame->ram, frame->size, &inner);
        memcpy(cpu, &inner, sizeof inner);
        if (status != PR_SYSTEM_LEAF_RETURNED)
            return PR_U77_1734_CALLEE_STOP;
    } else if (target == 0x0BB8u) {
        size_t budget = frame->resident_steps;
        const pr_res00ba_status status = pr_res00ba_0bb8_cpu(frame->ram, frame->size, cpu, &budget);

        if (status == PR_RES00BA_TRANSFER)
            return PR_U77_1734_TRANSFER;
        if (status == PR_RES00BA_LIMIT)
            return PR_U77_1734_LIMIT;
        if (status != PR_RES00BA_OK)
            return PR_U77_1734_CALLEE_STOP;
    } else if (!frame->host || frame->host(frame->context, site, frame->ram, frame->size, cpu)) {
        return PR_U77_1734_HOST_STOP;
    }

    return cpu->cs == caller && cpu->ip == next ? PR_U77_1734_RETURNED : PR_U77_1734_TRANSFER;
}

static pr_u77_1734_status call_capacity(trade_frame *frame)
{
    pr_res00ba_cpu *cpu = frame->cpu;
    const uint16_t caller = cpu->cs;
    const size_t at = physical(caller, 0x178Au);
    const uint16_t next = 0x178Du;
    const uint16_t target = 0x275Bu;
    size_t budget = 0;
    pr_ovl0077_275b_status status;

    push_pair(frame, -4);
    push_pair(frame, 6);
    push_word(frame, caller);
    cpu->ip = 0x178Au;
    if (frame->ram[at] != 0xE8u || word_at(frame->ram, (at + 1u) & MASK) != (uint16_t)(target - next))
        return PR_U77_1734_CODE;
    push_word(frame, next);
    cpu->ip = target;

    status = pr_ovl0077_275b_cpu(frame->ram, frame->size, cpu, &budget, NULL);
    if (status == PR_OVL0077_275B_TRANSFER)
        return PR_U77_1734_TRANSFER;
    if (status == PR_OVL0077_275B_LIMIT)
        return PR_U77_1734_LIMIT;
    if (status != PR_OVL0077_275B_RETURNED)
        return PR_U77_1734_CALLEE_STOP;

    return cpu->cs == caller && cpu->ip == next ? PR_U77_1734_RETURNED : PR_U77_1734_TRANSFER;
}

static pr_u77_1734_status load_prompt(trade_frame *frame, unsigned local_bytes,
                                      uint16_t literal, uint16_t site)
{
    push_local(frame, local_bytes);
    frame->cpu->di = literal;
    push_word(frame, frame->cpu->cs);
    push_word(frame, frame->cpu->di);
    return call_far(frame, site, 0x0B0Bu);
}

static pr_u77_1734_status transfer_item(trade_frame *frame)
{
    pr_res00ba_cpu *cpu = frame->cpu;
    pr_u77_1734_status status;

    push_pair(frame, -4);
    push_pair(frame, 6);
    status = call_far(frame, 0x17B3u, 0x15F7u);
    if (status != PR_U77_1734_RETURNED)
        return status;

    push_word(frame, word_at(frame->ram, physical(cpu->ds, 0x5D94u)));
    push_word(frame, word_at(frame->ram, physical(cpu->ds, 0x5D92u)));
    push_pair(frame, 6);
    status = call_far(frame, 0x17C6u, 0x1509u);
    if (status != PR_U77_1734_RETURNED)
        return status;

    push_pair(frame, -4);
    return call_far(frame, 0x17D1u, 0x0BB8u);
}

pr_u77_1734_status pr_u77_trade_1734_cpu(uint8_t *ram, size_t ram_size,
                                        pr_res00ba_cpu *cpu, size_t resident_steps,
                                        pr_u77_1734_host host, void *context)
{
    trade_frame frame = {ram, ram_size, cpu, resident_steps, host, context};
    pr_u77_1734_status status;
    uint16_t ret_sp;

    if (!ram || !cpu || ram_size != PR_U9E_10E4_RAM_SIZE || cpu->ip != 0x1734u ||
        cpu->sp < 0x0030u || cpu->sp > 0xFFF8u)
        return PR_U77_1734_ARGUMENT;

    push_word(&frame, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = subtract_flags(cpu, cpu->sp, 0x16u, 0xFFFFu, 0x8000u);
    cpu->ax = word_at(ram, physical(cpu->ds, 0x471Au));
    cpu->dx = word_at(ram, physical(cpu->ds, 0x471Cu));
    put_word(ram, local(cpu, -4), cpu->ax);
    put_word(ram, local(cpu, -2), cpu->dx);

    status = call_far(&frame, 0x1747u, 0x27D9u);
    if (status != PR_U77_1734_RETURNED)
        return status;
    status = load_prompt(&frame, 0x15u, 0x1718u, 0x1756u);
    if (status != PR_U77_1734_RETURNED)
        return status;

    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 1u);
    push_word(&frame, cpu->ax);
    push_local(&frame, 4);
    status = call_far(&frame, 0x1763u, 0x2C48u);
    if (status != PR_U77_1734_RETURNED)
        return status;

    cpu->ax = (uint16_t)(word_at(ram, local(cpu, -4)) | word_at(ram, local(cpu, -2)));
    (void)subtract_flags(cpu, cpu->ax, 0u, 0xFFFFu, 0x8000u);
    if (cpu->ax != 0u) {
        cpu->ax = word_at(ram, local(cpu, -4));
        cpu->dx = word_at(ram, local(cpu, -2));
        put_word(ram, physical(cpu->ds, 0x471Au), cpu->ax);
        put_word(ram, physical(cpu->ds, 0x471Cu), cpu->dx);

        status = call_capacity(&frame);
        if (status != PR_U77_1734_RETURNED)
            return status;
        (void)subtract_flags(cpu, (uint8_t)cpu->ax, 0u, 0xFFu, 0x80u);
        if ((uint8_t)cpu->ax != 0u) {
            status = load_prompt(&frame, 0x0Fu, 0x1729u, 0x179Bu);
            if (status == PR_U77_1734_RETURNED)
                status = call_far(&frame, 0x17A0u, 0x1693u);
        } else {
            status = transfer_item(&frame);
        }
        if (status != PR_U77_1734_RETURNED)
            return status;
    }

    ret_sp = (uint16_t)(cpu->bp + 2u);
    cpu->bp = word_at(ram, local(cpu, 0));
    cpu->ip = word_at(ram, physical(cpu->ss, ret_sp));
    cpu->cs = word_at(ram, physical(cpu->ss, (uint16_t)(ret_sp + 2u)));
    cpu->sp = (uint16_t)(ret_sp + 8u);
    return PR_U77_1734_RETURNED;
}
