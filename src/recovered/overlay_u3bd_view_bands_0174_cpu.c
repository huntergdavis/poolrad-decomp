/* GAME.OVR U3BD [0174,0211); docs/re/U3BD_VIEW_BANDS_0174_CPU.md. */
#include "poolrad/recovered/overlay_u3bd_view_bands_0174_cpu.h"

#define MASK (PR_SYSTEM_LEAF_RAM_SIZE - 1u)

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & MASK;
}

static uint16_t word_at(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8u));
}

static void push_word(uint8_t *ram, pr_u3bd_0174_cpu *cpu, uint16_t value)
{
    size_t at;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static uint16_t pop_word(const uint8_t *ram, pr_u3bd_0174_cpu *cpu)
{
    const uint16_t value = word_at(ram, physical(cpu->ss, cpu->sp));

    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}

pr_u3bd_0174_status pr_u3bd_view_bands_0174_cpu(
    uint8_t *ram, size_t size, pr_u3bd_0174_cpu *cpu, pr_u3bd_0174_host host, void *context)
{
    static const struct {
        uint16_t site, row, height;
    } bands[] = {
        {0x0198u, 16u, 43u},
        {0x01BEu, 59u, 1u},
        {0x01E4u, 60u, 2u},
        {0x020Au, 62u, 42u}
    };
    uint16_t ip;

    if (!ram || size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu || cpu->ip != 0x0174u ||
        cpu->sp < 0x0018u || cpu->sp > 0xFFFCu)
        return PR_U3BD_0174_ARGUMENT;

    push_word(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    for (unsigned i = 0u; i < sizeof(bands) / sizeof(bands[0]); ++i) {
        const uint16_t caller = cpu->cs;
        const uint16_t site = bands[i].site;
        const uint16_t continuation = (uint16_t)(site + 5u);
        const size_t at = physical(caller, site);
        uint16_t segment;

        cpu->ip = (uint16_t)(site - 0x21u);
        if (cpu->sp < 22u)
            return PR_U3BD_0174_FRAME;

        push_word(ram, cpu, 2u);
        push_word(ram, cpu, bands[i].row);
        push_word(ram, cpu, 11u);
        push_word(ram, cpu, bands[i].height);
        cpu->ax = ram[physical(cpu->ds, (uint16_t)(0x6A60u + i))];
        push_word(ram, cpu, cpu->ax);
        cpu->di = 0x260Au;
        push_word(ram, cpu, cpu->ds);
        push_word(ram, cpu, cpu->di);
        push_word(ram, cpu, word_at(ram, physical(cpu->ds, 0x4A22u)));
        push_word(ram, cpu, word_at(ram, physical(cpu->ds, 0x4A20u)));

        cpu->ip = site;
        if (ram[at] != 0x9Au || word_at(ram, (at + 1u) & MASK) != 0x2632u)
            return PR_U3BD_0174_CODE;
        segment = word_at(ram, (at + 3u) & MASK);
        push_word(ram, cpu, caller);
        push_word(ram, cpu, continuation);
        cpu->cs = segment;
        cpu->ip = 0x2632u;
        if (!host || host(context, ram, size, cpu))
            return PR_U3BD_0174_HOST_STOP;
        if (cpu->cs != caller || cpu->ip != continuation)
            return PR_U3BD_0174_TRANSFER;
    }

    if (cpu->sp > 0xFFFAu)
        return PR_U3BD_0174_FRAME;
    cpu->bp = pop_word(ram, cpu);
    ip = pop_word(ram, cpu);
    cpu->cs = pop_word(ram, cpu);
    cpu->ip = ip;
    return PR_U3BD_0174_RETURNED;
}
