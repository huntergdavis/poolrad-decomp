/* GAME.OVR U1C [13D7,1435), 94 bytes. Evidence: docs/re/U1C_STORE_FOUR_13D7.md. */
#include "poolrad/recovered/overlay_u1c_store_four_13d7.h"

#define RAM_MASK (PR_U25_0756_RAM_SIZE - 1u)
#define ARITH_FLAGS 0x08D5u

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & RAM_MASK;
}

static uint16_t read16(const uint8_t *ram, uint16_t segment, uint16_t offset)
{
    size_t at = physical(segment, offset);
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & RAM_MASK] << 8u));
}

static void push16(uint8_t *ram, pr_u25_store_word_cpu *cpu, uint16_t value)
{
    size_t at;
    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & RAM_MASK] = (uint8_t)(value >> 8u);
}

static uint16_t pop16(const uint8_t *ram, pr_u25_store_word_cpu *cpu)
{
    uint16_t value = read16(ram, cpu->ss, cpu->sp);
    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}

pr_u25_store_word_status pr_u1c_store_four_13d7(
    uint8_t *ram, size_t ram_size, pr_u25_store_word_cpu *cpu, uint16_t store_cs)
{
    static const struct {
        uint16_t address_back, value_back, return_ip;
    } stores[] = {
        {0x13u, 0x11u, 0x13F0u},
        {0x15u, 0x10u, 0x1406u},
        {0x17u, 0x0Fu, 0x141Cu},
        {0x19u, 0x0Au, 0x1431u},
    };
    const size_t store_count = sizeof stores / sizeof stores[0];
    uint16_t caller_cs;

    if (!ram || ram_size < PR_U25_0756_RAM_SIZE || !cpu || cpu->ip != 0x13D7u)
        return PR_U25_STORE_WORD_ARGUMENT;

    caller_cs = cpu->cs;
    push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    for (size_t i = 0; i < store_count; ++i) {
        pr_u25_store_word_status status;
        uint8_t value;

        /* The address push itself may alias the parent-frame argument. */
        cpu->di = read16(ram, cpu->ss, (uint16_t)(cpu->bp + 6u));
        push16(ram, cpu, read16(ram, cpu->ss,
                              (uint16_t)(cpu->di - stores[i].address_back)));
        cpu->di = read16(ram, cpu->ss, (uint16_t)(cpu->bp + 6u));
        value = ram[physical(cpu->ss, (uint16_t)(cpu->di - stores[i].value_back))];
        cpu->ax = value;
        if (i + 1u == store_count) {
            /* +142A CBW sign-extends AL without writing flags. */
            if ((value & 0x80u) != 0u)
                cpu->ax |= 0xFF00u;
        } else {
            /* XOR AH,AH sets PF and ZF and clears CF, AF, SF and OF. */
            cpu->flags = (uint16_t)((cpu->flags & ~ARITH_FLAGS) | 0x0044u);
        }
        push16(ram, cpu, cpu->ax);
        push16(ram, cpu, caller_cs);
        push16(ram, cpu, stores[i].return_ip);
        cpu->cs = store_cs;
        cpu->ip = 0x0C77u;
        status = pr_u25_store_word_0c77(ram, ram_size, cpu);
        if (status != PR_U25_STORE_WORD_OK)
            return status;
        if (cpu->cs != caller_cs || cpu->ip != stores[i].return_ip)
            return PR_U25_STORE_WORD_TRANSFER;
    }

    cpu->bp = pop16(ram, cpu);
    cpu->ip = pop16(ram, cpu);
    cpu->cs = pop16(ram, cpu);
    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return PR_U25_STORE_WORD_OK;
}
