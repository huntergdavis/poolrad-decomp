#include "poolrad/recovered/resident_0464_flush_1b52_cpu.h"
#include "poolrad/borland_rtl.h"

#include <assert.h>
#include <stdlib.h>
#include <string.h>

static void wr16(uint8_t *ram, uint16_t seg, uint16_t off, uint16_t v)
{
    size_t p = (((size_t)seg << 4u) + off) & (PR_BUS_RAM_SIZE - 1u);
    ram[p] = (uint8_t)(v & 0xFFu);
    ram[(p + 1u) & (PR_BUS_RAM_SIZE - 1u)] = (uint8_t)(v >> 8u);
}

static uint16_t rd16(const uint8_t *ram, uint16_t seg, uint16_t off)
{
    size_t p = (((size_t)seg << 4u) + off) & (PR_BUS_RAM_SIZE - 1u);
    return (uint16_t)(ram[p] | ((uint16_t)ram[(p + 1u) & (PR_BUS_RAM_SIZE - 1u)] << 8u));
}

int main(void)
{
    uint8_t *ram = (uint8_t *)calloc(1u, PR_BUS_RAM_SIZE);
    pr_ega *ega = (pr_ega *)calloc(1u, sizeof(pr_ega));
    pr_bus bus;
    pr_cpu cpu;
    uint16_t ds = 0x3000u, es = 0x3800u, ss = 0x4000u, sp = 0x7E00u;
    uint16_t row;
    pr_vm_status st;

    assert(ram != NULL);
    assert(ega != NULL);

    pr_vm_registry_clear();
    pr_vm_register_res0464_flush_1b52();

    memset(&bus, 0, sizeof(bus));
    bus.ram = ram;
    bus.ega = ega;
    pr_ega_reset(ega);

    /* Mode 1 (EGA planar stage to A200 + Write Mode 1 latch copy to A000) */
    ram[(ds << 4u) + 0x4A1Eu] = 1u;
    ram[(ds << 4u) + 0x25F6u] = 0x01u;
    ram[(ds << 4u) + 0x25F7u] = 0x02u;
    ram[(ds << 4u) + 0x25F8u] = 0x04u;
    ram[(ds << 4u) + 0x25F9u] = 0x08u;

    /* Offscreen bitmap object at ES:1000 (pixel payload starts at +0x17) */
    wr16(ram, ds, 0x4A20u, 0x1000u);
    wr16(ram, ds, 0x4A22u, es);
    ram[(es << 4u) + 0x1017u + 0u] = 0x11u; /* plane 0 col 0 */
    ram[(es << 4u) + 0x1017u + 1u] = 0x22u; /* plane 1 col 0 */
    ram[(es << 4u) + 0x1017u + 2u] = 0x44u; /* plane 2 col 0 */
    ram[(es << 4u) + 0x1017u + 3u] = 0x88u; /* plane 3 col 0 */

    for (row = 0u; row < 168u; ++row) {
        wr16(ram, ds, (uint16_t)(0x5050u + 2u * (row + 8u)), (uint16_t)(row * 40u));
        wr16(ram, ds, (uint16_t)(0x4AD0u + 2u * row), 0u);
        wr16(ram, ds, (uint16_t)(0x4C20u + 2u * row), 0xFFFFu);
        wr16(ram, ds, (uint16_t)(0x4D70u + 2u * row), 0u);
    }
    /* Mark row 2 dirty over 1 column (bytes 0..3) */
    ram[(ds << 4u) + 0x4A28u + 2u] = 1u;
    wr16(ram, ds, 0x4AD0u + 4u, 6u);
    wr16(ram, ds, 0x4C20u + 4u, 0u);
    wr16(ram, ds, 0x4D70u + 4u, 3u);

    /* Pre-seed EGA active page neighbor bytes */
    memset(ega->plane[0], 0xAA, 0x4000u);
    memset(ega->plane[1], 0xBB, 0x4000u);
    memset(ega->plane[2], 0xCC, 0x4000u);
    memset(ega->plane[3], 0xDD, 0x4000u);

    /* Far return sentinel 0F00:00F0 */
    wr16(ram, ss, sp, 0x00F0u);
    wr16(ram, ss, (uint16_t)(sp + 2u), 0x0F00u);

    memset(&cpu, 0, sizeof(cpu));
    cpu.cs = 0x1464u;
    cpu.ip = 0x1B52u;
    cpu.ds = ds;
    cpu.es = es;
    cpu.ss = ss;
    cpu.sp = sp;
    cpu.bp = 0x7F80u;
    cpu.flags = 0x0202u;

    st = pr_vm_run_res_0464_1b52(&cpu, &bus, 0x1000u, 500000ull);
    assert(st == PR_VM_OK);
    assert(cpu.cs == 0x0F00u);
    assert(cpu.ip == 0x00F0u);
    assert(cpu.sp == (uint16_t)(sp + 4u));

    /* Row 2 base offset = DS:[5050 + 2*10] + DS:[4AD0 + 4] + 1 = 80 + 6 + 1 = 87 */
    assert(ega->plane[0][0x2000u + 87u] == 0x11u);
    assert(ega->plane[1][0x2000u + 87u] == 0x22u);
    assert(ega->plane[2][0x2000u + 87u] == 0x44u);
    assert(ega->plane[3][0x2000u + 87u] == 0x88u);

    assert(ega->plane[0][87u] == 0x11u);
    assert(ega->plane[1][87u] == 0x22u);
    assert(ega->plane[2][87u] == 0x44u);
    assert(ega->plane[3][87u] == 0x88u);

    /* Clean neighbors untouched */
    assert(ega->plane[0][86u] == 0xAAu);
    assert(ega->plane[0][88u] == 0xAAu);

    /* All 168 dirty flags and extents reset via real FillChar */
    for (row = 0u; row < 168u; ++row) {
        assert(ram[(ds << 4u) + 0x4A28u + row] == 0u);
        assert(rd16(ram, ds, (uint16_t)(0x4C20u + 2u * row)) == 0xFFFFu);
        assert(rd16(ram, ds, (uint16_t)(0x4D70u + 2u * row)) == 0x0000u);
    }
    /* Write Mode restored to 0 at exit */
    assert(ega->gc[5] == 0u);

    free(ega);
    free(ram);
    return 0;
}
