/* GAME.OVR U86 [2540,25F3); docs/re/U86_REMOVE_CURSE_2540_CPU.md. */
#include "poolrad/recovered/overlay_u86_remove_curse_2540_cpu.h"

#define MASK (PR_SYSTEM_LEAF_RAM_SIZE - 1u)

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & MASK;
}

static uint16_t word_at(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8u));
}

static uint16_t subtract_flags(pr_u86_2540_cpu *cpu, uint16_t left, uint16_t right,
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

static void push_word(uint8_t *ram, pr_u86_2540_cpu *cpu, uint16_t value)
{
    size_t at;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static uint16_t pop_word(const uint8_t *ram, pr_u86_2540_cpu *cpu)
{
    const uint16_t value = word_at(ram, physical(cpu->ss, cpu->sp));

    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}

static void push_target(uint8_t *ram, pr_u86_2540_cpu *cpu)
{
    push_word(ram, cpu, word_at(ram, physical(cpu->ds, 0x6C97u)));
    push_word(ram, cpu, word_at(ram, physical(cpu->ds, 0x6C95u)));
}

static int enter_far(uint8_t *ram, pr_u86_2540_cpu *cpu, uint16_t site, uint16_t ip)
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

static int test_al(pr_u86_2540_cpu *cpu)
{
    const uint8_t al = (uint8_t)cpu->ax;

    /* OR AL,AL uses the same SZP as subtracting zero and clears CF/OF.
     * The pinned stored logic flag convention clears AF. */
    subtract_flags(cpu, al, 0u, 0xFFu, 0x80u);
    return al != 0u;
}


static void push_byte_argument(uint8_t *ram, pr_u86_2540_cpu *cpu, uint8_t value)
{
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | value);
    push_word(ram, cpu, cpu->ax);
}

static pr_u86_2540_status call_host(
    uint8_t *ram, size_t size, pr_u86_2540_cpu *cpu,
    uint16_t site, uint16_t target, pr_u86_2540_boundary boundary,
    pr_u86_2540_host host, void *context)
{
    const uint16_t caller = cpu->cs;

    if (!enter_far(ram, cpu, site, target))
        return PR_U86_2540_CODE;
    if (!host || host(context, boundary, ram, size, cpu))
        return PR_U86_2540_HOST_STOP;
    return cpu->cs == caller && cpu->ip == (uint16_t)(site + 5u)
        ? PR_U86_2540_RETURNED : PR_U86_2540_TRANSFER;
}


static size_t local(const pr_u86_2540_cpu *cpu, unsigned distance)
{
    return physical(cpu->ss, (uint16_t)(cpu->bp - distance));
}

static void store_word(uint8_t *ram, size_t at, uint16_t value)
{
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static void load_far(const uint8_t *ram, pr_u86_2540_cpu *cpu, size_t pointer)
{
    cpu->di = word_at(ram, pointer);
    cpu->es = word_at(ram, (pointer + 2u) & MASK);
}

static void read_link(uint8_t *ram, pr_u86_2540_cpu *cpu, uint16_t offset)
{
    cpu->ax = word_at(ram, physical(cpu->es, (uint16_t)(cpu->di + offset)));
    cpu->dx = word_at(ram, physical(cpu->es, (uint16_t)(cpu->di + offset + 2u)));
    store_word(ram, local(cpu, 4u), cpu->ax);
    store_word(ram, local(cpu, 2u), cpu->dx);
}

static pr_u86_2540_status clear_first_item(
    uint8_t *ram, pr_u86_2540_cpu *cpu, unsigned max_items)
{
    unsigned visited = 0u;
    uint8_t changed;

    ram[local(cpu, 5u)] = 0u;
    load_far(ram, cpu, physical(cpu->ds, 0x6C95u));
    read_link(ram, cpu, 0xC8u);
    for (;;) {
        cpu->ax = (uint16_t)(word_at(ram, local(cpu, 4u)) |
                             word_at(ram, local(cpu, 2u)));
        subtract_flags(cpu, cpu->ax, 0u, 0xFFFFu, 0x8000u);
        if (cpu->ax == 0u || ram[local(cpu, 5u)] != 0u)
            break;
        if (visited == max_items) {
            subtract_flags(cpu, 0u, 0u, 0xFFu, 0x80u);
            cpu->ip = 0x25A1u;
            return PR_U86_2540_ITEM_LIMIT;
        }
        ++visited;
        load_far(ram, cpu, local(cpu, 4u));
        if (ram[physical(cpu->es, (uint16_t)(cpu->di + 0x36u))] != 0u) {
            ram[local(cpu, 5u)] = 1u;
            load_far(ram, cpu, local(cpu, 4u));
            ram[physical(cpu->es, (uint16_t)(cpu->di + 0x36u))] = 0u;
        }
        load_far(ram, cpu, local(cpu, 4u));
        read_link(ram, cpu, 0x2Au);
    }
    changed = ram[local(cpu, 5u)];
    subtract_flags(cpu, changed, 0u, 0xFFu, 0x80u);
    return PR_U86_2540_RETURNED;
}

static pr_u86_2540_status show_result(
    uint8_t *ram, size_t size, pr_u86_2540_cpu *cpu, int member,
    pr_u86_2540_host host, void *context)
{
    const uint16_t caller = cpu->cs;
    const uint16_t local_size = member ? 18u : 26u;
    const uint16_t load_site = member ? 0x256Fu : 0x25E5u;
    const uint16_t display_site = (uint16_t)(load_site + 5u);

    cpu->ip = member ? 0x255Au : 0x25D0u;
    if (cpu->sp < 18u || cpu->bp < local_size)
        return PR_U86_2540_FRAME;
    push_target(ram, cpu);
    push_byte_argument(ram, cpu, 1u);
    cpu->di = (uint16_t)(cpu->bp - local_size);
    push_word(ram, cpu, cpu->ss);
    push_word(ram, cpu, cpu->di);
    cpu->di = member ? 0x251Eu : 0x252Bu;
    push_word(ram, cpu, caller);
    push_word(ram, cpu, cpu->di);
    if (!enter_far(ram, cpu, load_site, 0x0B0Bu))
        return PR_U86_2540_CODE;
    if (pr_system_strload_0b0b(ram, size, cpu) != PR_SYSTEM_LEAF_RETURNED)
        return PR_U86_2540_CALLEE_STOP;
    if (cpu->cs != caller || cpu->ip != display_site)
        return PR_U86_2540_TRANSFER;
    return call_host(ram, size, cpu, display_site, 0x1FEBu,
                     PR_U86_2540_DISPLAY, host, context);
}

pr_u86_2540_status pr_u86_remove_curse_2540_cpu(
    uint8_t *ram, size_t size, pr_u86_2540_cpu *cpu, unsigned max_items,
    pr_u86_2540_host host, void *context)
{
    pr_u86_2540_status status;
    uint16_t ip;
    int member;

    if (!ram || size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu || cpu->ip != 0x2540u ||
        cpu->sp < 0x002Eu || cpu->sp > 0xFFFCu)
        return PR_U86_2540_ARGUMENT;

    push_word(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = subtract_flags(cpu, cpu->sp, 26u, 0xFFFFu, 0x8000u);
    push_target(ram, cpu);
    push_byte_argument(ram, cpu, 0x24u);
    status = call_host(ram, size, cpu, 0x2551u, 0x006Bu, PR_U86_2540_LOOKUP, host, context);
    if (status != PR_U86_2540_RETURNED)
        return status;

    member = test_al(cpu);
    if (!member) {
        status = clear_first_item(ram, cpu, max_items);
        if (status != PR_U86_2540_RETURNED)
            return status;
    }
    if (member || ram[local(cpu, 5u)] != 0u) {
        status = show_result(ram, size, cpu, member, host, context);
        if (status != PR_U86_2540_RETURNED)
            return status;
    }

    cpu->ip = 0x25EFu;
    if (cpu->bp > 0xFFFAu)
        return PR_U86_2540_FRAME;
    cpu->sp = cpu->bp;
    cpu->bp = pop_word(ram, cpu);
    ip = pop_word(ram, cpu);
    cpu->cs = pop_word(ram, cpu);
    cpu->ip = ip;
    return PR_U86_2540_RETURNED;
}
