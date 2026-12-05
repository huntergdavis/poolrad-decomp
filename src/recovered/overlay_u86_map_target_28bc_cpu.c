/* GAME.OVR U86 [28BC,295B); docs/re/U86_MAP_TARGET_28BC_CPU.md. */
#include "poolrad/recovered/overlay_u86_map_target_28bc_cpu.h"

#define MASK (PR_SYSTEM_LEAF_RAM_SIZE - 1u)

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & MASK;
}

static uint16_t word_at(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8u));
}

static uint16_t subtract_flags(pr_u86_28bc_cpu *cpu, uint16_t left, uint16_t right,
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

static void push_word(uint8_t *ram, pr_u86_28bc_cpu *cpu, uint16_t value)
{
    size_t at;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static uint16_t pop_word(const uint8_t *ram, pr_u86_28bc_cpu *cpu)
{
    const uint16_t value = word_at(ram, physical(cpu->ss, cpu->sp));

    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}

static int enter_far(uint8_t *ram, pr_u86_28bc_cpu *cpu, uint16_t site, uint16_t ip)
{
    const size_t at = physical(cpu->cs, site);
    uint16_t segment;

    cpu->ip = site;
    if (ram[at] != 0x9Au || word_at(ram, (at + 1u) & MASK) != ip)
        return 0;
    segment = word_at(ram, (at + 3u) & MASK);
    push_word(ram, cpu, cpu->cs);
    push_word(ram, cpu, (uint16_t)(site + 5u));
    cpu->cs = segment;
    cpu->ip = ip;
    return 1;
}


static size_t local(const pr_u86_28bc_cpu *cpu, unsigned distance)
{
    return physical(cpu->ss, (uint16_t)(cpu->bp - distance));
}

static size_t argument(const pr_u86_28bc_cpu *cpu, unsigned offset)
{
    return physical(cpu->ss, (uint16_t)(cpu->bp + offset));
}

static size_t global(const pr_u86_28bc_cpu *cpu, uint16_t offset)
{
    return physical(cpu->ds, offset);
}

static void store_word(uint8_t *ram, size_t at, uint16_t value)
{
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static void push_byte_argument(uint8_t *ram, pr_u86_28bc_cpu *cpu, uint8_t value)
{
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | value);
    push_word(ram, cpu, cpu->ax);
}

static void set_output(uint8_t *ram, pr_u86_28bc_cpu *cpu, uint8_t value)
{
    const size_t ptr = argument(cpu, 6u);

    cpu->di = word_at(ram, ptr);
    cpu->es = word_at(ram, (ptr + 2u) & MASK);
    ram[physical(cpu->es, cpu->di)] = value;
}

static pr_u86_28bc_status call_host(
    uint8_t *ram, size_t size, pr_u86_28bc_cpu *cpu,
    uint16_t site, uint16_t target, pr_u86_28bc_boundary boundary,
    pr_u86_28bc_host host, void *context)
{
    const uint16_t caller = cpu->cs;

    if (!enter_far(ram, cpu, site, target))
        return PR_U86_28BC_CODE;
    if (!host || host(context, boundary, ram, size, cpu))
        return PR_U86_28BC_HOST_STOP;
    return cpu->cs == caller && cpu->ip == (uint16_t)(site + 5u)
        ? PR_U86_28BC_RETURNED : PR_U86_28BC_TRANSFER;
}

static pr_u86_28bc_status query_tile(
    uint8_t *ram, size_t size, pr_u86_28bc_cpu *cpu, pr_u86_28bc_host host, void *context)
{
    set_output(ram, cpu, 0u);
    push_byte_argument(ram, cpu, ram[argument(cpu, 16u)]);
    push_byte_argument(ram, cpu, ram[argument(cpu, 14u)]);
    cpu->di = (uint16_t)(cpu->bp - 5u);
    push_word(ram, cpu, cpu->ss);
    push_word(ram, cpu, cpu->di);
    cpu->di = (uint16_t)(cpu->bp - 6u);
    push_word(ram, cpu, cpu->ss);
    push_word(ram, cpu, cpu->di);
    return call_host(ram, size, cpu, 0x28DBu, 0x003Eu, PR_U86_28BC_MAP, host, context);
}

static void push_member(uint8_t *ram, pr_u86_28bc_cpu *cpu)
{
    push_word(ram, cpu, word_at(ram, local(cpu, 2u)));
    push_word(ram, cpu, word_at(ram, local(cpu, 4u)));
}

static pr_u86_28bc_status affect_occupant(
    uint8_t *ram, size_t size, pr_u86_28bc_cpu *cpu, uint8_t occupant,
    pr_u86_28bc_host host, void *context)
{
    pr_u86_28bc_status status;

    if (cpu->sp < 20u) {
        cpu->ip = 0x2905u;
        return PR_U86_28BC_FRAME;
    }
    cpu->di = (uint16_t)(4u * occupant);
    subtract_flags(cpu, cpu->di, 0u, 0xFFFFu, 0x8000u);
    cpu->ax = word_at(ram, global(cpu, (uint16_t)(0x65B9u + cpu->di)));
    cpu->dx = word_at(ram, global(cpu, (uint16_t)(0x65BBu + cpu->di)));
    store_word(ram, local(cpu, 4u), cpu->ax);
    store_word(ram, local(cpu, 2u), cpu->dx);
    ram[global(cpu, 0x6819u)] = 0x0Cu;
    push_member(ram, cpu);
    push_byte_argument(ram, cpu, ram[argument(cpu, 12u)]);
    push_byte_argument(ram, cpu, 2u);
    push_member(ram, cpu);
    push_byte_argument(ram, cpu, ram[argument(cpu, 10u)]);
    push_byte_argument(ram, cpu, 0u);
    status = call_host(ram, size, cpu, 0x293Du, 0x0043u, PR_U86_28BC_SAVE, host, context);
    if (status != PR_U86_28BC_RETURNED)
        return status;
    if (cpu->sp < 6u)
        return PR_U86_28BC_FRAME;
    push_word(ram, cpu, cpu->ax);
    status = call_host(ram, size, cpu, 0x2943u, 0x007Fu, PR_U86_28BC_EFFECT, host, context);
    if (status != PR_U86_28BC_RETURNED)
        return status;
    if (cpu->sp < 6u)
        return PR_U86_28BC_FRAME;
    push_byte_argument(ram, cpu, 0x13u);
    status = call_host(ram, size, cpu, 0x294Bu, 0x19DEu, PR_U86_28BC_RESIDENT, host, context);
    if (status == PR_U86_28BC_RETURNED)
        ram[global(cpu, 0x6819u)] = 0u;
    return status;
}

pr_u86_28bc_status pr_u86_map_target_28bc_cpu(
    uint8_t *ram, size_t size, pr_u86_28bc_cpu *cpu, pr_u86_28bc_host host, void *context)
{
    pr_u86_28bc_status status;
    uint16_t ip;
    uint8_t tile, occupant;

    if (!ram || size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu || cpu->ip != 0x28BCu ||
        cpu->sp < 0x001Eu || cpu->sp > 0xFFF0u)
        return PR_U86_28BC_ARGUMENT;

    push_word(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = subtract_flags(cpu, cpu->sp, 8u, 0xFFFFu, 0x8000u);
    status = query_tile(ram, size, cpu, host, context);
    if (status != PR_U86_28BC_RETURNED)
        return status;
    if (cpu->bp < 6u || cpu->bp > 0xFFEFu)
        return PR_U86_28BC_FRAME;

    tile = ram[local(cpu, 6u)];
    if (tile != 0u) {
        cpu->ax = tile;
        cpu->di = (uint16_t)(4u * tile);
        if (ram[global(cpu, (uint16_t)(0x2744u + cpu->di))] == 0xFFu)
            set_output(ram, cpu, 1u);
    }
    occupant = ram[local(cpu, 5u)];
    subtract_flags(cpu, occupant, 0u, 0xFFu, 0x80u);
    if (occupant != 0u) {
        status = affect_occupant(ram, size, cpu, occupant, host, context);
        if (status != PR_U86_28BC_RETURNED)
            return status;
    }

    cpu->ip = 0x2955u;
    if (cpu->bp > 0xFFFAu)
        return PR_U86_28BC_FRAME;
    cpu->sp = cpu->bp;
    cpu->bp = pop_word(ram, cpu);
    ip = pop_word(ram, cpu);
    cpu->cs = pop_word(ram, cpu);
    cpu->ip = ip;
    cpu->sp = (uint16_t)(cpu->sp + 12u);
    return PR_U86_28BC_RETURNED;
}
