/* SUPERSEDED for OVL_005E_2998 by src/game/combat/confirm_ally_attack_and_mark_party_state_on_yes.c; kept for its own tests and audits. */ /* U005E [2998,2A69). See docs/re/U5E_ALLY_ATTACK_2998_CPU.md. */
#include "poolrad/recovered/overlay_u5e_ally_attack_2998_cpu.h"
#include "poolrad/recovered/resident_00ba_zero_test_23b7_cpu.h"
#include "poolrad/recovered/resident_00ba_party_count_23db_cpu.h"
#include "poolrad/recovered/system_string_leaves_cpu.h"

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
    pr_system_leaf_cpu *cpu;
} ally_frame;

static void ally_flags(pr_system_leaf_cpu *cpu, uint16_t result, uint16_t sign,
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

static uint16_t ally_subtract(pr_system_leaf_cpu *cpu, uint16_t left, uint16_t right,
                               uint16_t mask, uint16_t sign)
{
    const uint16_t result = (uint16_t)((left - right) & mask);

    ally_flags(cpu, result, sign, left < right, ((left ^ right ^ result) & 0x10u) != 0u,
                ((left ^ right) & (left ^ result) & sign) != 0u);
    return result;
}

static size_t ally_local(const pr_system_leaf_cpu *cpu, unsigned distance)
{
    return physical(cpu->ss, (uint16_t)(cpu->bp - distance));
}

static void ally_push(ally_frame *frame, uint16_t value)
{
    pr_system_leaf_cpu *cpu = frame->cpu;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    put_word(frame->ram, physical(cpu->ss, cpu->sp), value);
}

static uint16_t ally_read(const ally_frame *frame, uint16_t seg, uint16_t off)
{
    return word_at(frame->ram, physical(seg, off));
}

static void ally_load_far(ally_frame *frame, uint16_t seg, uint16_t off)
{
    size_t at = physical(seg, off);

    frame->cpu->di = word_at(frame->ram, at);
    frame->cpu->es = word_at(frame->ram, (at + 2u) & MASK);
}

static size_t ally_field(const ally_frame *frame, uint16_t off)
{
    return physical(frame->cpu->es, (uint16_t)(frame->cpu->di + off));
}

static void ally_set_al(pr_system_leaf_cpu *cpu, uint8_t value)
{
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | value);
}

static int ally_open_call(ally_frame *frame, uint16_t site, uint16_t target)
{
    pr_system_leaf_cpu *cpu = frame->cpu;
    size_t at = physical(cpu->cs, site);
    uint16_t segment;

    cpu->ip = site;
    if (frame->ram[at] != 0x9Au || word_at(frame->ram, (at + 1u) & MASK) != target)
        return 0;
    segment = word_at(frame->ram, (at + 3u) & MASK);
    ally_push(frame, cpu->cs);
    ally_push(frame, (uint16_t)(site + 5u));
    cpu->cs = segment;
    cpu->ip = target;
    return 1;
}

static pr_u5e_2998_status ally_probe(ally_frame *frame)
{
    pr_system_leaf_cpu *cpu = frame->cpu;
    pr_res_23b7_cpu nested;
    uint16_t caller = cpu->cs;
    pr_res_23b7_status result;

    _Static_assert(sizeof nested == sizeof *cpu, "probe CPU layout");
    ally_push(frame, ally_read(frame, cpu->ss, (uint16_t)(cpu->bp + 8u)));
    ally_push(frame, ally_read(frame, cpu->ss, (uint16_t)(cpu->bp + 6u)));
    if (!ally_open_call(frame, 0x29A4u, 0x23B7u)) return PR_U5E_2998_CODE;
    memcpy(&nested, cpu, sizeof nested);
    result = pr_res_00ba_zero_test_23b7_cpu(frame->ram, PR_SYSTEM_LEAF_RAM_SIZE, &nested);
    memcpy(cpu, &nested, sizeof nested);
    if (result == PR_RES_23B7_TRANSFER) return PR_U5E_2998_TRANSFER;
    if (result != PR_RES_23B7_RETURNED) return PR_U5E_2998_CALLEE_STOP;
    return cpu->cs == caller && cpu->ip == 0x29A9u
        ? PR_U5E_2998_RETURNED : PR_U5E_2998_TRANSFER;
}

static pr_u5e_2998_status ally_prompt(ally_frame *frame, const pr_u5e_2998_io *io)
{
    pr_system_leaf_cpu *cpu = frame->cpu;
    uint16_t caller = cpu->cs;

    cpu->di = (uint16_t)(cpu->bp - 0x13u);
    ally_push(frame, cpu->ss);
    ally_push(frame, cpu->di);
    cpu->di = 0x298Au;
    ally_push(frame, cpu->cs);
    ally_push(frame, cpu->di);
    if (!ally_open_call(frame, 0x29CFu, 0x0B0Bu)) return PR_U5E_2998_CODE;
    if (pr_system_strload_0b0b(frame->ram, PR_SYSTEM_LEAF_RAM_SIZE, cpu) != PR_SYSTEM_LEAF_RETURNED)
        return PR_U5E_2998_CALLEE_STOP;
    if (cpu->cs != caller || cpu->ip != 0x29D4u) return PR_U5E_2998_TRANSFER;
    if (cpu->sp < 10u || cpu->sp > 0xFFFAu) return PR_U5E_2998_FRAME;
    ally_set_al(cpu, 0x0Du);
    ally_push(frame, cpu->ax);
    ally_set_al(cpu, 0x0Au);
    ally_push(frame, cpu->ax);
    ally_set_al(cpu, 0x0Fu);
    ally_push(frame, cpu->ax);
    if (!ally_open_call(frame, 0x29DDu, 0x0039u)) return PR_U5E_2998_CODE;
    if (!io->select || io->select(io->context, frame->ram, PR_SYSTEM_LEAF_RAM_SIZE, cpu))
        return PR_U5E_2998_CALLEE_STOP;
    return cpu->cs == caller && cpu->ip == 0x29E2u
        ? PR_U5E_2998_RETURNED : PR_U5E_2998_TRANSFER;
}

static pr_u5e_2998_status ally_count(ally_frame *frame, size_t budget)
{
    pr_system_leaf_cpu *cpu = frame->cpu;
    pr_res_23db_cpu nested;
    uint16_t caller = cpu->cs;
    pr_res_23db_status result;

    _Static_assert(sizeof nested == sizeof *cpu, "count CPU layout");
    cpu->ip = 0x2A5Bu;
    if (cpu->sp < 10u || cpu->sp > 0xFFFCu) return PR_U5E_2998_FRAME;
    if (!ally_open_call(frame, 0x2A5Bu, 0x23DBu)) return PR_U5E_2998_CODE;
    memcpy(&nested, cpu, sizeof nested);
    result = pr_res_00ba_party_count_23db_cpu(frame->ram, PR_SYSTEM_LEAF_RAM_SIZE, &nested, &budget);
    memcpy(cpu, &nested, sizeof nested);
    if (result == PR_RES_23DB_TRANSFER) return PR_U5E_2998_TRANSFER;
    if (result == PR_RES_23DB_LIMIT) return PR_U5E_2998_LIMIT;
    if (result != PR_RES_23DB_RETURNED) return PR_U5E_2998_CALLEE_STOP;
    return cpu->cs == caller && cpu->ip == 0x2A60u
        ? PR_U5E_2998_RETURNED : PR_U5E_2998_TRANSFER;
}

static pr_u5e_2998_status ally_record_decision(ally_frame *frame, size_t members, size_t budget)
{
    uint8_t *ram = frame->ram;
    pr_system_leaf_cpu *cpu = frame->cpu;

    ram[ally_local(cpu, 1u)] = 1u;
    ram[physical(cpu->ds, 0x6DE2u)] = 1u;
    ally_load_far(frame, cpu->ds, 0x49D6u);
    put_word(ram, ally_field(frame, 0x0666u), 1u);
    cpu->ax = ally_read(frame, cpu->ds, 0x5D96u);
    cpu->dx = ally_read(frame, cpu->ds, 0x5D98u);
    for (;;) {
        put_word(ram, ally_local(cpu, 5u), cpu->ax);
        put_word(ram, ally_local(cpu, 3u), cpu->dx);
        cpu->ax = (uint16_t)(word_at(ram, ally_local(cpu, 5u)) |
                            word_at(ram, ally_local(cpu, 3u)));
        ally_flags(cpu, cpu->ax, 0x8000u, 0, 0, 0);
        if (cpu->ax == 0u) break;
        cpu->ip = 0x2A15u;
        if (members == 0u) return PR_U5E_2998_LIMIT;
        --members;
        ally_load_far(frame, cpu->ss, (uint16_t)(cpu->bp - 5u));
        if (ram[ally_field(frame, 0x010Cu)] == 0u) {
            ally_load_far(frame, cpu->ss, (uint16_t)(cpu->bp - 5u));
            if (ram[ally_field(frame, 0x0084u)] > 0x7Fu) {
                ally_load_far(frame, cpu->ss, (uint16_t)(cpu->bp - 5u));
                ram[ally_field(frame, 0x010Eu)] = 1u;
                ally_load_far(frame, cpu->ss, (uint16_t)(cpu->bp - 5u));
                ally_load_far(frame, cpu->es, (uint16_t)(cpu->di + 0x0108u));
                cpu->ax = 0u;
                put_word(ram, ally_field(frame, 0x0Au), cpu->ax);
                put_word(ram, ally_field(frame, 0x0Cu), cpu->ax);
            }
        }
        /* The loop-head OR replaces all arithmetic flags before any boundary. */
        ally_load_far(frame, cpu->ss, (uint16_t)(cpu->bp - 5u));
        cpu->ax = ally_read(frame, cpu->es, (uint16_t)(cpu->di + 0x0104u));
        cpu->dx = ally_read(frame, cpu->es, (uint16_t)(cpu->di + 0x0106u));
    }
    return ally_count(frame, budget);
}

pr_u5e_2998_status pr_u5e_ally_attack_2998_cpu(
    uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu, const pr_u5e_2998_io *io)
{
    ally_frame frame = {ram, cpu};
    pr_u5e_2998_status status;
    uint16_t ret_ip;

    if (!ram || !cpu || !io || size != PR_SYSTEM_LEAF_RAM_SIZE ||
        cpu->ip != 0x2998u || cpu->sp < 0x22u || cpu->sp > 0xFFF3u)
        return PR_U5E_2998_ARGUMENT;
    ally_push(&frame, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = ally_subtract(cpu, cpu->sp, 0x14u, 0xFFFFu, 0x8000u);
    status = ally_probe(&frame);
    if (status != PR_U5E_2998_RETURNED) return status;

    ally_load_far(&frame, cpu->ss, (uint16_t)(cpu->bp + 0x0Au));
    if (ally_subtract(cpu, (uint8_t)cpu->ax, ram[ally_field(&frame, 0x010Eu)], 0xFFu, 0x80u) == 0u) {
        ram[ally_local(cpu, 1u)] = 1u;
    } else {
        ally_load_far(&frame, cpu->ss, (uint16_t)(cpu->bp + 0x0Au));
        if (ally_subtract(cpu, ram[ally_field(&frame, 0x010Fu)], 0u, 0xFFu, 0x80u) != 0u) {
            ram[ally_local(cpu, 1u)] = 1u;
        } else {
            status = ally_prompt(&frame, io);
            if (status != PR_U5E_2998_RETURNED) return status;
            if (ally_subtract(cpu, (uint8_t)cpu->ax, 0x59u, 0xFFu, 0x80u) == 0u) {
                status = ally_record_decision(&frame, io->max_members, io->count_budget);
                if (status != PR_U5E_2998_RETURNED) return status;
            } else {
                ram[ally_local(cpu, 1u)] = 0u;
            }
        }
    }

    ally_set_al(cpu, ram[ally_local(cpu, 1u)]);
    cpu->sp = cpu->bp;
    cpu->ip = 0x2A65u;
    if (cpu->sp > 0xFFF1u) return PR_U5E_2998_FRAME;
    cpu->bp = ally_read(&frame, cpu->ss, cpu->sp);
    ret_ip = ally_read(&frame, cpu->ss, (uint16_t)(cpu->sp + 2u));
    cpu->cs = ally_read(&frame, cpu->ss, (uint16_t)(cpu->sp + 4u));
    cpu->ip = ret_ip;
    cpu->sp = (uint16_t)(cpu->sp + 14u);
    return PR_U5E_2998_RETURNED;
}
