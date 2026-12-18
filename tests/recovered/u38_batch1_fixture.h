#ifndef POOLRAD_TESTS_U38_BATCH1_FIXTURE_H
#define POOLRAD_TESTS_U38_BATCH1_FIXTURE_H

#include "poolrad/recovered/overlay_u38_target_select_101d.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define U38B1_CHECK(expr) do {                                                  \
    if (!(expr)) {                                                              \
        fprintf(stderr, "U38 batch1 line %d: %s\n", __LINE__, #expr);         \
        exit(1);                                                                \
    }                                                                           \
} while (0)

static uint8_t u38b1_ram[PR_U38_101D_RAM_SIZE];

static size_t u38b1_at(uint16_t seg, uint16_t off)
{
    return (((size_t)seg << 4) + off) & (PR_U38_101D_RAM_SIZE - 1u);
}

static uint16_t u38b1_get16(uint16_t seg, uint16_t off)
{
    size_t a = u38b1_at(seg, off);
    return (uint16_t)(u38b1_ram[a] | ((uint16_t)u38b1_ram[(a + 1u) &
                      (PR_U38_101D_RAM_SIZE - 1u)] << 8));
}

static void u38b1_put16(uint16_t seg, uint16_t off, uint16_t value)
{
    size_t a = u38b1_at(seg, off);
    u38b1_ram[a] = (uint8_t)value;
    u38b1_ram[(a + 1u) & (PR_U38_101D_RAM_SIZE - 1u)] = (uint8_t)(value >> 8);
}

static pr_u38_101d_cpu u38b1_cpu(uint16_t entry, uint16_t sp,
                                 uint16_t ds, uint16_t ss)
{
    pr_u38_101d_cpu cpu = {
        .ax = 0xA5CDu, .bx = 0x3456u, .cx = 0x5678u, .dx = 0x789Au,
        .si = 0x9ABCu, .di = 0xBCDEu, .bp = 0x7777u, .sp = sp,
        .cs = 0xF000u, .ip = entry, .ds = ds, .es = 0x1111u,
        .ss = ss, .flags = 0x72D3u
    };
    memset(u38b1_ram, 0, sizeof u38b1_ram);
    u38b1_put16(ss, sp, 0x1234u);
    u38b1_put16(ss, (uint16_t)(sp + 2u), 0xD000u);
    for (unsigned i = 0; i < 5u; ++i)
        u38b1_put16(ss, (uint16_t)(sp + 4u + 2u * i),
                    (uint16_t)(0xA100u + i));
    return cpu;
}

static void u38b1_return(pr_u38_101d_cpu *cpu, uint16_t argument_bytes)
{
    cpu->ip = u38b1_get16(cpu->ss, cpu->sp);
    cpu->sp = (uint16_t)(cpu->sp + 2u);
    cpu->cs = u38b1_get16(cpu->ss, cpu->sp);
    cpu->sp = (uint16_t)(cpu->sp + 2u + argument_bytes);
}

static void u38b1_returned(const pr_u38_101d_cpu *cpu, uint16_t sp)
{
    U38B1_CHECK(cpu->cs == 0xD000u && cpu->ip == 0x1234u &&
                cpu->sp == (uint16_t)(sp + 14u) && cpu->bp == 0x7777u);
}

#endif
