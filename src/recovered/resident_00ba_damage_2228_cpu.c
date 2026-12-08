#include "poolrad/recovered/resident_00ba_damage_2228_cpu.h"

static size_t address(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4) + offset) & (PR_SYSTEM_LEAF_RAM_SIZE - 1u);
}

static uint16_t word(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & 0xFFFFFu] << 8));
}

static void push(uint8_t *ram, pr_system_leaf_cpu *cpu, uint16_t value)
{
    cpu->sp = (uint16_t)(cpu->sp - 2u);
    const size_t at = address(cpu->ss, cpu->sp);
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & 0xFFFFFu] = (uint8_t)(value >> 8);
}

static void load_far(const uint8_t *ram, pr_system_leaf_cpu *cpu, size_t at)
{
    cpu->di = word(ram, at);
    cpu->es = word(ram, (at + 2u) & 0xFFFFFu);
}

static void sub8_flags(pr_system_leaf_cpu *cpu, uint8_t left, uint8_t right,
                       uint16_t mask)
{
    const uint8_t result = (uint8_t)(left - right);
    uint8_t parity = (uint8_t)(result ^ (result >> 4));
    parity = (uint8_t)(parity ^ (parity >> 2));
    parity = (uint8_t)(parity ^ (parity >> 1));
    uint16_t flags = (parity & 1u) ? 0u : 4u;
    if (left < right) flags |= 0x01u;
    if ((left ^ right ^ result) & 0x10u) flags |= 0x10u;
    if (result == 0u) flags |= 0x40u;
    if (result & 0x80u) flags |= 0x80u;
    if ((left ^ right) & (left ^ result) & 0x80u) flags |= 0x800u;
    cpu->flags = (uint16_t)((cpu->flags & ~mask) | (flags & mask));
}

pr_system_leaf_status pr_res00ba_damage_2228_cpu(uint8_t *ram, size_t size,
                                              pr_system_leaf_cpu *cpu)
{
    if (!ram || !cpu || size != PR_SYSTEM_LEAF_RAM_SIZE)
        return PR_SYSTEM_LEAF_ARGUMENT;

    push(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->sp - 2u);
    const size_t remaining = address(cpu->ss, cpu->sp);
    const size_t deficit = address(cpu->ss, (uint16_t)(cpu->bp - 1u));
    const size_t member = address(cpu->ss, (uint16_t)(cpu->bp + 8u));
    ram[deficit] = 0;
    ram[remaining] = 0;
    load_far(ram, cpu, member);

    const uint8_t hp = ram[address(cpu->es, (uint16_t)(cpu->di + 0x11Bu))];
    const uint8_t damage = ram[address(cpu->ss, (uint16_t)(cpu->bp + 6u))];
    if (hp < damage) {
        cpu->dx = hp;
        ram[deficit] = (uint8_t)(damage - hp);
    } else {
        cpu->dx = damage;
        ram[remaining] = (uint8_t)(hp - damage);
    }

    const size_t combat_mode = address(cpu->ds, 0x49F3u);
    const size_t status = address(cpu->es, (uint16_t)(cpu->di + 0x10Cu));
    if (ram[deficit] > 9u || (ram[remaining] == 0u && ram[status] == 1u)) {
        ram[status] = 6;
    } else if (ram[deficit] != 0u) {
        ram[status] = 5;
        if (ram[combat_mode] == 5u) {
            load_far(ram, cpu, address(cpu->es, (uint16_t)(cpu->di + 0x108u)));
            ram[address(cpu->es, (uint16_t)(cpu->di + 0x0Eu))] = ram[deficit];
        }
    } else if (ram[remaining] == 0u) {
        ram[status] = 4;
    }

    /* The subtraction paths zero AH. SYSTEM TEST supersedes the earlier
     * arithmetic flags. Preserve the material far-call stack writes. */
    load_far(ram, cpu, member);
    cpu->ax = ram[address(cpu->es, (uint16_t)(cpu->di + 0x10Cu))];
    push(ram, cpu, cpu->ax);
    push(ram, cpu, cpu->cs);
    push(ram, cpu, 0x2208u);
    push(ram, cpu, cpu->cs);
    push(ram, cpu, 0x22DCu);
    cpu->di = 0x2208u;
    cpu->cs = word(ram, address(cpu->cs, 0x22DAu));
    cpu->ip = 0x0DC0u;
    (void)pr_system_set_in_0dc0(ram, size, cpu);

    const int outside_set = (cpu->flags & 0x40u) != 0u;
    load_far(ram, cpu, member);
    if (outside_set) {
        ram[address(cpu->es, (uint16_t)(cpu->di + 0x10Du))] = 0;
        ram[address(cpu->es, (uint16_t)(cpu->di + 0x11Bu))] = 0;
        sub8_flags(cpu, ram[combat_mode], 5u, 0x08D5u);
        if (ram[combat_mode] == 5u) {
            const uint8_t index = ram[address(cpu->es, (uint16_t)(cpu->di + 0x10Eu))];
            cpu->ax = index < 128u ? index : (uint16_t)(0xFF00u | index);
            const size_t counter = address(cpu->ds, (uint16_t)(0x6814u + cpu->ax));
            sub8_flags(cpu, ram[counter], 1u, 0x08D4u);
            ram[counter] = (uint8_t)(ram[counter] - 1u);
            load_far(ram, cpu, address(cpu->es, (uint16_t)(cpu->di + 0x108u)));
            ram[address(cpu->es, (uint16_t)(cpu->di + 3u))] = 0;
        }
    } else {
        cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | ram[remaining]);
        ram[address(cpu->es, (uint16_t)(cpu->di + 0x11Bu))] = ram[remaining];
    }

    cpu->sp = cpu->bp;
    cpu->bp = word(ram, address(cpu->ss, cpu->sp));
    const size_t frame = address(cpu->ss, (uint16_t)(cpu->sp + 2u));
    cpu->ip = word(ram, frame);
    cpu->cs = word(ram, (frame + 2u) & 0xFFFFFu);
    cpu->sp = (uint16_t)(cpu->sp + 12u);
    return PR_SYSTEM_LEAF_RETURNED;
}
