#include "poolrad/recovered/overlay_u38_handler_1ba8.h"
#include "u38_batch1_fixture.h"

enum { SP0 = 0x8000, DS0 = 0x3000, SS0 = 0xE000,
       REC_SEG = 0x4000, REC_OFF = 0x0100 };

typedef struct {
    unsigned mode;
    unsigned count;
    int abort;
    int transfer;
    pr_u38_1ba8_target targets[16];
} fixture;

static pr_u38_101d_cpu setup(unsigned mode)
{
    pr_u38_101d_cpu cpu = u38b1_cpu(0x1BA8u, SP0, DS0, SS0);
    u38b1_put16(SS0, SP0 + 10u, 0x3333u); /* [bp+0xc] */
    u38b1_put16(SS0, SP0 + 12u, 0x4444u); /* [bp+0xe] */
    u38b1_put16(0xF000u, 0x1BD8u, 0x5678u); /* 002A seg */
    u38b1_put16(0xF000u, 0x1BF1u, 0x3456u); /* 23B7 seg */
    u38b1_put16(0xF000u, 0x1C34u, 0x5678u); /* 0043 seg */
    u38b1_put16(0xF000u, 0x1C4Bu, 0x5678u); /* 0048 seg */
    u38b1_put16(0xF000u, 0x1C6Au, 0x4567u); /* 0B0B seg */
    u38b1_put16(0xF000u, 0x1C6Fu, 0x5678u); /* 0084 seg */

    if (mode == 0) {
        u38b1_put16(DS0, 0x5D96u, 0);
        u38b1_put16(DS0, 0x5D98u, 0);
        return cpu;
    }
    u38b1_put16(DS0, 0x5D96u, REC_OFF);
    u38b1_put16(DS0, 0x5D98u, REC_SEG);
    u38b1_put16(REC_SEG, REC_OFF + 0x104u, 0);
    u38b1_put16(REC_SEG, REC_OFF + 0x106u, 0);
    if (mode == 1) {
        u38b1_ram[u38b1_at(REC_SEG, REC_OFF + 0x10Du)] = 0;
        u38b1_ram[u38b1_at(REC_SEG, REC_OFF + 0x10Eu)] = 0;
    } else if (mode == 2) {
        u38b1_ram[u38b1_at(REC_SEG, REC_OFF + 0x10Du)] = 1;
        u38b1_ram[u38b1_at(REC_SEG, REC_OFF + 0x10Eu)] = 5;
    } else if (mode == 3) {
        u38b1_ram[u38b1_at(REC_SEG, REC_OFF + 0x10Du)] = 1;
        u38b1_ram[u38b1_at(REC_SEG, REC_OFF + 0x10Eu)] = 2;
        u38b1_ram[u38b1_at(DS0, 0x6816u)] = 3;
        u38b1_ram[u38b1_at(REC_SEG, REC_OFF + 0x2Eu)] = 5;
    } else if (mode == 4) {
        u38b1_ram[u38b1_at(REC_SEG, REC_OFF + 0x10Du)] = 1;
        u38b1_ram[u38b1_at(REC_SEG, REC_OFF + 0x10Eu)] = 2;
        u38b1_ram[u38b1_at(DS0, 0x6816u)] = 6;
        u38b1_ram[u38b1_at(REC_SEG, REC_OFF + 0x2Eu)] = 7;
    }
    return cpu;
}

static uint16_t arg_bytes(pr_u38_1ba8_target target)
{
    switch (target) {
    case PR_U38_1BA8_DISPATCH_002A: return 10u;
    case PR_U38_1BA8_ZERO_TEST_23B7: return 4u;
    case PR_U38_1BA8_ROLL_0043: return 8u;
    case PR_U38_1BA8_ROLL_0048: return 10u;
    case PR_U38_1BA8_STRLOAD_0B0B: return 18u;
    case PR_U38_1BA8_DISPLAY_0084: return 0u;
    }
    return 0u;
}

static int call(void *context, pr_u38_1ba8_target target,
                uint8_t *ram, size_t size, pr_u38_101d_cpu *cpu)
{
    fixture *f = context;
    U38B1_CHECK(ram == u38b1_ram && size == sizeof u38b1_ram);
    U38B1_CHECK(f->count < 16u);
    f->targets[f->count++] = target;
    if (f->abort) return 0;
    cpu->flags = 0x7202u;
    if (target == PR_U38_1BA8_ZERO_TEST_23B7)
        cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | (f->mode >= 3 ? 2u : 0u));
    u38b1_return(cpu, arg_bytes(target));
    if (f->transfer) cpu->ip = 0x0123u;
    return 1;
}

static void sequence(const fixture *f, const pr_u38_1ba8_target *expected,
                     unsigned count)
{
    U38B1_CHECK(f->count == count);
    for (unsigned i = 0; i < count; ++i)
        U38B1_CHECK(f->targets[i] == expected[i]);
}

int main(void)
{
    static const pr_u38_1ba8_target m1[] = {PR_U38_1BA8_DISPATCH_002A};
    static const pr_u38_1ba8_target m2[] = {
        PR_U38_1BA8_DISPATCH_002A, PR_U38_1BA8_ZERO_TEST_23B7
    };
    static const pr_u38_1ba8_target m34[] = {
        PR_U38_1BA8_DISPATCH_002A, PR_U38_1BA8_ZERO_TEST_23B7,
        PR_U38_1BA8_ROLL_0043, PR_U38_1BA8_ROLL_0048,
        PR_U38_1BA8_STRLOAD_0B0B, PR_U38_1BA8_DISPLAY_0084
    };

    for (unsigned mode = 0; mode < 5u; ++mode) {
        fixture f = {.mode = mode};
        pr_u38_101d_cpu cpu = setup(mode);
        U38B1_CHECK(pr_u38_handler_1ba8(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_1BA8_OK);
        u38b1_returned(&cpu, SP0);
        if (mode == 0) sequence(&f, m1, 0u);
        else if (mode == 1) sequence(&f, m1, 1u);
        else if (mode == 2) sequence(&f, m2, 2u);
        else sequence(&f, m34, 6u);
    }

    {
        fixture f = {.abort = 1};
        pr_u38_101d_cpu cpu = setup(3);
        U38B1_CHECK(pr_u38_handler_1ba8(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_1BA8_CALL_ABORT);
        U38B1_CHECK(f.count == 1u);
    }
    {
        fixture f = {.transfer = 1};
        pr_u38_101d_cpu cpu = setup(3);
        U38B1_CHECK(pr_u38_handler_1ba8(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_1BA8_TRANSFER);
        U38B1_CHECK(cpu.ip == 0x0123u);
    }
    {
        fixture f = {0};
        pr_u38_101d_cpu cpu = setup(0);
        U38B1_CHECK(pr_u38_handler_1ba8(NULL, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_1BA8_ARGUMENT);
        U38B1_CHECK(pr_u38_handler_1ba8(u38b1_ram, sizeof u38b1_ram - 1u, &cpu,
                                        call, &f) == PR_U38_1BA8_ARGUMENT);
        U38B1_CHECK(pr_u38_handler_1ba8(u38b1_ram, sizeof u38b1_ram, NULL,
                                        call, &f) == PR_U38_1BA8_ARGUMENT);
        U38B1_CHECK(pr_u38_handler_1ba8(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        NULL, &f) == PR_U38_1BA8_ARGUMENT);
        cpu.ip = 0u;
        U38B1_CHECK(pr_u38_handler_1ba8(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_1BA8_ARGUMENT);
    }

    puts("U38 +1BA8: five routes, abort, transfer, and argument checks passed");
    return 0;
}
