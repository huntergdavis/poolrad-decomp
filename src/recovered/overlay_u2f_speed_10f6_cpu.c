/* Unit 2F:+10F6..+122A; docs/re/U2F_SPEED_10F6_CPU.md. */
#include "poolrad/recovered/overlay_u2f_speed_10f6_cpu.h"
#include "poolrad/recovered/resident_00ba_byte_string_1037_cpu.h"
#include "poolrad/recovered/system_string_leaves_cpu.h"
#include "poolrad/recovered/system_strstore_fullstate_0b25.h"

#include <string.h>

#define MASK (PR_SYSTEM_LEAF_RAM_SIZE - 1u)

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4) + offset) & MASK;
}

static uint16_t word_at(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8));
}

static void put_word(uint8_t *ram, size_t at, uint16_t value)
{
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static uint16_t parity_flag(uint8_t value)
{
    value ^= (uint8_t)(value >> 4u);
    value ^= (uint8_t)(value >> 2u);
    value ^= (uint8_t)(value >> 1u);
    return (value & 1u) == 0u ? 0x0004u : 0u;
}

typedef struct {
    uint8_t *ram;
    size_t size;
    pr_system_leaf_cpu *cpu;
    const pr_u2f_speed_io *io;
} speed_frame;

static void speed_flags(pr_system_leaf_cpu *cpu, uint16_t result, uint16_t sign,
                        int carry, int auxiliary, int overflow)
{
    uint16_t flags = (uint16_t)((cpu->flags & ~0x08D5u) | parity_flag((uint8_t)result));

    if (carry) flags |= 0x0001u;
    if (auxiliary) flags |= 0x0010u;
    if (result == 0u) flags |= 0x0040u;
    if ((result & sign) != 0u) flags |= 0x0080u;
    if (overflow) flags |= 0x0800u;
    cpu->flags = flags;
}

static uint16_t speed_subtract(pr_system_leaf_cpu *cpu, uint16_t left, uint16_t right,
                               uint16_t mask, uint16_t sign)
{
    const uint16_t result = (uint16_t)((left - right) & mask);

    speed_flags(cpu, result, sign, left < right, ((left ^ right ^ result) & 0x10u) != 0u,
                ((left ^ right) & (left ^ result) & sign) != 0u);
    return result;
}

static size_t speed_local(const pr_system_leaf_cpu *cpu, unsigned distance)
{
    return physical(cpu->ss, (uint16_t)(cpu->bp - distance));
}

static void speed_push(speed_frame *frame, uint16_t value)
{
    pr_system_leaf_cpu *cpu = frame->cpu;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    put_word(frame->ram, physical(cpu->ss, cpu->sp), value);
}

static void speed_push_byte(speed_frame *frame, uint8_t value)
{
    frame->cpu->ax = (uint16_t)((frame->cpu->ax & 0xFF00u) | value);
    speed_push(frame, frame->cpu->ax);
}

static void speed_push_pointer(speed_frame *frame, uint16_t segment, uint16_t offset)
{
    frame->cpu->di = offset;
    speed_push(frame, segment);
    speed_push(frame, offset);
}

static void speed_push_local(speed_frame *frame, unsigned distance)
{
    speed_push_pointer(frame, frame->cpu->ss, (uint16_t)(frame->cpu->bp - distance));
}

static pr_u2f_speed_status speed_formatter(speed_frame *frame)
{
    pr_res_1037_cpu nested;
    pr_res_1037_status status;

    _Static_assert(sizeof(nested) == sizeof(*frame->cpu), "CPU layout (formatter)");
    memcpy(&nested, frame->cpu, sizeof nested);
    status = pr_res_00ba_1037_cpu(frame->ram, frame->size, &nested, NULL, NULL);
    memcpy(frame->cpu, &nested, sizeof nested);
    switch (status) {
    case PR_RES_1037_OK: return PR_U2F_SPEED_RETURNED;
    case PR_RES_1037_CODE: return PR_U2F_SPEED_CODE;
    case PR_RES_1037_TRANSFER: return PR_U2F_SPEED_TRANSFER;
    default: return PR_U2F_SPEED_CALLEE_STOP;
    }
}

static void speed_store(speed_frame *frame)
{
    pr_system_0b25_cpu nested;

    _Static_assert(sizeof(nested) == sizeof(*frame->cpu), "CPU layout (StrStore)");
    memcpy(&nested, frame->cpu, sizeof nested);
    (void)pr_system_strstore_0b25(frame->ram, frame->size, &nested);
    memcpy(frame->cpu, &nested, sizeof nested);
}

static pr_u2f_speed_status speed_call(speed_frame *frame, uint16_t site, uint16_t target)
{
    pr_system_leaf_cpu *cpu = frame->cpu;
    const uint16_t caller = cpu->cs;
    const uint16_t next = (uint16_t)(site + 5u);
    const size_t at = physical(caller, site);
    uint16_t segment;
    pr_u2f_speed_status status;

    cpu->ip = site;
    if (frame->ram[at] != 0x9Au || word_at(frame->ram, (at + 1u) & MASK) != target)
        return PR_U2F_SPEED_CODE;
    segment = word_at(frame->ram, (at + 3u) & MASK);
    speed_push(frame, caller);
    speed_push(frame, next);
    cpu->cs = segment;
    cpu->ip = target;
    switch (target) {
    case 0x0DC0u:
        (void)pr_system_set_in_0dc0(frame->ram, frame->size, cpu);
        break;
    case 0x0B0Bu:
        (void)pr_system_strload_0b0b(frame->ram, frame->size, cpu);
        break;
    case 0x0B98u:
        (void)pr_system_strcat_0b98(frame->ram, frame->size, cpu);
        break;
    case 0x0B25u:
        speed_store(frame);
        break;
    case 0x1037u:
        status = speed_formatter(frame);
        if (status != PR_U2F_SPEED_RETURNED)
            return status;
        break;
    case 0x002Au:
        if (!frame->io->pick || frame->io->pick(frame->io->context, frame->ram, frame->size, cpu))
            return PR_U2F_SPEED_CALLEE_STOP;
        break;
    default:
        return PR_U2F_SPEED_CODE;
    }
    return cpu->cs == caller && cpu->ip == next ? PR_U2F_SPEED_RETURNED : PR_U2F_SPEED_TRANSFER;
}

static pr_u2f_speed_status speed_store_local(speed_frame *frame, uint16_t site,
                                             unsigned distance)
{
    speed_push_local(frame, distance);
    frame->cpu->ax = 0x28u;
    speed_push(frame, frame->cpu->ax);
    return speed_call(frame, site, 0x0B25u);
}

static pr_u2f_speed_status speed_title(speed_frame *frame)
{
    pr_system_leaf_cpu *cpu = frame->cpu;
    pr_u2f_speed_status status;

    speed_push_local(frame, 0x253u);
    speed_push_pointer(frame, cpu->cs, 0x10CFu);
    status = speed_call(frame, 0x111Fu, 0x0B0Bu);
    if (status != PR_U2F_SPEED_RETURNED)
        return status;
    speed_push_local(frame, 0x153u);
    speed_push_byte(frame, frame->ram[physical(cpu->ds, 0x49E2u)]);
    status = speed_call(frame, 0x112Eu, 0x1037u);
    if (status != PR_U2F_SPEED_RETURNED)
        return status;
    status = speed_call(frame, 0x1133u, 0x0B98u);
    if (status != PR_U2F_SPEED_RETURNED)
        return status;
    speed_push_pointer(frame, cpu->cs, 0x10DBu);
    status = speed_call(frame, 0x113Du, 0x0B98u);
    if (status != PR_U2F_SPEED_RETURNED)
        return status;
    return speed_store_local(frame, 0x114Bu, 0x52u);
}

static pr_u2f_speed_status speed_append_option(speed_frame *frame, uint16_t literal,
                                               uint16_t load, uint16_t concat, uint16_t store)
{
    pr_u2f_speed_status status;

    speed_push_local(frame, 0x153u);
    speed_push_local(frame, 0x29u);
    status = speed_call(frame, load, 0x0B0Bu);
    if (status != PR_U2F_SPEED_RETURNED)
        return status;
    speed_push_pointer(frame, frame->cpu->cs, literal);
    status = speed_call(frame, concat, 0x0B98u);
    if (status != PR_U2F_SPEED_RETURNED)
        return status;
    return speed_store_local(frame, store, 0x29u);
}

static pr_u2f_speed_status speed_menu(speed_frame *frame)
{
    pr_system_leaf_cpu *cpu = frame->cpu;
    pr_u2f_speed_status status = speed_title(frame);
    uint8_t speed;

    if (status != PR_U2F_SPEED_RETURNED)
        return status;
    speed_push_pointer(frame, cpu->cs, 0x10DFu);
    status = speed_store_local(frame, 0x115Eu, 0x29u);
    if (status != PR_U2F_SPEED_RETURNED)
        return status;

    speed = frame->ram[physical(cpu->ds, 0x49E2u)];
    (void)speed_subtract(cpu, speed, 9u, 0xFFu, 0x80u);
    if (speed < 9u) {
        status = speed_append_option(frame, 0x10E1u, 0x1175u, 0x117Fu, 0x118Du);
        if (status != PR_U2F_SPEED_RETURNED)
            return status;
    }
    speed = frame->ram[physical(cpu->ds, 0x49E2u)];
    (void)speed_subtract(cpu, speed, 0u, 0xFFu, 0x80u);
    if (speed != 0u) {
        status = speed_append_option(frame, 0x10E9u, 0x11A4u, 0x11AEu, 0x11BCu);
        if (status != PR_U2F_SPEED_RETURNED)
            return status;
    }
    status = speed_append_option(frame, 0x10F1u, 0x11CCu, 0x11D6u, 0x11E4u);
    if (status != PR_U2F_SPEED_RETURNED)
        return status;

    speed_push_local(frame, 0x52u);
    speed_push_local(frame, 0x29u);
    speed_push_byte(frame, 0x0Du);
    speed_push_byte(frame, 0x0Au);
    speed_push_byte(frame, 0x0Fu);
    speed_push_byte(frame, 0u);
    speed_push_byte(frame, 0u);
    speed_push_pointer(frame, cpu->ds, 0x6E31u);
    return speed_call(frame, 0x1207u, 0x002Au);
}

static void apply_speed_key(speed_frame *frame)
{
    pr_system_leaf_cpu *cpu = frame->cpu;
    const uint8_t key = (uint8_t)cpu->ax;
    uint8_t before, after;
    int slower;
    size_t at;

    frame->ram[speed_local(cpu, 0x53u)] = key;
    slower = speed_subtract(cpu, key, 0x53u, 0xFFu, 0x80u) == 0u;
    if (!slower && speed_subtract(cpu, key, 0x46u, 0xFFu, 0x80u) != 0u)
        return;
    at = physical(cpu->ds, 0x49E2u);
    before = frame->ram[at];
    after = (uint8_t)(slower ? before + 1u : before - 1u);
    frame->ram[at] = after;
    speed_flags(cpu, after, 0x80u, (cpu->flags & 1u) != 0u,
                ((before ^ 1u ^ after) & 0x10u) != 0u,
                slower ? before == 0x7Fu : before == 0x80u);
}

pr_u2f_speed_status pr_u2f_speed_10f6_cpu(
    uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu, const pr_u2f_speed_io *io)
{
    speed_frame frame = {ram, size, cpu, io};
    size_t remaining, at;

    if (!ram || size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu || !io || cpu->ip != 0x10F6u)
        return PR_U2F_SPEED_ARGUMENT;

    remaining = io->menu_visits;
    speed_push(&frame, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = speed_subtract(cpu, cpu->sp, 0x254u, 0xFFFFu, 0x8000u);
    ram[speed_local(cpu, 0x53u)] = 0x20u;
    for (;;) {
        pr_u2f_speed_status status;

        speed_push_byte(&frame, ram[speed_local(cpu, 0x53u)]);
        speed_push_pointer(&frame, cpu->cs, 0x10AFu);
        status = speed_call(&frame, 0x110Au, 0x0DC0u);
        if (status != PR_U2F_SPEED_RETURNED)
            return status;
        if ((cpu->flags & 0x40u) == 0u)
            break;
        cpu->ip = 0x1114u;
        if (remaining == 0u)
            return PR_U2F_SPEED_LIMIT;
        --remaining;
        status = speed_menu(&frame);
        if (status != PR_U2F_SPEED_RETURNED)
            return status;
        apply_speed_key(&frame);
    }

    cpu->sp = cpu->bp;
    cpu->bp = word_at(ram, physical(cpu->ss, cpu->sp));
    cpu->sp = (uint16_t)(cpu->sp + 2u);
    at = physical(cpu->ss, cpu->sp);
    cpu->ip = word_at(ram, at);
    cpu->cs = word_at(ram, (at + 2u) & MASK);
    cpu->sp = (uint16_t)(cpu->sp + 4u);
    return PR_U2F_SPEED_RETURNED;
}
