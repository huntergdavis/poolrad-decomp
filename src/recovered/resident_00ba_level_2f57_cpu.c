/* START.EXE resident 00BA:[2F57,309E); docs/re/RES_00BA_LEVEL_2F57_CPU.md. */
#include "poolrad/recovered/resident_00ba_level_2f57_cpu.h"

#define MASK (PR_SYSTEM_LEAF_RAM_SIZE - 1u)

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & MASK;
}

static uint16_t read_word(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8u));
}

static void write_word(uint8_t *ram, size_t at, uint16_t word)
{
    ram[at] = (uint8_t)word;
    ram[(at + 1u) & MASK] = (uint8_t)(word >> 8u);
}

static void read_pointer(const uint8_t *ram, pr_system_leaf_cpu *cpu, size_t at)
{
    cpu->di = read_word(ram, at);
    cpu->es = read_word(ram, (at + 2u) & MASK);
}

static int compare_byte(pr_system_leaf_cpu *cpu, uint8_t left, uint8_t right)
{
    const int difference = (int)left - (int)right;
    const uint8_t result = (uint8_t)difference;
    uint8_t parity = result;
    uint16_t flags = (uint16_t)(cpu->flags & ~0x08d5u);

    parity ^= (uint8_t)(parity >> 4u);
    parity ^= (uint8_t)(parity >> 2u);
    parity ^= (uint8_t)(parity >> 1u);
    if ((parity & 1u) == 0u) flags |= 0x0004u;
    if (difference < 0) flags |= 0x0001u;
    if (((left ^ right ^ result) & 0x10u) != 0u) flags |= 0x0010u;
    if (result == 0u) flags |= 0x0040u;
    if ((result & 0x80u) != 0u) flags |= 0x0080u;
    if (((left ^ right) & (left ^ result) & 0x80u) != 0u) flags |= 0x0800u;
    cpu->flags = flags;
    return difference;
}

static uint8_t character_byte(const uint8_t *ram, pr_system_leaf_cpu *cpu,
                              size_t saved_pointer, uint16_t offset)
{
    read_pointer(ram, cpu, saved_pointer);
    return ram[physical(cpu->es, (uint16_t)(cpu->di + offset))];
}

static int compare_strength(const uint8_t *ram, pr_system_leaf_cpu *cpu,
                            size_t saved_pointer, uint8_t threshold)
{
    return compare_byte(cpu, character_byte(ram, cpu, saved_pointer, 0x10u), threshold);
}

/* The short-circuit order keeps the last CMP and reached LES observable. */
static int eligible(const uint8_t *ram, pr_system_leaf_cpu *cpu,
                    size_t pointer, uint8_t index, uint8_t level, uint8_t kind)
{
    if (compare_byte(cpu, kind, 1u) == 0) {
        return compare_byte(cpu, index, 2u) == 0 &&
            ((compare_byte(cpu, level, 8u) == 0 && compare_strength(ram, cpu, pointer, 17u) == 0) ||
             (compare_byte(cpu, level, 7u) == 0 && compare_strength(ram, cpu, pointer, 17u) < 0));
    }
    if (compare_byte(cpu, kind, 2u) == 0) {
        return compare_byte(cpu, index, 2u) == 0 &&
            (compare_byte(cpu, level, 7u) == 0 ||
             (compare_byte(cpu, level, 6u) == 0 && compare_strength(ram, cpu, pointer, 17u) == 0) ||
             (compare_byte(cpu, level, 5u) == 0 && compare_strength(ram, cpu, pointer, 17u) < 0));
    }
    if (compare_byte(cpu, kind, 3u) == 0) {
        return compare_byte(cpu, index, 2u) == 0 &&
            (compare_byte(cpu, level, 6u) == 0 ||
             (compare_byte(cpu, level, 5u) == 0 && compare_strength(ram, cpu, pointer, 18u) < 0));
    }
    if (compare_byte(cpu, kind, 4u) == 0) {
        return (compare_byte(cpu, index, 0u) == 0 && compare_byte(cpu, level, 5u) == 0) ||
            (compare_byte(cpu, index, 2u) == 0 &&
             (compare_byte(cpu, level, 8u) == 0 ||
              (compare_byte(cpu, level, 7u) == 0 && compare_strength(ram, cpu, pointer, 17u) == 0) ||
              (compare_byte(cpu, level, 6u) == 0 && compare_strength(ram, cpu, pointer, 17u) < 0)));
    }
    return compare_byte(cpu, kind, 5u) == 0 && compare_byte(cpu, index, 2u) == 0 &&
        (compare_byte(cpu, level, 6u) == 0 ||
         (compare_byte(cpu, level, 5u) == 0 && compare_strength(ram, cpu, pointer, 17u) == 0) ||
         (compare_byte(cpu, level, 4u) == 0 && compare_strength(ram, cpu, pointer, 17u) < 0));
}

pr_system_leaf_status pr_res_00ba_level_2f57_cpu(
    uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu)
{
    size_t result_slot, pointer, index_slot, frame;
    uint8_t index, level;

    if (!ram || size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu ||
        cpu->ip != 0x2f57u || cpu->sp < 8u || cpu->sp > 0xfff6u)
        return PR_SYSTEM_LEAF_ARGUMENT;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    write_word(ram, physical(cpu->ss, cpu->sp), cpu->bp);
    cpu->bp = cpu->sp;
    result_slot = physical(cpu->ss, (uint16_t)(cpu->bp - 1u));
    pointer = physical(cpu->ss, (uint16_t)(cpu->bp - 6u));
    index_slot = physical(cpu->ss, (uint16_t)(cpu->bp + 6u));
    ram[result_slot] = 0u;
    read_pointer(ram, cpu, physical(cpu->ss, (uint16_t)(cpu->bp + 8u)));
    write_word(ram, pointer, cpu->di);
    write_word(ram, (pointer + 2u) & MASK, cpu->es);
    index = ram[index_slot];
    cpu->ax = (uint16_t)(index | (index & 0x80u ? 0xff00u : 0u));
    read_pointer(ram, cpu, pointer);
    cpu->di = (uint16_t)(cpu->di + cpu->ax);
    level = ram[physical(cpu->es, (uint16_t)(cpu->di + 0x96u))];
    ram[physical(cpu->ss, (uint16_t)(cpu->bp - 2u))] = level;
    compare_byte(cpu, level, 0u);
    if (level != 0u && level < 0x80u) {
        const uint8_t kind = character_byte(ram, cpu, pointer, 0x2eu);
        if (eligible(ram, cpu, pointer, ram[index_slot], level, kind))
            ram[result_slot] = 1u;
    }

    cpu->ax = (uint16_t)((cpu->ax & 0xff00u) | ram[result_slot]);
    cpu->bp = read_word(ram, physical(cpu->ss, cpu->sp));
    cpu->sp = (uint16_t)(cpu->sp + 2u);
    frame = physical(cpu->ss, cpu->sp);
    cpu->ip = read_word(ram, frame);
    cpu->cs = read_word(ram, (frame + 2u) & MASK);
    cpu->sp = (uint16_t)(cpu->sp + 10u);
    return PR_SYSTEM_LEAF_RETURNED;
}
