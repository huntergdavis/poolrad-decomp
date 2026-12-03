/* GAME.OVR U1E [083A,090A) and [0928,09B5).
 * Evidence: docs/re/U1E_REMOVE_CURSE_083A_CPU.md and docs/re/U1E_STONE_TO_FLESH_0928_CPU.md. */
#include "poolrad/recovered/overlay_u1e_stone_to_flesh_0928_cpu.h"

#include "poolrad/recovered/resident_00ba_sidecar_lookup_2199_cpu.h"
#include "poolrad/recovered/system_string_leaves_cpu.h"

#include <string.h>

#define RAM_MASK (PR_SYSTEM_LEAF_RAM_SIZE - 1u)

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & RAM_MASK;
}

static size_t frame(const pr_system_leaf_cpu *cpu, int displacement)
{
    return physical(cpu->ss, (uint16_t)(cpu->bp + displacement));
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

static void push_word(uint8_t *ram, pr_system_leaf_cpu *cpu, uint16_t value)
{
    cpu->sp = (uint16_t)(cpu->sp - 2u);
    write_word(ram, physical(cpu->ss, cpu->sp), value);
}

static uint16_t pop_word(const uint8_t *ram, pr_system_leaf_cpu *cpu)
{
    const uint16_t word = read_word(ram, physical(cpu->ss, cpu->sp));
    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return word;
}

static int equal_after_cmp(pr_system_leaf_cpu *cpu, uint8_t left, uint8_t right)
{
    const uint8_t result = (uint8_t)(left - right);
    uint16_t flags = (uint16_t)(cpu->flags & ~0x08D5u);
    uint8_t parity = result;

    parity ^= (uint8_t)(parity >> 4u);
    parity ^= (uint8_t)(parity >> 2u);
    parity ^= (uint8_t)(parity >> 1u);
    if ((parity & 1u) == 0u)
        flags |= 0x0004u;
    if (left < right)
        flags |= 0x0001u;
    if (((left ^ right ^ result) & 0x10u) != 0u)
        flags |= 0x0010u;
    if (result == 0u)
        flags |= 0x0040u;
    if ((result & 0x80u) != 0u)
        flags |= 0x0080u;
    if (((left ^ right) & (left ^ result) & 0x80u) != 0u)
        flags |= 0x0800u;
    cpu->flags = flags;
    return result == 0u;
}

static void load_far(const uint8_t *ram, pr_system_leaf_cpu *cpu, size_t at)
{
    cpu->di = read_word(ram, at);
    cpu->es = read_word(ram, (at + 2u) & RAM_MASK);
}

static size_t field(const pr_system_leaf_cpu *cpu, uint16_t offset)
{
    return physical(cpu->es, (uint16_t)(cpu->di + offset));
}

static size_t member_field(const uint8_t *ram, pr_system_leaf_cpu *cpu, uint16_t offset)
{
    load_far(ram, cpu, physical(cpu->ds, 0x5D92u));
    return field(cpu, offset);
}

static pr_u1e_0928_status expected_return(const pr_system_leaf_cpu *cpu,
                                         uint16_t segment, uint16_t offset)
{
    if (cpu->cs != segment || cpu->ip != offset)
        return PR_U1E_0928_TRANSFER;
    return PR_U1E_0928_RETURNED;
}

static int enter_far_call(uint8_t *ram, pr_system_leaf_cpu *cpu,
                          uint16_t site, uint16_t destination)
{
    const size_t at = physical(cpu->cs, site);
    uint16_t segment;

    cpu->ip = site;
    if (ram[at] != 0x9Au || read_word(ram, (at + 1u) & RAM_MASK) != destination)
        return 0;
    segment = read_word(ram, (at + 3u) & RAM_MASK);
    push_word(ram, cpu, cpu->cs);
    push_word(ram, cpu, (uint16_t)(site + 5u));
    cpu->cs = segment;
    cpu->ip = destination;
    return 1;
}

static pr_u1e_0928_status load_prompt(uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu,
                                     uint16_t site, uint16_t literal, uint16_t local)
{
    const uint16_t caller = cpu->cs;

    cpu->di = (uint16_t)(cpu->bp - local);
    push_word(ram, cpu, cpu->ss);
    push_word(ram, cpu, cpu->di);
    cpu->di = literal;
    push_word(ram, cpu, caller);
    push_word(ram, cpu, cpu->di);
    if (!enter_far_call(ram, cpu, site, 0x0B0Bu))
        return PR_U1E_0928_CODE;
    if (pr_system_strload_0b0b(ram, size, cpu) != PR_SYSTEM_LEAF_RETURNED)
        return PR_U1E_0928_CALLEE_STOP;
    return expected_return(cpu, caller, (uint16_t)(site + 5u));
}

static pr_u1e_0928_status call_ui(uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu,
                                 pr_u1e_0928_host_call host, void *context,
                                 uint16_t site, uint16_t destination)
{
    const uint16_t caller = cpu->cs;
    const uint16_t next = (uint16_t)(site + 3u);
    const size_t at = physical(caller, site);

    push_word(ram, cpu, caller);
    cpu->ip = site;
    if (ram[at] != 0xE8u ||
        read_word(ram, (at + 1u) & RAM_MASK) != (uint16_t)(destination - next))
        return PR_U1E_0928_CODE;
    push_word(ram, cpu, next);
    cpu->ip = destination;
    if (!host || host(context, site, ram, size, cpu))
        return PR_U1E_0928_CALLEE_STOP;
    return expected_return(cpu, caller, next);
}

static pr_u1e_0928_status return_service(const uint8_t *ram, pr_system_leaf_cpu *cpu)
{
    cpu->sp = cpu->bp;
    cpu->bp = pop_word(ram, cpu);
    cpu->ip = pop_word(ram, cpu);
    cpu->cs = pop_word(ram, cpu);
    return PR_U1E_0928_RETURNED;
}

pr_u1e_0928_status pr_u1e_stone_to_flesh_0928_cpu(
    uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu,
    pr_u1e_0928_host_call host, void *context)
{
    pr_u1e_0928_status status;

    if (!ram || size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu || cpu->ip != 0x0928u)
        return PR_U1E_0928_ARGUMENT;

    push_word(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->sp - 0x114u); /* CMP replaces the SUB flags. */
    ram[frame(cpu, -0x104)] = 0u;
    ram[frame(cpu, -0x105)] = 0x59u;
    if (!equal_after_cmp(cpu, ram[member_field(ram, cpu, 0x10Cu)], 7u)) {
        status = load_prompt(ram, size, cpu, 0x0950u, 0x090Au, 0x114u);
        if (status != PR_U1E_0928_RETURNED)
            return status;
        status = call_ui(ram, size, cpu, host, context, 0x0956u, 0x0013u);
        if (status != PR_U1E_0928_RETURNED)
            return status;
        ram[frame(cpu, -0x105)] = (uint8_t)cpu->ax;
    }

    if (equal_after_cmp(cpu, ram[frame(cpu, -0x105)], 0x59u)) {
        status = load_prompt(ram, size, cpu, 0x096Fu, 0x0919u, 0x114u);
        if (status != PR_U1E_0928_RETURNED)
            return status;
        cpu->ax = 0x07D0u;
        push_word(ram, cpu, cpu->ax);
        status = call_ui(ram, size, cpu, host, context, 0x0979u, 0x00BFu);
        if (status != PR_U1E_0928_RETURNED)
            return status;
        ram[frame(cpu, -0x105)] = (uint8_t)cpu->ax;
        if (equal_after_cmp(cpu, ram[frame(cpu, -0x105)], 0x59u) &&
            equal_after_cmp(cpu, ram[member_field(ram, cpu, 0x10Cu)], 7u)) {
            ram[physical(cpu->es, (uint16_t)(cpu->di + 0x10Cu))] = 0u;
            ram[member_field(ram, cpu, 0x10Du)] = 1u;
            ram[member_field(ram, cpu, 0x11Bu)] = 1u;
        }
    }

    return return_service(ram, cpu);
}

static void read_inventory_link(uint8_t *ram, pr_system_leaf_cpu *cpu, uint16_t offset)
{
    cpu->ax = read_word(ram, field(cpu, offset));
    cpu->dx = read_word(ram, field(cpu, (uint16_t)(offset + 2u)));
    write_word(ram, frame(cpu, -5), cpu->ax);
    write_word(ram, frame(cpu, -3), cpu->dx);
}

static pr_u1e_0928_status scan_inventory(uint8_t *ram, pr_system_leaf_cpu *cpu,
                                        size_t remaining)
{
    load_far(ram, cpu, physical(cpu->ds, 0x5D92u));
    read_inventory_link(ram, cpu, 0x00C8u);
    for (;;) {
        cpu->ax = (uint16_t)(read_word(ram, frame(cpu, -5)) |
                             read_word(ram, frame(cpu, -3)));
        /* The guard or the post-loop CMP supersedes the OR flags. */
        if (cpu->ax == 0u || !equal_after_cmp(cpu, ram[frame(cpu, -1)], 0u))
            return PR_U1E_0928_RETURNED;
        if (remaining == 0u) {
            cpu->ip = 0x0871u;
            return PR_U1E_083A_LIMIT;
        }
        --remaining;

        load_far(ram, cpu, frame(cpu, -5));
        if (!equal_after_cmp(cpu, ram[field(cpu, 0x36u)], 0u))
            ram[frame(cpu, -1)] = 1u;
        load_far(ram, cpu, frame(cpu, -5));
        read_inventory_link(ram, cpu, 0x002Au);
    }
}

static pr_u1e_0928_status find_curse_sidecar(uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu,
                                            unsigned loopbacks)
{
    const uint16_t caller = cpu->cs;
    pr_res_2199_cpu inner;
    pr_res_2199_status status;

    push_word(ram, cpu, read_word(ram, physical(cpu->ds, 0x5D94u)));
    push_word(ram, cpu, read_word(ram, physical(cpu->ds, 0x5D92u)));
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x24u);
    push_word(ram, cpu, cpu->ax);
    cpu->di = (uint16_t)(cpu->bp - 9u);
    push_word(ram, cpu, cpu->ss);
    push_word(ram, cpu, cpu->di);
    if (!enter_far_call(ram, cpu, 0x08A8u, 0x2199u))
        return PR_U1E_0928_CODE;
    _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (resident lookup)");
    memcpy(&inner, cpu, sizeof inner);
    status = pr_res_00ba_2199_cpu(ram, size, &inner, loopbacks);
    memcpy(cpu, &inner, sizeof inner);
    if (status == PR_RES_2199_LIMIT)
        return PR_U1E_083A_LIMIT;
    if (status != PR_RES_2199_OK)
        return PR_U1E_0928_CALLEE_STOP;
    return expected_return(cpu, caller, 0x08ADu);
}

pr_u1e_0928_status pr_u1e_remove_curse_083a_cpu(
    uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu, const pr_u1e_083a_io *io)
{
    pr_u1e_0928_status status;

    if (!ram || size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu || !io || cpu->ip != 0x083Au)
        return PR_U1E_0928_ARGUMENT;

    push_word(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->sp - 0x11Au); /* CMP replaces the SUB flags. */
    ram[frame(cpu, -0x109)] = 0u;
    ram[frame(cpu, -0x10A)] = 0x59u;
    ram[frame(cpu, -1)] = 0u;
    status = scan_inventory(ram, cpu, io->inventory_visits);
    if (status != PR_U1E_0928_RETURNED)
        return status;
    if (equal_after_cmp(cpu, ram[frame(cpu, -1)], 0u)) {
        status = find_curse_sidecar(ram, size, cpu, io->sidecar_loopbacks);
        if (status != PR_U1E_0928_RETURNED)
            return status;
        /* OR AL,AL has the same stored flags as this comparison with zero. */
        if (equal_after_cmp(cpu, (uint8_t)cpu->ax, 0u)) {
            status = load_prompt(ram, size, cpu, 0x08BCu, 0x081Eu, 0x119u);
            if (status != PR_U1E_0928_RETURNED)
                return status;
            status = call_ui(ram, size, cpu, io->host, io->context, 0x08C2u, 0x0013u);
            if (status != PR_U1E_0928_RETURNED)
                return status;
            ram[frame(cpu, -0x10A)] = (uint8_t)cpu->ax;
        }
    }

    if (equal_after_cmp(cpu, ram[frame(cpu, -0x10A)], 0x59u)) {
        status = load_prompt(ram, size, cpu, 0x08DBu, 0x082Du, 0x117u);
        if (status != PR_U1E_0928_RETURNED)
            return status;
        cpu->ax = 0x0DACu;
        push_word(ram, cpu, cpu->ax);
        status = call_ui(ram, size, cpu, io->host, io->context, 0x08E5u, 0x00BFu);
        if (status != PR_U1E_0928_RETURNED)
            return status;
        ram[frame(cpu, -0x10A)] = (uint8_t)cpu->ax;
        if (equal_after_cmp(cpu, ram[frame(cpu, -0x10A)], 0x59u)) {
            const uint16_t caller = cpu->cs;
            cpu->ax = read_word(ram, physical(cpu->ds, 0x5D92u));
            cpu->dx = read_word(ram, physical(cpu->ds, 0x5D94u));
            write_word(ram, physical(cpu->ds, 0x6C95u), cpu->ax);
            write_word(ram, physical(cpu->ds, 0x6C97u), cpu->dx);
            if (!enter_far_call(ram, cpu, 0x0901u, 0x004Du))
                return PR_U1E_0928_CODE;
            if (!io->host || io->host(io->context, 0x0901u, ram, size, cpu))
                return PR_U1E_0928_CALLEE_STOP;
            status = expected_return(cpu, caller, 0x0906u);
            if (status != PR_U1E_0928_RETURNED)
                return status;
        }
    }
    return return_service(ram, cpu);
}
