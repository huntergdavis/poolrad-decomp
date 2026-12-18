#include "poolrad/recovered/overlay_u38_handler_23ec.h"
#include "u38_batch1_fixture.h"

enum { SP0 = 0x8000, DS0 = 0x3000, SS0 = 0xE000,
       REC_SEG = 0x4000, REC_OFF = 0x0200,
       P1_SEG = 0x5000, P1_OFF = 0x0300,
       TGT_SEG = 0x6000, TGT_OFF = 0x0400 };

typedef struct {
    unsigned mode;
    unsigned count;
    int abort;
    int transfer;
    pr_u38_23ec_target targets[8];
} fixture;

static pr_u38_101d_cpu setup(unsigned mode)
{
    pr_u38_101d_cpu cpu = u38b1_cpu(0x23ECu, SP0, DS0, SS0);
    (void)mode;
    u38b1_put16(SS0, SP0 + 10u, REC_OFF);
    u38b1_put16(SS0, SP0 + 12u, REC_SEG);
    u38b1_put16(REC_SEG, REC_OFF + 0x108u, P1_OFF);
    u38b1_put16(REC_SEG, REC_OFF + 0x10Au, P1_SEG);
    u38b1_put16(P1_SEG, P1_OFF + 0x0Au, TGT_OFF);
    u38b1_put16(P1_SEG, P1_OFF + 0x0Cu, TGT_SEG);
    u38b1_put16(0xF000u, 0x241Cu, 0x3456u); /* 2199 seg */
    u38b1_put16(0xF000u, 0x243Au, 0x5678u); /* 0052 seg */
    u38b1_put16(0xF000u, 0x2454u, 0x5678u); /* 0048 seg */
    u38b1_put16(0xF000u, 0x2466u, 0x5678u); /* 0052 seg */
    u38b1_put16(0xF000u, 0x247Du, 0x4567u); /* 0B0B seg */
    u38b1_put16(0xF000u, 0x2488u, 0x3456u); /* 16EC seg */
    return cpu;
}

static uint16_t arg_bytes(pr_u38_23ec_target target)
{
    switch (target) {
    case PR_U38_23EC_PARSE_2199: return 10u;
    case PR_U38_23EC_FMT_0052: return 12u;
    case PR_U38_23EC_ROLL_0048: return 12u;
    case PR_U38_23EC_STRLOAD_0B0B: return 4u;
    case PR_U38_23EC_DISPLAY_16EC: return 12u;
    }
    return 0u;
}

static int call(void *context, pr_u38_23ec_target target,
                uint8_t *ram, size_t size, pr_u38_101d_cpu *cpu)
{
    fixture *f = context;
    U38B1_CHECK(ram == u38b1_ram && size == sizeof u38b1_ram);
    U38B1_CHECK(f->count < 8u);
    f->targets[f->count++] = target;
    if (f->abort) return 0;
    cpu->flags = 0x7202u;
    if (target == PR_U38_23EC_PARSE_2199)
        cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | (f->mode == 0 ? 1u : 0u));
    u38b1_return(cpu, arg_bytes(target));
    if (f->transfer) cpu->ip = 0x0123u;
    return 1;
}

static void sequence(const fixture *f, const pr_u38_23ec_target *expected,
                     unsigned count)
{
    U38B1_CHECK(f->count == count);
    for (unsigned i = 0; i < count; ++i)
        U38B1_CHECK(f->targets[i] == expected[i]);
}

int main(void)
{
    static const pr_u38_23ec_target skip[] = {PR_U38_23EC_PARSE_2199};
    static const pr_u38_23ec_target full[] = {
        PR_U38_23EC_PARSE_2199, PR_U38_23EC_FMT_0052,
        PR_U38_23EC_ROLL_0048, PR_U38_23EC_FMT_0052,
        PR_U38_23EC_STRLOAD_0B0B, PR_U38_23EC_DISPLAY_16EC
    };

    for (unsigned mode = 0; mode < 2u; ++mode) {
        fixture f = {.mode = mode};
        pr_u38_101d_cpu cpu = setup(mode);
        U38B1_CHECK(pr_u38_handler_23ec(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_23EC_OK);
        u38b1_returned(&cpu, SP0);
        U38B1_CHECK(u38b1_get16(DS0, 0x6826u) == TGT_OFF);
        U38B1_CHECK(u38b1_get16(DS0, 0x6828u) == TGT_SEG);
        if (mode == 0) sequence(&f, skip, 1u);
        else sequence(&f, full, 6u);
    }

    {
        fixture f = {.abort = 1};
        pr_u38_101d_cpu cpu = setup(1);
        U38B1_CHECK(pr_u38_handler_23ec(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_23EC_CALL_ABORT);
        U38B1_CHECK(f.count == 1u);
    }
    {
        fixture f = {.transfer = 1};
        pr_u38_101d_cpu cpu = setup(1);
        U38B1_CHECK(pr_u38_handler_23ec(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_23EC_TRANSFER);
        U38B1_CHECK(cpu.ip == 0x0123u);
    }
    {
        fixture f = {0};
        pr_u38_101d_cpu cpu = setup(0);
        U38B1_CHECK(pr_u38_handler_23ec(NULL, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_23EC_ARGUMENT);
        U38B1_CHECK(pr_u38_handler_23ec(u38b1_ram, sizeof u38b1_ram - 1u, &cpu,
                                        call, &f) == PR_U38_23EC_ARGUMENT);
        U38B1_CHECK(pr_u38_handler_23ec(u38b1_ram, sizeof u38b1_ram, NULL,
                                        call, &f) == PR_U38_23EC_ARGUMENT);
        U38B1_CHECK(pr_u38_handler_23ec(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        NULL, &f) == PR_U38_23EC_ARGUMENT);
        cpu.ip = 0u;
        U38B1_CHECK(pr_u38_handler_23ec(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_23EC_ARGUMENT);
    }

    puts("U38 +23EC: two routes, abort, transfer, and argument checks passed");
    return 0;
}
