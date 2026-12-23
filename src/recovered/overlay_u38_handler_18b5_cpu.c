/* SUPERSEDED for OVL_0038_18B5 by overlay_u38_handler_18b5_dos16.c; kept for its own tests and audits. */ /* GAME.OVR U38 [18B5,1928), [1935,19D9), [1CAD,1E63), [1E77,2002),
 * [23EC,2490), [2556,25A2), [2610,264B), [2730,27D9), [2866,28A5),
 * [28BF,2901), [2901,2915), [2C1C,2D38), [2EDA,2F4B), [2F57,30A5),
 * [30A5,311B), and [317A,319B).
 * Evidence: docs/re/U38_HANDLER_18B5_CPU.md,
 * docs/re/U38_HANDLER_1935_CPU.md, docs/re/U38_HANDLER_1CAD_CPU.md,
 * docs/re/U38_HANDLER_1E77_CPU.md, docs/re/U38_HANDLER_23EC_CPU.md,
 * docs/re/U38_HANDLER_2556_CPU.md, docs/re/U38_HANDLER_2610_CPU.md,
 * docs/re/U38_HANDLER_2730_CPU.md, docs/re/U38_HANDLER_2866_CPU.md,
 * docs/re/U38_HANDLER_28BF_CPU.md, docs/re/U38_HANDLER_2901_CPU.md,
 * docs/re/U38_HANDLER_2C1C_CPU.md, docs/re/U38_HANDLER_2EDA_CPU.md,
 * docs/re/U38_HANDLER_2F57_CPU.md, docs/re/U38_HANDLER_30A5_CPU.md,
 * and docs/re/U38_HANDLER_317A_CPU.md. */
#include "poolrad/recovered/overlay_u38_handler_18b5_cpu.h"

#include "poolrad/recovered/overlay_u3c2_entry5_0422.h"
#include "poolrad/recovered/overlay_u3c6_slot_getters_cpu.h"
#include "poolrad/recovered/overlay_u38_helper_cluster_cpu.h"
#include "poolrad/recovered/overlay_u9e_character_pair_115c_cpu.h"
#include "poolrad/recovered/overlay_u9e_entry17_110d.h"
#include "poolrad/recovered/overlay_u9e_entry8_fullstate_compose_0de3.h"
#include "poolrad/recovered/overlay_u9e_entry9_roll_latch_0e2e.h"
#include "poolrad/recovered/overlay_u9e_list_append_0e52_cpu.h"
#include "poolrad/recovered/resident_00ba_sidecar_lookup_2199_cpu.h"
#include "poolrad/recovered/resident_00ba_target_reset_2637_cpu.h"
#include "poolrad/recovered/system_string_leaves_cpu.h"

#include <string.h>

#define RAM_MASK (PR_U38_001F_RAM_SIZE - 1u)

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & RAM_MASK;
}

static uint16_t read_word(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & RAM_MASK] << 8u));
}

static void write_word(uint8_t *ram, size_t at, uint16_t value)
{
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & RAM_MASK] = (uint8_t)(value >> 8u);
}

static void push16(uint8_t *ram, pr_u38_001f_cpu *cpu, uint16_t value)
{
    cpu->sp = (uint16_t)(cpu->sp - 2u);
    write_word(ram, physical(cpu->ss, cpu->sp), value);
}

static uint16_t pop16(const uint8_t *ram, pr_u38_001f_cpu *cpu)
{
    uint16_t value = read_word(ram, physical(cpu->ss, cpu->sp));
    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}

static void load_far(const uint8_t *ram, pr_u38_001f_cpu *cpu, size_t at)
{
    cpu->di = read_word(ram, at);
    cpu->es = read_word(ram, (at + 2u) & RAM_MASK);
}

static void push_target(uint8_t *ram, pr_u38_001f_cpu *cpu)
{
    push16(ram, cpu, read_word(ram, physical(cpu->ds, 0x6828u)));
    push16(ram, cpu, read_word(ram, physical(cpu->ds, 0x6826u)));
}

static void push_al(uint8_t *ram, pr_u38_001f_cpu *cpu, uint8_t value)
{
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | value);
    push16(ram, cpu, cpu->ax);
}

static void zero_ax(pr_u38_001f_cpu *cpu)
{
    cpu->ax = 0u;
    cpu->flags = (uint16_t)((cpu->flags & ~0x08D5u) | 0x0044u);
}

/* A nonzero entry resolves the loaded stub for a composed callee. The
 * dispatcher host receives the state before the stub executes. */
static pr_u38_18b5_status enter_call(uint8_t *ram, pr_u38_001f_cpu *cpu,
                                     uint16_t site, uint16_t stub, uint16_t entry)
{
    size_t at = physical(cpu->cs, site);
    uint16_t target_segment;
    uint16_t target_offset = stub;

    cpu->ip = site;
    if (ram[at] != 0x9Au || read_word(ram, (at + 1u) & RAM_MASK) != stub)
        return PR_U38_18B5_CODE;
    target_segment = read_word(ram, (at + 3u) & RAM_MASK);
    if (entry != 0u) {
        at = physical(target_segment, stub);
        if (ram[at] != 0xEAu || read_word(ram, (at + 1u) & RAM_MASK) != entry)
            return PR_U38_18B5_CODE;
        target_segment = read_word(ram, (at + 3u) & RAM_MASK);
        target_offset = entry;
    }
    push16(ram, cpu, cpu->cs);
    push16(ram, cpu, (uint16_t)(site + 5u));
    cpu->cs = target_segment;
    cpu->ip = target_offset;
    return PR_U38_18B5_RETURNED;
}

static pr_u38_18b5_status check_return(const pr_u38_001f_cpu *cpu, int stopped,
                                       uint16_t caller_cs, uint16_t return_ip)
{
    if (stopped)
        return PR_U38_18B5_CALLEE_STOP;
    if (cpu->cs != caller_cs || cpu->ip != return_ip)
        return PR_U38_18B5_TRANSFER;
    return PR_U38_18B5_RETURNED;
}

static pr_u38_18b5_status get_slot(uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
                                   size_t slot_visits, uint16_t site,
                                   uint16_t stub, uint16_t entry)
{
    uint16_t caller_cs = cpu->cs;
    pr_u3c6_getter_cpu inner;
    pr_u3c6_getter_status result;
    pr_u38_18b5_status status = enter_call(ram, cpu, site, stub, entry);

    if (status != PR_U38_18B5_RETURNED)
        return status;
    _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (slot getter)");
    memcpy(&inner, cpu, sizeof inner);
    result = pr_u3c6_slot_getter_cpu(ram, size, &inner, slot_visits);
    memcpy(cpu, &inner, sizeof inner);
    if (result == PR_U3C6_GETTER_TRANSFER)
        return PR_U38_18B5_TRANSFER;
    return check_return(cpu, result != PR_U3C6_GETTER_OK, caller_cs, (uint16_t)(site + 5u));
}

static pr_u38_18b5_status append(uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
                                 unsigned heap_steps, size_t links, uint16_t site)
{
    uint16_t caller_cs = cpu->cs;
    pr_u9e_0e52_cpu inner;
    pr_u9e_0e52_status result;
    pr_u38_18b5_status status = enter_call(ram, cpu, site, 0x0052u, 0x0E52u);

    if (status != PR_U38_18B5_RETURNED)
        return status;
    _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (append)");
    memcpy(&inner, cpu, sizeof inner);
    result = pr_u9e_list_append_0e52_cpu(ram, size, &inner, heap_steps, links, NULL);
    memcpy(cpu, &inner, sizeof inner);
    if (result == PR_U9E_0E52_TRANSFER)
        return PR_U38_18B5_TRANSFER;
    return check_return(cpu, result != PR_U9E_0E52_OK, caller_cs, (uint16_t)(site + 5u));
}

static void load_target(uint8_t *ram, pr_u38_001f_cpu *cpu)
{
    load_far(ram, cpu, physical(cpu->ss, (uint16_t)(cpu->bp + 0x0Cu)));
    load_far(ram, cpu, physical(cpu->es, (uint16_t)(cpu->di + 0x0108u)));
    cpu->ax = read_word(ram, physical(cpu->es, (uint16_t)(cpu->di + 0x0Au)));
    cpu->dx = read_word(ram, physical(cpu->es, (uint16_t)(cpu->di + 0x0Cu)));
    write_word(ram, physical(cpu->ds, 0x6826u), cpu->ax);
    write_word(ram, physical(cpu->ds, 0x6828u), cpu->dx);
}

static void push_actor(uint8_t *ram, pr_u38_001f_cpu *cpu)
{
    push16(ram, cpu, read_word(ram, physical(cpu->ss, (uint16_t)(cpu->bp + 0x0Eu))));
    push16(ram, cpu, read_word(ram, physical(cpu->ss, (uint16_t)(cpu->bp + 0x0Cu))));
}

static void push_record_key(uint8_t *ram, pr_u38_001f_cpu *cpu, uint8_t key)
{
    push_actor(ram, cpu);
    push_al(ram, cpu, key);
}

/* The getter through dispatcher sequences are byte-identical apart from
 * relocated operands. The same displacements locate all four calls. */
static pr_u38_18b5_status run_effect(uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
                                     const pr_u38_18b5_io *io, uint16_t getter_site)
{
    const uint16_t caller_cs = cpu->cs;
    const uint16_t first_append_site = (uint16_t)(getter_site + 0x09u);
    const uint16_t second_append_site = (uint16_t)(getter_site + 0x22u);
    const uint16_t dispatch_site = (uint16_t)(getter_site + 0x3Bu);
    pr_u38_18b5_status status;

    push_target(ram, cpu);
    status = get_slot(ram, size, cpu, io->slot_visits, getter_site, 0x006Bu, 0x0C5Fu);
    if (status != PR_U38_18B5_RETURNED)
        return status;

    push16(ram, cpu, cpu->ax);
    push_al(ram, cpu, 1u);
    status = append(ram, size, cpu, io->heap_steps, io->links, first_append_site);
    if (status != PR_U38_18B5_RETURNED)
        return status;

    push_target(ram, cpu);
    push_al(ram, cpu, 0x3Au);
    zero_ax(cpu);
    push16(ram, cpu, cpu->ax);
    push_al(ram, cpu, 0xFFu);
    push_al(ram, cpu, 0u);
    status = append(ram, size, cpu, io->heap_steps, io->links, second_append_site);
    if (status != PR_U38_18B5_RETURNED)
        return status;

    push_al(ram, cpu, 0x3Au);
    push_target(ram, cpu);
    zero_ax(cpu);
    cpu->dx = 0u;
    push16(ram, cpu, cpu->dx);
    push16(ram, cpu, cpu->ax);
    push_al(ram, cpu, 0u);
    status = enter_call(ram, cpu, dispatch_site, 0x0025u, 0u);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    return check_return(cpu, !io->dispatch || io->dispatch(io->context, ram, size, cpu),
                        caller_cs, (uint16_t)(dispatch_site + 5u));
}

static void return_outer(const uint8_t *ram, pr_u38_001f_cpu *cpu)
{
    cpu->bp = pop16(ram, cpu);
    cpu->ip = pop16(ram, cpu);
    cpu->cs = pop16(ram, cpu);
    cpu->sp = (uint16_t)(cpu->sp + 10u);
}

pr_u38_18b5_status pr_u38_handler_18b5_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, const pr_u38_18b5_io *io)
{
    pr_u38_18b5_status status;

    if (!ram || size != PR_U38_001F_RAM_SIZE || !cpu || !io || cpu->ip != 0x18B5u ||
        cpu->sp < 0x40u || cpu->sp > 0xFFF2u)
        return PR_U38_18B5_ARGUMENT;

    push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    load_target(ram, cpu);
    push_record_key(ram, cpu, 0x4Bu);
    cpu->ax = 0x00CFu;
    push16(ram, cpu, cpu->ax);

    status = run_effect(ram, size, cpu, io, 0x18E4u);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    return_outer(ram, cpu);
    return PR_U38_18B5_RETURNED;
}

static uint16_t subtract_flags(pr_u38_001f_cpu *cpu, uint16_t value, uint16_t limit,
                               uint16_t mask, uint16_t sign)
{
    const uint16_t result = (uint16_t)((value - limit) & mask);
    uint16_t flags = (uint16_t)(cpu->flags & ~0x08D5u);
    uint8_t parity = (uint8_t)result;

    parity ^= (uint8_t)(parity >> 4u);
    parity ^= (uint8_t)(parity >> 2u);
    parity ^= (uint8_t)(parity >> 1u);
    if ((parity & 1u) == 0u)
        flags |= 0x0004u;
    if (value < limit)
        flags |= 0x0001u;
    if (((value ^ limit ^ result) & 0x0010u) != 0u)
        flags |= 0x0010u;
    if (result == 0u)
        flags |= 0x0040u;
    if ((result & sign) != 0u)
        flags |= 0x0080u;
    if (((value ^ limit) & (value ^ result) & sign) != 0u)
        flags |= 0x0800u;
    cpu->flags = flags;
    return result;
}

static pr_u38_18b5_status copy_literal(uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
                                       uint16_t local, uint16_t literal, uint16_t site)
{
    const uint16_t caller_cs = cpu->cs;
    pr_system_leaf_cpu inner;
    pr_system_leaf_status result;
    pr_u38_18b5_status status;

    cpu->di = (uint16_t)(cpu->bp - local);
    push16(ram, cpu, cpu->ss);
    push16(ram, cpu, cpu->di);
    cpu->di = literal;
    push16(ram, cpu, cpu->cs);
    push16(ram, cpu, cpu->di);
    status = enter_call(ram, cpu, site, 0x0B0Bu, 0u);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (SYSTEM StrLoad)");
    memcpy(&inner, cpu, sizeof inner);
    result = pr_system_strload_0b0b(ram, size, &inner);
    memcpy(cpu, &inner, sizeof inner);
    return check_return(cpu, result != PR_SYSTEM_LEAF_RETURNED, caller_cs, (uint16_t)(site + 5u));
}

pr_u38_18b5_status pr_u38_handler_1935_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
    const pr_u38_18b5_io *io, pr_u38_1935_window window)
{
    uint16_t caller_cs;
    pr_u38_18b5_status status;

    if (!ram || size != PR_U38_001F_RAM_SIZE || !cpu || !io || cpu->ip != 0x1935u ||
        cpu->sp < 0x40u || cpu->sp > 0xFFF2u)
        return PR_U38_18B5_ARGUMENT;

    caller_cs = cpu->cs;
    push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->sp - 0x0Eu);
    load_target(ram, cpu);
    load_far(ram, cpu, physical(cpu->ds, 0x6826u));
    /* CMP replaces the arithmetic flags from SUB SP,0Eh. */
    (void)subtract_flags(cpu, ram[physical(cpu->es, (uint16_t)(cpu->di + 0x10u))],
                         0x13u, 0xFFu, 0x80u);
    if ((cpu->flags & 1u) != 0u) {
        push_record_key(ram, cpu, 0x4Au);
        zero_ax(cpu);
        push16(ram, cpu, cpu->ax);
        status = run_effect(ram, size, cpu, io, 0x1971u);
        if (status != PR_U38_18B5_RETURNED)
            return status;
        push_target(ram, cpu);
        status = copy_literal(ram, size, cpu, 0x0Du, 0x1928u, 0x19C3u);
        if (status != PR_U38_18B5_RETURNED)
            return status;
        push_al(ram, cpu, 0x0Au);
        push_al(ram, cpu, 1u);
        status = enter_call(ram, cpu, 0x19CEu, 0x16ECu, 0u);
        if (status != PR_U38_18B5_RETURNED)
            return status;
        status = check_return(cpu, !window || window(io->context, ram, size, cpu),
                              caller_cs, 0x19D3u);
        if (status != PR_U38_18B5_RETURNED)
            return status;
    }

    cpu->sp = cpu->bp;
    return_outer(ram, cpu);
    return PR_U38_18B5_RETURNED;
}

static size_t frame(const pr_u38_001f_cpu *cpu, int offset)
{
    return physical(cpu->ss, (uint16_t)(cpu->bp + offset));
}

static size_t field(const pr_u38_001f_cpu *cpu, uint16_t offset)
{
    return physical(cpu->es, (uint16_t)(cpu->di + offset));
}

static pr_u38_18b5_status call_host(uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
                                    pr_u38_18b5_host_call call, void *context,
                                    uint16_t site, uint16_t entry)
{
    const uint16_t caller_cs = cpu->cs;
    pr_u38_18b5_status status = enter_call(ram, cpu, site, entry, 0u);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    return check_return(cpu, !call || call(context, site, ram, size, cpu),
                        caller_cs, (uint16_t)(site + 5u));
}

typedef void (*push_character)(uint8_t *ram, pr_u38_001f_cpu *cpu);

static pr_u38_18b5_status push_slot_words(uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
                                         size_t slot_visits, push_character push_char,
                                         uint16_t first_site, uint16_t second_site)
{
    pr_u38_18b5_status status;

    push_char(ram, cpu);
    status = get_slot(ram, size, cpu, slot_visits, first_site, 0x005Cu, 0x0BE7u);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    push16(ram, cpu, cpu->ax);
    push_char(ram, cpu);
    status = get_slot(ram, size, cpu, slot_visits, second_site, 0x0061u, 0x0C0Fu);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    push16(ram, cpu, cpu->ax);
    return PR_U38_18B5_RETURNED;
}

static pr_u38_18b5_status show_comparison(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, size_t slot_visits,
    pr_u38_18b5_host_call call, void *context, const uint16_t sites[5], int reverse)
{
    pr_u38_18b5_status status;

    status = push_slot_words(ram, size, cpu, slot_visits,
                             reverse ? push_target : push_actor, sites[0], sites[1]);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    status = push_slot_words(ram, size, cpu, slot_visits,
                             reverse ? push_actor : push_target, sites[2], sites[3]);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    push_al(ram, cpu, 4u);
    push_al(ram, cpu, 0x2Du);
    return call_host(ram, size, cpu, call, context, sites[4], 0x1A29u);
}

static void push_local_address(uint8_t *ram, pr_u38_001f_cpu *cpu, int offset)
{
    cpu->di = (uint16_t)(cpu->bp + offset);
    push16(ram, cpu, cpu->ss);
    push16(ram, cpu, cpu->di);
}

static pr_u38_18b5_status lookup_sidecar(uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
                                        unsigned lookup_loopbacks, uint16_t site)
{
    const uint16_t caller_cs = cpu->cs;
    pr_res_2199_cpu inner;
    pr_res_2199_status result;
    pr_u38_18b5_status status;

    status = enter_call(ram, cpu, site, 0x2199u, 0u);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (resident sidecar lookup)");
    memcpy(&inner, cpu, sizeof inner);
    result = pr_res_00ba_2199_cpu(ram, size, &inner, lookup_loopbacks);
    memcpy(cpu, &inner, sizeof inner);
    return check_return(cpu, result != PR_RES_2199_OK, caller_cs, (uint16_t)(site + 5u));
}

static void save_scan_link(uint8_t *ram, pr_u38_001f_cpu *cpu, uint16_t offset)
{
    cpu->ax = read_word(ram, field(cpu, offset));
    cpu->dx = read_word(ram, field(cpu, (uint16_t)(offset + 2u)));
    write_word(ram, frame(cpu, -4), cpu->ax);
    write_word(ram, frame(cpu, -2), cpu->dx);
}

static int scan_record_matches(const uint8_t *ram, pr_u38_001f_cpu *cpu)
{
    load_far(ram, cpu, frame(cpu, -4));
    if (subtract_flags(cpu, ram[field(cpu, 0x34u)], 0u, 0xFFu, 0x80u) == 0u)
        return 0;
    return subtract_flags(cpu, ram[field(cpu, 0x2Fu)], 0x76u, 0xFFu, 0x80u) == 0u ||
           subtract_flags(cpu, ram[field(cpu, 0x30u)], 0x76u, 0xFFu, 0x80u) == 0u ||
           subtract_flags(cpu, ram[field(cpu, 0x31u)], 0x76u, 0xFFu, 0x80u) == 0u;
}

static pr_u38_18b5_status scan_target(uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
                                      const pr_u38_1cad_io *io)
{
    static const uint16_t reverse_sites[] = {0x1DCCu, 0x1DDAu, 0x1DE6u, 0x1DF2u, 0x1DFEu};
    size_t remaining = io->list_visits;
    pr_u38_18b5_status status;

    ram[frame(cpu, -5)] = 0u;
    load_far(ram, cpu, physical(cpu->ds, 0x6826u));
    save_scan_link(ram, cpu, 0xC8u);
    for (;;) {
        cpu->ax = (uint16_t)(read_word(ram, frame(cpu, -4)) | read_word(ram, frame(cpu, -2)));
        if (subtract_flags(cpu, cpu->ax, 0u, 0xFFFFu, 0x8000u) == 0u ||
            subtract_flags(cpu, ram[frame(cpu, -5)], 0u, 0xFFu, 0x80u) != 0u)
            return PR_U38_18B5_RETURNED;
        if (remaining == 0u) {
            cpu->ip = 0x1D77u;
            return PR_U38_18B5_LIMIT;
        }
        --remaining;
        if (scan_record_matches(ram, cpu)) {
            push_target(ram, cpu);
            status = copy_literal(ram, size, cpu, 0x16u, 0x1C96u, 0x1DB4u);
            if (status != PR_U38_18B5_RETURNED)
                return status;
            push_al(ram, cpu, 0x0Cu);
            push_al(ram, cpu, 0u);
            status = call_host(ram, size, cpu, io->call, io->context, 0x1DBFu, 0x16ECu);
            if (status != PR_U38_18B5_RETURNED)
                return status;
            status = show_comparison(ram, size, cpu, io->slot_visits,
                                     io->call, io->context, reverse_sites, 1);
            if (status != PR_U38_18B5_RETURNED)
                return status;
            ram[frame(cpu, -5)] = 1u;
            cpu->ax = read_word(ram, frame(cpu, 0x0C));
            cpu->dx = read_word(ram, frame(cpu, 0x0E));
            write_word(ram, physical(cpu->ds, 0x6826u), cpu->ax);
            write_word(ram, physical(cpu->ds, 0x6828u), cpu->dx);
        }
        load_far(ram, cpu, frame(cpu, -4));
        save_scan_link(ram, cpu, 0x2Au);
    }
}

static pr_u38_18b5_status enter_near_call(uint8_t *ram, pr_u38_001f_cpu *cpu,
                                          uint16_t site, uint16_t target)
{
    const uint16_t return_ip = (uint16_t)(site + 3u);
    const size_t at = physical(cpu->cs, site);

    push16(ram, cpu, cpu->cs);
    cpu->ip = site;
    if (ram[at] != 0xE8u ||
        read_word(ram, (at + 1u) & RAM_MASK) != (uint16_t)(target - return_ip))
        return PR_U38_18B5_CODE;
    push16(ram, cpu, return_ip);
    cpu->ip = target;
    return PR_U38_18B5_RETURNED;
}

static pr_u38_18b5_status call_final_notice(uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
                                            const pr_u38_1cad_io *io)
{
    const uint16_t caller_cs = cpu->cs;
    pr_u38_18b5_status status;

    push_target(ram, cpu);
    push_al(ram, cpu, 7u);
    status = copy_literal(ram, size, cpu, 0x13u, 0x1CA3u, 0x1E54u);
    if (status != PR_U38_18B5_RETURNED)
        return status;

    status = enter_near_call(ram, cpu, 0x1E5Au, 0x0058u);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    return check_return(cpu, !io->call || io->call(io->context, 0x1E5Au, ram, size, cpu),
                        caller_cs, 0x1E5Du);
}

pr_u38_18b5_status pr_u38_handler_1cad_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, const pr_u38_1cad_io *io)
{
    static const uint16_t forward_sites[] = {0x1CF8u, 0x1D04u, 0x1D12u, 0x1D20u, 0x1D2Cu};
    pr_u38_18b5_status status;

    if (!ram || size != PR_U38_001F_RAM_SIZE || !cpu || !io || cpu->ip != 0x1CADu)
        return PR_U38_18B5_ARGUMENT;

    push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = subtract_flags(cpu, cpu->sp, 0x16u, 0xFFFFu, 0x8000u);
    load_target(ram, cpu);
    push_actor(ram, cpu);
    status = copy_literal(ram, size, cpu, 0x12u, 0x1C8Du, 0x1CDAu);
    if (status != PR_U38_18B5_RETURNED)
        return status;

    push_al(ram, cpu, 0x0Au);
    push_al(ram, cpu, 0u);
    status = call_host(ram, size, cpu, io->call, io->context, 0x1CE5u, 0x16ECu);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    push_al(ram, cpu, 0x12u);
    status = call_host(ram, size, cpu, io->call, io->context, 0x1CEDu, 0x19DEu);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    status = show_comparison(ram, size, cpu, io->slot_visits,
                             io->call, io->context, forward_sites, 0);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    push_record_key(ram, cpu, 0x7Fu);
    push_local_address(ram, cpu, -9);
    status = lookup_sidecar(ram, size, cpu, io->lookup_loopbacks, 0x1D3Fu);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    if (subtract_flags(cpu, (uint8_t)cpu->ax, 0u, 0xFFu, 0x80u) != 0u) {
        status = scan_target(ram, size, cpu, io);
        if (status != PR_U38_18B5_RETURNED)
            return status;
    }

    push_target(ram, cpu);
    push_al(ram, cpu, 1u);
    push_al(ram, cpu, 0u);
    status = call_host(ram, size, cpu, io->call, io->context, 0x1E36u, 0x0043u);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    if (subtract_flags(cpu, (uint8_t)cpu->ax, 0u, 0xFFu, 0x80u) == 0u) {
        status = call_final_notice(ram, size, cpu, io);
        if (status != PR_U38_18B5_RETURNED)
            return status;
    }

    cpu->sp = cpu->bp;
    return_outer(ram, cpu);
    return PR_U38_18B5_RETURNED;
}

static pr_u38_18b5_status check_line(uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
                                    const pr_u38_1e77_io *io)
{
    const uint16_t caller_cs = cpu->cs;
    pr_u3c2_0422_cpu inner;
    pr_u3c2_0422_status result;
    pr_u38_18b5_status status;

    status = push_slot_words(ram, size, cpu, io->slot_visits, push_actor, 0x1ED4u, 0x1EE0u);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    push_local_address(ram, cpu, -7);
    push_local_address(ram, cpu, -8);
    push_local_address(ram, cpu, -2);
    push16(ram, cpu, read_word(ram, physical(cpu->ds, 0x6718u)));
    push16(ram, cpu, read_word(ram, physical(cpu->ds, 0x6716u)));
    status = enter_call(ram, cpu, 0x1EFDu, 0x0039u, 0x0422u);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (U3C2 line check)");
    memcpy(&inner, cpu, sizeof inner);
    result = pr_u3c2_line_check_0422(ram, size, &inner, io->line_iterations);
    memcpy(cpu, &inner, sizeof inner);
    return check_return(cpu, result != PR_U3C2_0422_OK, caller_cs, 0x1F02u);
}

static pr_u38_18b5_status show_line_effect(uint8_t *ram, size_t size,
                                           pr_u38_001f_cpu *cpu,
                                           const pr_u38_1e77_io *io)
{
    static const uint16_t comparison_sites[] = {0x1F37u, 0x1F43u, 0x1F51u, 0x1F5Fu, 0x1F6Bu};
    pr_u38_18b5_status status;
    uint16_t amount;

    push_actor(ram, cpu);
    status = copy_literal(ram, size, cpu, 0x11u, 0x1E63u, 0x1F19u);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    push_al(ram, cpu, 0x0Au);
    push_al(ram, cpu, 0u);
    status = call_host(ram, size, cpu, io->call, io->context, 0x1F24u, 0x16ECu);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    push_al(ram, cpu, 0x12u);
    status = call_host(ram, size, cpu, io->call, io->context, 0x1F2Cu, 0x19DEu);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    status = show_comparison(ram, size, cpu, io->slot_visits,
                             io->call, io->context, comparison_sites, 0);
    if (status != PR_U38_18B5_RETURNED)
        return status;

    ram[physical(cpu->ds, 0x681Bu)] = 0x0Au;
    push_target(ram, cpu);
    push_al(ram, cpu, 0x0Bu);
    push16(ram, cpu, 0u);
    load_far(ram, cpu, frame(cpu, 0x0C));
    amount = ram[field(cpu, 0x010Eu)];
    if ((amount & 0x80u) != 0u)
        amount |= 0xFF00u;
    cpu->cx = (uint16_t)((cpu->cx & 0xFF00u) | 7u);
    cpu->ax = (uint16_t)(((uint32_t)amount << 7u) + 0x0Cu);
    /* ADD AX,0Ch has no carry, auxiliary carry or overflow for these
     * shifted signed bytes. Its flags replace the XOR and SHL flags. */
    (void)subtract_flags(cpu, cpu->ax, 0u, 0xFFFFu, 0x8000u);
    push16(ram, cpu, cpu->ax);
    push_al(ram, cpu, 1u);
    push_al(ram, cpu, 1u);
    load_far(ram, cpu, frame(cpu, 0x0C));
    load_far(ram, cpu, field(cpu, 0x0108u));
    push16(ram, cpu, read_word(ram, field(cpu, 0x0Cu)));
    push16(ram, cpu, read_word(ram, field(cpu, 0x0Au)));
    push_al(ram, cpu, 4u);
    push_al(ram, cpu, 0xFEu);
    status = call_host(ram, size, cpu, io->call, io->context, 0x1FB0u, 0x0043u);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    push16(ram, cpu, cpu->ax);
    status = copy_literal(ram, size, cpu, 0x13u, 0x1E6Cu, 0x1FC0u);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    return call_host(ram, size, cpu, io->call, io->context, 0x1FC5u, 0x0084u);
}

pr_u38_18b5_status pr_u38_handler_1e77_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, const pr_u38_1e77_io *io)
{
    pr_u38_18b5_status status;

    if (!ram || size != PR_U38_001F_RAM_SIZE || !cpu || !io || cpu->ip != 0x1E77u)
        return PR_U38_18B5_ARGUMENT;

    push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = subtract_flags(cpu, cpu->sp, 0x14u, 0xFFFFu, 0x8000u);
    load_target(ram, cpu);
    push_target(ram, cpu);
    status = get_slot(ram, size, cpu, io->slot_visits, 0x1E9Cu, 0x005Cu, 0x0BE7u);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    ram[frame(cpu, -7)] = (uint8_t)cpu->ax;
    push_target(ram, cpu);
    status = get_slot(ram, size, cpu, io->slot_visits, 0x1EACu, 0x0061u, 0x0C0Fu);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    ram[frame(cpu, -8)] = (uint8_t)cpu->ax;

    push_actor(ram, cpu);
    push_target(ram, cpu);
    status = call_host(ram, size, cpu, io->call, io->context, 0x1EC2u, 0x0048u);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    if (subtract_flags(cpu, (uint8_t)cpu->ax, 0u, 0xFFu, 0x80u) == 0u)
        goto finish;

    status = check_line(ram, size, cpu, io);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    if (subtract_flags(cpu, (uint8_t)cpu->ax, 0u, 0xFFu, 0x80u) == 0u)
        goto finish;
    status = show_line_effect(ram, size, cpu, io);
    if (status != PR_U38_18B5_RETURNED)
        return status;

    push_target(ram, cpu);
    push_al(ram, cpu, 0x0Bu);
    push_local_address(ram, cpu, -6);
    status = lookup_sidecar(ram, size, cpu, io->lookup_loopbacks, 0x1FDAu);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    if (subtract_flags(cpu, (uint8_t)cpu->ax, 0u, 0xFFu, 0x80u) != 0u) {
        push_al(ram, cpu, 0x0Bu);
        push_target(ram, cpu);
        push16(ram, cpu, read_word(ram, frame(cpu, -4)));
        push16(ram, cpu, read_word(ram, frame(cpu, -6)));
        push_al(ram, cpu, 0u);
        status = call_host(ram, size, cpu, io->call, io->context, 0x1FF7u, 0x0025u);
        if (status != PR_U38_18B5_RETURNED)
            return status;
    }

finish:
    cpu->sp = cpu->bp;
    return_outer(ram, cpu);
    return PR_U38_18B5_RETURNED;
}

static pr_u38_18b5_status roll_dice(uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
                                    unsigned max_system_calls, uint16_t site)
{
    const uint16_t caller_cs = cpu->cs;
    pr_u9e_entry8_compose_cpu inner;
    pr_u9e_entry8_compose_status result;
    pr_u38_18b5_status status;

    status = enter_call(ram, cpu, site, 0x0048u, 0x0DE3u);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (U9E +0DE3)");
    memcpy(&inner, cpu, sizeof inner);
    result = pr_u9e_entry8_fullstate_compose_0de3(ram, size, &inner, max_system_calls);
    memcpy(cpu, &inner, sizeof inner);
    if (result == PR_U9E_ENTRY8_COMPOSE_SYSTEM_TRANSFER ||
        result == PR_U9E_ENTRY8_COMPOSE_RETURN_TRANSFER)
        return PR_U38_18B5_TRANSFER;
    return check_return(cpu, result != PR_U9E_ENTRY8_COMPOSE_RETURNED,
                        caller_cs, (uint16_t)(site + 5u));
}

pr_u38_18b5_status pr_u38_handler_23ec_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, const pr_u38_23ec_io *io)
{
    pr_u38_18b5_status status;
    uint16_t caller_cs;

    if (!ram || size != PR_U38_001F_RAM_SIZE || !cpu || !io || cpu->ip != 0x23ECu)
        return PR_U38_18B5_ARGUMENT;

    push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = subtract_flags(cpu, cpu->sp, 0x10u, 0xFFFFu, 0x8000u);
    load_target(ram, cpu);
    push_target(ram, cpu);
    push_al(ram, cpu, 0x32u);
    push_local_address(ram, cpu, -4);
    status = lookup_sidecar(ram, size, cpu, io->lookup_loopbacks, 0x2419u);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    if (subtract_flags(cpu, (uint8_t)cpu->ax, 0u, 0xFFu, 0x80u) != 0u)
        goto finish;

    push_target(ram, cpu);
    push_al(ram, cpu, 0x32u);
    cpu->ax = 0x3840u;
    push16(ram, cpu, cpu->ax);
    push_al(ram, cpu, 0xFFu);
    push_al(ram, cpu, 1u);
    status = append(ram, size, cpu, io->heap_steps, io->links, 0x2437u);
    if (status != PR_U38_18B5_RETURNED)
        return status;

    push_target(ram, cpu);
    push_al(ram, cpu, 0x39u);
    cpu->ax = 0xA8C0u;
    push16(ram, cpu, cpu->ax);
    push_al(ram, cpu, 1u);
    push_al(ram, cpu, 6u);
    status = roll_dice(ram, size, cpu, io->roll_system_calls, 0x2451u);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    cpu->cx = (uint16_t)((cpu->cx & 0xFF00u) | 4u);
    cpu->ax = (uint16_t)(((uint16_t)(uint8_t)cpu->ax << 4u) + 0x0Fu);
    /* ADD replaces XOR/SHL flags. The zero-extended byte shifted by
     * four has no carry, auxiliary carry or overflow on adding 0Fh. */
    (void)subtract_flags(cpu, cpu->ax, 0u, 0xFFFFu, 0x8000u);
    push16(ram, cpu, cpu->ax);
    push_al(ram, cpu, 1u);
    status = append(ram, size, cpu, io->heap_steps, io->links, 0x2463u);
    if (status != PR_U38_18B5_RETURNED)
        return status;

    push_target(ram, cpu);
    status = copy_literal(ram, size, cpu, 0x10u, 0x23E0u, 0x247Au);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    push_al(ram, cpu, 0x0Au);
    push_al(ram, cpu, 1u);
    caller_cs = cpu->cs;
    status = enter_call(ram, cpu, 0x2485u, 0x16ECu, 0u);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    status = check_return(cpu, !io->window || io->window(io->context, ram, size, cpu),
                          caller_cs, 0x248Au);
    if (status != PR_U38_18B5_RETURNED)
        return status;

finish:
    cpu->sp = cpu->bp;
    return_outer(ram, cpu);
    return PR_U38_18B5_RETURNED;
}

static pr_u38_18b5_status clear_state(uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
                                     uint16_t site)
{
    const uint16_t caller_cs = cpu->cs;
    pr_u38c_cpu inner;
    pr_u38c_status result;
    pr_u38_18b5_status status;

    push_al(ram, cpu, 0u);
    status = enter_near_call(ram, cpu, site, 0u);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (U38 +0000 helper)");
    memcpy(&inner, cpu, sizeof inner);
    result = pr_u38_helper_0000_cpu(ram, size, &inner);
    memcpy(cpu, &inner, sizeof inner);
    if (result == PR_U38C_TRANSFER)
        return PR_U38_18B5_TRANSFER;
    return check_return(cpu, result != PR_U38C_OK, caller_cs, (uint16_t)(site + 3u));
}

pr_u38_18b5_status pr_u38_handler_2556_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
    pr_u38_1935_window window, void *context)
{
    pr_u38_18b5_status status;

    if (!ram || size != PR_U38_001F_RAM_SIZE || !cpu || cpu->ip != 0x2556u)
        return PR_U38_18B5_ARGUMENT;

    push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->sp - 0x0Eu); /* CMP replaces the SUB flags. */
    if (subtract_flags(cpu, ram[physical(cpu->ds, 0x681Bu)], 0x0Fu, 0xFFu, 0x80u) == 0u) {
        const uint16_t caller_cs = cpu->cs;

        status = clear_state(ram, size, cpu, 0x2567u);
        if (status != PR_U38_18B5_RETURNED)
            return status;
        push_actor(ram, cpu);
        status = copy_literal(ram, size, cpu, 0x0Eu, 0x2548u, 0x257Au);
        if (status != PR_U38_18B5_RETURNED)
            return status;
        push_al(ram, cpu, 0x0Au);
        push_al(ram, cpu, 1u);
        status = enter_call(ram, cpu, 0x2585u, 0x16ECu, 0u);
        if (status != PR_U38_18B5_RETURNED)
            return status;
        status = check_return(cpu, !window || window(context, ram, size, cpu),
                              caller_cs, 0x258Au);
        if (status != PR_U38_18B5_RETURNED)
            return status;
    } else {
        const uint8_t bit = (uint8_t)(ram[physical(cpu->ds, 0x6819u)] & 4u);
        cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | bit);
        if (subtract_flags(cpu, bit, 0u, 0xFFu, 0x80u) != 0u) {
            status = clear_state(ram, size, cpu, 0x2599u);
            if (status != PR_U38_18B5_RETURNED)
                return status;
        }
    }

    cpu->sp = cpu->bp;
    return_outer(ram, cpu);
    return PR_U38_18B5_RETURNED;
}

pr_u38_18b5_status pr_u38_handler_2610_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
    pr_u38_18b5_host_call notice, void *context)
{
    pr_u38_18b5_status status;
    uint16_t caller_cs;

    if (!ram || size != PR_U38_001F_RAM_SIZE || !cpu || cpu->ip != 0x2610u)
        return PR_U38_18B5_ARGUMENT;

    push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->sp - 0x0Cu); /* CMP replaces the SUB flags. */
    load_far(ram, cpu, frame(cpu, 8));
    ram[field(cpu, 4u)] = 0u;
    load_far(ram, cpu, frame(cpu, 0x0C));
    if (subtract_flags(cpu, ram[field(cpu, 0x010Du)], 0u, 0xFFu, 0x80u) != 0u) {
        caller_cs = cpu->cs;
        push_actor(ram, cpu);
        push_al(ram, cpu, 6u);
        status = copy_literal(ram, size, cpu, 0x0Bu, 0x2605u, 0x263Cu);
        if (status != PR_U38_18B5_RETURNED)
            return status;
        status = enter_near_call(ram, cpu, 0x2642u, 0x0058u);
        if (status != PR_U38_18B5_RETURNED)
            return status;
        status = check_return(cpu, !notice || notice(context, 0x2642u, ram, size, cpu),
                              caller_cs, 0x2645u);
        if (status != PR_U38_18B5_RETURNED)
            return status;
    }

    cpu->sp = cpu->bp;
    return_outer(ram, cpu);
    return PR_U38_18B5_RETURNED;
}

static pr_u38_18b5_status release_sidecar(uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
                                         const pr_u9e_0026_limits *limits, uint16_t site)
{
    const uint16_t caller_cs = cpu->cs;
    pr_u9e_0026_cpu inner;
    pr_u9e_0026_status result;
    pr_u38_18b5_status status = enter_call(ram, cpu, site, 0x002Au, 0x0026u);

    if (status != PR_U38_18B5_RETURNED)
        return status;
    _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (U9E +0026)");
    memcpy(&inner, cpu, sizeof inner);
    result = pr_u9e_list_release_0026_cpu(ram, size, &inner, limits, NULL);
    memcpy(cpu, &inner, sizeof inner);
    if (result == PR_U9E_0026_TRANSFER)
        return PR_U38_18B5_TRANSFER;
    return check_return(cpu, result != PR_U9E_0026_OK, caller_cs, (uint16_t)(site + 5u));
}

pr_u38_18b5_status pr_u38_handler_2730_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, const pr_u38_2730_io *io)
{
    pr_u38_18b5_status status;

    if (!ram || size != PR_U38_001F_RAM_SIZE || !cpu || !io || cpu->ip != 0x2730u)
        return PR_U38_18B5_ARGUMENT;

    push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->sp - 2u); /* The local CMP replaces these flags. */
    ram[frame(cpu, -1)] = 0u;
    load_far(ram, cpu, frame(cpu, 0x0C));
    if (ram[field(cpu, 0x010Cu)] == 5u) {
        uint8_t rank;

        load_far(ram, cpu, field(cpu, 0x0108u));
        rank = ram[field(cpu, 0x0Eu)];
        if (rank < 6u) {
            cpu->dx = rank;
            cpu->ax = (uint16_t)(6u - rank);
            ram[frame(cpu, -1)] = (uint8_t)cpu->ax;
        }
    }
    load_far(ram, cpu, frame(cpu, 0x0C));
    if (ram[field(cpu, 0x010Cu)] == 4u)
        ram[frame(cpu, -1)] = 6u;
    if (subtract_flags(cpu, ram[frame(cpu, -1)], 0u, 0xFFu, 0x80u) == 0u)
        goto finish;

    push_actor(ram, cpu);
    push_al(ram, cpu, ram[frame(cpu, -1)]);
    status = call_host(ram, size, cpu, io->probe, io->context, 0x278Bu, 0x008Eu);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    /* OR AL,AL produces the same modeled flags as subtracting zero. */
    if (subtract_flags(cpu, (uint8_t)cpu->ax, 0u, 0xFFu, 0x80u) == 0u)
        goto finish;

    push_actor(ram, cpu);
    push_al(ram, cpu, 0x5Fu);
    push_al(ram, cpu, 1u);
    push_al(ram, cpu, 4u);
    status = roll_dice(ram, size, cpu, io->roll_system_calls, 0x27A3u);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    /* XOR AH,AH clears CF. INC AX can set AF, but cannot overflow here. */
    cpu->ax = (uint16_t)((uint8_t)cpu->ax + 1u);
    (void)subtract_flags(cpu, cpu->ax, 0u, 0xFFFFu, 0x8000u);
    if ((cpu->ax & 0x0Fu) == 0u)
        cpu->flags |= 0x0010u;
    push16(ram, cpu, cpu->ax);
    push_al(ram, cpu, 0xFFu);
    push_al(ram, cpu, 1u);
    status = append(ram, size, cpu, io->heap_steps, io->links, 0x27B2u);
    if (status != PR_U38_18B5_RETURNED)
        return status;

    load_far(ram, cpu, frame(cpu, 8));
    ram[field(cpu, 4u)] = 0u;
    push_actor(ram, cpu);
    push_al(ram, cpu, 0x63u);
    push16(ram, cpu, read_word(ram, frame(cpu, 0x0A)));
    push16(ram, cpu, read_word(ram, frame(cpu, 8)));
    status = release_sidecar(ram, size, cpu, &io->release, 0x27CEu);
    if (status != PR_U38_18B5_RETURNED)
        return status;

finish:
    cpu->sp = cpu->bp;
    return_outer(ram, cpu);
    return PR_U38_18B5_RETURNED;
}

pr_u38_18b5_status pr_u38_handler_2866_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, const pr_u38_2866_io *io)
{
    pr_u38_18b5_status status;

    if (!ram || size != PR_U38_001F_RAM_SIZE || !cpu || !io || cpu->ip != 0x2866u)
        return PR_U38_18B5_ARGUMENT;

    push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = subtract_flags(cpu, cpu->sp, 2u, 0xFFFFu, 0x8000u);
    push_actor(ram, cpu);
    load_far(ram, cpu, frame(cpu, 0x0C));
    push_al(ram, cpu, ram[field(cpu, 0x32u)]);
    status = call_host(ram, size, cpu, io->probe, io->context, 0x287Au, 0x008Eu);
    if (status != PR_U38_18B5_RETURNED)
        return status;

    /* OR AL,AL produces the same modeled flags as subtracting zero. */
    if (subtract_flags(cpu, (uint8_t)cpu->ax, 0u, 0xFFu, 0x80u) == 0u) {
        const uint16_t caller_cs = cpu->cs;
        pr_u38_001f_status result;

        push_actor(ram, cpu);
        push_al(ram, cpu, 0x66u);
        load_far(ram, cpu, frame(cpu, 8));
        push_al(ram, cpu, ram[field(cpu, 3u)]);
        cpu->ax = 1u;
        push16(ram, cpu, cpu->ax);
        status = enter_near_call(ram, cpu, 0x2899u, 0x001Fu);
        if (status != PR_U38_18B5_RETURNED)
            return status;
        result = pr_u38_gated_append_001f_cpu(ram, size, cpu, io->heap_steps, io->links, NULL);
        if (result == PR_U38_001F_TRANSFER)
            return PR_U38_18B5_TRANSFER;
        status = check_return(cpu, result != PR_U38_001F_OK, caller_cs, 0x289Cu);
        if (status != PR_U38_18B5_RETURNED)
            return status;
        ram[frame(cpu, -1)] = (uint8_t)cpu->ax;
    }

    cpu->sp = cpu->bp;
    return_outer(ram, cpu);
    return PR_U38_18B5_RETURNED;
}

static pr_u38_18b5_status update_record_28bf(uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
                                           const pr_u3c6_1298_cpu_hooks *hooks)
{
    const uint16_t caller_cs = cpu->cs;
    pr_u3c6_1298_cpu inner;
    pr_u3c6_1298_cpu_status result;
    pr_u38_18b5_status status = enter_call(ram, cpu, 0x28D9u, 0x007Fu, 0x1298u);

    if (status != PR_U38_18B5_RETURNED)
        return status;
    _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (U3C6 +1298)");
    memcpy(&inner, cpu, sizeof inner);
    result = pr_u3c6_1298_cpu_run(ram, size, &inner, PR_U3C6_1298_RETF_CONTIGUOUS_PHYSICAL, hooks);
    memcpy(cpu, &inner, sizeof inner);
    if (result == PR_U3C6_1298_CPU_CALLEE_TRANSFER || result == PR_U3C6_1298_CPU_RETURN_CHANGED)
        return PR_U38_18B5_TRANSFER;
    return check_return(cpu, result != PR_U3C6_1298_CPU_RETURNED, caller_cs, 0x28DEu);
}

pr_u38_18b5_status pr_u38_handler_28bf_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, const pr_u38_28bf_io *io)
{
    pr_u38_18b5_status status;

    if (!ram || size != PR_U38_001F_RAM_SIZE || !cpu || !io || cpu->ip != 0x28BFu)
        return PR_U38_18B5_ARGUMENT;

    push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = subtract_flags(cpu, cpu->sp, 0x1Au, 0xFFFFu, 0x8000u);
    load_far(ram, cpu, frame(cpu, 8));
    ram[field(cpu, 4u)] = 0u;

    push_actor(ram, cpu);
    push_al(ram, cpu, 3u);
    push_al(ram, cpu, 0u);
    status = update_record_28bf(ram, size, cpu, &io->record);
    if (status != PR_U38_18B5_RETURNED)
        return status;

    push_actor(ram, cpu);
    push_al(ram, cpu, 3u);
    status = copy_literal(ram, size, cpu, 0x1Au, 0x28A5u, 0x28F1u);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    status = call_host(ram, size, cpu, io->display, io->context, 0x28F6u, 0x0057u);
    if (status != PR_U38_18B5_RETURNED)
        return status;

    cpu->sp = cpu->bp;
    return_outer(ram, cpu);
    return PR_U38_18B5_RETURNED;
}

pr_u38_18b5_status pr_u38_handler_2901_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
    pr_u38_18b5_host_call linked_effect, void *context)
{
    pr_u38_18b5_status status;
    uint16_t caller_cs;

    if (!ram || size != PR_U38_001F_RAM_SIZE || !cpu || cpu->ip != 0x2901u)
        return PR_U38_18B5_ARGUMENT;

    caller_cs = cpu->cs;
    push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push_actor(ram, cpu);
    push_al(ram, cpu, 0x3Cu);
    status = enter_near_call(ram, cpu, 0x290Eu, 0x0FACu);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    status = check_return(cpu, !linked_effect || linked_effect(context, 0x290Eu, ram, size, cpu),
                          caller_cs, 0x2911u);
    if (status != PR_U38_18B5_RETURNED)
        return status;

    return_outer(ram, cpu);
    return PR_U38_18B5_RETURNED;
}

static pr_u38_18b5_status reset_actor_2c1c(uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu)
{
    const uint16_t caller_cs = cpu->cs;
    pr_res_2637_cpu inner;
    pr_res_2637_status result;
    pr_u38_18b5_status status;

    push_actor(ram, cpu);
    status = enter_call(ram, cpu, 0x2C6Bu, 0x2637u, 0u);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (resident :2637)");
    memcpy(&inner, cpu, sizeof inner);
    result = pr_res_00ba_target_reset_2637_cpu(ram, size, &inner);
    memcpy(cpu, &inner, sizeof inner);
    return check_return(cpu, result != PR_RES_2637_OK, caller_cs, 0x2C70u);
}

static pr_u38_18b5_status show_target_2c1c(uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
                                           const pr_u38_2c1c_io *io)
{
    pr_u38_18b5_status status;

    push_actor(ram, cpu);
    status = copy_literal(ram, size, cpu, 0x0Cu, 0x2C11u, 0x2C83u);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    push_al(ram, cpu, 0x0Au);
    push_al(ram, cpu, 1u);
    status = call_host(ram, size, cpu, io->call, io->context, 0x2C8Eu, 0x16ECu);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    push_al(ram, cpu, 0x17u);
    status = call_host(ram, size, cpu, io->call, io->context, 0x2C96u, 0x19DEu);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    status = push_slot_words(ram, size, cpu, io->slot_visits, push_actor, 0x2CA1u, 0x2CADu);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    status = push_slot_words(ram, size, cpu, io->slot_visits, push_target, 0x2CBBu, 0x2CC9u);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    push_al(ram, cpu, 1u);
    push_al(ram, cpu, 0x1Eu);
    return call_host(ram, size, cpu, io->call, io->context, 0x2CD5u, 0x1A29u);
}

static pr_u38_18b5_status latch_2c1c(uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
                                    unsigned max_system_calls)
{
    const uint16_t caller_cs = cpu->cs;
    pr_roll_chain_cpu inner;
    pr_roll_chain_status result;
    pr_u38_18b5_status status;

    push_target(ram, cpu);
    push_al(ram, cpu, 8u);
    push_al(ram, cpu, 4u);
    status = enter_call(ram, cpu, 0x2CE8u, 0x004Du, 0x0E2Eu);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (U9E +0E2E)");
    memcpy(&inner, cpu, sizeof inner);
    result = pr_u9e_roll_latch_0e2e_cpu(ram, size, &inner, max_system_calls, NULL);
    memcpy(cpu, &inner, sizeof inner);
    if (result == PR_ROLL_CHAIN_TRANSFER)
        return PR_U38_18B5_TRANSFER;
    return check_return(cpu, result != PR_ROLL_CHAIN_RETURNED, caller_cs, 0x2CEDu);
}

pr_u38_18b5_status pr_u38_handler_2c1c_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, const pr_u38_2c1c_io *io)
{
    pr_u38_18b5_status status;

    if (!ram || size != PR_U38_001F_RAM_SIZE || !cpu || !io || cpu->ip != 0x2C1Cu)
        return PR_U38_18B5_ARGUMENT;

    push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = subtract_flags(cpu, cpu->sp, 0x0Cu, 0xFFFFu, 0x8000u);
    load_target(ram, cpu);
    push_al(ram, cpu, 1u);
    push_al(ram, cpu, 0x64u);
    status = roll_dice(ram, size, cpu, io->roll_system_calls, 0x2C3Fu);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    (void)subtract_flags(cpu, (uint8_t)cpu->ax, 0x19u, 0xFFu, 0x80u);
    if ((cpu->flags & 0x0041u) == 0u)
        goto finish;

    push_actor(ram, cpu);
    push_target(ram, cpu);
    status = call_host(ram, size, cpu, io->call, io->context, 0x2C59u, 0x255Bu);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    (void)subtract_flags(cpu, (uint8_t)cpu->ax, 4u, 0xFFu, 0x80u);
    if ((cpu->flags & 1u) == 0u)
        goto finish;

    status = reset_actor_2c1c(ram, size, cpu);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    ram[frame(cpu, -1)] = (uint8_t)cpu->ax;
    status = show_target_2c1c(ram, size, cpu, io);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    status = latch_2c1c(ram, size, cpu, io->roll_system_calls);
    if (status != PR_U38_18B5_RETURNED)
        return status;

    push16(ram, cpu, cpu->ax);
    push_al(ram, cpu, 2u);
    push_target(ram, cpu);
    push_al(ram, cpu, 3u);
    push_al(ram, cpu, 0u);
    status = call_host(ram, size, cpu, io->call, io->context, 0x2CFFu, 0x0043u);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    push16(ram, cpu, cpu->ax);
    status = call_host(ram, size, cpu, io->call, io->context, 0x2D05u, 0x007Fu);
    if (status != PR_U38_18B5_RETURNED)
        return status;

    push_actor(ram, cpu);
    push_al(ram, cpu, 0x79u);
    push16(ram, cpu, read_word(ram, frame(cpu, 0x0A)));
    push16(ram, cpu, read_word(ram, frame(cpu, 8)));
    status = release_sidecar(ram, size, cpu, &io->release, 0x2D19u);
    if (status != PR_U38_18B5_RETURNED)
        return status;

    push_actor(ram, cpu);
    push_al(ram, cpu, 0x50u);
    zero_ax(cpu);
    cpu->dx = 0u;
    push16(ram, cpu, cpu->dx);
    push16(ram, cpu, cpu->ax);
    status = release_sidecar(ram, size, cpu, &io->release, 0x2D2Du);
    if (status != PR_U38_18B5_RETURNED)
        return status;

finish:
    cpu->sp = cpu->bp;
    return_outer(ram, cpu);
    return PR_U38_18B5_RETURNED;
}

static pr_u38_18b5_status dispatch_2eda(uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
                                        const pr_u38_2eda_io *io)
{
    const uint16_t caller_cs = cpu->cs;
    size_t steps = io->dispatch_steps;
    pr_u9e_0000_cpu inner;
    pr_u9e_0000_status result;
    pr_u38_18b5_status status = enter_call(ram, cpu, 0x2F40u, 0x0025u, 0u);

    if (status != PR_U38_18B5_RETURNED)
        return status;
    /* enter_call leaves an uncomposed stub in place when the entry is zero. */
    if (ram[physical(cpu->cs, 0x0025u)] != 0xEAu ||
        read_word(ram, physical(cpu->cs, 0x0026u)) != 0u)
        return PR_U38_18B5_CODE;
    cpu->cs = read_word(ram, physical(cpu->cs, 0x0028u));
    cpu->ip = 0u;
    _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (U9E +0000)");
    memcpy(&inner, cpu, sizeof inner);
    result = pr_u9e_dispatch_0000_cpu(ram, size, &inner, &steps, &io->dispatch, NULL);
    memcpy(cpu, &inner, sizeof inner);
    if (result == PR_U9E_0000_TRANSFER)
        return PR_U38_18B5_TRANSFER;
    if (result == PR_U9E_0000_LIMIT)
        return PR_U38_18B5_LIMIT;
    return check_return(cpu, result != PR_U9E_0000_RETURNED, caller_cs, 0x2F45u);
}

pr_u38_18b5_status pr_u38_handler_2eda_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, const pr_u38_2eda_io *io)
{
    pr_u38_18b5_status status;

    if (!ram || size != PR_U38_001F_RAM_SIZE || !cpu || !io || cpu->ip != 0x2EDAu)
        return PR_U38_18B5_ARGUMENT;

    push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->sp - 4u); /* CMP replaces the SUB flags. */
    cpu->ax = read_word(ram, frame(cpu, 8));
    cpu->dx = read_word(ram, frame(cpu, 0x0A));
    write_word(ram, frame(cpu, -4), cpu->ax);
    write_word(ram, frame(cpu, -2), cpu->dx);
    if (subtract_flags(cpu, ram[frame(cpu, 6)], 0u, 0xFFu, 0x80u) != 0u) {
        push_actor(ram, cpu);
        load_far(ram, cpu, frame(cpu, -4));
        push_al(ram, cpu, ram[field(cpu, 0x3Du)]);
        zero_ax(cpu);
        cpu->dx = 0u;
        push16(ram, cpu, cpu->dx);
        push16(ram, cpu, cpu->ax);
        status = release_sidecar(ram, size, cpu, &io->release, 0x2F06u);
    } else {
        push_actor(ram, cpu);
        load_far(ram, cpu, frame(cpu, -4));
        push_al(ram, cpu, ram[field(cpu, 0x3Du)]);
        zero_ax(cpu);
        push16(ram, cpu, cpu->ax);
        push_al(ram, cpu, 0x0Cu);
        push_al(ram, cpu, 0u);
        status = append(ram, size, cpu, io->dispatch.heap_steps, io->dispatch.links, 0x2F24u);
        if (status != PR_U38_18B5_RETURNED)
            return status;

        load_far(ram, cpu, frame(cpu, -4));
        push_al(ram, cpu, ram[field(cpu, 0x3Du)]);
        push_actor(ram, cpu);
        zero_ax(cpu);
        cpu->dx = 0u;
        push16(ram, cpu, cpu->dx);
        push16(ram, cpu, cpu->ax);
        push16(ram, cpu, cpu->ax);
        status = dispatch_2eda(ram, size, cpu, io);
    }
    if (status != PR_U38_18B5_RETURNED)
        return status;

    cpu->sp = cpu->bp;
    return_outer(ram, cpu);
    return PR_U38_18B5_RETURNED;
}

static pr_u38_18b5_status decode_2f57(uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu)
{
    const uint16_t caller_cs = cpu->cs;
    pr_u9e_110d_cpu inner;
    pr_u9e_110d_status result;
    pr_u38_18b5_status status;

    push16(ram, cpu, read_word(ram, frame(cpu, -7)));
    push16(ram, cpu, read_word(ram, frame(cpu, -9)));
    push_local_address(ram, cpu, -2);
    push_local_address(ram, cpu, -3);
    status = enter_call(ram, cpu, 0x2FC1u, 0x0075u, 0x110Du);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (U9E +110D)");
    memcpy(&inner, cpu, sizeof inner);
    result = pr_u9e_entry17_110d(ram, size, &inner);
    memcpy(cpu, &inner, sizeof inner);
    return check_return(cpu, result != PR_U9E_110D_OK, caller_cs, 0x2FC6u);
}

static int matches_2f57(const uint8_t *ram, pr_u38_001f_cpu *cpu)
{
    if (subtract_flags(cpu, ram[frame(cpu, -4)], 0u, 0xFFu, 0x80u) != 0u) {
        load_far(ram, cpu, frame(cpu, -9));
        (void)subtract_flags(cpu, ram[field(cpu, 0u)], 0x80u, 0xFFu, 0x80u);
        if ((cpu->flags & 1u) != 0u)
            return 1;
    }
    return subtract_flags(cpu, ram[frame(cpu, -2)], 0x12u, 0xFFu, 0x80u) == 0u &&
           subtract_flags(cpu, ram[frame(cpu, -3)], 0x64u, 0xFFu, 0x80u) == 0u &&
           subtract_flags(cpu, ram[frame(cpu, -4)], 0u, 0xFFu, 0x80u) == 0u;
}

static pr_u38_18b5_status scan_2f57(uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
                                    const pr_u38_2f57_io *io)
{
    size_t remaining = io->scan_visits;
    pr_u38_18b5_status status;

    ram[frame(cpu, -5)] = 0u;
    load_far(ram, cpu, frame(cpu, 0x0C));
    cpu->ax = read_word(ram, field(cpu, 0x7Fu));
    cpu->dx = read_word(ram, field(cpu, 0x81u));
    write_word(ram, frame(cpu, -9), cpu->ax);
    write_word(ram, frame(cpu, -7), cpu->dx);
    load_far(ram, cpu, frame(cpu, 0x0C));
    if (ram[field(cpu, 0x10u)] == 0x12u) {
        load_far(ram, cpu, frame(cpu, 0x0C));
        ram[frame(cpu, -4)] = ram[field(cpu, 0x16u)] == 0x64u;
    } else {
        ram[frame(cpu, -4)] = 0u;
    }

    for (;;) {
        cpu->ax = (uint16_t)(read_word(ram, frame(cpu, -9)) | read_word(ram, frame(cpu, -7)));
        if (subtract_flags(cpu, cpu->ax, 0u, 0xFFFFu, 0x8000u) == 0u ||
            subtract_flags(cpu, ram[frame(cpu, -5)], 0u, 0xFFu, 0x80u) != 0u)
            return PR_U38_18B5_RETURNED;
        if (remaining == 0u) {
            cpu->ip = 0x2FA8u;
            return PR_U38_18B5_LIMIT;
        }
        --remaining;

        load_far(ram, cpu, frame(cpu, -9));
        if (subtract_flags(cpu, ram[field(cpu, 0u)], 0x26u, 0xFFu, 0x80u) == 0u) {
            status = decode_2f57(ram, size, cpu);
            if (status != PR_U38_18B5_RETURNED)
                return status;
            if (matches_2f57(ram, cpu)) {
                push_actor(ram, cpu);
                push_al(ram, cpu, 0x26u);
                push16(ram, cpu, read_word(ram, frame(cpu, -7)));
                push16(ram, cpu, read_word(ram, frame(cpu, -9)));
                status = release_sidecar(ram, size, cpu, &io->release, 0x2FF6u);
                if (status != PR_U38_18B5_RETURNED)
                    return status;
                ram[frame(cpu, -5)] = 1u;
            }
        }
        load_far(ram, cpu, frame(cpu, -9));
        cpu->ax = read_word(ram, field(cpu, 5u));
        cpu->dx = read_word(ram, field(cpu, 7u));
        write_word(ram, frame(cpu, -9), cpu->ax);
        write_word(ram, frame(cpu, -7), cpu->dx);
    }
}

static pr_u38_18b5_status replace_pair_2f57(uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
                                           size_t pair_steps)
{
    const uint16_t caller_cs = cpu->cs;
    pr_u9e_10e4_cpu inner;
    pr_res00ba_status result;
    pr_u38_18b5_status status;

    push_actor(ram, cpu);
    push_al(ram, cpu, 0x12u);
    push_al(ram, cpu, 0x64u);
    push_local_address(ram, cpu, -1);
    status = enter_call(ram, cpu, 0x3026u, 0x007Au, 0x115Cu);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (U9E +115C)");
    memcpy(&inner, cpu, sizeof inner);
    result = pr_u9e_character_pair_115c(ram, size, &inner,
                                        read_word(ram, physical(cpu->cs, 0x1266u)), &pair_steps);
    memcpy(cpu, &inner, sizeof inner);
    if (result == PR_RES00BA_TRANSFER)
        return PR_U38_18B5_TRANSFER;
    if (result == PR_RES00BA_LIMIT)
        return PR_U38_18B5_LIMIT;
    return check_return(cpu, result != PR_RES00BA_OK, caller_cs, 0x302Bu);
}

static pr_u38_18b5_status apply_2f57(uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
                                     const pr_u38_2f57_io *io)
{
    pr_u38_18b5_status status = replace_pair_2f57(ram, size, cpu, io->pair_steps);

    if (status != PR_U38_18B5_RETURNED)
        return status;
    if (subtract_flags(cpu, (uint8_t)cpu->ax, 0u, 0xFFu, 0x80u) != 0u) {
        const int changed_mode =
            subtract_flags(cpu, ram[physical(cpu->ds, 0x49F3u)], 5u, 0xFFu, 0x80u) == 0u;

        if (changed_mode)
            ram[physical(cpu->ds, 0x49F3u)] = 2u;
        push_actor(ram, cpu);
        status = copy_literal(ram, size, cpu, 0x15u, 0x2F4Bu, changed_mode ? 0x304Bu : 0x3072u);
        if (status != PR_U38_18B5_RETURNED)
            return status;
        push_al(ram, cpu, 0x0Au);
        push_al(ram, cpu, 1u);
        status = call_host(ram, size, cpu, io->window, io->context,
                           changed_mode ? 0x3056u : 0x307Du, 0x16ECu);
        if (status != PR_U38_18B5_RETURNED)
            return status;
        if (changed_mode)
            ram[physical(cpu->ds, 0x49F3u)] = 5u;
    }

    ram[physical(cpu->ds, 0x6821u)] = 1u;
    push_actor(ram, cpu);
    push_al(ram, cpu, 0x26u);
    zero_ax(cpu);
    push16(ram, cpu, cpu->ax);
    push_al(ram, cpu, ram[frame(cpu, -1)]);
    push_al(ram, cpu, 1u);
    return append(ram, size, cpu, io->heap_steps, io->links, 0x309Au);
}

pr_u38_18b5_status pr_u38_handler_2f57_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, const pr_u38_2f57_io *io)
{
    pr_u38_18b5_status status;

    if (!ram || size != PR_U38_001F_RAM_SIZE || !cpu || !io || cpu->ip != 0x2F57u)
        return PR_U38_18B5_ARGUMENT;

    push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->sp - 0x16u); /* CMP replaces the SUB flags. */
    if (subtract_flags(cpu, ram[frame(cpu, 6)], 0u, 0xFFu, 0x80u) == 0u)
        status = apply_2f57(ram, size, cpu, io);
    else
        status = scan_2f57(ram, size, cpu, io);
    if (status != PR_U38_18B5_RETURNED)
        return status;

    cpu->sp = cpu->bp;
    return_outer(ram, cpu);
    return PR_U38_18B5_RETURNED;
}

static pr_u38_18b5_status apply_30a5(uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
                                     const pr_u38_30a5_io *io)
{
    pr_u38_18b5_status status;

    load_far(ram, cpu, frame(cpu, -4));
    ram[field(cpu, 0x34u)] = 0u;
    load_far(ram, cpu, frame(cpu, -4));
    /* The mode comparison replaces the XOR and SHR flags. */
    cpu->ax = (uint16_t)(ram[field(cpu, 0x3Du)] >> 4u);
    cpu->cx = (uint16_t)((cpu->cx & 0xFF00u) | 4u);
    ram[frame(cpu, -5)] = (uint8_t)cpu->ax;
    ram[physical(cpu->ds, 0x6819u)] = 8u;

    if (subtract_flags(cpu, ram[physical(cpu->ds, 0x49F3u)], 5u, 0xFFu, 0x80u) == 0u) {
        status = call_host(ram, size, cpu, io->call, io->context, 0x30F6u, 0x2B88u);
        if (status != PR_U38_18B5_RETURNED)
            return status;
    }
    push_actor(ram, cpu);
    push_al(ram, cpu, ram[frame(cpu, -5)]);
    push_al(ram, cpu, 0u);
    push_al(ram, cpu, 0u);
    status = call_host(ram, size, cpu, io->call, io->context, 0x310Bu, 0x007Fu);
    if (status == PR_U38_18B5_RETURNED)
        ram[physical(cpu->ds, 0x6821u)] = 1u;
    return status;
}

pr_u38_18b5_status pr_u38_handler_30a5_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, const pr_u38_30a5_io *io)
{
    pr_u38_18b5_status status;

    if (!ram || size != PR_U38_001F_RAM_SIZE || !cpu || !io || cpu->ip != 0x30A5u)
        return PR_U38_18B5_ARGUMENT;

    push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->sp - 6u); /* CMP replaces the SUB flags. */
    cpu->ax = read_word(ram, frame(cpu, 8));
    cpu->dx = read_word(ram, frame(cpu, 0x0A));
    write_word(ram, frame(cpu, -4), cpu->ax);
    write_word(ram, frame(cpu, -2), cpu->dx);

    if (subtract_flags(cpu, ram[frame(cpu, 6)], 0u, 0xFFu, 0x80u) == 0u) {
        load_far(ram, cpu, frame(cpu, -4));
        cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | (ram[field(cpu, 0x3Du)] & 0x0Fu));
        load_far(ram, cpu, frame(cpu, 0x0C));
        if (subtract_flags(cpu, (uint8_t)cpu->ax, ram[field(cpu, 0xA0u)], 0xFFu, 0x80u) != 0u) {
            status = apply_30a5(ram, size, cpu, io);
            if (status != PR_U38_18B5_RETURNED)
                return status;
        }
    }
    cpu->sp = cpu->bp;
    return_outer(ram, cpu);
    return PR_U38_18B5_RETURNED;
}

pr_u38_18b5_status pr_u38_handler_317a_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, const pr_u9e_0026_limits *limits)
{
    pr_u38_18b5_status status;

    if (!ram || size != PR_U38_001F_RAM_SIZE || !cpu || !limits || cpu->ip != 0x317Au)
        return PR_U38_18B5_ARGUMENT;

    push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    if (subtract_flags(cpu, ram[frame(cpu, 6)], 0u, 0xFFu, 0x80u) != 0u) {
        push_actor(ram, cpu);
        push_al(ram, cpu, 0x17u);
        zero_ax(cpu);
        cpu->dx = 0u;
        push16(ram, cpu, cpu->dx);
        push16(ram, cpu, cpu->ax);
        status = release_sidecar(ram, size, cpu, limits, 0x3192u);
        if (status != PR_U38_18B5_RETURNED)
            return status;
    }
    return_outer(ram, cpu);
    return PR_U38_18B5_RETURNED;
}
