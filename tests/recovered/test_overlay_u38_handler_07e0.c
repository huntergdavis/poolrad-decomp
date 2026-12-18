#include "poolrad/recovered/overlay_u38_handler_07e0.h"
#include "u38_batch1_fixture.h"

enum { SP0 = 0x8000, DS0 = 0x3000, SS0 = 0xE000,
       REC_SEG = 0x4000, REC_OFF = 0x0100,
       NODE1_SEG = 0x5000, NODE1_OFF = 0x0800,
       NODE2_SEG = 0x6000, NODE2_OFF = 0x0900 };

typedef struct {
    unsigned mode;
    unsigned count;
    int abort;
    int transfer;
    pr_u38_07e0_target targets[16];
} fixture;

static void fixups(void)
{
    static const uint16_t ba[] = {0x0855u, 0x08D6u, 0x0905u, 0x0910u};
    static const uint16_t sys[] = {0x087Eu, 0x0895u, 0x08E5u, 0x08FAu};
    for (unsigned i = 0; i < sizeof ba / sizeof *ba; ++i)
        u38b1_put16(0xF000u, ba[i], 0x3456u);
    for (unsigned i = 0; i < sizeof sys / sizeof *sys; ++i)
        u38b1_put16(0xF000u, sys[i], 0x4567u);
}

static pr_u38_101d_cpu setup(unsigned mode)
{
    pr_u38_101d_cpu cpu = u38b1_cpu(0x07E0u, SP0, DS0, SS0);
    u38b1_put16(SS0, SP0 + 4u, mode == 1 || mode == 3 || mode == 7 ? 1u : 0u);
    u38b1_put16(SS0, SP0 + 10u, REC_OFF);
    u38b1_put16(SS0, SP0 + 12u, REC_SEG);
    fixups();
    if (mode == 2 || mode == 3) {
        u38b1_put16(REC_SEG, REC_OFF + 0xC8u, NODE1_OFF);
        u38b1_put16(REC_SEG, REC_OFF + 0xCAu, NODE1_SEG);
        u38b1_ram[u38b1_at(NODE1_SEG, NODE1_OFF + 0x2Eu)] = 0x14u;
        u38b1_ram[u38b1_at(NODE1_SEG, NODE1_OFF + 0x31u)] = 0xF3u;
    } else if (mode == 4 || mode == 5 || mode == 7 || mode == 8) {
        u38b1_put16(REC_SEG, REC_OFF + 0xC8u, NODE1_OFF);
        u38b1_put16(REC_SEG, REC_OFF + 0xCAu, NODE1_SEG);
        if (mode == 4 || mode == 7) {
            u38b1_put16(NODE1_SEG, NODE1_OFF + 0x2Au, NODE2_OFF);
            u38b1_put16(NODE1_SEG, NODE1_OFF + 0x2Cu, NODE2_SEG);
            u38b1_ram[u38b1_at(NODE2_SEG, NODE2_OFF + 0x2Eu)] = 0x14u;
            u38b1_ram[u38b1_at(NODE2_SEG, NODE2_OFF + 0x31u)] = 0xF3u;
        }
        if (mode == 8) {
            u38b1_ram[u38b1_at(NODE1_SEG, NODE1_OFF + 0x2Eu)] = 0x14u;
            u38b1_ram[u38b1_at(NODE1_SEG, NODE1_OFF + 0x31u)] = 0x00u;
        }
    }
    u38b1_ram[u38b1_at(REC_SEG, REC_OFF + 0xC7u)] =
        mode == 6 ? 0x10u : 0u;
    return cpu;
}

static uint16_t argument_bytes(pr_u38_07e0_target target)
{
    switch (target) {
    case PR_U38_07E0_GETMEM_023F: return 2u;
    case PR_U38_07E0_FILLCHAR_16A8:
    case PR_U38_07E0_REMOVE_1509:
    case PR_U38_07E0_INSERT_15F7: return 8u;
    case PR_U38_07E0_FREEMEM_0254: return 6u;
    case PR_U38_07E0_STRLOAD_0B0B:
    case PR_U38_07E0_RECALC_0BB8: return 4u;
    case PR_U38_07E0_DISPLAY_16EC: return 12u;
    }
    return 0u;
}

static int call(void *context, pr_u38_07e0_target target,
                uint8_t *ram, size_t size, pr_u38_101d_cpu *cpu)
{
    fixture *f = context;
    U38B1_CHECK(ram == u38b1_ram && size == sizeof u38b1_ram);
    U38B1_CHECK(f->count < 16u);
    f->targets[f->count++] = target;
    if (f->abort) return 0;
    if (target == PR_U38_07E0_GETMEM_023F) {
        cpu->ax = 0x0800u;
        cpu->dx = 0x7000u;
    }
    cpu->flags = 0x7202u;
    u38b1_return(cpu, argument_bytes(target));
    if (f->transfer) cpu->ip = 0x0123u;
    return 1;
}

static void check_sequence(const fixture *f, const pr_u38_07e0_target *expected,
                           unsigned count)
{
    if (f->count != count)
        fprintf(stderr, "U38 +07E0 mode %u: expected %u calls, got %u\n",
                f->mode, count, f->count);
    U38B1_CHECK(f->count == count);
    for (unsigned i = 0; i < count; ++i)
        U38B1_CHECK(f->targets[i] == expected[i]);
}

int main(void)
{
    static const pr_u38_07e0_target allocation[] = {
        PR_U38_07E0_GETMEM_023F, PR_U38_07E0_FILLCHAR_16A8,
        PR_U38_07E0_INSERT_15F7, PR_U38_07E0_FREEMEM_0254,
        PR_U38_07E0_STRLOAD_0B0B, PR_U38_07E0_DISPLAY_16EC,
        PR_U38_07E0_RECALC_0BB8
    };
    static const pr_u38_07e0_target recalc[] = {PR_U38_07E0_RECALC_0BB8};
    static const pr_u38_07e0_target removal[] = {
        PR_U38_07E0_REMOVE_1509, PR_U38_07E0_RECALC_0BB8
    };
    for (unsigned mode = 0; mode < 9u; ++mode) {
        fixture f = {.mode = mode};
        pr_u38_101d_cpu cpu = setup(mode);
        U38B1_CHECK(pr_u38_handler_07e0(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_07E0_OK);
        u38b1_returned(&cpu, SP0);
        if (mode == 0 || mode == 5 || mode == 8) {
            check_sequence(&f, allocation, 7u);
            U38B1_CHECK(u38b1_ram[u38b1_at(0x7000u, 0x0800u + 0x3Eu)] == 0x89u);
        } else if (mode == 3 || mode == 7) {
            check_sequence(&f, removal, 2u);
        } else {
            check_sequence(&f, recalc, 1u);
        }
    }

    {
        fixture f = {.abort = 1};
        pr_u38_101d_cpu cpu = setup(0);
        U38B1_CHECK(pr_u38_handler_07e0(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_07E0_CALL_ABORT);
        U38B1_CHECK(cpu.cs == 0x4567u && cpu.ip == 0x023Fu);
    }
    {
        fixture f = {.transfer = 1};
        pr_u38_101d_cpu cpu = setup(0);
        U38B1_CHECK(pr_u38_handler_07e0(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_07E0_TRANSFER);
        U38B1_CHECK(cpu.cs == 0xF000u && cpu.ip == 0x0123u);
    }
    {
        fixture f = {0};
        pr_u38_101d_cpu cpu = setup(0);
        U38B1_CHECK(pr_u38_handler_07e0(NULL, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_07E0_ARGUMENT);
        U38B1_CHECK(pr_u38_handler_07e0(u38b1_ram, sizeof u38b1_ram - 1u, &cpu,
                                        call, &f) == PR_U38_07E0_ARGUMENT);
        U38B1_CHECK(pr_u38_handler_07e0(u38b1_ram, sizeof u38b1_ram, NULL,
                                        call, &f) == PR_U38_07E0_ARGUMENT);
        U38B1_CHECK(pr_u38_handler_07e0(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        NULL, &f) == PR_U38_07E0_ARGUMENT);
        cpu.ip = 0u;
        U38B1_CHECK(pr_u38_handler_07e0(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_07E0_ARGUMENT);
    }
    puts("U38 +07E0: nine routes, abort, transfer, and argument checks passed");
    return 0;
}
