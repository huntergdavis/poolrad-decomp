#include "poolrad/recovered/overlay_u38_handler_0bcf.h"
#include "u38_batch1_fixture.h"

enum { SP0 = 0x8000, DS0 = 0x3000, SS0 = 0xE000 };

typedef struct {
    unsigned count;
    int abort;
    int transfer;
    pr_u38_0bcf_target targets[4];
} fixture;

static pr_u38_101d_cpu setup(void)
{
    pr_u38_101d_cpu cpu = u38b1_cpu(0x0BCFu, SP0, DS0, SS0);
    u38b1_ram[u38b1_at(SS0, SP0 + 4u)] = 0x77u; /* [bp+6] low byte */
    u38b1_put16(SS0, SP0 + 6u, 0x1111u);
    u38b1_put16(SS0, SP0 + 8u, 0x2222u);
    u38b1_put16(SS0, SP0 + 10u, 0x3333u);
    u38b1_put16(SS0, SP0 + 12u, 0x4444u);
    u38b1_put16(0xF000u, 0x0BE8u, 0x5678u);
    u38b1_put16(0xF000u, 0x0C00u, 0x5678u);
    return cpu;
}

static int call(void *context, pr_u38_0bcf_target target,
                uint8_t *ram, size_t size, pr_u38_101d_cpu *cpu)
{
    fixture *f = context;
    U38B1_CHECK(ram == u38b1_ram && size == sizeof u38b1_ram);
    U38B1_CHECK(f->count < 4u);
    f->targets[f->count++] = target;
    if (f->abort) return 0;
    cpu->flags = 0x7202u;
    u38b1_return(cpu, 12u);
    if (f->transfer) cpu->ip = 0x0123u;
    return 1;
}

static void sequence(const fixture *f, const pr_u38_0bcf_target *expected,
                     unsigned count)
{
    U38B1_CHECK(f->count == count);
    for (unsigned i = 0; i < count; ++i)
        U38B1_CHECK(f->targets[i] == expected[i]);
}

int main(void)
{
    static const pr_u38_0bcf_target both[] = {
        PR_U38_0BCF_FMT_0025, PR_U38_0BCF_FMT_0025
    };

    {
        fixture f = {0};
        pr_u38_101d_cpu cpu = setup();
        U38B1_CHECK(pr_u38_handler_0bcf(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_0BCF_OK);
        u38b1_returned(&cpu, SP0);
        sequence(&f, both, 2u);
    }

    {
        fixture f = {.abort = 1};
        pr_u38_101d_cpu cpu = setup();
        U38B1_CHECK(pr_u38_handler_0bcf(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_0BCF_CALL_ABORT);
        U38B1_CHECK(cpu.cs == 0x5678u && cpu.ip == 0x0025u);
        U38B1_CHECK(f.count == 1u);
    }

    {
        fixture f = {.transfer = 1};
        pr_u38_101d_cpu cpu = setup();
        U38B1_CHECK(pr_u38_handler_0bcf(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_0BCF_TRANSFER);
        U38B1_CHECK(cpu.ip == 0x0123u);
    }

    {
        fixture f = {0};
        pr_u38_101d_cpu cpu = setup();
        U38B1_CHECK(pr_u38_handler_0bcf(NULL, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_0BCF_ARGUMENT);
        U38B1_CHECK(pr_u38_handler_0bcf(u38b1_ram, sizeof u38b1_ram - 1u, &cpu,
                                        call, &f) == PR_U38_0BCF_ARGUMENT);
        U38B1_CHECK(pr_u38_handler_0bcf(u38b1_ram, sizeof u38b1_ram, NULL,
                                        call, &f) == PR_U38_0BCF_ARGUMENT);
        U38B1_CHECK(pr_u38_handler_0bcf(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        NULL, &f) == PR_U38_0BCF_ARGUMENT);
        cpu.ip = 0u;
        U38B1_CHECK(pr_u38_handler_0bcf(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_0BCF_ARGUMENT);
    }

    puts("U38 +0BCF: both-call route, abort, transfer, and argument checks passed");
    return 0;
}
