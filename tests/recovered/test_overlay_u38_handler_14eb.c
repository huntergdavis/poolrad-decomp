#include "poolrad/recovered/overlay_u38_handler_14eb.h"
#include "u38_batch1_fixture.h"

enum { SP0 = 0x8000, DS0 = 0x3000, SS0 = 0xE000,
       REC_SEG = 0x4000, REC_OFF = 0x0200 };

typedef struct {
    unsigned mode;
    unsigned count;
    int abort;
    int transfer;
    pr_u38_14eb_target targets[8];
} fixture;

static pr_u38_101d_cpu setup(unsigned mode)
{
    pr_u38_101d_cpu cpu = u38b1_cpu(0x14EBu, SP0, DS0, SS0);
    (void)mode;
    u38b1_put16(SS0, SP0 + 6u, REC_OFF);   /* [bp+8]  */
    u38b1_put16(SS0, SP0 + 8u, REC_SEG);   /* [bp+0xa] */
    u38b1_put16(SS0, SP0 + 10u, 0x5555u);  /* [bp+0xc] */
    u38b1_put16(SS0, SP0 + 12u, 0x6666u);  /* [bp+0xe] */
    u38b1_ram[u38b1_at(REC_SEG, REC_OFF + 3u)] = 0x99u;
    u38b1_put16(0xF000u, 0x151Au, 0x5678u); /* 0089 seg */
    u38b1_put16(0xF000u, 0x1529u, 0x3456u); /* 234A seg */
    return cpu;
}

static int call(void *context, pr_u38_14eb_target target,
                uint8_t *ram, size_t size, pr_u38_101d_cpu *cpu)
{
    fixture *f = context;
    uint16_t arg_bytes = target == PR_U38_14EB_CHECK_001F ? 10u :
                         target == PR_U38_14EB_DISPATCH_0089 ? 8u : 4u;
    U38B1_CHECK(ram == u38b1_ram && size == sizeof u38b1_ram);
    U38B1_CHECK(f->count < 8u);
    f->targets[f->count++] = target;
    if (f->abort) return 0;
    cpu->flags = 0x7202u;
    if (target == PR_U38_14EB_CHECK_001F)
        cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | (f->mode == 0 ? 0u : 1u));
    else if (target == PR_U38_14EB_DISPATCH_0089)
        cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | (f->mode == 2 ? 1u : 0u));
    u38b1_return(cpu, arg_bytes);
    if (f->transfer) cpu->ip = 0x0123u;
    return 1;
}

static void sequence(const fixture *f, const pr_u38_14eb_target *expected,
                     unsigned count)
{
    U38B1_CHECK(f->count == count);
    for (unsigned i = 0; i < count; ++i)
        U38B1_CHECK(f->targets[i] == expected[i]);
}

int main(void)
{
    static const pr_u38_14eb_target only_001f[] = {PR_U38_14EB_CHECK_001F};
    static const pr_u38_14eb_target to_0089[] = {
        PR_U38_14EB_CHECK_001F, PR_U38_14EB_DISPATCH_0089
    };
    static const pr_u38_14eb_target all[] = {
        PR_U38_14EB_CHECK_001F, PR_U38_14EB_DISPATCH_0089, PR_U38_14EB_ACTION_234A
    };

    for (unsigned mode = 0; mode < 3u; ++mode) {
        fixture f = {.mode = mode};
        pr_u38_101d_cpu cpu = setup(mode);
        U38B1_CHECK(pr_u38_handler_14eb(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_14EB_OK);
        u38b1_returned(&cpu, SP0);
        if (mode == 0) sequence(&f, only_001f, 1u);
        else if (mode == 1) sequence(&f, to_0089, 2u);
        else sequence(&f, all, 3u);
    }

    {
        fixture f = {.abort = 1};
        pr_u38_101d_cpu cpu = setup(2);
        U38B1_CHECK(pr_u38_handler_14eb(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_14EB_CALL_ABORT);
        U38B1_CHECK(f.count == 1u);
    }
    {
        fixture f = {.transfer = 1};
        pr_u38_101d_cpu cpu = setup(2);
        U38B1_CHECK(pr_u38_handler_14eb(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_14EB_TRANSFER);
        U38B1_CHECK(cpu.ip == 0x0123u);
    }
    {
        fixture f = {0};
        pr_u38_101d_cpu cpu = setup(0);
        U38B1_CHECK(pr_u38_handler_14eb(NULL, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_14EB_ARGUMENT);
        U38B1_CHECK(pr_u38_handler_14eb(u38b1_ram, sizeof u38b1_ram - 1u, &cpu,
                                        call, &f) == PR_U38_14EB_ARGUMENT);
        U38B1_CHECK(pr_u38_handler_14eb(u38b1_ram, sizeof u38b1_ram, NULL,
                                        call, &f) == PR_U38_14EB_ARGUMENT);
        U38B1_CHECK(pr_u38_handler_14eb(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        NULL, &f) == PR_U38_14EB_ARGUMENT);
        cpu.ip = 0u;
        U38B1_CHECK(pr_u38_handler_14eb(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_14EB_ARGUMENT);
    }

    puts("U38 +14EB: three routes, abort, transfer, and argument checks passed");
    return 0;
}
