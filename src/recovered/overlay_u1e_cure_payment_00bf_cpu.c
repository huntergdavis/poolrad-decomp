/* GAME.OVR U1E [00BF,022C); docs/re/U1E_CURE_PAYMENT_00BF_CPU.md. */
#include "poolrad/recovered/overlay_u1e_cure_payment_00bf_cpu.h"
#include "poolrad/recovered/overlay_u77_weighted_28be_cpu.h"
#include "poolrad/recovered/overlay_u7f_div5_leaves_cpu.h"
#include "poolrad/recovered/overlay_u7f_weighted_00a8_cpu.h"
#include "poolrad/recovered/resident_00ba_word_string_1073_cpu.h"
#include "poolrad/recovered/system_string_leaves_cpu.h"
#include "poolrad/recovered/system_strstore_fullstate_0b25.h"

#include <string.h>

#define MASK (PR_SYSTEM_LEAF_RAM_SIZE - 1u)

typedef struct {
    uint8_t *ram;
    size_t size;
    pr_system_leaf_cpu *cpu;
    const pr_u1e_payment_io *io;
} payment_frame;

typedef union {
    pr_res_1073_cpu formatter;
    pr_u77_28be_cpu member;
    pr_u7f_00a8_cpu party;
} payment_callee_cpu;

_Static_assert(sizeof(payment_callee_cpu) == sizeof(pr_system_leaf_cpu), "CPU layout");
_Static_assert((int)PR_U77_28BE_CPU_OK == (int)PR_RES_1073_OK &&
               (int)PR_U7F_00A8_OK == (int)PR_RES_1073_OK &&
               (int)PR_U77_28BE_CPU_CODE == (int)PR_RES_1073_CODE &&
               (int)PR_U7F_00A8_CODE == (int)PR_RES_1073_CODE &&
               (int)PR_U77_28BE_CPU_TRANSFER == (int)PR_RES_1073_TRANSFER &&
               (int)PR_U7F_00A8_TRANSFER == (int)PR_RES_1073_TRANSFER,
               "Formatter and balance status mapping");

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

static size_t local(const pr_system_leaf_cpu *cpu, int offset)
{
    return physical(cpu->ss, (uint16_t)(cpu->bp + offset));
}

static uint16_t subtract_flags(pr_system_leaf_cpu *cpu, uint16_t left, uint16_t right,
                               unsigned borrow, uint16_t mask, uint16_t sign)
{
    const uint16_t result = (uint16_t)((left - right - borrow) & mask);
    uint16_t flags = (uint16_t)(cpu->flags & ~0x08D5u);
    uint8_t parity = (uint8_t)result;

    parity ^= (uint8_t)(parity >> 4u);
    parity ^= (uint8_t)(parity >> 2u);
    parity ^= (uint8_t)(parity >> 1u);
    if ((parity & 1u) == 0u) flags |= 0x0004u;
    if ((unsigned)left < (unsigned)right + borrow) flags |= 0x0001u;
    if (((left ^ right ^ result) & 0x10u) != 0u) flags |= 0x0010u;
    if (result == 0u) flags |= 0x0040u;
    if ((result & sign) != 0u) flags |= 0x0080u;
    if (((left ^ right) & (left ^ result) & sign) != 0u) flags |= 0x0800u;
    cpu->flags = flags;
    return result;
}

static uint16_t sub_word(pr_system_leaf_cpu *cpu, uint16_t left, uint16_t right,
                         unsigned borrow)
{
    return subtract_flags(cpu, left, right, borrow, 0xFFFFu, 0x8000u);
}

static int confirmed(payment_frame *frame)
{
    pr_system_leaf_cpu *cpu = frame->cpu;

    return subtract_flags(cpu, frame->ram[local(cpu, -0x102)], 0x59u, 0u, 0xFFu, 0x80u) == 0u;
}

static void push_word(payment_frame *frame, uint16_t value)
{
    pr_system_leaf_cpu *cpu = frame->cpu;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    put_word(frame->ram, physical(cpu->ss, cpu->sp), value);
}

static void set_al(pr_system_leaf_cpu *cpu, uint8_t value)
{
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | value);
}

static void push_byte(payment_frame *frame, uint8_t value)
{
    set_al(frame->cpu, value);
    push_word(frame, frame->cpu->ax);
}

static void push_pointer(payment_frame *frame, uint16_t segment, uint16_t offset)
{
    frame->cpu->di = offset;
    push_word(frame, segment);
    push_word(frame, offset);
}

static void push_local(payment_frame *frame, unsigned distance)
{
    push_pointer(frame, frame->cpu->ss, (uint16_t)(frame->cpu->bp - distance));
}

static void push_member(payment_frame *frame)
{
    const uint16_t ds = frame->cpu->ds;

    push_word(frame, word_at(frame->ram, physical(ds, 0x5D94u)));
    push_word(frame, word_at(frame->ram, physical(ds, 0x5D92u)));
}

static pr_u1e_payment_status call_setter(payment_frame *frame)
{
    pr_bus bus = {.ram = frame->ram};
    pr_u7f_div5_cpu inner;
    size_t steps = frame->io->setter_steps;
    pr_u7f_div5_cpu_status status;

    _Static_assert(sizeof(inner) == sizeof(*frame->cpu), "CPU layout (setter)");
    memcpy(&inner, frame->cpu, sizeof inner);
    if (inner.ip == 0x0130u)
        status = pr_u7f_div5_0130_cpu(&bus, frame->size, &inner, &steps);
    else
        status = pr_u7f_div5_0185_cpu(&bus, frame->size, &inner, &steps);
    memcpy(frame->cpu, &inner, sizeof inner);
    switch (status) {
    case PR_U7F_DIV5_CPU_RETURNED: return PR_U1E_PAYMENT_RETURNED;
    case PR_U7F_DIV5_CPU_LIMIT: return PR_U1E_PAYMENT_LIMIT;
    case PR_U7F_DIV5_CPU_TRANSFER: return PR_U1E_PAYMENT_TRANSFER;
    default: return PR_U1E_PAYMENT_CALLEE_STOP;
    }
}

static pr_u1e_payment_status call_formatter_or_balance(payment_frame *frame)
{
    pr_bus bus = {.ram = frame->ram};
    payment_callee_cpu inner;
    int status;

    memcpy(&inner, frame->cpu, sizeof inner);
    switch (frame->cpu->ip) {
    case 0x1073u:
        status = (int)pr_res_00ba_1073_cpu(&bus, frame->size, &inner.formatter, NULL, NULL);
        break;
    case 0x28BEu:
        status = (int)pr_u77_weighted_28be_cpu(frame->ram, frame->size, &inner.member, NULL);
        break;
    default:
        status = (int)pr_u7f_weighted_00a8_cpu(frame->ram, frame->size, &inner.party, NULL);
        break;
    }
    memcpy(frame->cpu, &inner, sizeof inner);
    switch (status) {
    case PR_RES_1073_OK: return PR_U1E_PAYMENT_RETURNED;
    case PR_RES_1073_CODE: return PR_U1E_PAYMENT_CODE;
    case PR_RES_1073_TRANSFER: return PR_U1E_PAYMENT_TRANSFER;
    default: return PR_U1E_PAYMENT_CALLEE_STOP;
    }
}

static pr_u1e_payment_status call_target(payment_frame *frame, uint16_t site,
                                         uint16_t target, uint16_t entry)
{
    pr_system_leaf_cpu *cpu = frame->cpu;
    const uint16_t caller = cpu->cs;
    const uint16_t next = (uint16_t)(site + 5u);
    const size_t at = physical(caller, site);
    uint16_t segment;
    pr_u1e_payment_status status = PR_U1E_PAYMENT_RETURNED;

    cpu->ip = site;
    if (frame->ram[at] != 0x9Au || word_at(frame->ram, (at + 1u) & MASK) != target)
        return PR_U1E_PAYMENT_CODE;
    segment = word_at(frame->ram, (at + 3u) & MASK);
    if (entry != 0u) {
        const size_t stub = physical(segment, target);
        if (frame->ram[stub] != 0xEAu || word_at(frame->ram, (stub + 1u) & MASK) != entry)
            return PR_U1E_PAYMENT_CODE;
        segment = word_at(frame->ram, (stub + 3u) & MASK);
        target = entry;
    }
    push_word(frame, caller);
    push_word(frame, next);
    cpu->cs = segment;
    cpu->ip = target;

    switch (target) {
    case 0x0B25u: {
        pr_system_0b25_cpu inner;
        _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (StrStore)");
        memcpy(&inner, cpu, sizeof inner);
        (void)pr_system_strstore_0b25(frame->ram, frame->size, &inner);
        memcpy(cpu, &inner, sizeof inner);
        break;
    }
    case 0x0B0Bu:
        (void)pr_system_strload_0b0b(frame->ram, frame->size, cpu);
        break;
    case 0x0B98u:
        (void)pr_system_strcat_0b98(frame->ram, frame->size, cpu);
        break;
    case 0x1073u:
    case 0x28BEu:
    case 0x00A8u:
        status = call_formatter_or_balance(frame);
        break;
    case 0x0130u:
    case 0x0185u:
        status = call_setter(frame);
        break;
    default:
        if (!frame->io->host || frame->io->host(frame->io->context, site, frame->ram, frame->size, cpu))
            return PR_U1E_PAYMENT_HOST_STOP;
        break;
    }
    if (status != PR_U1E_PAYMENT_RETURNED)
        return status;
    return cpu->cs == caller && cpu->ip == next ? PR_U1E_PAYMENT_RETURNED : PR_U1E_PAYMENT_TRANSFER;
}

static pr_u1e_payment_status store_local_name(payment_frame *frame, uint16_t site)
{
    push_local(frame, 0x101u);
    frame->cpu->ax = 0x00FFu;
    push_word(frame, frame->cpu->ax);
    return call_target(frame, site, 0x0B25u, 0u);
}

static pr_u1e_payment_status load_literal(payment_frame *frame, uint16_t site,
                                          unsigned distance, uint16_t literal)
{
    push_local(frame, distance);
    push_pointer(frame, frame->cpu->cs, literal);
    return call_target(frame, site, 0x0B0Bu, 0u);
}

static pr_u1e_payment_status quote_and_pick(payment_frame *frame)
{
    static const uint8_t print_words[] = {1u, 0x11u, 0x26u, 0x16u, 0x0Au, 1u};
    pr_system_leaf_cpu *cpu = frame->cpu;
    const size_t name = local(cpu, 8);
    pr_u1e_payment_status status;

    cpu->di = word_at(frame->ram, name);
    cpu->es = word_at(frame->ram, (name + 2u) & MASK);
    push_pointer(frame, cpu->es, cpu->di);
    status = store_local_name(frame, 0x00D5u);
    if (status != PR_U1E_PAYMENT_RETURNED)
        return status;
    push_local(frame, 0x208u);
    push_local(frame, 0x101u);
    status = call_target(frame, 0x00E6u, 0x0B0Bu, 0u);
    if (status != PR_U1E_PAYMENT_RETURNED)
        return status;
    push_pointer(frame, cpu->cs, 0x0076u);
    status = call_target(frame, 0x00F0u, 0x0B98u, 0u);
    if (status != PR_U1E_PAYMENT_RETURNED)
        return status;
    push_local(frame, 0x308u);
    push_word(frame, word_at(frame->ram, local(cpu, 6)));
    status = call_target(frame, 0x00FEu, 0x1073u, 0u);
    if (status != PR_U1E_PAYMENT_RETURNED)
        return status;
    status = call_target(frame, 0x0103u, 0x0B98u, 0u);
    if (status != PR_U1E_PAYMENT_RETURNED)
        return status;
    push_pointer(frame, cpu->cs, 0x0087u);
    status = call_target(frame, 0x010Du, 0x0B98u, 0u);
    if (status != PR_U1E_PAYMENT_RETURNED)
        return status;
    status = store_local_name(frame, 0x011Cu);
    if (status != PR_U1E_PAYMENT_RETURNED)
        return status;

    for (size_t i = 0u; i < sizeof(print_words); ++i)
        push_byte(frame, print_words[i]);
    push_local(frame, 0x101u);
    status = call_target(frame, 0x0139u, 0x0768u, 0u);
    if (status != PR_U1E_PAYMENT_RETURNED)
        return status;
    status = load_literal(frame, 0x0149u, 0x116u, 0x0095u);
    if (status != PR_U1E_PAYMENT_RETURNED)
        return status;
    push_byte(frame, 0x0Du);
    push_byte(frame, 0x0Fu);
    push_byte(frame, 0x0Au);
    return call_target(frame, 0x0157u, 0x0039u, 0u);
}

static pr_u1e_payment_status pay_from_pool(payment_frame *frame)
{
    pr_system_leaf_cpu *cpu = frame->cpu;
    uint8_t *ram = frame->ram;
    pr_u1e_payment_status status;
    uint16_t high, low, balance, borrow;
    int insufficient;

    push_pointer(frame, cpu->ds, 0x67F4u);
    status = call_target(frame, 0x019Bu, 0x005Cu, 0x00A8u);
    if (status != PR_U1E_PAYMENT_RETURNED)
        return status;
    put_word(ram, local(cpu, -0x108), cpu->ax);
    put_word(ram, local(cpu, -0x106), cpu->dx);
    cpu->ax = word_at(ram, local(cpu, 6));
    cpu->dx = 0u;
    high = word_at(ram, local(cpu, -0x106));
    (void)sub_word(cpu, cpu->dx, high, 0u);
    insufficient = (high & 0x8000u) != 0u;
    if (high == 0u) {
        low = word_at(ram, local(cpu, -0x108));
        (void)sub_word(cpu, cpu->ax, low, 0u);
        insufficient = cpu->ax > low;
    }
    if (insufficient) {
        status = load_literal(frame, 0x01DEu, 0x11Au, 0x00A3u);
        if (status != PR_U1E_PAYMENT_RETURNED)
            return status;
        status = call_target(frame, 0x01E3u, 0x1693u, 0u);
        if (status == PR_U1E_PAYMENT_RETURNED)
            ram[local(cpu, -0x102)] = 0x4Eu;
        return status;
    }

    cpu->ax = word_at(ram, local(cpu, 6));
    low = word_at(ram, local(cpu, -0x108));
    balance = sub_word(cpu, low, cpu->ax, 0u);
    put_word(ram, local(cpu, -0x108), balance);
    borrow = cpu->flags & 1u;
    high = word_at(ram, local(cpu, -0x106));
    high = sub_word(cpu, high, cpu->dx, borrow);
    put_word(ram, local(cpu, -0x106), high);
    push_word(frame, word_at(ram, local(cpu, -0x108)));
    return call_target(frame, 0x01CCu, 0x0057u, 0x0185u);
}

static pr_u1e_payment_status take_payment(payment_frame *frame)
{
    pr_system_leaf_cpu *cpu = frame->cpu;
    uint8_t *ram = frame->ram;
    pr_u1e_payment_status status;
    uint16_t balance;

    push_member(frame);
    status = call_target(frame, 0x0172u, 0x0057u, 0x28BEu);
    if (status != PR_U1E_PAYMENT_RETURNED)
        return status;
    put_word(ram, local(cpu, -0x104), cpu->ax);
    cpu->ax = word_at(ram, local(cpu, 6));
    balance = word_at(ram, local(cpu, -0x104));
    (void)sub_word(cpu, cpu->ax, balance, 0u);
    if (cpu->ax > balance)
        return pay_from_pool(frame);

    cpu->ax = word_at(ram, local(cpu, 6));
    balance = sub_word(cpu, word_at(ram, local(cpu, -0x104)), cpu->ax, 0u);
    put_word(ram, local(cpu, -0x104), balance);
    push_word(frame, word_at(ram, local(cpu, -0x104)));
    return call_target(frame, 0x018Fu, 0x0052u, 0x0130u);
}

pr_u1e_payment_status pr_u1e_cure_payment_00bf_cpu(
    uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu, const pr_u1e_payment_io *io)
{
    payment_frame frame = {ram, size, cpu, io};
    pr_u1e_payment_status status;
    size_t at;

    if (!ram || size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu || !io || cpu->ip != 0x00BFu)
        return PR_U1E_PAYMENT_ARGUMENT;

    push_word(&frame, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = sub_word(cpu, cpu->sp, 0x308u, 0u);
    status = quote_and_pick(&frame);
    if (status != PR_U1E_PAYMENT_RETURNED)
        return status;
    ram[local(cpu, -0x102)] = (uint8_t)cpu->ax;
    if (confirmed(&frame)) {
        status = take_payment(&frame);
        if (status != PR_U1E_PAYMENT_RETURNED)
            return status;
    }
    if (confirmed(&frame)) {
        status = call_target(&frame, 0x01F4u, 0x17E3u, 0u);
        if (status != PR_U1E_PAYMENT_RETURNED)
            return status;
        push_member(&frame);
        status = load_literal(&frame, 0x020Cu, 0x112u, 0x00B5u);
        if (status != PR_U1E_PAYMENT_RETURNED)
            return status;
        push_byte(&frame, 0u);
        push_byte(&frame, 1u);
        status = call_target(&frame, 0x0217u, 0x16ECu, 0u);
        if (status != PR_U1E_PAYMENT_RETURNED)
            return status;
    }

    set_al(cpu, ram[local(cpu, -0x102)]);
    ram[local(cpu, -1)] = (uint8_t)cpu->ax;
    set_al(cpu, ram[local(cpu, -1)]);
    cpu->sp = cpu->bp;
    cpu->bp = word_at(ram, physical(cpu->ss, cpu->sp));
    cpu->sp = (uint16_t)(cpu->sp + 2u);
    at = physical(cpu->ss, cpu->sp);
    cpu->ip = word_at(ram, at);
    cpu->cs = word_at(ram, (at + 2u) & MASK);
    cpu->sp = (uint16_t)(cpu->sp + 10u);
    return PR_U1E_PAYMENT_RETURNED;
}
