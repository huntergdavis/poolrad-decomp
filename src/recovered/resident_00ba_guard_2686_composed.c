#include "poolrad/recovered/resident_00ba_guard_2686_cpu.h"
#include "poolrad/recovered/resident_00ba_target_reset_2637_cpu.h"
#include "poolrad/recovered/resident_00ba_display_1693_cpu.h"
#include "poolrad/recovered/system_string_leaves_cpu.h"
#include <string.h>

typedef struct {
    pr_bus *bus;
    pr_res_2686_status stop;
} guard_context;

/* No caller-supplied dispatch. The raw parent has already executed its CALL
 * frame pushes and checked the original target offset. It also checks the
 * returned CS:IP before resuming at each of the three continuations. */
static int execute_child(void *ctx, uint16_t site, uint8_t *ram, pr_system_leaf_cpu *cpu)
{
    guard_context *g = ctx;
    if (site == 0x2693u) {
        pr_res_2637_cpu c;
        _Static_assert(sizeof c == sizeof *cpu, "CPU14 layout");
        memcpy(&c, cpu, sizeof c);
        pr_res_2637_status s = pr_res_00ba_target_reset_2637_cpu(ram, PR_BUS_RAM_SIZE, &c);
        memcpy(cpu, &c, sizeof c);
        return s != PR_RES_2637_OK;
    }
    if (site == 0x26B0u)
        return pr_system_strload_0b0b(ram, PR_BUS_RAM_SIZE, cpu) != PR_SYSTEM_LEAF_RETURNED;
    if (site == 0x26B6u) {
        pr_r00ba_1693_cpu c;
        _Static_assert(sizeof c == sizeof *cpu, "CPU14 layout");
        memcpy(&c, cpu, sizeof c);
        pr_r00ba_1693_status s = pr_r00ba_display_1693_cpu(
            g->bus, PR_BUS_RAM_SIZE, &c, 65536u, 65536u, 65536u, 65536u, UINT64_MAX, NULL);
        memcpy(cpu, &c, sizeof c);
        if (s == PR_R00BA_1693_TRANSFER) g->stop = PR_RES_2686_TRANSFER;
        if (s == PR_R00BA_1693_CODE) g->stop = PR_RES_2686_CODE;
        return s != PR_R00BA_1693_OK;
    }
    g->stop = PR_RES_2686_CODE;
    return 1;
}

static int ordinary_segment(uint16_t segment)
{
    return segment <= 0x9000u || segment >= 0xB000u;
}

pr_res_2686_status pr_res_00ba_guard_2686_composed(pr_bus *bus, size_t size, pr_system_leaf_cpu *cpu)
{
    if (!bus || !bus->ram || !bus->ega || !cpu || size != PR_BUS_RAM_SIZE ||
        cpu->ip != 0x2686u || cpu->sp < 0x017Eu || cpu->sp > 0xFFF8u ||
        !ordinary_segment(cpu->ds) || !ordinary_segment(cpu->ss) || !ordinary_segment(cpu->cs))
        return PR_RES_2686_ARGUMENT;
    guard_context g = {bus, PR_RES_2686_CALLEE_STOP};
    pr_res_2686_status s = pr_res_00ba_guard_2686_cpu(bus->ram, size, cpu, execute_child, &g);
    return s == PR_RES_2686_CALLEE_STOP ? g.stop : s;
}
