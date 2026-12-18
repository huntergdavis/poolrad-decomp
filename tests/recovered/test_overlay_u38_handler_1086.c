#include "poolrad/recovered/overlay_u38_handler_1086.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(expr) do {                                                        \
    if (!(expr)) {                                                              \
        fprintf(stderr, "U38 +1086 line %d: %s\n", __LINE__, #expr);           \
        exit(1);                                                                \
    }                                                                           \
} while (0)

enum {
    OV = 0xF000, DS0 = 0x3000, SS0 = 0xE000, SP0 = 0x8000,
    RESIDENT = 0x3456, CHAR1_SEG = 0x4000, CHAR1_OFF = 0x2300,
    CHAR2_SEG = 0x4500, CHAR2_OFF = 0x2800,
    TARGET1_SEG = 0x5000, TARGET1_OFF = 0x2200,
    TARGET2_SEG = 0x6000, TARGET2_OFF = 0x3300
};

static uint8_t ram[PR_U38_101D_RAM_SIZE];

static size_t at(uint16_t seg, uint16_t off)
{
    return (((size_t)seg << 4) + off) & (PR_U38_101D_RAM_SIZE - 1u);
}

static uint16_t get16(uint16_t seg, uint16_t off)
{
    size_t a = at(seg, off);
    return (uint16_t)(ram[a] | ((uint16_t)ram[(a + 1u) &
                      (PR_U38_101D_RAM_SIZE - 1u)] << 8));
}

static void put16(uint16_t seg, uint16_t off, uint16_t value)
{
    size_t a = at(seg, off);
    ram[a] = (uint8_t)value;
    ram[(a + 1u) & (PR_U38_101D_RAM_SIZE - 1u)] = (uint8_t)(value >> 8);
}

typedef struct {
    unsigned select_calls;
    unsigned dispatch_calls;
    unsigned mode;
} fixture;

static pr_u38_101d_cpu setup(int mode)
{
    pr_u38_101d_cpu cpu = {
        .ax = 0xA5CDu, .bx = 0x3456u, .cx = 0x5678u, .dx = 0x789Au,
        .si = 0x9ABCu, .di = 0xBCDEu, .bp = 0x7777u, .sp = SP0,
        .cs = OV, .ip = 0x1086u, .ds = DS0, .es = 0x1111u,
        .ss = SS0, .flags = 0x72D3u
    };
    memset(ram, 0, sizeof ram);
    put16(OV, 0x1048u, RESIDENT);
    put16(SS0, SP0, 0x1234u);
    put16(SS0, SP0 + 2u, 0xD000u);
    for (unsigned i = 0; i < 5u; ++i)
        put16(SS0, (uint16_t)(SP0 + 4u + 2u * i),
              (uint16_t)(0xA100u + i));
    put16(DS0, 0x5D92u, CHAR1_OFF);
    put16(DS0, 0x5D94u, CHAR1_SEG);
    if (mode != 0) {
        put16(CHAR1_SEG, CHAR1_OFF + 0xCCu, 0x1800u);
        put16(CHAR1_SEG, CHAR1_OFF + 0xCEu, 0x4800u);
    }
    if (mode != 1 && mode != 4) {
        put16(CHAR2_SEG, CHAR2_OFF + 0xCCu, 0x4400u);
        put16(CHAR2_SEG, CHAR2_OFF + 0xCEu, 0x7000u);
    }
    ram[at(0u, 0x0032u)] = (mode == 1) ? 1u : 0u;
    ram[at(TARGET1_SEG, TARGET1_OFF + 0x32u)] = 1u;
    ram[at(TARGET2_SEG, TARGET2_OFF + 0x32u)] =
        (mode == 2u) ? 1u : 0u;
    ram[at(DS0, 0x6818u)] = 0xA7u;
    return cpu;
}

static int select_target(void *context, uint8_t *memory, size_t size,
                         pr_u38_101d_cpu *cpu)
{
    fixture *f = context;
    unsigned index = f->select_calls++;
    uint16_t sp = cpu->sp;
    uint16_t out_off = get16(cpu->ss, (uint16_t)(sp + 4u));
    uint16_t out_seg = get16(cpu->ss, (uint16_t)(sp + 6u));
    uint16_t char_off = get16(cpu->ss, (uint16_t)(sp + 8u));
    uint16_t char_seg = get16(cpu->ss, (uint16_t)(sp + 10u));
    CHECK(memory == ram && size == sizeof ram);
    CHECK(cpu->cs == RESIDENT && cpu->ip == 0x2E8Bu);
    CHECK(get16(cpu->ss, sp) == 0x104Au && get16(cpu->ss, sp + 2u) == OV);
    CHECK(char_off == (index == 0u ? CHAR1_OFF : CHAR2_OFF));
    CHECK(char_seg == (index == 0u ? CHAR1_SEG : CHAR2_SEG));
    CHECK(index < 2u);
    put16(out_seg, out_off, index == 0u ? TARGET1_OFF : TARGET2_OFF);
    put16(out_seg, (uint16_t)(out_off + 2u),
          index == 0u ? TARGET1_SEG : TARGET2_SEG);
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 1u);
    cpu->bx = 0xBEEFu;
    cpu->flags = 0x0247u;
    /* The wrapper must reread this pointer before its second selection. */
    put16(DS0, 0x5D92u, CHAR2_OFF);
    put16(DS0, 0x5D94u, CHAR2_SEG);
    return 1;
}

static int dispatch(void *context, uint8_t *memory, size_t size,
                    pr_u38_101d_cpu *cpu)
{
    fixture *f = context;
    uint16_t sp = cpu->sp;
    ++f->dispatch_calls;
    CHECK(memory == ram && size == sizeof ram);
    CHECK(cpu->cs == OV && cpu->ip == 0x0FACu && sp == 0x7FF4u);
    CHECK(get16(SS0, sp) == 0x10BDu && get16(SS0, sp + 2u) == OV);
    CHECK(get16(SS0, sp + 4u) == (f->mode == 4u ? 0x0064u : 0x3364u));
    CHECK(get16(SS0, sp + 6u) == 0xA103u);
    CHECK(get16(SS0, sp + 8u) == 0xA104u);
    ram[at(DS0, 0x6818u)] = 0x5Au;
    cpu->ax = 0xBEEFu;
    cpu->flags = 0x0213u;
    return 1;
}

static int abort_select(void *context, uint8_t *memory, size_t size,
                        pr_u38_101d_cpu *cpu)
{
    (void)select_target(context, memory, size, cpu);
    return 0;
}

static int abort_dispatch(void *context, uint8_t *memory, size_t size,
                          pr_u38_101d_cpu *cpu)
{
    fixture *f = context;
    CHECK(cpu->cs == OV && cpu->ip == 0x0FACu);
    ++f->dispatch_calls;
    (void)memory;
    (void)size;
    return 0;
}

static void run(int mode)
{
    fixture f = {.mode = (unsigned)mode};
    pr_u38_101d_cpu cpu = setup(mode);
    pr_u38_1086_status status = pr_u38_handler_1086(
        ram, sizeof ram, &cpu, select_target, dispatch, &f);

    CHECK(status == PR_U38_1086_OK);
    CHECK(cpu.cs == 0xD000u && cpu.ip == 0x1234u &&
          cpu.sp == 0x800Eu && cpu.bp == 0x7777u);
    CHECK(f.select_calls == (mode == 0 ? 0u :
          ((mode == 1 || mode == 4) ? 1u : 2u)));
    CHECK(f.dispatch_calls == (mode == 3 || mode == 4 ? 1u : 0u));
    CHECK(ram[at(DS0, 0x6818u)] ==
          (mode == 3 || mode == 4 ? 0x5Au : 0xA7u));
    if (mode != 0) {
        CHECK(get16(DS0, 0x5D92u) == CHAR2_OFF);
        CHECK(get16(DS0, 0x5D94u) == CHAR2_SEG);
    }
    if (mode == 3 || mode == 4)
        CHECK(cpu.ax == 0xBEEFu && cpu.flags == 0x0213u);
}

int main(void)
{
    fixture f = {0};
    pr_u38_101d_cpu cpu;

    for (int mode = 0; mode < 5; ++mode)
        run(mode);

    cpu = setup(3);
    CHECK(pr_u38_handler_1086(ram, sizeof ram, &cpu, select_target,
                              abort_dispatch, &f) == PR_U38_1086_CALL_ABORT);
    CHECK(f.select_calls == 2u && f.dispatch_calls == 1u);
    CHECK(cpu.cs == OV && cpu.ip == 0x0FACu && get16(SS0, cpu.sp) == 0x10BDu);

    f = (fixture){0};
    cpu = setup(5);
    CHECK(pr_u38_handler_1086(ram, sizeof ram, &cpu, abort_select,
                              dispatch, &f) == PR_U38_1086_CALL_ABORT);
    CHECK(f.select_calls == 1u && f.dispatch_calls == 0u);
    CHECK(cpu.cs == RESIDENT && cpu.ip == 0x2E8Bu);

    cpu = setup(0);
    CHECK(pr_u38_handler_1086(NULL, sizeof ram, &cpu, select_target,
                              dispatch, &f) == PR_U38_1086_ARGUMENT);
    CHECK(pr_u38_handler_1086(ram, sizeof ram - 1u, &cpu, select_target,
                              dispatch, &f) == PR_U38_1086_ARGUMENT);
    CHECK(pr_u38_handler_1086(ram, sizeof ram, NULL, select_target,
                              dispatch, &f) == PR_U38_1086_ARGUMENT);
    CHECK(pr_u38_handler_1086(ram, sizeof ram, &cpu, NULL,
                              dispatch, &f) == PR_U38_1086_ARGUMENT);
    CHECK(pr_u38_handler_1086(ram, sizeof ram, &cpu, select_target,
                              NULL, &f) == PR_U38_1086_ARGUMENT);
    cpu.ip = 0u;
    CHECK(pr_u38_handler_1086(ram, sizeof ram, &cpu, select_target,
                              dispatch, &f) == PR_U38_1086_ARGUMENT);

    puts("U38 +1086: five return routes, two aborts, and argument checks passed");
    return 0;
}
