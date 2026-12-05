/* GAME.OVR U86 [190F,19C2); docs/re/U86_SNAKE_CHARM_190F_CPU.md. */
#include "poolrad/recovered/overlay_u86_snake_charm_190f_cpu.h"

#define MASK (PR_SYSTEM_LEAF_RAM_SIZE - 1u)

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & MASK;
}

static uint16_t word_at(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8u));
}

static uint16_t subtract_flags(pr_u86_190f_cpu *cpu, uint16_t left, uint16_t right,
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

static void push_word(uint8_t *ram, pr_u86_190f_cpu *cpu, uint16_t value)
{
    size_t at;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static uint16_t pop_word(const uint8_t *ram, pr_u86_190f_cpu *cpu)
{
    const uint16_t value = word_at(ram, physical(cpu->ss, cpu->sp));

    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}


static void store_word(uint8_t *ram, size_t at, uint16_t value)
{
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static uint16_t ds_word(const uint8_t *ram, const pr_u86_190f_cpu *cpu, uint16_t offset)
{
    return word_at(ram, physical(cpu->ds, offset));
}

static size_t local(const pr_u86_190f_cpu *cpu, unsigned distance)
{
    return physical(cpu->ss, (uint16_t)(cpu->bp - distance));
}

static void load_far(const uint8_t *ram, pr_u86_190f_cpu *cpu, size_t pointer)
{
    cpu->di = word_at(ram, pointer);
    cpu->es = word_at(ram, (pointer + 2u) & MASK);
}

static void set_node(uint8_t *ram, const pr_u86_190f_cpu *cpu)
{
    store_word(ram, local(cpu, 4u), cpu->ax);
    store_word(ram, local(cpu, 2u), cpu->dx);
}

static void append_target(uint8_t *ram, pr_u86_190f_cpu *cpu, uint8_t cost)
{
    const size_t count = physical(cpu->ds, 0x6C94u);
    const size_t budget = physical(cpu->ds, 0x4844u);

    cpu->dx = cost;
    ram[budget] = (uint8_t)(ram[budget] - cost);
    ++ram[count];
    cpu->cx = word_at(ram, local(cpu, 4u));
    cpu->bx = word_at(ram, local(cpu, 2u));
    cpu->di = (uint16_t)(4u * ram[count]);
    store_word(ram, physical(cpu->ds, (uint16_t)(cpu->di + 0x6C91u)), cpu->cx);
    store_word(ram, physical(cpu->ds, (uint16_t)(cpu->di + 0x6C93u)), cpu->bx);
}

static pr_u86_190f_status collect_targets(
    uint8_t *ram, pr_u86_190f_cpu *cpu, unsigned max_nodes)
{
    unsigned visited = 0u;
    uint8_t cost;

    load_far(ram, cpu, physical(cpu->ds, 0x5D92u));
    ram[physical(cpu->ds, 0x4844u)] =
        ram[physical(cpu->es, (uint16_t)(cpu->di + 0x11Bu))];
    ram[physical(cpu->ds, 0x6C94u)] = 0u;
    cpu->ax = ds_word(ram, cpu, 0x5D96u);
    cpu->dx = ds_word(ram, cpu, 0x5D98u);
    set_node(ram, cpu);

    for (;;) {
        cpu->ax = (uint16_t)(word_at(ram, local(cpu, 4u)) |
                             word_at(ram, local(cpu, 2u)));
        /* OR AX sets the same SZP as subtraction by zero. */
        subtract_flags(cpu, cpu->ax, 0u, 0xFFFFu, 0x8000u);
        if (cpu->ax == 0u)
            return PR_U86_190F_RETURNED;
        if (visited == max_nodes) {
            cpu->ip = 0x193Bu;
            return PR_U86_190F_NODE_LIMIT;
        }
        ++visited;
        load_far(ram, cpu, local(cpu, 4u));
        if (ram[physical(cpu->es, (uint16_t)(cpu->di + 0x9Fu))] == 0x0Eu) {
            cost = ram[physical(cpu->es, (uint16_t)(cpu->di + 0x11Bu))];
            if (ram[physical(cpu->ds, 0x4844u)] >= cost)
                append_target(ram, cpu, cost);
        }

        /* Output slots can alias the current local, its node, or the link. */
        load_far(ram, cpu, local(cpu, 4u));
        cpu->ax = word_at(ram, physical(cpu->es, (uint16_t)(cpu->di + 0x104u)));
        cpu->dx = word_at(ram, physical(cpu->es, (uint16_t)(cpu->di + 0x106u)));
        set_node(ram, cpu);
    }
}

static pr_u86_190f_status load_message(uint8_t *ram, size_t size, pr_u86_190f_cpu *cpu)
{
    const uint16_t caller = cpu->cs;
    const size_t site = physical(caller, 0x19B5u);
    uint16_t segment;

    cpu->ax = ram[physical(cpu->ds, 0x681Bu)];
    push_word(ram, cpu, cpu->ax);
    cpu->ax = 0u;
    for (unsigned i = 0; i < 4u; ++i)
        push_word(ram, cpu, 0u);
    cpu->di = (uint16_t)(cpu->bp - 15u);
    push_word(ram, cpu, cpu->ss);
    push_word(ram, cpu, cpu->di);
    cpu->di = 0x1904u;
    push_word(ram, cpu, caller);
    push_word(ram, cpu, cpu->di);
    cpu->ip = 0x19B5u;
    if (ram[site] != 0x9Au || word_at(ram, (site + 1u) & MASK) != 0x0B0Bu)
        return PR_U86_190F_CODE;
    segment = word_at(ram, (site + 3u) & MASK);
    push_word(ram, cpu, caller);
    push_word(ram, cpu, 0x19BAu);
    cpu->cs = segment;
    cpu->ip = 0x0B0Bu;
    if (pr_system_strload_0b0b(ram, size, cpu) != PR_SYSTEM_LEAF_RETURNED)
        return PR_U86_190F_CALLEE_STOP;
    return cpu->cs == caller && cpu->ip == 0x19BAu
        ? PR_U86_190F_RETURNED : PR_U86_190F_TRANSFER;
}

pr_u86_190f_status pr_u86_snake_charm_190f_cpu(
    uint8_t *ram, size_t size, pr_u86_190f_cpu *cpu, unsigned max_nodes,
    pr_u86_190f_host host, void *context)
{
    pr_u86_190f_status status;
    uint16_t caller, ip;
    size_t site;

    if (!ram || size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu || cpu->ip != 0x190Fu ||
        cpu->sp < 0x0028u || cpu->sp > 0xFFFCu)
        return PR_U86_190F_ARGUMENT;

    push_word(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->sp - 16u);
    status = collect_targets(ram, cpu, max_nodes);
    if (status != PR_U86_190F_RETURNED)
        return status;
    status = load_message(ram, size, cpu);
    if (status != PR_U86_190F_RETURNED)
        return status;

    caller = cpu->cs;
    push_word(ram, cpu, caller);
    cpu->ip = 0x19BBu;
    site = physical(caller, cpu->ip);
    if (ram[site] != 0xE8u || word_at(ram, (site + 1u) & MASK) != 0xEF05u)
        return PR_U86_190F_CODE;
    push_word(ram, cpu, 0x19BEu);
    cpu->ip = 0x08C3u;
    if (!host || host(context, ram, size, cpu))
        return PR_U86_190F_HOST_STOP;
    if (cpu->cs != caller || cpu->ip != 0x19BEu)
        return PR_U86_190F_TRANSFER;
    if (cpu->bp > 0xFFFAu)
        return PR_U86_190F_FRAME;

    cpu->sp = cpu->bp;
    cpu->bp = pop_word(ram, cpu);
    ip = pop_word(ram, cpu);
    cpu->cs = pop_word(ram, cpu);
    cpu->ip = ip;
    return PR_U86_190F_RETURNED;
}
