/* Synthetic status-injection probe for OVL_03B0_1140 only; no original media or oracle input.
 * GetMem (0AF8:023F) is a mock. The control run (count 3) makes 3 GetMem calls (+114A once, +11A8 twice) and returns OK.
 * The probe then injects every non-RETURNED member of GetMem's status enum at each call and checks the outer status
 * against the callee status contract (tools/overlay/callee_status_contract.py):
 *   - RunError propagates as RUNERROR;
 *   - TRANSFER propagates as TRANSFER;
 *   - ARGUMENT, HEAP_ERROR and LIMIT are CALLEE;
 * and in every case *getmem_status is GetMem's own status. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "poolrad/recovered/overlay_u3b0_entry6_1140.h"
#include "poolrad/recovered/system_getmem_023f_cpu.h"

static uint8_t ram[PR_U3B0_1140_RAM_SIZE];
static unsigned calls, selected;
static int injected;
static uint16_t seen_site[8];

static size_t at(uint16_t seg, uint16_t off) { return (((size_t)seg << 4) + off) & (PR_U3B0_1140_RAM_SIZE - 1u); }
static uint16_t get16(uint16_t seg, uint16_t off) { return (uint16_t)(ram[at(seg, off)] | (ram[at(seg, (uint16_t)(off + 1u))] << 8)); }
static void put16(uint16_t seg, uint16_t off, uint16_t v) { ram[at(seg, off)] = (uint8_t)v; ram[at(seg, (uint16_t)(off + 1u))] = (uint8_t)(v >> 8); }

pr_system_getmem_status pr_system_getmem_023f(uint8_t *r, size_t n, pr_system_getmem_cpu *c, unsigned steps)
{
    const unsigned k = calls++;
    (void)r; (void)n; (void)steps;
    if (k < 8u) seen_site[k] = (uint16_t)(get16(c->ss, c->sp) - 5u);
    if (k + 1u == selected) return (pr_system_getmem_status)injected;
    c->ip = get16(c->ss, c->sp); c->cs = get16(c->ss, (uint16_t)(c->sp + 2u));
    c->sp = (uint16_t)(c->sp + 6u);                  /* RETF 2 */
    c->dx = (uint16_t)(0x3400u + 0x10u * k); c->ax = 0u;   /* a distinct block per call */
    return PR_SYSTEM_GETMEM_RETURNED;
}

static int run(pr_u3b0_1140_cpu *cpu, int *diagnostic)
{
    memset(ram, 0xA5, sizeof ram);
    *cpu = (pr_u3b0_1140_cpu){0x1234, 0x3456, 0x5678, 0x789A, 0x9ABC, 0xBCDE, 0x7777, 0x8000, 0x8800, 0x1140, 0x1800, 0x7890,
                              0x2800, 0x0602};
    put16(cpu->ss, 0x8000, 0x7000); put16(cpu->ss, 0x8002, 0x9001);   /* far return */
    put16(cpu->ss, 0x8004, 0x7000); put16(cpu->ss, 0x8006, cpu->ds);   /* output pointer */
    put16(cpu->ss, 0x8008, 3u);                                         /* count */
    ram[at(cpu->cs, 0x114A)] = ram[at(cpu->cs, 0x11A8)] = 0x9Au;        /* LCALL 0AF8:023F guards */
    put16(cpu->cs, 0x114B, 0x023F); put16(cpu->cs, 0x114D, 0x0AF8);
    put16(cpu->cs, 0x11A9, 0x023F); put16(cpu->cs, 0x11AB, 0x0AF8);
    calls = 0;
    return (int)pr_u3b0_entry6_1140_cpu(ram, sizeof ram, cpu, 128u, 64u, diagnostic);
}

static int expected(int s)
{
    if (s == PR_SYSTEM_GETMEM_RUNERROR) return PR_U3B0_1140_CPU_RUNERROR;
    if (s == PR_SYSTEM_GETMEM_TRANSFER) return PR_U3B0_1140_CPU_TRANSFER;
    return PR_U3B0_1140_CPU_CALLEE;
}

int main(void)
{
    static const uint16_t control_sites[] = {0x114A, 0x11A8, 0x11A8};
    static const int statuses[] = {PR_SYSTEM_GETMEM_ARGUMENT, PR_SYSTEM_GETMEM_RUNERROR, PR_SYSTEM_GETMEM_HEAP_ERROR,
                                   PR_SYSTEM_GETMEM_TRANSFER, PR_SYSTEM_GETMEM_LIMIT};
    const unsigned control = sizeof control_sites / sizeof *control_sites, kinds = sizeof statuses / sizeof *statuses;
    unsigned probes = 0, runerror = 0, transfer = 0, callee = 0;
    pr_u3b0_1140_cpu cpu;
    int diagnostic;
    selected = 0;
    if (run(&cpu, &diagnostic) != PR_U3B0_1140_CPU_OK || calls != control || diagnostic != PR_SYSTEM_GETMEM_RETURNED ||
        cpu.cs != 0x9001u || cpu.ip != 0x7000u || cpu.sp != 0x800Au) {
        printf("CONTROL FAIL: calls=%u diagnostic=%d cs:ip=%04X:%04X sp=%04X\n", calls, diagnostic, cpu.cs, cpu.ip, cpu.sp);
        return 1;
    }
    for (unsigned i = 0; i < control; ++i)
        if (seen_site[i] != control_sites[i]) { printf("CONTROL SITE FAIL #%u %04X\n", i + 1u, seen_site[i]); return 1; }
    for (selected = 1; selected <= control; ++selected) {
        for (unsigned j = 0; j < kinds; ++j) {
            int rc, want;
            injected = statuses[j];
            rc = run(&cpu, &diagnostic);
            want = expected(injected);
            ++probes;
            if (rc != want || calls != selected || diagnostic != injected) {
                printf("PROBE FAIL GetMem call #%u site %04X status %d: outer %d want %d (getmem_status %d, calls %u)\n",
                       selected, control_sites[selected - 1u], injected, rc, want, diagnostic, calls);
                return 1;
            }
            runerror += want == PR_U3B0_1140_CPU_RUNERROR; transfer += want == PR_U3B0_1140_CPU_TRANSFER;
            callee += want == PR_U3B0_1140_CPU_CALLEE;
            printf("GetMem #%u site %04X status %d -> outer %d\n", selected, control_sites[selected - 1u], injected, rc);
        }
    }
    printf("STATUS_PROBES PASS: OK control (3 GetMem calls, sites 114A/11A8) + %u injections (RUNERROR %u, TRANSFER %u, CALLEE %u)\n",
           probes, runerror, transfer, callee);
    return 0;
}
