/* Synthetic status-injection probe only; no original media or oracle input. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#if defined(TEST_0E5E)
#include "poolrad/recovered/overlay_u1c_gettable_0e5e_cpu.h"
#define CPU pr_u1c_0e5e_cpu
#define ENV pr_u1c_0e5e_env
#define DIAG pr_u1c_0e5e_diagnostic
#define RUN pr_u1c_gettable_0e5e_cpu
#define ENTRY 0x0E5Eu
#define TRANSFER PR_U1C_0E5E_TRANSFER
#elif defined(TEST_0DEF)
#include "poolrad/recovered/overlay_u1c_and_or_0def_cpu.h"
#define CPU pr_u1c_0def_cpu
#define ENV pr_u1c_0def_env
#define DIAG pr_u1c_0def_diagnostic
#define RUN pr_u1c_and_or_0def_cpu
#define ENTRY 0x0DEFu
#define TRANSFER PR_U1C_0DEF_TRANSFER
#else
#error Select a U1C wrapper to probe
#endif

enum { CALLER = 0x5400, STACK = 0x3000, STUB = 0x102B, TARGET = 0x4000 };
static uint8_t ram[1u << 20];
static unsigned selected, entered;

static size_t at(uint16_t seg, uint16_t off) { return ((size_t)seg << 4) + off; }

static void put16(uint16_t seg, uint16_t off, uint16_t value)
{
    ram[at(seg, off)] = (uint8_t)value;
    ram[at(seg, off) + 1] = (uint8_t)(value >> 8);
}

static uint16_t get16(uint16_t seg, uint16_t off)
{
    return (uint16_t)(ram[at(seg, off)] | ((unsigned)ram[at(seg, off) + 1] << 8));
}

/* Non-selected mock callees perform only the far-return frame cleanup. */
static int inject(uint16_t ss, uint16_t *sp, uint16_t *cs, uint16_t *ip, unsigned args)
{
    if (++entered == selected) {
        *ip = 0xCAFEu; /* leave the callee at a non-continuation IP */
        return 1;
    }
    *ip = get16(ss, *sp);
    *cs = get16(ss, (uint16_t)(*sp + 2u));
    *sp = (uint16_t)(*sp + 4u + args);
    return 0;
}

#define CONTROL(args, transfer, ok) \
    ((void)b, (void)n, inject(c->ss, &c->sp, &c->cs, &c->ip, (args)) ? (transfer) : (ok))

pr_u25_0000_status pr_u25_load_operands_0000(uint8_t *b, size_t n, pr_u25_0000_cpu *c,
                                          uint16_t system, size_t operands, size_t strings)
{
    (void)system; (void)operands; (void)strings;
    return CONTROL(2u, PR_U25_0000_TRANSFER, PR_U25_0000_OK);
}

pr_u25_0000_status pr_u25_word_06af(uint8_t *b, size_t n, pr_u25_0000_cpu *c)
{
    return CONTROL(4u, PR_U25_0000_TRANSFER, PR_U25_0000_OK);
}

pr_u25_slot_value_status pr_u25_slot_value_0136(uint8_t *b, size_t n, pr_u25_slot_value_cpu *c)
{
    return CONTROL(2u, PR_U25_SLOT_VALUE_TRANSFER, PR_U25_SLOT_VALUE_OK);
}

pr_u25_0c77_status pr_u25_store_word_0c77_cpu(uint8_t *b, size_t n, pr_u25_0c77_cpu *c,
                                            const pr_u25_0c77_env *e, pr_u25_0c77_diagnostic *d)
{
    (void)e; (void)d;
    return CONTROL(4u, PR_U25_0C77_TRANSFER, PR_U25_0C77_OK);
}

#if defined(TEST_0E5E)
pr_u25_load_word_status pr_u25_load_word_0e0c(uint8_t *b, size_t n, pr_u25_load_word_cpu *c)
{
    return CONTROL(2u, PR_U25_LOAD_WORD_TRANSFER, PR_U25_LOAD_WORD_OK);
}
#else
pr_u25_18eb_status pr_u25_compare_words_18eb_cpu(uint8_t *b, size_t n, pr_u25_18eb_cpu *c)
{
    return CONTROL(4u, PR_U25_18EB_TRANSFER, PR_U25_18EB_RETURNED);
}
#endif

static const struct {
    uint16_t continuation, stub, entry;
    int status;
} sites[] = {
#if defined(TEST_0E5E)
    {0x0E6C, 0x2A, 0x0000, PR_U25_0000_TRANSFER},
    {0x0E79, 0x4D, 0x06AF, PR_U25_0000_TRANSFER},
    {0x0E84, 0x25, 0x0136, PR_U25_SLOT_VALUE_TRANSFER},
    {0x0E94, 0x4D, 0x06AF, PR_U25_0000_TRANSFER},
    {0x0EAA, 0x57, 0x0E0C, PR_U25_LOAD_WORD_TRANSFER},
    {0x0EB8, 0x52, 0x0C77, PR_U25_0C77_TRANSFER},
#else
    {0x0DFD, 0x2A, 0x0000, PR_U25_0000_TRANSFER},
    {0x0E05, 0x25, 0x0136, PR_U25_SLOT_VALUE_TRANSFER},
    {0x0E10, 0x25, 0x0136, PR_U25_SLOT_VALUE_TRANSFER},
    {0x0E20, 0x4D, 0x06AF, PR_U25_0000_TRANSFER},
    {0x0E4C, 0x70, 0x18EB, PR_U25_18EB_TRANSFER},
    {0x0E5A, 0x52, 0x0C77, PR_U25_0C77_TRANSFER},
#endif
};

int main(void)
{
    const unsigned count = sizeof sites / sizeof sites[0];
    for (selected = 0; selected <= count; ++selected) {
        CPU c = {.cs = CALLER, .ip = ENTRY, .ds = 0x2000, .ss = STACK, .sp = 0xF000};
        const ENV e = {0};
        DIAG d = {0};
        entered = 0;
        memset(ram, 0, sizeof ram);
        put16(STACK, c.sp, 0xBEEFu);
        put16(STACK, (uint16_t)(c.sp + 2u), 0x1000u);
        for (unsigned i = 0; i < count; ++i) {
            const uint16_t stub = sites[i].stub;
            put16(CALLER, (uint16_t)(sites[i].continuation - 2u), STUB);
            ram[at(STUB, stub)] = 0xEAu;
            put16(STUB, (uint16_t)(stub + 1u), sites[i].entry);
            put16(STUB, (uint16_t)(stub + 3u), TARGET);
        }
        const int rc = RUN(ram, sizeof ram, &c, &e, &d);
        if (!selected) {
            if (rc != 0 || entered != count || d.calls != count || d.site_cs || d.site ||
                d.status != -1 || c.cs != 0x1000u || c.ip != 0xBEEFu || c.sp != 0xF004u)
                return 1;
        } else {
            const unsigned i = selected - 1u;
            printf("U25:%04X #%u status=%d outer=%d site=%04X:%04X calls=%u\n",
                   (unsigned)sites[i].entry, selected, d.status, rc,
                   (unsigned)d.site_cs, (unsigned)d.site, d.calls);
            if (rc != 3 || rc != TRANSFER || entered != selected || d.calls != selected ||
                d.site_cs != CALLER || d.site != sites[i].continuation ||
                d.status != sites[i].status || c.cs != TARGET || c.ip != 0xCAFEu)
                return 1;
        }
    }
    puts("TRANSFER_PROBES PASS: RETURN control + 6 calls");
    return 0;
}
