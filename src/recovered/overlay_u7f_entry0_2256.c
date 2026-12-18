#include <stdbool.h>

#include "poolrad/vm.h"  /* pr_cpu register layout */

static size_t stack_address(const pr_cpu *cpu)
{
    return ((size_t)cpu->ss << 4u) + cpu->sp;
}

static uint16_t pop_word(pr_cpu *cpu, pr_bus *bus)
{
    const size_t address = stack_address(cpu);
    const uint8_t low = pr_bus_read8(bus, address);
    const uint8_t high = pr_bus_read8(bus, address + 1u);
    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return (uint16_t)(low | ((uint16_t)high << 8u));
}

/* U7F [2256,225B), entered with a far return frame at SS:SP. */
bool pr_u7f_entry0_2256(pr_cpu *cpu, pr_bus *bus)
{
    if (!cpu || !bus || !bus->ram)
        return false;

    /* Empty Pascal frame. The saved-BP word remains on the bus after POP. */
    cpu->sp = (uint16_t)(cpu->sp - 2u);
    const size_t saved_bp = stack_address(cpu);
    const uint16_t caller_bp = cpu->bp;
    pr_bus_write8(bus, saved_bp, (uint8_t)caller_bp);
    pr_bus_write8(bus, saved_bp + 1u, (uint8_t)(caller_bp >> 8u));
    cpu->bp = cpu->sp;
    cpu->bp = pop_word(cpu, bus);

    /* Far return takes IP then CS, with no argument cleanup. */
    const uint16_t return_ip = pop_word(cpu, bus);
    const uint16_t return_cs = pop_word(cpu, bus);
    cpu->ip = return_ip;
    cpu->cs = return_cs;
    return true;
}
