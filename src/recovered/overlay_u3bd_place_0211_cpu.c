/* GAME.OVR U3BD:+0211..+031E composed with U40C +015D; docs/re/U3BD_PLACE_0211_CPU.md. */
#include "poolrad/recovered/overlay_u3bd_place_0211_cpu.h"

#include <string.h>

#define MASK (PR_U3BD_0211_RAM_SIZE - 1u)

_Static_assert(sizeof(pr_ovl040c_015d_regs) == sizeof(pr_u3bd_0211_cpu), "CPU layout (015D)");

typedef struct {
    pr_bus *bus;
    const pr_ovl040c_015d_env *env;
    pr_u3bd_0211_cpu_diagnostic *diagnostic;
    int stub_refused;
} tile_context;

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & MASK;
}

static uint16_t word_at(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8u));
}

/* Runs at +02FB after the far return frame is pushed and CS:IP names the
 * live call target, the loaded overlay stub. */
static int tile_call(uint8_t *ram, size_t ram_size, pr_u3bd_0211_cpu *cpu, void *opaque)
{
    tile_context *context = opaque;
    const size_t stub = physical(cpu->cs, cpu->ip);
    pr_ovl040c_015d_regs inner;
    pr_ovl040c_015d_status status;

    if (ram[stub] != 0xEAu || word_at(ram, (stub + 1u) & MASK) != 0x015Du) {
        context->stub_refused = 1;
        return 1;
    }
    cpu->cs = word_at(ram, (stub + 3u) & MASK);
    cpu->ip = 0x015Du;
    memcpy(&inner, cpu, sizeof inner);
    status = pr_ovl040c_015d_cpu(context->bus, ram_size, &inner, context->env, &context->diagnostic->tile);
    memcpy(cpu, &inner, sizeof inner);
    ++context->diagnostic->calls;
    context->diagnostic->status = (int)status;
    return status == PR_OVL040C_015D_OK ? 0 : 1;
}

pr_u3bd_0211_cpu_status pr_u3bd_place_0211_bus_cpu(
    pr_bus *bus, size_t ram_size, pr_u3bd_0211_cpu *cpu,
    const pr_ovl040c_015d_env *env, pr_u3bd_0211_cpu_diagnostic *diagnostic)
{
    pr_u3bd_0211_cpu_diagnostic ignored;
    tile_context context;
    pr_u3bd_0211_status status;

    if (!diagnostic)
        diagnostic = &ignored;
    memset(diagnostic, 0, sizeof *diagnostic);
    diagnostic->status = -1;
    if (!bus || !bus->ram || !cpu || !env || ram_size != PR_U3BD_0211_RAM_SIZE ||
        cpu->ip != 0x0211u || cpu->sp < 0x021Eu || cpu->sp > 0xFFF4u)
        return PR_U3BD_0211_CPU_ARGUMENT;
    context = (tile_context){.bus = bus, .env = env, .diagnostic = diagnostic};
    status = pr_u3bd_place_0211(bus->ram, ram_size, cpu, tile_call, &context);
    if (status == PR_U3BD_0211_OK)
        return PR_U3BD_0211_CPU_RETURNED;
    if (context.stub_refused || status == PR_U3BD_0211_CALLEE_TRANSFER)
        return PR_U3BD_0211_CPU_TRANSFER;
    return PR_U3BD_0211_CPU_CALLEE;
}
