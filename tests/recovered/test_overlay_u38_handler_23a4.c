#include "poolrad/recovered/overlay_u38_handler_23a4.h"
#include "u38_batch1_fixture.h"

enum { SP0 = 0x8000, DS0 = 0x3000, SS0 = 0xE000,
       REC_SEG = 0x4000, REC_OFF = 0x0200,
       P1_SEG = 0x5000, P1_OFF = 0x0300 };

typedef struct {
    unsigned count;
    int abort;
    int transfer;
    pr_u38_23a4_target targets[4];
} fixture;

static pr_u38_101d_cpu setup(void)
{
    pr_u38_101d_cpu cpu = u38b1_cpu(0x23A4u, SP0, DS0, SS0);
    u38b1_put16(SS0, SP0 + 10u, REC_OFF);  /* [bp+0xc] */
    u38b1_put16(SS0, SP0 + 12u, REC_SEG);  /* [bp+0xe] */
    u38b1_put16(REC_SEG, REC_OFF + 0x108u, P1_OFF);
    u38b1_put16(REC_SEG, REC_OFF + 0x10Au, P1_SEG);
    u38b1_put16(P1_SEG, P1_OFF + 0x0Au, 0x1111u);
    u38b1_put16(P1_SEG, P1_OFF + 0x0Cu, 0x2222u);
    return cpu;
}

static int call(void *context, pr_u38_23a4_target target,
                uint8_t *ram, size_t size, pr_u38_101d_cpu *cpu)
{
    fixture *f = context;
    U38B1_CHECK(ram == u38b1_ram && size == sizeof u38b1_ram);
    U38B1_CHECK(f->count < 4u);
    f->targets[f->count++] = target;
    if (f->abort) return 0;
    cpu->flags = 0x7202u;
    u38b1_return(cpu, 6u);
    if (f->transfer) cpu->ip = 0x0123u;
    return 1;
}

static void sequence(const fixture *f, const pr_u38_23a4_target *expected,
                     unsigned count)
{
    U38B1_CHECK(f->count == count);
    for (unsigned i = 0; i < count; ++i)
        U38B1_CHECK(f->targets[i] == expected[i]);
}

int main(void)
{
    static const pr_u38_23a4_target calls[] = {PR_U38_23A4_HELPER_2122};

    {
        fixture f = {0};
        pr_u38_101d_cpu cpu = setup();
        U38B1_CHECK(pr_u38_handler_23a4(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_23A4_OK);
        u38b1_returned(&cpu, SP0);
        sequence(&f, calls, 1u);
    }

    {
        fixture f = {.abort = 1};
        pr_u38_101d_cpu cpu = setup();
        U38B1_CHECK(pr_u38_handler_23a4(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_23A4_CALL_ABORT);
        U38B1_CHECK(f.count == 1u);
    }
    {
        fixture f = {.transfer = 1};
        pr_u38_101d_cpu cpu = setup();
        U38B1_CHECK(pr_u38_handler_23a4(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_23A4_TRANSFER);
        U38B1_CHECK(cpu.ip == 0x0123u);
    }
    {
        fixture f = {0};
        pr_u38_101d_cpu cpu = setup();
        U38B1_CHECK(pr_u38_handler_23a4(NULL, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_23A4_ARGUMENT);
        U38B1_CHECK(pr_u38_handler_23a4(u38b1_ram, sizeof u38b1_ram - 1u, &cpu,
                                        call, &f) == PR_U38_23A4_ARGUMENT);
        U38B1_CHECK(pr_u38_handler_23a4(u38b1_ram, sizeof u38b1_ram, NULL,
                                        call, &f) == PR_U38_23A4_ARGUMENT);
        U38B1_CHECK(pr_u38_handler_23a4(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        NULL, &f) == PR_U38_23A4_ARGUMENT);
        cpu.ip = 0u;
        U38B1_CHECK(pr_u38_handler_23a4(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_23A4_ARGUMENT);
    }

    puts("U38 +23A4: one route, abort, transfer, and argument checks passed");
    return 0;
}
