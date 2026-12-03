/* GAME.OVR U1E [0928,09B5), Stone to Flesh. Evidence: docs/re/U1E_STONE_TO_FLESH_0928_CPU.md. */
#include "poolrad/recovered/overlay_u1e_stone_to_flesh_0928_cpu.h"

#include "poolrad/recovered/system_string_leaves_cpu.h"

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

static void push_word(uint8_t *ram, pr_system_leaf_cpu *cpu, uint16_t value)
{
    size_t at;
    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & RAM_MASK] = (uint8_t)(value >> 8u);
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

static size_t member_field(const uint8_t *ram, pr_system_leaf_cpu *cpu, uint16_t offset)
{
    const size_t pointer = physical(cpu->ds, 0x5D92u);
    cpu->di = read_word(ram, pointer);
    cpu->es = read_word(ram, (pointer + 2u) & RAM_MASK);
    return physical(cpu->es, (uint16_t)(cpu->di + offset));
}

static pr_u1e_0928_status expected_return(const pr_system_leaf_cpu *cpu,
                                         uint16_t segment, uint16_t offset)
{
    if (cpu->cs != segment || cpu->ip != offset)
        return PR_U1E_0928_TRANSFER;
    return PR_U1E_0928_RETURNED;
}

static pr_u1e_0928_status load_prompt(uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu,
                                     uint16_t site, uint16_t literal)
{
    const uint16_t caller = cpu->cs;
    const size_t at = physical(caller, site);
    uint16_t segment;

    cpu->di = (uint16_t)(cpu->bp - 0x114u);
    push_word(ram, cpu, cpu->ss);
    push_word(ram, cpu, cpu->di);
    cpu->di = literal;
    push_word(ram, cpu, caller);
    push_word(ram, cpu, cpu->di);
    cpu->ip = site;
    if (ram[at] != 0x9Au || read_word(ram, (at + 1u) & RAM_MASK) != 0x0B0Bu)
        return PR_U1E_0928_CODE;
    segment = read_word(ram, (at + 3u) & RAM_MASK);
    push_word(ram, cpu, caller);
    push_word(ram, cpu, (uint16_t)(site + 5u));
    cpu->cs = segment;
    cpu->ip = 0x0B0Bu;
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
        status = load_prompt(ram, size, cpu, 0x0950u, 0x090Au);
        if (status != PR_U1E_0928_RETURNED)
            return status;
        status = call_ui(ram, size, cpu, host, context, 0x0956u, 0x0013u);
        if (status != PR_U1E_0928_RETURNED)
            return status;
        ram[frame(cpu, -0x105)] = (uint8_t)cpu->ax;
    }

    if (equal_after_cmp(cpu, ram[frame(cpu, -0x105)], 0x59u)) {
        status = load_prompt(ram, size, cpu, 0x096Fu, 0x0919u);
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

    cpu->sp = cpu->bp;
    cpu->bp = pop_word(ram, cpu);
    cpu->ip = pop_word(ram, cpu);
    cpu->cs = pop_word(ram, cpu);
    return PR_U1E_0928_RETURNED;
}
