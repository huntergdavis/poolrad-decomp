#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "poolrad/recovered/batch4b_vm.h"

/* The leaf has no public header or runtime wiring in this slot. */
bool pr_u7f_entry0_2256(pr_cpu *cpu, pr_bus *bus);

static uint8_t oracle_ram[PR_BUS_RAM_SIZE];
static uint8_t leaf_ram[PR_BUS_RAM_SIZE];

static void seed_word(uint16_t ss, uint16_t off, uint16_t word)
{
    const size_t address = ((size_t)ss << 4u) + off;
    oracle_ram[address % PR_BUS_RAM_SIZE] = (uint8_t)word;
    oracle_ram[(address + 1u) % PR_BUS_RAM_SIZE] = (uint8_t)(word >> 8u);
}

static bool compare_cpu(const char *name, const pr_cpu *leaf, const pr_cpu *oracle)
{
    bool same = true;
#define CHECK(reg) do { \
    if (leaf->reg != oracle->reg) { \
        fprintf(stderr, "%s: " #reg " mismatch: leaf=%04X oracle=%04X\n", \
                name, (unsigned)leaf->reg, (unsigned)oracle->reg); \
        same = false; \
    } \
} while (0)
    CHECK(ax); CHECK(bx); CHECK(cx); CHECK(dx); CHECK(si); CHECK(di);
    CHECK(bp); CHECK(sp); CHECK(cs); CHECK(ip); CHECK(ds); CHECK(es);
    CHECK(ss); CHECK(flags);
#undef CHECK
    return same;
}

static bool compare_ram(const char *name)
{
    if (memcmp(leaf_ram, oracle_ram, sizeof(leaf_ram)) == 0)
        return true;

    for (size_t i = 0; i < sizeof(leaf_ram); ++i) {
        if (leaf_ram[i] != oracle_ram[i]) {
            fprintf(stderr, "%s: RAM[%05zX] mismatch: leaf=%02X oracle=%02X\n",
                    name, i, (unsigned)leaf_ram[i], (unsigned)oracle_ram[i]);
            break;
        }
    }
    return false;
}

static bool run_case(const char *name, pr_cpu entry, uint16_t return_ip, uint16_t return_cs)
{
    pr_bus oracle_bus = { .ram = oracle_ram };
    pr_bus leaf_bus = { .ram = leaf_ram };
    pr_cpu oracle = entry;
    pr_cpu leaf = entry;

    memset(oracle_ram, 0xA5, sizeof(oracle_ram));
    seed_word(entry.ss, entry.sp, return_ip);
    seed_word(entry.ss, (uint16_t)(entry.sp + 2u), return_cs);
    memcpy(leaf_ram, oracle_ram, sizeof(leaf_ram));

    const pr_vm_status status = pr_vm_run_ovl_007f_2256(&oracle, &oracle_bus, 0u, 4u);
    const bool returned = pr_u7f_entry0_2256(&leaf, &leaf_bus);
    if (status != PR_VM_OK || !returned) {
        fprintf(stderr, "%s: return status: leaf=%d oracle=%d\n", name, returned, (int)status);
        return false;
    }

    const bool cpu_matches = compare_cpu(name, &leaf, &oracle);
    const bool ram_matches = compare_ram(name);
    return cpu_matches && ram_matches;
}

int main(void)
{
    static const struct {
        const char *name;
        uint16_t ss, sp, bp, flags, return_ip, return_cs;
    } cases[] = {
        { "ordinary",         0x2345, 0x8000, 0x1234, 0x0ED7, 0x1357, 0x2468 },
        { "push wraps SP",    0x1200, 0x0000, 0x4321, 0x0000, 0x5432, 0x3456 },
        { "retf wraps SP",    0x2222, 0xFFFC, 0xBEEF, 0xFFFF, 0x1111, 0x2222 },
        { "offset word edge", 0x2400, 0x0001, 0x89AB, 0x0402, 0x7777, 0x8888 },
        { "A20 word edge",    0xFFFF, 0x0011, 0xCDEF, 0x0803, 0x9876, 0x6789 },
    };
    const size_t count = sizeof(cases) / sizeof(cases[0]);
    size_t passed = 0;
    for (size_t i = 0; i < count; ++i) {
        const pr_cpu entry = {
            .ax = 0x0123, .bx = 0x4567, .cx = 0x89AB, .dx = 0xCDEF,
            .si = 0x1020, .di = 0x3040, .ds = 0x2200, .es = 0x3300,
            .cs = 0x707F, .ip = 0x2256, .ss = cases[i].ss,
            .sp = cases[i].sp, .bp = cases[i].bp, .flags = cases[i].flags,
        };
        if (run_case(cases[i].name, entry, cases[i].return_ip, cases[i].return_cs))
            ++passed;
    }

    printf("OVL_007F_2256: %s %zu/%zu VM differential cases (all CPU words and 1 MiB RAM)\n",
           passed == count ? "MATCH" : "MISMATCH", passed, count);
    return passed == count ? 0 : 1;
}
