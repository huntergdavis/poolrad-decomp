#include "poolrad/recovered/overlay_u38_handler_0a65.h"
#include "u38_batch1_fixture.h"

enum { SP0 = 0x8000, DS0 = 0x3000, SS0 = 0xE000,
       REC_SEG = 0x4000, REC_OFF = 0x0100, Q_SEG = 0x5000, Q_OFF = 0x0800 };

typedef struct {
    unsigned count;
    int abort;
    int transfer;
    pr_u38_0a65_target targets[8];
} fixture;

static pr_u38_101d_cpu setup(unsigned mode)
{
    pr_u38_101d_cpu cpu = u38b1_cpu(0x0A65u, SP0, DS0, SS0);
    u38b1_put16(SS0, SP0 + 10u, REC_OFF);
    u38b1_put16(SS0, SP0 + 12u, REC_SEG);
    u38b1_put16(REC_SEG, REC_OFF + 0x108u, Q_OFF);
    u38b1_put16(REC_SEG, REC_OFF + 0x10Au, Q_SEG);
    u38b1_ram[u38b1_at(Q_SEG, Q_OFF + 1u)] = 1u;
    u38b1_ram[u38b1_at(Q_SEG, Q_OFF + 2u)] = mode == 1 || mode == 2 || mode == 5;
    u38b1_ram[u38b1_at(REC_SEG, REC_OFF + 0x112u)] =
        mode == 1 ? 0x36u : mode == 2 ? 0x35u : mode == 3 ? 0x33u :
        mode == 4 ? 0xFFu : mode == 5 ? 0u : 0x34u;
    if (mode == 1 || mode == 3) {
        u38b1_put16(DS0, 0x5D92u, REC_OFF);
        u38b1_put16(DS0, 0x5D94u, REC_SEG);
    } else if (mode == 6) {
        u38b1_put16(DS0, 0x5D92u, (uint16_t)(REC_OFF + 1u));
        u38b1_put16(DS0, 0x5D94u, REC_SEG);
    }
    u38b1_put16(0xF000u, 0x0A8Du, 0x4567u);
    u38b1_put16(0xF000u, 0x0A98u, 0x3456u);
    u38b1_put16(0xF000u, 0x0ABDu, 0x3456u);
    u38b1_put16(0xF000u, 0x0B09u, 0x3456u);
    return cpu;
}

static int call(void *context, pr_u38_0a65_target target,
                uint8_t *ram, size_t size, pr_u38_101d_cpu *cpu)
{
    fixture *f = context;
    uint16_t args = target == PR_U38_0A65_STRLOAD_0B0B ? 4u :
                    target == PR_U38_0A65_DISPLAY_16EC ? 12u : 4u;
    U38B1_CHECK(ram == u38b1_ram && size == sizeof u38b1_ram && f->count < 8u);
    f->targets[f->count++] = target;
    if (f->abort) return 0;
    cpu->flags = 0x7202u;
    u38b1_return(cpu, args);
    if (f->transfer) cpu->ip = 0x0123u;
    return 1;
}

static void sequence(const fixture *f, const pr_u38_0a65_target *expected,
                     unsigned count)
{
    U38B1_CHECK(f->count == count);
    for (unsigned i = 0; i < count; ++i)
        U38B1_CHECK(f->targets[i] == expected[i]);
}

int main(void)
{
    static const pr_u38_0a65_target recalc[] = {PR_U38_0A65_RECALC_0BB8};
    static const pr_u38_0a65_target active[] = {
        PR_U38_0A65_RECALC_0BB8, PR_U38_0A65_ACTIVE_09E3
    };
    static const pr_u38_0a65_target message[] = {
        PR_U38_0A65_STRLOAD_0B0B, PR_U38_0A65_DISPLAY_16EC,
        PR_U38_0A65_RECALC_0BB8
    };
    static const pr_u38_0a65_target message_active[] = {
        PR_U38_0A65_STRLOAD_0B0B, PR_U38_0A65_DISPLAY_16EC,
        PR_U38_0A65_RECALC_0BB8, PR_U38_0A65_ACTIVE_09E3
    };
    for (unsigned mode = 0; mode < 7u; ++mode) {
        fixture f = {0};
        pr_u38_101d_cpu cpu = setup(mode);
        uint8_t expected = mode == 1 ? 0x34u : mode == 2 ? 0x33u :
                           mode == 4 ? 0xFDu : mode == 6 ? 0x32u : 0x32u;
        U38B1_CHECK(pr_u38_handler_0a65(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_0A65_OK);
        u38b1_returned(&cpu, SP0);
        if (mode == 1) sequence(&f, message_active, 4u);
        else if (mode == 2 || mode == 5) sequence(&f, message, 3u);
        else if (mode == 3) sequence(&f, active, 2u);
        else sequence(&f, recalc, 1u);
        U38B1_CHECK(u38b1_ram[u38b1_at(REC_SEG, REC_OFF + 0x112u)] == expected);
        U38B1_CHECK(u38b1_ram[u38b1_at(REC_SEG, REC_OFF + 0x111u)] == expected);
        U38B1_CHECK(u38b1_ram[u38b1_at(Q_SEG, Q_OFF + 1u)] == 0u);
        U38B1_CHECK(u38b1_ram[u38b1_at(Q_SEG, Q_OFF + 2u)] == 0u);
    }
    {
        fixture f = {.abort = 1};
        pr_u38_101d_cpu cpu = setup(1);
        U38B1_CHECK(pr_u38_handler_0a65(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_0A65_CALL_ABORT);
        U38B1_CHECK(cpu.cs == 0x4567u && cpu.ip == 0x0B0Bu);
    }
    {
        fixture f = {.transfer = 1};
        pr_u38_101d_cpu cpu = setup(1);
        U38B1_CHECK(pr_u38_handler_0a65(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_0A65_TRANSFER);
        U38B1_CHECK(cpu.ip == 0x0123u);
    }
    {
        fixture f = {0};
        pr_u38_101d_cpu cpu = setup(0);
        U38B1_CHECK(pr_u38_handler_0a65(NULL, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_0A65_ARGUMENT);
        U38B1_CHECK(pr_u38_handler_0a65(u38b1_ram, sizeof u38b1_ram - 1u, &cpu,
                                        call, &f) == PR_U38_0A65_ARGUMENT);
        U38B1_CHECK(pr_u38_handler_0a65(u38b1_ram, sizeof u38b1_ram, NULL,
                                        call, &f) == PR_U38_0A65_ARGUMENT);
        U38B1_CHECK(pr_u38_handler_0a65(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        NULL, &f) == PR_U38_0A65_ARGUMENT);
        cpu.ip = 0u;
        U38B1_CHECK(pr_u38_handler_0a65(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_0A65_ARGUMENT);
    }
    puts("U38 +0A65: seven routes, abort, transfer, and argument checks passed");
    return 0;
}
