/* GAME.OVR U86 [185B,1904); docs/re/U86_SLOW_POISON_185B_CPU.md. */
#include "poolrad/recovered/overlay_u86_slow_poison_185b_cpu.h"

#define MASK (PR_SYSTEM_LEAF_RAM_SIZE - 1u)

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & MASK;
}

static uint16_t word_at(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8u));
}

static uint16_t subtract_flags(pr_u86_185b_cpu *cpu, uint16_t left, uint16_t right,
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

static void push_word(uint8_t *ram, pr_u86_185b_cpu *cpu, uint16_t value)
{
    size_t at;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static uint16_t pop_word(const uint8_t *ram, pr_u86_185b_cpu *cpu)
{
    const uint16_t value = word_at(ram, physical(cpu->ss, cpu->sp));

    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}

static int enter_far(uint8_t *ram, pr_u86_185b_cpu *cpu, uint16_t site, uint16_t ip)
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

static int test_al(pr_u86_185b_cpu *cpu)
{
    const uint8_t al = (uint8_t)cpu->ax;

    /* OR AL,AL uses the same SZP as subtracting zero and clears CF/OF.
     * The pinned stored logic flag convention clears AF. */
    subtract_flags(cpu, al, 0u, 0xFFu, 0x80u);
    return al != 0u;
}


static void push_byte_argument(uint8_t *ram, pr_u86_185b_cpu *cpu, uint8_t value)
{
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | value);
    push_word(ram, cpu, cpu->ax);
}

static pr_u86_185b_status call_host(
    uint8_t *ram, size_t size, pr_u86_185b_cpu *cpu,
    uint16_t site, uint16_t target, pr_u86_185b_boundary boundary,
    pr_u86_185b_host host, void *context)
{
    const uint16_t caller = cpu->cs;

    if (!enter_far(ram, cpu, site, target))
        return PR_U86_185B_CODE;
    if (!host || host(context, boundary, ram, size, cpu))
        return PR_U86_185B_HOST_STOP;
    return cpu->cs == caller && cpu->ip == (uint16_t)(site + 5u)
        ? PR_U86_185B_RETURNED : PR_U86_185B_TRANSFER;
}



static size_t local(const pr_u86_185b_cpu *cpu, unsigned distance)
{
    return physical(cpu->ss, (uint16_t)(cpu->bp - distance));
}

static size_t global(const pr_u86_185b_cpu *cpu, uint16_t offset)
{
    return physical(cpu->ds, offset);
}

static void store_word(uint8_t *ram, size_t at, uint16_t value)
{
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static size_t target_field(const uint8_t *ram, pr_u86_185b_cpu *cpu, uint16_t field)
{
    const size_t pointer = local(cpu, 8u);

    cpu->di = word_at(ram, pointer);
    cpu->es = word_at(ram, (pointer + 2u) & MASK);
    return physical(cpu->es, (uint16_t)(cpu->di + field));
}

static void push_target(uint8_t *ram, pr_u86_185b_cpu *cpu)
{
    push_word(ram, cpu, word_at(ram, local(cpu, 6u)));
    push_word(ram, cpu, word_at(ram, local(cpu, 8u)));
}

static pr_u86_185b_status apply_poison_delay(
    uint8_t *ram, size_t size, pr_u86_185b_cpu *cpu, pr_u86_185b_host host, void *context)
{
    const uint16_t caller = cpu->cs;
    pr_u86_185b_status status;
    size_t site;

    if (!subtract_flags(cpu, ram[target_field(ram, cpu, 0x11Bu)], 0u, 0xFFu, 0x80u))
        ram[target_field(ram, cpu, 0x11Bu)] = 1u;

    cpu->ip = 0x18AEu;
    if (cpu->sp < 22u || cpu->bp < 20u)
        return PR_U86_185B_FRAME;
    push_byte_argument(ram, cpu, ram[global(cpu, 0x681Bu)]);
    push_byte_argument(ram, cpu, 0xFFu);
    push_byte_argument(ram, cpu, 1u);
    push_byte_argument(ram, cpu, 0u);
    push_byte_argument(ram, cpu, 0u);
    cpu->di = (uint16_t)(cpu->bp - 20u);
    push_word(ram, cpu, cpu->ss);
    push_word(ram, cpu, cpu->di);
    cpu->di = 0x184Fu;
    push_word(ram, cpu, caller);
    push_word(ram, cpu, cpu->di);
    if (!enter_far(ram, cpu, 0x18C8u, 0x0B0Bu))
        return PR_U86_185B_CODE;
    if (pr_system_strload_0b0b(ram, size, cpu) != PR_SYSTEM_LEAF_RETURNED)
        return PR_U86_185B_CALLEE_STOP;
    if (cpu->cs != caller || cpu->ip != 0x18CDu)
        return PR_U86_185B_TRANSFER;

    push_word(ram, cpu, caller);
    cpu->ip = 0x18CEu;
    site = physical(caller, cpu->ip);
    if (ram[site] != 0xE8u || word_at(ram, (site + 1u) & MASK) != 0xEFF2u)
        return PR_U86_185B_CODE;
    push_word(ram, cpu, 0x18D1u);
    cpu->ip = 0x08C3u;
    if (host(context, PR_U86_185B_WORKER, ram, size, cpu))
        return PR_U86_185B_HOST_STOP;
    if (cpu->cs != caller || cpu->ip != 0x18D1u)
        return PR_U86_185B_TRANSFER;

    if (cpu->sp < 16u)
        return PR_U86_185B_FRAME;
    push_byte_argument(ram, cpu, 0x4Eu);
    push_target(ram, cpu);
    cpu->ax = 0u;
    cpu->dx = 0u;
    subtract_flags(cpu, 0u, 0u, 0xFFFFu, 0x8000u);
    push_word(ram, cpu, 0u);
    push_word(ram, cpu, 0u);
    push_byte_argument(ram, cpu, 1u);
    status = call_host(ram, size, cpu, 0x18E3u, 0x0025u, PR_U86_185B_DISPATCH, host, context);
    if (status != PR_U86_185B_RETURNED)
        return status;

    if (cpu->sp < 16u)
        return PR_U86_185B_FRAME;
    push_target(ram, cpu);
    push_byte_argument(ram, cpu, 0x0Fu);
    cpu->ax = 10u;
    push_word(ram, cpu, cpu->ax);
    push_byte_argument(ram, cpu, 0xFFu);
    push_byte_argument(ram, cpu, 1u);
    return call_host(ram, size, cpu, 0x18FBu, 0x0052u, PR_U86_185B_APPEND, host, context);
}

pr_u86_185b_status pr_u86_slow_poison_185b_cpu(
    uint8_t *ram, size_t size, pr_u86_185b_cpu *cpu, pr_u86_185b_host host, void *context)
{
    pr_u86_185b_status status;
    uint16_t ip;

    if (!ram || size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu || cpu->ip != 0x185Bu ||
        cpu->sp < 0x002Cu || cpu->sp > 0xFFFCu)
        return PR_U86_185B_ARGUMENT;

    push_word(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = subtract_flags(cpu, cpu->sp, 20u, 0xFFFFu, 0x8000u);
    cpu->ax = word_at(ram, global(cpu, 0x6C95u));
    cpu->dx = word_at(ram, global(cpu, 0x6C97u));
    store_word(ram, local(cpu, 8u), cpu->ax);
    store_word(ram, local(cpu, 6u), cpu->dx);

    if (!subtract_flags(cpu, ram[target_field(ram, cpu, 0x10Cu)], 1u, 0xFFu, 0x80u)) {
        cpu->ax = 0u;
        subtract_flags(cpu, 0u, 0u, 0xFFFFu, 0x8000u);
        store_word(ram, global(cpu, 0x6C95u), 0u);
        store_word(ram, global(cpu, 0x6C97u), 0u);
    } else {
        push_target(ram, cpu);
        push_byte_argument(ram, cpu, 0x37u);
        cpu->di = (uint16_t)(cpu->bp - 4u);
        push_word(ram, cpu, cpu->ss);
        push_word(ram, cpu, cpu->di);
        status = call_host(ram, size, cpu, 0x1891u, 0x2199u, PR_U86_185B_LOOKUP, host, context);
        if (status != PR_U86_185B_RETURNED)
            return status;
        if (test_al(cpu)) {
            status = apply_poison_delay(ram, size, cpu, host, context);
            if (status != PR_U86_185B_RETURNED)
                return status;
        }
    }

    cpu->ip = 0x1900u;
    if (cpu->bp > 0xFFFAu)
        return PR_U86_185B_FRAME;
    cpu->sp = cpu->bp;
    cpu->bp = pop_word(ram, cpu);
    ip = pop_word(ram, cpu);
    cpu->cs = pop_word(ram, cpu);
    cpu->ip = ip;
    return PR_U86_185B_RETURNED;
}
