#ifndef POOLRAD_RECOVERED_OVERLAY_U38_BATCH1_INTERNAL_H
#define POOLRAD_RECOVERED_OVERLAY_U38_BATCH1_INTERNAL_H

#include "poolrad/recovered/overlay_u38_target_select_101d.h"

#define U38B1_RAM_MASK (PR_U38_101D_RAM_SIZE - 1u)
#define U38B1_ARITH_FLAGS 0x08D5u

static inline size_t u38b1_physical(uint16_t seg, uint16_t off)
{
    return (((size_t)seg << 4) + off) & U38B1_RAM_MASK;
}

static inline uint8_t u38b1_read8(const uint8_t *ram, uint16_t seg, uint16_t off)
{
    return ram[u38b1_physical(seg, off)];
}

static inline uint16_t u38b1_read16(const uint8_t *ram, uint16_t seg, uint16_t off)
{
    size_t a = u38b1_physical(seg, off);
    return (uint16_t)(ram[a] | ((uint16_t)ram[(a + 1u) & U38B1_RAM_MASK] << 8));
}

static inline void u38b1_write8(uint8_t *ram, uint16_t seg, uint16_t off, uint8_t value)
{
    ram[u38b1_physical(seg, off)] = value;
}

static inline void u38b1_write16(uint8_t *ram, uint16_t seg, uint16_t off, uint16_t value)
{
    size_t a = u38b1_physical(seg, off);
    ram[a] = (uint8_t)value;
    ram[(a + 1u) & U38B1_RAM_MASK] = (uint8_t)(value >> 8);
}

static inline void u38b1_push16(uint8_t *ram, pr_u38_101d_cpu *cpu, uint16_t value)
{
    cpu->sp = (uint16_t)(cpu->sp - 2u);
    u38b1_write16(ram, cpu->ss, cpu->sp, value);
}

static inline uint16_t u38b1_pop16(const uint8_t *ram, pr_u38_101d_cpu *cpu)
{
    uint16_t value = u38b1_read16(ram, cpu->ss, cpu->sp);
    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}

static inline uint8_t u38b1_parity(uint8_t value)
{
    value ^= (uint8_t)(value >> 4);
    value ^= (uint8_t)(value >> 2);
    value ^= (uint8_t)(value >> 1);
    return (uint8_t)((value & 1u) == 0u);
}

static inline void u38b1_szp(pr_u38_101d_cpu *cpu, uint16_t value, unsigned bits)
{
    if (u38b1_parity((uint8_t)value)) cpu->flags |= 4u;
    if (value == 0u) cpu->flags |= 0x40u;
    if (value & (bits == 8u ? 0x80u : 0x8000u)) cpu->flags |= 0x80u;
}

static inline uint16_t u38b1_logic(pr_u38_101d_cpu *cpu, uint16_t value, unsigned bits)
{
    cpu->flags &= (uint16_t)~U38B1_ARITH_FLAGS;
    u38b1_szp(cpu, value, bits);
    return value;
}

static inline uint16_t u38b1_sub(pr_u38_101d_cpu *cpu, uint16_t left, uint16_t right,
                          unsigned bits)
{
    uint16_t mask = bits == 8u ? 0x00FFu : 0xFFFFu;
    uint16_t sign = bits == 8u ? 0x0080u : 0x8000u;
    uint16_t result = (uint16_t)((left - right) & mask);
    cpu->flags &= (uint16_t)~U38B1_ARITH_FLAGS;
    if ((left & mask) < (right & mask)) cpu->flags |= 1u;
    if ((left ^ right ^ result) & 0x10u) cpu->flags |= 0x10u;
    if (((left ^ right) & (left ^ result) & sign) != 0u) cpu->flags |= 0x800u;
    u38b1_szp(cpu, result, bits);
    return result;
}

static inline uint16_t u38b1_add(pr_u38_101d_cpu *cpu, uint16_t left, uint16_t right,
                          unsigned bits)
{
    uint32_t mask = bits == 8u ? 0xFFu : 0xFFFFu;
    uint16_t sign = bits == 8u ? 0x80u : 0x8000u;
    uint32_t wide = (uint32_t)(left & mask) + (right & mask);
    uint16_t result = (uint16_t)(wide & mask);
    cpu->flags &= (uint16_t)~U38B1_ARITH_FLAGS;
    if (wide > mask) cpu->flags |= 1u;
    if ((left ^ right ^ result) & 0x10u) cpu->flags |= 0x10u;
    if ((~(left ^ right) & (left ^ result) & sign) != 0u) cpu->flags |= 0x800u;
    u38b1_szp(cpu, result, bits);
    return result;
}

static inline void u38b1_enter_far(uint8_t *ram, pr_u38_101d_cpu *cpu,
                            uint16_t segment_fixup, uint16_t target_ip,
                            uint16_t return_ip)
{
    uint16_t caller_cs = cpu->cs;
    u38b1_push16(ram, cpu, caller_cs);
    u38b1_push16(ram, cpu, return_ip);
    cpu->cs = u38b1_read16(ram, caller_cs, segment_fixup);
    cpu->ip = target_ip;
}

#endif
