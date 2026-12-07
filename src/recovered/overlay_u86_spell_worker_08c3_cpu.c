#include "poolrad/recovered/overlay_u86_spell_worker_08c3_cpu.h"
#include "poolrad/recovered/resident_00ba_class_value_26c2_cpu.h"
#include "poolrad/recovered/system_strstore_fullstate_0b25.h"

#include <string.h>

#define MASK (PR_U86_07D6_RAM_SIZE - 1u)
#define ARITH 0x08D5u
#define CF 0x0001u
#define PF 0x0004u
#define AF 0x0010u
#define ZF 0x0040u
#define SF 0x0080u
#define OF 0x0800u

_Static_assert(sizeof(pr_u86_08c3_cpu) == sizeof(pr_system_0b25_cpu), "StrStore CPU layout");
_Static_assert(sizeof(pr_u86_08c3_cpu) == sizeof(pr_res_26c2_cpu), "class-value CPU layout");

static size_t physical(uint16_t seg, uint16_t off)
{
    return (((size_t)seg << 4) + off) & MASK;
}

static uint8_t byte(const uint8_t *ram, uint16_t seg, uint16_t off)
{
    return ram[physical(seg, off)];
}

static uint16_t word_at(const uint8_t *ram, size_t pos)
{
    return (uint16_t)(ram[pos] | ((uint16_t)ram[(pos + 1u) & MASK] << 8));
}

static uint16_t word(const uint8_t *ram, uint16_t seg, uint16_t off)
{
    return word_at(ram, physical(seg, off));
}

static void store_word(uint8_t *ram, uint16_t seg, uint16_t off, uint16_t value)
{
    size_t pos = physical(seg, off);
    ram[pos] = (uint8_t)value;
    ram[(pos + 1u) & MASK] = (uint8_t)(value >> 8);
}

static void push(uint8_t *ram, pr_u86_08c3_cpu *cpu, uint16_t value)
{
    cpu->sp = (uint16_t)(cpu->sp - 2u);
    store_word(ram, cpu->ss, cpu->sp, value);
}

static void al(pr_u86_08c3_cpu *cpu, uint8_t value)
{
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | value);
}

static uint16_t parity(uint8_t value)
{
    value ^= (uint8_t)(value >> 4);
    value ^= (uint8_t)(value >> 2);
    value ^= (uint8_t)(value >> 1);
    return (value & 1u) == 0u ? PF : 0u;
}

static void flags(pr_u86_08c3_cpu *cpu, uint16_t value)
{
    cpu->flags = (uint16_t)((cpu->flags & ~ARITH) | value);
}

static uint16_t subtract_flags(uint16_t lhs, uint16_t rhs, unsigned bits)
{
    uint16_t sign = bits == 8u ? 0x80u : 0x8000u;
    uint16_t result = (uint16_t)((lhs - rhs) & (bits == 8u ? 0xFFu : 0xFFFFu));
    return (uint16_t)(parity((uint8_t)result) | (lhs < rhs ? CF : 0u) |
                      ((lhs ^ rhs ^ result) & AF) | (result == 0u ? ZF : 0u) |
                      (result & sign ? SF : 0u) | ((lhs ^ rhs) & (lhs ^ result) & sign ? OF : 0u));
}

/* The shift's source is always a zero-extended byte, so neither the sign
 * nor carry changes for shifts by two or four. XOR AH,AH precedes the shift. */
static void index_byte(pr_u86_08c3_cpu *cpu, unsigned shift)
{
    cpu->ax &= 0xFFu;
    cpu->di = (uint16_t)(cpu->ax << shift);
    if (shift == 4u)
        cpu->cx = (uint16_t)((cpu->cx & 0xFF00u) | 4u);
    flags(cpu, (uint16_t)(parity((uint8_t)cpu->di) | (cpu->di == 0u ? ZF : 0u)));
}

static int far_call(uint8_t *ram, pr_u86_08c3_cpu *cpu, uint16_t site, uint16_t target)
{
    if (byte(ram, cpu->cs, site) != 0x9Au || word(ram, cpu->cs, (uint16_t)(site + 1u)) != target) {
        cpu->ip = site;
        return 0;
    }
    uint16_t segment = word(ram, cpu->cs, (uint16_t)(site + 3u));
    push(ram, cpu, cpu->cs);
    push(ram, cpu, (uint16_t)(site + 5u));
    cpu->cs = segment;
    cpu->ip = target;
    return 1;
}

static pr_u86_08c3_status stop_at(pr_u86_08c3_diagnostic *d, uint16_t site, pr_u86_08c3_status status)
{
    if (d != NULL)
        d->site = site;
    return status;
}

#define STACK_BYTE(offset) byte(ram, cpu->ss, (uint16_t)(cpu->bp + (offset)))
#define STACK_WORD(offset) word(ram, cpu->ss, (uint16_t)(cpu->bp + (offset)))
#define SET_BYTE(offset, value) (ram[physical(cpu->ss, (uint16_t)(cpu->bp + (offset)))] = (value))
#define SET_WORD(offset, value) store_word(ram, cpu->ss, (uint16_t)(cpu->bp + (offset)), (value))
#define DATA_BYTE(offset) byte(ram, cpu->ds, (uint16_t)(offset))
#define DATA_WORD(offset) word(ram, cpu->ds, (uint16_t)(offset))
#define PUSH(value) push(ram, cpu, (value))
#define PENDING(site, target) return stop_at(d, (site), far_call(ram, cpu, (site), (target)) ? PR_U86_08C3_PENDING : PR_U86_08C3_CODE)

pr_u86_08c3_status pr_u86_spell_worker_08c3_cpu(uint8_t *ram, size_t ram_size, pr_u86_08c3_cpu *cpu,
                                               unsigned max_system_calls, pr_u86_08c3_diagnostic *d)
{
    if (d != NULL)
        *d = (pr_u86_08c3_diagnostic){0u, -1};
    if (ram == NULL || cpu == NULL || ram_size != PR_U86_07D6_RAM_SIZE || cpu->ip != 0x08C3u)
        return PR_U86_08C3_ARGUMENT;

    uint16_t cs = cpu->cs;
    PUSH(cpu->bp);
    cpu->bp = cpu->sp;
    flags(cpu, subtract_flags(cpu->sp, 0x32u, 16u));
    cpu->sp = (uint16_t)(cpu->sp - 0x32u);
    size_t source = physical(cpu->ss, (uint16_t)(cpu->bp + 6u));
    cpu->di = word_at(ram, source);
    cpu->es = word_at(ram, (source + 2u) & MASK);
    PUSH(cpu->es);
    PUSH(cpu->di);
    cpu->di = (uint16_t)(cpu->bp - 0x29u);
    PUSH(cpu->ss);
    PUSH(cpu->di);
    cpu->ax = 0x28u;
    PUSH(cpu->ax);
    if (!far_call(ram, cpu, 0x08D7u, 0x0B25u))
        return stop_at(d, 0x08D7u, PR_U86_08C3_CODE);
    pr_system_0b25_cpu string_cpu;
    memcpy(&string_cpu, cpu, sizeof string_cpu);
    pr_system_strstore_0b25(ram, ram_size, &string_cpu);
    memcpy(cpu, &string_cpu, sizeof string_cpu);
    if (cpu->cs != cs || cpu->ip != 0x08DCu)
        return stop_at(d, 0x08D7u, PR_U86_08C3_TRANSFER);

    uint8_t active = 0;
    if (STACK_BYTE(0x0C) != 0u) {
        active = STACK_BYTE(0x0A);
        al(cpu, active);
    }
    ram[physical(cpu->ds, 0x6819u)] = active;
    uint8_t count = DATA_BYTE(0x6C94u);
    flags(cpu, subtract_flags(count, 0u, 8u));
    if (count == 0u)
        goto finish;

    uint8_t level = STACK_BYTE(0x10);
    flags(cpu, subtract_flags(level, 0u, 8u));
    if (level == 0u) {
        al(cpu, STACK_BYTE(0x12));
        PUSH(cpu->ax);
        if (!far_call(ram, cpu, 0x0903u, 0x26C2u))
            return stop_at(d, 0x0903u, PR_U86_08C3_CODE);
        pr_res_26c2_cpu class_cpu;
        memcpy(&class_cpu, cpu, sizeof class_cpu);
        pr_res_00ba_26c2_cpu(ram, ram_size, &class_cpu);
        memcpy(cpu, &class_cpu, sizeof class_cpu);
        if (cpu->cs != cs || cpu->ip != 0x0908u)
            return stop_at(d, 0x0903u, PR_U86_08C3_TRANSFER);
        level = (uint8_t)cpu->ax;
    } else {
        al(cpu, level);
    }
    SET_BYTE(-0x2A, level);
    count = DATA_BYTE(0x6C94u);
    SET_BYTE(-0x31, count);
    al(cpu, 1u);
    flags(cpu, subtract_flags(1u, STACK_BYTE(-0x31), 8u));
    if (cpu->flags & CF || cpu->flags & ZF) {
        SET_BYTE(-0x2B, 1u);
        for (unsigned visits = 0; ; ++visits) {
            if (visits == 255u) {
                cpu->ip = 0x092Bu;
                return stop_at(d, 0x092Bu, PR_U86_08C3_LIMIT);
            }
            al(cpu, STACK_BYTE(-0x2B));
            index_byte(cpu, 2u);
            cpu->ax = DATA_WORD(cpu->di + 0x6C91u);
            cpu->ax |= DATA_WORD(cpu->di + 0x6C93u);
            if (cpu->ax != 0u) {
                al(cpu, STACK_BYTE(-0x2B));
                index_byte(cpu, 2u);
                cpu->ax = DATA_WORD(cpu->di + 0x6C91u);
                cpu->dx = DATA_WORD(cpu->di + 0x6C93u);
                SET_WORD(-0x2F, cpu->ax);
                SET_WORD(-0x2D, cpu->dx);
                al(cpu, STACK_BYTE(0x12));
                index_byte(cpu, 4u);
                uint8_t effect = DATA_BYTE(cpu->di + 0x3202u);
                flags(cpu, subtract_flags(effect, 0u, 8u));
                if (effect != 0u) {
                    PUSH(STACK_WORD(-0x2D));
                    PUSH(STACK_WORD(-0x2F));
                    al(cpu, STACK_BYTE(0x12));
                    index_byte(cpu, 4u);
                    al(cpu, DATA_BYTE(cpu->di + 0x3203u));
                    PUSH(cpu->ax);
                    al(cpu, 0u);
                    PUSH(cpu->ax);
                    PENDING(0x098Du, 0x0043u);
                }
                SET_BYTE(-0x30, 0u);
                al(cpu, DATA_BYTE(0x681Bu));
                index_byte(cpu, 4u);
                uint8_t kind = DATA_BYTE(cpu->di + 0x31FCu);
                flags(cpu, subtract_flags(kind, 0xFFu, 8u));
                if (kind == 0xFFu) {
                    PUSH(STACK_WORD(-0x2D));
                    PUSH(STACK_WORD(-0x2F));
                    PENDING(0x09ADu, 0x0BB8u);
                }
                uint8_t duration = STACK_BYTE(0x0C);
                flags(cpu, subtract_flags(duration, 0u, 8u));
                if (duration != 0u) {
                    PUSH(STACK_WORD(-0x2D));
                    PUSH(STACK_WORD(-0x2F));
                    al(cpu, STACK_BYTE(0x0C));
                    PUSH(cpu->ax);
                    al(cpu, STACK_BYTE(0x12));
                    index_byte(cpu, 4u);
                    al(cpu, DATA_BYTE(cpu->di + 0x3202u));
                    PUSH(cpu->ax);
                    al(cpu, STACK_BYTE(-0x30));
                    PUSH(cpu->ax);
                    PENDING(0x0A0Cu, 0x007Fu);
                }

                al(cpu, STACK_BYTE(0x12));
                index_byte(cpu, 4u);
                uint8_t magnitude = DATA_BYTE(cpu->di + 0x3204u);
                flags(cpu, subtract_flags(magnitude, 0u, 8u));
                if (magnitude != 0u) {
                    PUSH(STACK_WORD(-0x2D));
                    PUSH(STACK_WORD(-0x2F));
                    al(cpu, STACK_BYTE(0x12));
                    index_byte(cpu, 4u);
                    al(cpu, DATA_BYTE(cpu->di + 0x3204u));
                    PUSH(cpu->ax);
                    al(cpu, STACK_BYTE(0x12));
                    PUSH(cpu->ax);
                    if (byte(ram, cs, 0x0A3Eu) != 0xE8u ||
                        (uint16_t)(0x0A41u + word(ram, cs, 0x0A3Fu)) != 0x07D6u) {
                        cpu->ip = 0x0A3Eu;
                        return stop_at(d, 0x0A3Eu, PR_U86_08C3_CODE);
                    }
                    PUSH(cpu->cs);
                    PUSH(0x0A41u);
                    cpu->ip = 0x07D6u;
                    pr_u86_07d6_status roll = pr_u86_roll_value_07d6_allow_pending(ram, ram_size, cpu, max_system_calls, NULL);
                    if (d != NULL)
                        d->callee_status = (int)roll;
                    if (roll != PR_U86_07D6_OK)
                        return stop_at(d, 0x0A3Eu, roll == PR_U86_07D6_PENDING ? PR_U86_08C3_PENDING : PR_U86_08C3_CALLEE);
                    if (cpu->cs != cs || cpu->ip != 0x0A41u)
                        return stop_at(d, 0x0A3Eu, PR_U86_08C3_TRANSFER);
                    PUSH(cpu->ax);
                    al(cpu, STACK_BYTE(-0x2A));
                    PUSH(cpu->ax);
                    al(cpu, STACK_BYTE(0x0E));
                    PUSH(cpu->ax);
                    al(cpu, STACK_BYTE(0x12));
                    index_byte(cpu, 4u);
                    al(cpu, DATA_BYTE(cpu->di + 0x3202u));
                    PUSH(cpu->ax);
                    al(cpu, STACK_BYTE(-0x30));
                    PUSH(cpu->ax);
                    cpu->di = (uint16_t)(cpu->bp - 0x29u);
                    PUSH(cpu->ss);
                    PUSH(cpu->di);
                    PENDING(0x0A63u, 0x0084u);
                }
            }
            uint8_t index = STACK_BYTE(-0x2B);
            al(cpu, index);
            count = STACK_BYTE(-0x31);
            flags(cpu, subtract_flags(index, count, 8u));
            if (index == count)
                break;
            uint8_t next = (uint8_t)(index + 1u);
            SET_BYTE(-0x2B, next);
            /* INC preserves CF. These flags survive only at the visit cap. */
            flags(cpu, (uint16_t)((cpu->flags & CF) | parity(next) |
                                  ((index ^ next) & AF) | (next == 0u ? ZF : 0u) |
                                  (next & 0x80u ? SF : 0u) | (next == 0x80u ? OF : 0u)));
        }
    }
    ram[physical(cpu->ds, 0x6819u)] = 0;

finish:
    cpu->sp = cpu->bp;
    cpu->bp = word(ram, cpu->ss, cpu->sp);
    cpu->sp = (uint16_t)(cpu->sp + 2u);
    size_t frame = physical(cpu->ss, cpu->sp);
    cpu->ip = word_at(ram, frame);
    cpu->cs = word_at(ram, (frame + 2u) & MASK);
    cpu->sp = (uint16_t)(cpu->sp + 18u);
    return PR_U86_08C3_RETURNED;
}
