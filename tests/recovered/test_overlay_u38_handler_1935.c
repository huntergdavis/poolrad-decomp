#include "poolrad/recovered/overlay_u38_handler_1935.h"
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
    pr_u38_1935_target targets[8];
} fixture;

static pr_u38_101d_cpu setup(unsigned mode)
{
    pr_u38_101d_cpu cpu = u38b1_cpu(0x1935u, SP0, DS0, SS0);
    u38b1_put16(SS0, SP0 + 10u, REC_OFF);  /* [bp+0xc] */
    u38b1_put16(SS0, SP0 + 12u, REC_SEG);  /* [bp+0xe] */
    u38b1_put16(REC_SEG, REC_OFF + 0x108u, P1_OFF);
    u38b1_put16(REC_SEG, REC_OFF + 0x10Au, P1_SEG);
    u38b1_put16(P1_SEG, P1_OFF + 0x0Au, TGT_OFF);
    u38b1_put16(P1_SEG, P1_OFF + 0x0Cu, TGT_SEG);
    u38b1_ram[u38b1_at(TGT_SEG, TGT_OFF + 0x10u)] = mode == 0 ? 0x13u : 0x12u;
    u38b1_put16(0xF000u, 0x1974u, 0x789Au); /* 006B seg */
    u38b1_put16(0xF000u, 0x197Du, 0x5678u); /* 0052 seg */
    u38b1_put16(0xF000u, 0x1996u, 0x5678u); /* 0052 seg */
    u38b1_put16(0xF000u, 0x19AFu, 0x5678u); /* 0025 seg */
    u38b1_put16(0xF000u, 0x19C6u, 0x4567u); /* 0B0B seg */
    u38b1_put16(0xF000u, 0x19D1u, 0x3456u); /* 16EC seg */
    return cpu;
}

static uint16_t arg_bytes(pr_u38_1935_target target)
{
    switch (target) {
    case PR_U38_1935_DISPATCH_006B: return 4u;
    case PR_U38_1935_STRLOAD_0B0B: return 4u;
    case PR_U38_1935_FMT_0052: return 12u;
    case PR_U38_1935_FMT_0025: return 12u;
    case PR_U38_1935_DISPLAY_16EC: return 12u;
    }
    return 0u;
}

static int call(void *context, pr_u38_1935_target target,
                uint8_t *ram, size_t size, pr_u38_101d_cpu *cpu)
{
    fixture *f = context;
    U38B1_CHECK(ram == u38b1_ram && size == sizeof u38b1_ram);
    U38B1_CHECK(f->count < 8u);
    f->targets[f->count++] = target;
    if (f->abort) return 0;
    cpu->flags = 0x7202u;
    u38b1_return(cpu, arg_bytes(target));
    if (f->transfer) cpu->ip = 0x0123u;
    return 1;
}

static void sequence(const fixture *f, const pr_u38_1935_target *expected,
                     unsigned count)
{
    U38B1_CHECK(f->count == count);
    for (unsigned i = 0; i < count; ++i)
        U38B1_CHECK(f->targets[i] == expected[i]);
}

int main(void)
{
    static const pr_u38_1935_target full[] = {
        PR_U38_1935_DISPATCH_006B, PR_U38_1935_FMT_0052,
        PR_U38_1935_FMT_0052, PR_U38_1935_FMT_0025,
        PR_U38_1935_STRLOAD_0B0B, PR_U38_1935_DISPLAY_16EC
    };

    for (unsigned mode = 0; mode < 2u; ++mode) {
        fixture f = {.mode = mode};
        pr_u38_101d_cpu cpu = setup(mode);
        U38B1_CHECK(pr_u38_handler_1935(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_1935_OK);
        u38b1_returned(&cpu, SP0);
        U38B1_CHECK(u38b1_get16(DS0, 0x6826u) == TGT_OFF);
        U38B1_CHECK(u38b1_get16(DS0, 0x6828u) == TGT_SEG);
        if (mode == 0) sequence(&f, full, 0u);
        else sequence(&f, full, 6u);
    }

    {
        fixture f = {.abort = 1};
        pr_u38_101d_cpu cpu = setup(1);
        U38B1_CHECK(pr_u38_handler_1935(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_1935_CALL_ABORT);
        U38B1_CHECK(f.count == 1u);
    }
    {
        fixture f = {.transfer = 1};
        pr_u38_101d_cpu cpu = setup(1);
        U38B1_CHECK(pr_u38_handler_1935(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_1935_TRANSFER);
        U38B1_CHECK(cpu.ip == 0x0123u);
    }
    {
        fixture f = {0};
        pr_u38_101d_cpu cpu = setup(0);
        U38B1_CHECK(pr_u38_handler_1935(NULL, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_1935_ARGUMENT);
        U38B1_CHECK(pr_u38_handler_1935(u38b1_ram, sizeof u38b1_ram - 1u, &cpu,
                                        call, &f) == PR_U38_1935_ARGUMENT);
        U38B1_CHECK(pr_u38_handler_1935(u38b1_ram, sizeof u38b1_ram, NULL,
                                        call, &f) == PR_U38_1935_ARGUMENT);
        U38B1_CHECK(pr_u38_handler_1935(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        NULL, &f) == PR_U38_1935_ARGUMENT);
        cpu.ip = 0u;
        U38B1_CHECK(pr_u38_handler_1935(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_1935_ARGUMENT);
    }

    puts("U38 +1935: two routes, abort, transfer, and argument checks passed");
    return 0;
}
