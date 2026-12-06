#include "poolrad/recovered/overlay_u9e_member_effect_1656_cpu.h"
#include "poolrad/recovered/overlay_u9e_sidecar_groups_02fa_cpu.h"
#include "poolrad/recovered/overlay_u9e_list_append_0e52_cpu.h"
#include "poolrad/recovered/resident_00ba_sidecar_lookup_2199_cpu.h"
#include "poolrad/recovered/system_string_leaves_cpu.h"
#include "poolrad/recovered/system_strstore_fullstate_0b25.h"

#include <string.h>

#define MASK (PR_U9E_0160_RAM_SIZE - 1u)
#define FLAGS_MASK 0x08D5u

_Static_assert(sizeof(pr_u9e_0160_cpu) == sizeof(pr_system_0b25_cpu), "StrStore CPU layout");
_Static_assert(sizeof(pr_u9e_0160_cpu) == sizeof(pr_system_leaf_cpu), "StrLoad CPU layout");
_Static_assert(sizeof(pr_u9e_0160_cpu) == sizeof(pr_res_2199_cpu), "lookup CPU layout");
_Static_assert(sizeof(pr_u9e_0160_cpu) == sizeof(pr_u9e_0026_cpu), "release CPU layout");
_Static_assert(sizeof(pr_u9e_0160_cpu) == sizeof(pr_u9e_0e52_cpu), "append CPU layout");

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4) + offset) & MASK;
}

static uint16_t word_at(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8));
}

static uint16_t word(const uint8_t *ram, uint16_t segment, uint16_t offset)
{
    return word_at(ram, physical(segment, offset));
}

static void push(uint8_t *ram, pr_u9e_0160_cpu *c, uint16_t value)
{
    c->sp = (uint16_t)(c->sp - 2u);
    size_t at = physical(c->ss, c->sp);
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8);
}

static void les(pr_u9e_0160_cpu *c, const uint8_t *ram, uint16_t offset)
{
    size_t at = physical(c->ss, offset);
    c->di = word_at(ram, at);
    c->es = word_at(ram, (at + 2u) & MASK);
}

static void al(pr_u9e_0160_cpu *c, uint8_t value)
{
    c->ax = (uint16_t)((c->ax & 0xFF00u) | value);
}

static uint16_t result_flags(uint16_t result, uint16_t sign)
{
    uint8_t parity = (uint8_t)result;
    parity ^= (uint8_t)(parity >> 4);
    parity ^= (uint8_t)(parity >> 2);
    parity ^= (uint8_t)(parity >> 1);
    return (uint16_t)((parity & 1u ? 0u : 4u) | (result == 0u ? 0x40u : 0u) |
                      (result & sign ? 0x80u : 0u));
}

static void arithmetic_flags(pr_u9e_0160_cpu *c, uint16_t result)
{
    c->flags = (uint16_t)((c->flags & ~FLAGS_MASK) | result);
}

static void compare(pr_u9e_0160_cpu *c, uint16_t lhs, uint16_t rhs, uint16_t sign)
{
    uint16_t result = (uint16_t)(lhs - rhs);
    if (sign == 0x80u)
        result &= 0xFFu;
    arithmetic_flags(c, (uint16_t)(result_flags(result, sign) | (lhs < rhs ? 1u : 0u) |
                                   ((lhs ^ rhs ^ result) & 0x10u) |
                                   ((lhs ^ rhs) & (lhs ^ result) & sign ? 0x800u : 0u)));
}

static int call(uint8_t *ram, pr_u9e_0160_cpu *c, uint16_t site, uint16_t target, int near)
{
    uint16_t operand = word(ram, c->cs, (uint16_t)(site + 1u));
    uint16_t next = (uint16_t)(site + (near ? 3u : 5u));
    uint16_t expected = near ? (uint16_t)(target - next) : target;
    if (ram[physical(c->cs, site)] != (near ? 0xE8u : 0x9Au) || operand != expected) {
        c->ip = site;
        return 0;
    }
    uint16_t segment = near ? c->cs : word(ram, c->cs, (uint16_t)(site + 3u));
    if (!near)
        push(ram, c, c->cs);
    push(ram, c, next);
    c->cs = segment;
    c->ip = target;
    return 1;
}

static pr_u9e_1656_status stop(pr_u9e_1656_diagnostic *d, uint16_t site, int detail, pr_u9e_1656_status status)
{
    if (d != NULL)
        *d = (pr_u9e_1656_diagnostic){site, detail};
    return status;
}

#define PUSH(value) push(ram, c, (value))
#define STACK8(offset) ram[physical(c->ss, (uint16_t)(c->bp + (offset)))]
#define STACK16(offset) word(ram, c->ss, (uint16_t)(c->bp + (offset)))
#define NEAR(site, target) do { PUSH(c->cs); if (!call(ram, c, (site), (target), 1)) \
    return stop(d, (site), -1, PR_U9E_1656_CODE); } while (0)
#define FAR(site, target) do { if (!call(ram, c, (site), (target), 0)) \
    return stop(d, (site), -1, PR_U9E_1656_CODE); } while (0)
#define CONTINUE(site, next) do { if (c->cs != cs || c->ip != (next)) \
    return stop(d, (site), -1, PR_U9E_1656_TRANSFER); } while (0)
#define MOVE_CPU(destination, source) memcpy((destination), (source), sizeof *c)

pr_u9e_1656_status pr_u9e_member_effect_1656_cpu(uint8_t *ram, size_t size, pr_u9e_0160_cpu *c,
                                                const pr_u9e_1656_limits *limits,
                                                pr_u9e_1656_diagnostic *d)
{
    if (d != NULL)
        *d = (pr_u9e_1656_diagnostic){0u, -1};
    if (ram == NULL || c == NULL || limits == NULL || size != PR_U9E_0160_RAM_SIZE || c->ip != 0x1656u ||
        c->sp < 0x01DEu || c->sp > 0xFFE8u)
        return PR_U9E_1656_ARGUMENT;

    uint16_t cs = c->cs;
    PUSH(c->bp);
    c->bp = c->sp;
    compare(c, c->sp, 0x3Cu, 0x8000u);
    c->sp = (uint16_t)(c->sp - 0x3Cu);
    les(c, ram, (uint16_t)(c->bp + 6u));
    PUSH(c->es);
    PUSH(c->di);
    c->di = (uint16_t)(c->bp - 0x29u);
    PUSH(c->ss);
    PUSH(c->di);
    c->ax = 0x28u;
    PUSH(c->ax);
    FAR(0x166Au, 0x0B25u);
    pr_system_0b25_cpu store;
    MOVE_CPU(&store, c);
    pr_system_strstore_0b25(ram, size, &store);
    MOVE_CPU(c, &store);
    CONTINUE(0x166Au, 0x166Fu);

    al(c, STACK8(0x14));
    ram[physical(c->ds, 0x6817u)] = (uint8_t)c->ax;
    al(c, 9u);
    PUSH(c->ax);
    PUSH(STACK16(0x18));
    PUSH(STACK16(0x16));
    NEAR(0x167Fu, 0x02FAu);
    pr_u9e_0160_status group = pr_u9e_sidecar_groups_02fa_cpu(ram, size, c, &limits->group_layout, &limits->group, NULL);
    if (group != PR_U9E_0160_OK)
        return stop(d, 0x167Fu, (int)group, group == PR_U9E_0160_PENDING ? PR_U9E_1656_PENDING : PR_U9E_1656_CALLEE);
    CONTINUE(0x167Fu, 0x1682u);

    uint8_t effect = ram[physical(c->ds, 0x6817u)];
    compare(c, effect, 0u, 0x80u);
    int reject = effect == 0u;
    if (!reject) {
        uint8_t option = STACK8(0x0A);
        compare(c, option, 0u, 0x80u);
        if (option != 0u) {
            uint8_t check = STACK8(0x0C);
            compare(c, check, 1u, 0x80u);
            reject = check == 1u;
        }
    }
    if (reject) {
        PUSH(STACK16(0x18));
        PUSH(STACK16(0x16));
        c->di = (uint16_t)(c->bp - 0x3Cu);
        PUSH(c->ss);
        PUSH(c->di);
        c->di = 0x1648u;
        PUSH(c->cs);
        PUSH(c->di);
        FAR(0x16A5u, 0x0B0Bu);
        pr_system_leaf_cpu load;
        MOVE_CPU(&load, c);
        pr_system_strload_0b0b(ram, size, &load);
        MOVE_CPU(c, &load);
        CONTINUE(0x16A5u, 0x16AAu);
        al(c, 0x0Au);
        PUSH(c->ax);
        al(c, 1u);
        PUSH(c->ax);
        FAR(0x16B0u, 0x16ECu);
        return stop(d, 0x16B0u, -1, PR_U9E_1656_PENDING);
    }

    PUSH(STACK16(0x18));
    PUSH(STACK16(0x16));
    al(c, STACK8(0x14));
    PUSH(c->ax);
    c->di = (uint16_t)(c->bp - 0x2Du);
    PUSH(c->ss);
    PUSH(c->di);
    FAR(0x16C7u, 0x2199u);
    pr_res_2199_cpu lookup;
    MOVE_CPU(&lookup, c);
    pr_res_2199_status found = pr_res_00ba_2199_cpu(ram, size, &lookup, limits->lookup_loopbacks);
    MOVE_CPU(c, &lookup);
    if (found != PR_RES_2199_OK)
        return stop(d, 0x16C7u, (int)found, PR_U9E_1656_CALLEE);
    CONTINUE(0x16C7u, 0x16CCu);
    arithmetic_flags(c, result_flags((uint8_t)c->ax, 0x80u));
    if ((uint8_t)c->ax != 0u) {
        les(c, ram, (uint16_t)(c->bp - 0x2Du));
        uint16_t old = word(ram, c->es, (uint16_t)(c->di + 1u));
        compare(c, old, 0u, 0x8000u);
        int replace = 0;
        if (old != 0u) {
            c->ax = STACK16(0x12);
            les(c, ram, (uint16_t)(c->bp - 0x2Du));
            old = word(ram, c->es, (uint16_t)(c->di + 1u));
            compare(c, c->ax, old, 0x8000u);
            replace = c->ax > old;
        }
        if (!replace) {
            uint16_t incoming = STACK16(0x12);
            compare(c, incoming, 0u, 0x8000u);
            replace = incoming == 0u;
        }
        if (replace) {
            PUSH(STACK16(0x18));
            PUSH(STACK16(0x16));
            al(c, STACK8(0x14));
            PUSH(c->ax);
            PUSH(STACK16(-0x2B));
            PUSH(STACK16(-0x2D));
            NEAR(0x16FDu, 0x0026u);
            pr_u9e_0026_cpu release;
            MOVE_CPU(&release, c);
            pr_u9e_0026_status released = pr_u9e_list_release_0026_cpu(ram, size, &release, &limits->release, NULL);
            MOVE_CPU(c, &release);
            if (released != PR_U9E_0026_OK)
                return stop(d, 0x16FDu, (int)released,
                            released == PR_U9E_0026_PENDING ? PR_U9E_1656_PENDING : PR_U9E_1656_CALLEE);
            CONTINUE(0x16FDu, 0x1700u);
        }
    }

    PUSH(STACK16(0x18));
    PUSH(STACK16(0x16));
    al(c, STACK8(0x14));
    PUSH(c->ax);
    PUSH(STACK16(0x12));
    al(c, STACK8(0x10));
    PUSH(c->ax);
    al(c, STACK8(0x0E));
    PUSH(c->ax);
    NEAR(0x1716u, 0x0E52u);
    pr_u9e_0e52_cpu append;
    MOVE_CPU(&append, c);
    pr_u9e_0e52_status appended = pr_u9e_list_append_0e52_cpu(ram, size, &append, limits->append_heap_steps,
                                                            limits->append_links, NULL);
    MOVE_CPU(c, &append);
    if (appended != PR_U9E_0E52_OK)
        return stop(d, 0x1716u, (int)appended, PR_U9E_1656_CALLEE);
    CONTINUE(0x1716u, 0x1719u);
    uint8_t length = STACK8(-0x29);
    compare(c, length, 0u, 0x80u);
    if (length != 0u) {
        PUSH(STACK16(0x18));
        PUSH(STACK16(0x16));
        al(c, 1u);
        PUSH(c->ax);
        c->di = (uint16_t)(c->bp - 0x29u);
        PUSH(c->ss);
        PUSH(c->di);
        FAR(0x172Du, 0x1FEBu);
        return stop(d, 0x172Du, -1, PR_U9E_1656_PENDING);
    }

    c->sp = c->bp;
    c->bp = word(ram, c->ss, c->sp);
    c->sp = (uint16_t)(c->sp + 2u);
    size_t frame = physical(c->ss, c->sp);
    c->ip = word_at(ram, frame);
    c->cs = word_at(ram, (frame + 2u) & MASK);
    c->sp = (uint16_t)(c->sp + 24u);
    return PR_U9E_1656_RETURNED;
}
