#include "poolrad/recovered/overlay_u38_handler_05eb.h"
#include "u38_batch1_fixture.h"

enum { SP0 = 0x8000, DS0 = 0x3000, SS0 = 0xE000,
       REC_SEG = 0x4000, REC_OFF = 0x0200,
       BLK_SEG = 0x5000, BLK_OFF = 0x0300 };

typedef struct {
    unsigned mode;
    unsigned count;
    int abort;
    int transfer;
    pr_u38_05eb_target targets[8];
} fixture;

static pr_u38_101d_cpu setup(unsigned mode)
{
    pr_u38_101d_cpu cpu = u38b1_cpu(0x05EBu, SP0, DS0, SS0);
    u38b1_put16(SS0, SP0 + 6u, REC_OFF);   /* [bp+8]  */
    u38b1_put16(SS0, SP0 + 8u, REC_SEG);  /* [bp+0xa] */
    u38b1_put16(SS0, SP0 + 10u, BLK_OFF); /* [bp+0xc] */
    u38b1_put16(SS0, SP0 + 12u, BLK_SEG); /* [bp+0xe] */
    u38b1_ram[u38b1_at(REC_SEG, REC_OFF + 3u)] = 0x99u;
    u38b1_ram[u38b1_at(BLK_SEG, BLK_OFF + 0x11Bu)] =
        (mode == 1u) ? 1u : ((mode == 3u) ? 0x80u : 2u);
    if (mode == 2u || mode == 3u)
        u38b1_ram[u38b1_at(DS0, 0x49F3)] = (mode == 2u) ? 5u : 4u;
    u38b1_ram[u38b1_at(DS0, 0x6819)] = 0xA7u;
    u38b1_put16(0xF000u, 0x062Du, 0x5678u); /* dispatch segment word */
    u38b1_put16(0xF000u, 0x0641u, 0x3456u); /* load segment word */
    return cpu;
}

static int call(void *context, pr_u38_05eb_target target,
                uint8_t *ram, size_t size, pr_u38_101d_cpu *cpu)
{
    fixture *f = context;
    uint16_t arg_bytes = target == PR_U38_05EB_CHECK_001F ? 10u :
                         target == PR_U38_05EB_DISPATCH_007F ? 10u : 4u;
    U38B1_CHECK(ram == u38b1_ram && size == sizeof u38b1_ram);
    U38B1_CHECK(f->count < 8u);
    f->targets[f->count++] = target;
    if (f->abort) return 0;
    cpu->flags = 0x7202u;
    if (target == PR_U38_05EB_CHECK_001F)
        cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | (f->mode == 0 ? 0u : 1u));
    u38b1_return(cpu, arg_bytes);
    if (f->transfer) cpu->ip = 0x0123u;
    return 1;
}

static void sequence(const fixture *f, const pr_u38_05eb_target *expected,
                     unsigned count)
{
    U38B1_CHECK(f->count == count);
    for (unsigned i = 0; i < count; ++i)
        U38B1_CHECK(f->targets[i] == expected[i]);
}

int main(void)
{
    static const pr_u38_05eb_target only_001f[] = {PR_U38_05EB_CHECK_001F};
    static const pr_u38_05eb_target to_007f[] = {
        PR_U38_05EB_CHECK_001F, PR_U38_05EB_DISPATCH_007F
    };
    static const pr_u38_05eb_target all3[] = {
        PR_U38_05EB_CHECK_001F, PR_U38_05EB_DISPATCH_007F,
        PR_U38_05EB_LOAD_0767
    };

    for (unsigned mode = 0; mode < 4u; ++mode) {
        fixture f = {.mode = mode};
        pr_u38_101d_cpu cpu = setup(mode);
        U38B1_CHECK(pr_u38_handler_05eb(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_05EB_OK);
        u38b1_returned(&cpu, SP0);
        if (mode == 0u || mode == 1u)
            sequence(&f, only_001f, 1u);
        else if (mode == 2u)
            sequence(&f, to_007f, 2u);
        else
            sequence(&f, all3, 3u);
        if (mode >= 2u)
            U38B1_CHECK(u38b1_ram[u38b1_at(DS0, 0x6819)] == 0u);
        else
            U38B1_CHECK(u38b1_ram[u38b1_at(DS0, 0x6819)] == 0xA7u);
    }

    {
        fixture f = {.abort = 1, .mode = 2};
        pr_u38_101d_cpu cpu = setup(2);
        U38B1_CHECK(pr_u38_handler_05eb(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_05EB_CALL_ABORT);
        U38B1_CHECK(f.count == 1u);
    }
    {
        fixture f = {.transfer = 1, .mode = 2};
        pr_u38_101d_cpu cpu = setup(2);
        U38B1_CHECK(pr_u38_handler_05eb(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_05EB_TRANSFER);
        U38B1_CHECK(cpu.ip == 0x0123u);
    }
    {
        fixture f = {0};
        pr_u38_101d_cpu cpu = setup(0);
        U38B1_CHECK(pr_u38_handler_05eb(NULL, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_05EB_ARGUMENT);
        U38B1_CHECK(pr_u38_handler_05eb(u38b1_ram, sizeof u38b1_ram - 1u, &cpu,
                                        call, &f) == PR_U38_05EB_ARGUMENT);
        U38B1_CHECK(pr_u38_handler_05eb(u38b1_ram, sizeof u38b1_ram, NULL,
                                        call, &f) == PR_U38_05EB_ARGUMENT);
        U38B1_CHECK(pr_u38_handler_05eb(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        NULL, &f) == PR_U38_05EB_ARGUMENT);
        cpu.ip = 0u;
        U38B1_CHECK(pr_u38_handler_05eb(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_05EB_ARGUMENT);
    }

    puts("U38 +05EB: four normal routes, abort, transfer, and argument checks passed");
    return 0;
}
