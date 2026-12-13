/* Synthetic status-injection probe for OVL_007F_0294 only; no original media or oracle input.
 * Every composed callee is a mock. The control run (keys '1', BS, Enter) reaches all 10 callee kinds through 18 calls at
 * 16 distinct sites. The probe then injects every non-OK status of the callee at each of those calls and checks the
 * outer status against the callee status contract (tools/overlay/callee_status_contract.py):
 *   - a nested TRANSFER propagates as TRANSFER;
 *   - an exit-class stop (Halt or Ctrl-Break: ReadKey EXIT or BREAK) is EXIT;
 *   - any other refusal is CALLEE;
 * and in every case the diagnostic keeps the stopping call site and the callee's own status. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "poolrad/recovered/overlay_u7f_number_0294_cpu.h"
#include "poolrad/recovered/system_str_1366_cpu.h"
#include "poolrad/recovered/system_string_leaves_cpu.h"
#include "poolrad/recovered/system_string_move_leaves_cpu.h"
#include "poolrad/recovered/system_strstore_fullstate_0b25.h"
#include "poolrad/recovered/system_val_13b1_cpu.h"

enum { BODY = 0x2000, STACK = 0x3000, ENTRY_SP = 0xF000, MAX_CALLS = 32 };
enum kind { K_STORE, K_SPACE, K_PRINT, K_STR, K_KEY, K_LOAD, K_CHAR, K_CAT, K_VAL, K_COPYS, KINDS };
static const char *const kind_name[KINDS] = {"0AF8:0B25", "0709:05EB", "0709:0626", "0AF8:1366", "0899:0059",
                                             "0AF8:0B0B", "0AF8:0C3B", "0AF8:0B98", "0AF8:13B1", "0AF8:0B57"};
/* Every non-OK member of each callee's API status enum (the 0709 enums skip the value 4). */
#define LEAF_STATUSES {PR_SYSTEM_LEAF_ARGUMENT}
static const int statuses[KINDS][10] = {
    {PR_SYSTEM_0B25_ARGUMENT},
    {PR_R0709_SPACE_CPU_ARGUMENT, PR_R0709_SPACE_CPU_CODE, PR_R0709_SPACE_CPU_CALLEE, PR_R0709_SPACE_CPU_TRANSFER},
    {PR_R0709_PRINTER_CPU_ARGUMENT, PR_R0709_PRINTER_CPU_CODE, PR_R0709_PRINTER_CPU_CALLEE, PR_R0709_PRINTER_CPU_TRANSFER,
     PR_R0709_PRINTER_CPU_LIMIT},
    LEAF_STATUSES,
    {PR_R0899_KEY_ARGUMENT, PR_R0899_KEY_EXIT, PR_R0899_KEY_BREAK, PR_R0899_KEY_CRT, PR_R0899_KEY_DRIVER, PR_R0899_KEY_LEAF,
     PR_R0899_KEY_QUIT, PR_R0899_KEY_LIMIT, PR_R0899_KEY_TRANSFER},
    LEAF_STATUSES, LEAF_STATUSES, LEAF_STATUSES,
    {PR_VAL_ARGUMENT},
    LEAF_STATUSES,
};
static const unsigned status_count[KINDS] = {1, 4, 5, 1, 9, 1, 1, 1, 1, 1};
/* The 18 calls of the control run, in order (LCALL site offsets in unit 7Fh). */
static const uint16_t control_sites[] = {0x02A9, 0x02BA, 0x02CE, 0x02F2, 0x02FB, 0x031F, 0x032E, 0x0333, 0x0341,
                                         0x0350, 0x03A4, 0x02FB, 0x03CB, 0x03D9, 0x03EB, 0x02FB, 0x040E, 0x042A};
static const uint8_t keys[] = {'1', 0x08, 0x0D};

static uint8_t ram[PR_U7F_NUMBER_RAM_SIZE];
static unsigned calls, selected, key_index;
static int injected;
static enum kind seen_kind[MAX_CALLS];
static uint16_t seen_site[MAX_CALLS];

static size_t at(uint16_t seg, uint16_t off) { return ((size_t)seg << 4) + off; }
static uint16_t get16(uint16_t seg, uint16_t off) { return (uint16_t)(ram[at(seg, off)] | (ram[at(seg, off) + 1u] << 8)); }
static void put16(uint16_t seg, uint16_t off, uint16_t v) { ram[at(seg, off)] = (uint8_t)v; ram[at(seg, off) + 1u] = (uint8_t)(v >> 8); }

/* Record the call; 1 = inject the selected status here (CPU left at the callee entry). Otherwise, far-return (RETF args). */
#define MOCK(k, args, cpu) do {                                                                       \
        const unsigned n_ = calls++;                                                                  \
        if (n_ < MAX_CALLS) { seen_kind[n_] = (k); seen_site[n_] = (uint16_t)(get16((cpu)->ss, (cpu)->sp) - 5u); } \
        if (n_ + 1u == selected) return injected;                                                     \
        (cpu)->ip = get16((cpu)->ss, (cpu)->sp); (cpu)->cs = get16((cpu)->ss, (uint16_t)((cpu)->sp + 2u)); \
        (cpu)->sp = (uint16_t)((cpu)->sp + 4u + (args));                                             \
    } while (0)

pr_system_0b25_status pr_system_strstore_0b25(uint8_t *r, size_t n, pr_system_0b25_cpu *c)
{
    (void)r; (void)n;
    /* StrStore(dest, src, max): give the destination a 1-character length so BS takes its Copy path. */
    ram[at(get16(c->ss, (uint16_t)(c->sp + 8u)), get16(c->ss, (uint16_t)(c->sp + 6u)))] = 1u;
    MOCK(K_STORE, 10u, c);
    return PR_SYSTEM_0B25_RETURNED;
}
pr_r0709_space_cpu_status pr_r0709_space_05eb_cpu(pr_bus *bus, size_t n, pr_r0709_space_cpu *c, size_t loops,
                                                  pr_r0709_space_cpu_diagnostic *d)
{
    (void)bus; (void)n; (void)loops; (void)d;
    MOCK(K_SPACE, 8u, c);
    return PR_R0709_SPACE_CPU_OK;
}
pr_r0709_printer_cpu_status pr_r0709_printer_0626_cpu(pr_bus *bus, size_t n, pr_r0709_printer_cpu *c, size_t loops,
                                                      size_t glyphs, pr_r0709_printer_cpu_diagnostic *d)
{
    (void)bus; (void)n; (void)loops; (void)glyphs; (void)d;
    MOCK(K_PRINT, 10u, c);
    return PR_R0709_PRINTER_CPU_OK;
}
pr_r0899_key_status pr_r0899_readkey_0059_cpu(uint8_t *r, size_t n, pr_r0899_cpu *c, const pr_r0899_key_env *e,
                                              pr_r0899_key_diagnostic *d)
{
    (void)r; (void)n; (void)e; (void)d;
    MOCK(K_KEY, 0u, c);
    c->ax = (uint16_t)((c->ax & 0xFF00u) | keys[key_index < sizeof keys ? key_index++ : sizeof keys - 1u]);
    return PR_R0899_KEY_RETURN;
}
pr_val_status pr_system_val_13b1(uint8_t *r, size_t n, pr_val_cpu *c)
{
    (void)r; (void)n;
    MOCK(K_VAL, 8u, c);
    c->ax = 0u; c->dx = 0u;
    return PR_VAL_RETURNED;
}
#define LEAF(name, k, args)                                                    \
    pr_system_leaf_status name(uint8_t *r, size_t n, pr_system_leaf_cpu *c)   \
    {                                                                          \
        (void)r; (void)n;                                                      \
        MOCK(k, args, c);                                                      \
        return PR_SYSTEM_LEAF_RETURNED;                                        \
    }
LEAF(pr_system_str_1366, K_STR, 12u)
LEAF(pr_system_strload_0b0b, K_LOAD, 4u)
LEAF(pr_system_charstr_0c3b, K_CHAR, 2u)
LEAF(pr_system_strcat_0b98, K_CAT, 4u)
LEAF(pr_system_strcopy_0b57, K_COPYS, 8u)

static int expected(enum kind k, int s)
{
    if (k == K_KEY && (s == PR_R0899_KEY_EXIT || s == PR_R0899_KEY_BREAK)) return PR_U7F_NUMBER_EXIT;
    if ((k == K_KEY && s == PR_R0899_KEY_TRANSFER) || (k == K_SPACE && s == PR_R0709_SPACE_CPU_TRANSFER) ||
        (k == K_PRINT && s == PR_R0709_PRINTER_CPU_TRANSFER))
        return PR_U7F_NUMBER_TRANSFER;
    return PR_U7F_NUMBER_CALLEE;
}

static int run(pr_u7f_cpu *c, pr_u7f_number_diagnostic *d)
{
    static pr_ega ega;
    pr_bus bus = {0};
    pr_u7f_number_env env;
    memset(&env, 0, sizeof env);
    env.key_limit = 16u;
    memset(ram, 0, sizeof ram);
    memset(c, 0, sizeof *c);
    c->cs = BODY; c->ip = 0x0294u; c->ds = 0x2800u; c->ss = STACK; c->sp = ENTRY_SP;
    put16(STACK, ENTRY_SP, 0xBEEFu); put16(STACK, ENTRY_SP + 2u, 0x1000u);   /* far return; arguments all zero */
    bus.ram = ram; bus.ega = &ega;
    calls = 0; key_index = 0;
    return (int)pr_u7f_number_0294_cpu(&bus, sizeof ram, c, &env, d);
}

int main(void)
{
    const unsigned control = sizeof control_sites / sizeof control_sites[0];
    unsigned probes = 0, transfer = 0, exits = 0, callee = 0, covered[KINDS] = {0};
    pr_u7f_cpu c;
    pr_u7f_number_diagnostic d;
    selected = 0;
    if (run(&c, &d) != PR_U7F_NUMBER_RETURN || calls != control || c.cs != 0x1000u || c.ip != 0xBEEFu ||
        c.sp != ENTRY_SP + 12u || d.site != 0u || d.keys != 3u) {
        printf("CONTROL FAIL: calls=%u cs:ip=%04X:%04X sp=%04X site=%04X keys=%u\n", calls, c.cs, c.ip, c.sp, d.site, d.keys);
        return 1;
    }
    for (unsigned i = 0; i < control; ++i) {
        if (seen_site[i] != control_sites[i]) { printf("CONTROL SITE FAIL #%u %04X\n", i + 1u, seen_site[i]); return 1; }
        covered[seen_kind[i]] = 1u;
    }
    for (unsigned k = 0; k < KINDS; ++k)
        if (!covered[k]) { printf("CONTROL KIND MISSING %s\n", kind_name[k]); return 1; }
    for (selected = 1; selected <= control; ++selected) {
        const enum kind k = seen_kind[selected - 1u];
        const uint16_t site = control_sites[selected - 1u];
        for (unsigned j = 0; j < status_count[k]; ++j) {
            int rc, want;
            injected = statuses[k][j];
            rc = run(&c, &d);
            want = expected(k, injected);
            ++probes;
            if (rc != want || calls != selected || d.site != site || d.status != injected) {
                printf("PROBE FAIL %s call #%u site %04X status %d: outer %d want %d (diagnostic %04X/%d, calls %u)\n",
                       kind_name[k], selected, site, injected, rc, want, d.site, d.status, calls);
                return 1;
            }
            transfer += want == PR_U7F_NUMBER_TRANSFER; exits += want == PR_U7F_NUMBER_EXIT; callee += want == PR_U7F_NUMBER_CALLEE;
            if (want != PR_U7F_NUMBER_CALLEE || j == 0u)
                printf("%s #%u site %04X status %d -> outer %d\n", kind_name[k], selected, site, injected, rc);
        }
    }
    printf("STATUS_PROBES PASS: RETURN control (18 calls, 16 sites, 10 callees) + %u injections "
           "(TRANSFER %u, EXIT %u, CALLEE %u)\n", probes, transfer, exits, callee);
    return 0;
}
