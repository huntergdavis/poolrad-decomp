#include "poolrad/recovered/overlay_u38_handler_16bb.h"
#include "u38_batch1_fixture.h"

enum { SP0 = 0x8000, DS0 = 0x3000, SS0 = 0xE000,
       REC_SEG = 0x4000, REC_OFF = 0x0200,
       P1_SEG = 0x5000, P1_OFF = 0x0300,
       P2_SEG = 0x6000, P2_OFF = 0x0400 };

typedef struct {
    unsigned mode;
    unsigned count;
    int abort;
    int transfer;
    pr_u38_16bb_target targets[4];
} fixture;

static pr_u38_101d_cpu setup(unsigned mode)
{
    pr_u38_101d_cpu cpu = u38b1_cpu(0x16BBu, SP0, DS0, SS0);
    u38b1_put16(SS0, SP0 + 10u, REC_OFF);  /* [bp+0xc] */
    u38b1_put16(SS0, SP0 + 12u, REC_SEG);  /* [bp+0xe] */
    u38b1_put16(REC_SEG, REC_OFF + 0x108u, P1_OFF);
    u38b1_put16(REC_SEG, REC_OFF + 0x10Au, P1_SEG);
    u38b1_put16(P1_SEG, P1_OFF + 0x0Au, P2_OFF);
    u38b1_put16(P1_SEG, P1_OFF + 0x0Cu, P2_SEG);
    u38b1_ram[u38b1_at(P2_SEG, P2_OFF + 0x2Eu)] = mode == 1 ? 2u : 5u;
    return cpu;
}

static int call(void *context, pr_u38_16bb_target target,
                uint8_t *ram, size_t size, pr_u38_101d_cpu *cpu)
{
    fixture *f = context;
    U38B1_CHECK(ram == u38b1_ram && size == sizeof u38b1_ram);
    U38B1_CHECK(f->count < 4u);
    f->targets[f->count++] = target;
    if (f->abort) return 0;
    cpu->flags = 0x7202u;
    u38b1_return(cpu, 8u);
    if (f->transfer) cpu->ip = 0x0123u;
    return 1;
}

static void sequence(const fixture *f, const pr_u38_16bb_target *expected,
                     unsigned count)
{
    U38B1_CHECK(f->count == count);
    for (unsigned i = 0; i < count; ++i)
        U38B1_CHECK(f->targets[i] == expected[i]);
}

int main(void)
{
    static const pr_u38_16bb_target calls[] = {PR_U38_16BB_CHECK_15EB};

    for (unsigned mode = 0; mode < 2u; ++mode) {
        fixture f = {.mode = mode};
        pr_u38_101d_cpu cpu = setup(mode);
        U38B1_CHECK(pr_u38_handler_16bb(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_16BB_OK);
        u38b1_returned(&cpu, SP0);
        if (mode == 0) sequence(&f, calls, 1u);
        else sequence(&f, calls, 0u);
    }

    {
        fixture f = {.abort = 1};
        pr_u38_101d_cpu cpu = setup(0);
        U38B1_CHECK(pr_u38_handler_16bb(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_16BB_CALL_ABORT);
        U38B1_CHECK(f.count == 1u);
    }
    {
        fixture f = {.transfer = 1};
        pr_u38_101d_cpu cpu = setup(0);
        U38B1_CHECK(pr_u38_handler_16bb(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_16BB_TRANSFER);
        U38B1_CHECK(cpu.ip == 0x0123u);
    }
    {
        fixture f = {0};
        pr_u38_101d_cpu cpu = setup(0);
        U38B1_CHECK(pr_u38_handler_16bb(NULL, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_16BB_ARGUMENT);
        U38B1_CHECK(pr_u38_handler_16bb(u38b1_ram, sizeof u38b1_ram - 1u, &cpu,
                                        call, &f) == PR_U38_16BB_ARGUMENT);
        U38B1_CHECK(pr_u38_handler_16bb(u38b1_ram, sizeof u38b1_ram, NULL,
                                        call, &f) == PR_U38_16BB_ARGUMENT);
        U38B1_CHECK(pr_u38_handler_16bb(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        NULL, &f) == PR_U38_16BB_ARGUMENT);
        cpu.ip = 0u;
        U38B1_CHECK(pr_u38_handler_16bb(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_16BB_ARGUMENT);
    }

    puts("U38 +16BB: two routes, abort, transfer, and argument checks passed");
    return 0;
}
