#include "poolrad/recovered/resident_0709_line_editor_09e3_cpu.h"
#include "poolrad/recovered/system_runtime_leaves_cpu.h"
#include "poolrad/recovered/system_string_leaves_cpu.h"
#include "poolrad/recovered/system_string_move_leaves_cpu.h"
#include "poolrad/recovered/system_strstore_fullstate_0b25.h"
#include <string.h>

typedef pr_r0709_0bf5_cpu cpu_t;
typedef struct {
    pr_bus *bus;
    uint8_t *ram;
    cpu_t *cpu;
    const pr_r0709_0bf5_env *env;
    pr_r0709_0bf5_diagnostic *diag;
    uint16_t home;
} editor;

static size_t physical(uint16_t seg, uint16_t off)
{
    return (((size_t)seg << 4) + off) & (PR_BUS_RAM_SIZE - 1u);
}

static uint16_t word(const editor *e, uint16_t seg, uint16_t off)
{
    size_t at = physical(seg, off);
    return (uint16_t)(e->ram[at] | (uint16_t)(e->ram[(at + 1u) & (PR_BUS_RAM_SIZE - 1u)] << 8));
}

static uint8_t *local(const editor *e, int displacement)
{
    return e->ram + physical(e->cpu->ss, (uint16_t)(e->cpu->bp + displacement));
}

static void push(editor *e, uint16_t value)
{
    cpu_t *c = e->cpu;
    c->sp = (uint16_t)(c->sp - 2u);
    size_t at = physical(c->ss, c->sp);
    e->ram[at] = (uint8_t)value;
    e->ram[(at + 1u) & (PR_BUS_RAM_SIZE - 1u)] = (uint8_t)(value >> 8);
}

static void set_al(cpu_t *c, uint8_t value)
{
    c->ax = (uint16_t)((c->ax & 0xFF00u) | value);
}

static void push_byte(editor *e, uint8_t value)
{
    set_al(e->cpu, value);
    push(e, e->cpu->ax);
}

static void push_local(editor *e, int displacement)
{
    cpu_t *c = e->cpu;
    c->di = (uint16_t)(c->bp + displacement);
    push(e, c->ss);
    push(e, c->di);
}

static void push_far_arg(editor *e, unsigned offset)
{
    cpu_t *c = e->cpu;
    c->di = word(e, c->ss, (uint16_t)(c->bp + offset));
    c->es = word(e, c->ss, (uint16_t)(c->bp + offset + 2u));
    push(e, c->es);
    push(e, c->di);
}

static unsigned szp(unsigned value, unsigned sign)
{
    unsigned byte = value & 255u;
    byte ^= byte >> 4;
    byte ^= byte >> 2;
    byte ^= byte >> 1;
    return (value == 0 ? 0x40u : 0u) | (value & sign ? 0x80u : 0u) | (byte & 1u ? 0u : 4u);
}

static void subtract_flags(cpu_t *c, unsigned a, unsigned b, unsigned sign)
{
    unsigned result = (a - b) & (sign * 2u - 1u);
    c->flags = (uint16_t)((c->flags & ~0x08D5u) | szp(result, sign) |
        (a < b ? 1u : 0u) | ((a ^ b ^ result) & 0x10u) |
        ((a ^ b) & (a ^ result) & sign ? 0x800u : 0u));
}

static unsigned step_by_one(cpu_t *c, unsigned before, unsigned sign, int increase)
{
    unsigned after = (increase ? before + 1u : before - 1u) & (sign * 2u - 1u);
    c->flags = (uint16_t)((c->flags & ~0x08D4u) | szp(after, sign) |
        ((before ^ after) & 0x10u) | (after == (increase ? sign : sign - 1u) ? 0x800u : 0u));
    return after;
}

static void zero_ah(cpu_t *c)
{
    c->ax &= 255u;
    c->flags = (uint16_t)((c->flags & ~0x08D5u) | 0x44u);
}

#define FRAME(type, call) do {                                                   \
    type frame;                                                                  \
    _Static_assert(sizeof(frame) == sizeof(*c), "incompatible CPU frame");        \
    memcpy(&frame, c, sizeof frame);                                              \
    status = (call);                                                             \
    memcpy(c, &frame, sizeof frame);                                              \
} while (0)

static pr_r0709_0bf5_status invoke(editor *e, uint16_t site, uint16_t target, int near_call)
{
    cpu_t *c = e->cpu;
    pr_r0709_0bf5_diagnostic *d = e->diag;
    uint16_t next = (uint16_t)(site + (near_call ? 3u : 5u));
    uint16_t operand = word(e, e->home, (uint16_t)(site + 1u));
    uint16_t segment = near_call ? e->home : word(e, e->home, (uint16_t)(site + 3u));
    uint16_t actual = near_call ? (uint16_t)(next + operand) : operand;
    int status;
    d->site = site;
    if (actual != target)
        return PR_R0709_0BF5_CALLEE;
    push(e, e->home);
    push(e, next);
    c->cs = segment;
    c->ip = target;
    switch (target) {
    case 0x05EB:
        FRAME(pr_r0709_space_cpu, pr_r0709_space_05eb_cpu(e->bus, PR_BUS_RAM_SIZE,
            &frame, e->env->space_loopbacks, &d->space));
        if (status != PR_R0709_SPACE_CPU_OK) {
            d->callee_status = status;
            return PR_R0709_0BF5_SPACE;
        }
        break;
    case 0x0626:
        FRAME(pr_r0709_printer_cpu, pr_r0709_printer_0626_cpu(e->bus, PR_BUS_RAM_SIZE,
            &frame, e->env->printer_loopbacks, e->env->glyph_loopbacks, &d->printer));
        if (status != PR_R0709_PRINTER_CPU_OK) {
            d->callee_status = status;
            return PR_R0709_0BF5_PRINTER;
        }
        break;
    case 0x0059:
        FRAME(pr_r0899_cpu, pr_r0899_readkey_0059_cpu(e->ram, PR_BUS_RAM_SIZE, &frame, &e->env->key, &d->key));
        d->key_status = status;
        if (status != PR_R0899_KEY_RETURN)
            return PR_R0709_0BF5_KEY;
        break;
    case 0x0B25:
        FRAME(pr_system_0b25_cpu, pr_system_strstore_0b25(e->ram, PR_BUS_RAM_SIZE, &frame));
        break;
    case 0x0B0B:
        FRAME(pr_system_leaf_cpu, pr_system_strload_0b0b(e->ram, PR_BUS_RAM_SIZE, &frame));
        break;
    case 0x0C3B:
        FRAME(pr_system_leaf_cpu, pr_system_charstr_0c3b(e->ram, PR_BUS_RAM_SIZE, &frame));
        break;
    case 0x0B98:
        FRAME(pr_system_leaf_cpu, pr_system_strcat_0b98(e->ram, PR_BUS_RAM_SIZE, &frame));
        break;
    case 0x0B57:
        FRAME(pr_system_leaf_cpu, pr_system_strcopy_0b57(e->ram, PR_BUS_RAM_SIZE, &frame));
        break;
    case 0x182A:
        FRAME(pr_system_leaf_cpu, pr_system_upcase_182a(e->ram, PR_BUS_RAM_SIZE, &frame));
        break;
    default:
        return PR_R0709_0BF5_CALLEE;
    }
    d->callee_status = status;
    if (status != 0 || c->cs != e->home || c->ip != next)
        return PR_R0709_0BF5_CALLEE;
    d->site = 0;
    d->callee_status = -1;
    return PR_R0709_0BF5_RETURNED;
}

#define CALL(site, target, near_call) do {                                       \
    pr_r0709_0bf5_status result = invoke(&e, (site), (target), (near_call));         \
    if (result != PR_R0709_0BF5_RETURNED) return result;                           \
} while (0)

static void row_clear_args(editor *e, uint8_t column, uint8_t cells)
{
    push_byte(e, column);
    push_byte(e, 24);
    push_byte(e, 0);
    push_byte(e, cells);
}

pr_r0709_0bf5_status pr_r0709_line_editor_09e3(pr_bus *bus, size_t ram_size, cpu_t *c,
    const pr_r0709_0bf5_env *env, pr_r0709_0bf5_diagnostic *diagnostic)
{
    pr_r0709_0bf5_diagnostic fallback;
    if (!bus || !bus->ram || !c || !env || ram_size != PR_BUS_RAM_SIZE ||
        c->ip != 0x09E3 || c->sp < 0x0600 || c->sp > 0xFFF0)
        return PR_R0709_0BF5_ARGUMENT;
    editor e = {bus, bus->ram, c, env, diagnostic ? diagnostic : &fallback, c->cs};
    memset(e.diag, 0, sizeof *e.diag);
    e.diag->key_status = e.diag->callee_status = -1;

    push(&e, c->bp);
    c->bp = c->sp;
    subtract_flags(c, c->sp, 0x32C, 0x8000);
    c->sp = (uint16_t)(c->sp - 0x32Cu);
    push_far_arg(&e, 0x0A);
    push_local(&e, -0x29);
    c->ax = 40;
    push(&e, c->ax);
    CALL(0x09F8, 0x0B25, 0);
    row_clear_args(&e, 0, 40);
    CALL(0x0A0A, 0x05EB, 1);
    push_byte(&e, 0);
    push_byte(&e, 24);
    push_byte(&e, *local(&e, 8));
    push_local(&e, -0x29);
    CALL(0x0A1D, 0x0626, 1);
    set_al(c, *local(&e, -0x29));
    *local(&e, -0x2A) = (uint8_t)c->ax;
    *local(&e, -0x12A) = 0;

    for (;;) {
        CALL(0x0A2B, 0x0059, 0);
        uint8_t key = (uint8_t)c->ax;
        *local(&e, -0x12B) = key;
        subtract_flags(c, key, 0x20, 0x80);
        if (key >= 0x20)
            subtract_flags(c, key, 0x7A, 0x80);
        if (key >= 0x20 && key <= 0x7A) {
            set_al(c, *local(&e, -0x12A));
            subtract_flags(c, (uint8_t)c->ax, *local(&e, 6), 0x80);
            if ((uint8_t)c->ax < *local(&e, 6)) {
                push_local(&e, -0x32B);
                push_local(&e, -0x12A);
                CALL(0x0A55, 0x0B0B, 0);
                push_local(&e, -0x22B);
                push_byte(&e, *local(&e, -0x12B));
                CALL(0x0A65, 0x0C3B, 0);
                CALL(0x0A6A, 0x0B98, 0);
                push_local(&e, -0x12A);
                c->ax = 255;
                push(&e, c->ax);
                CALL(0x0A79, 0x0B25, 0);
                *local(&e, -0x2A) = (uint8_t)step_by_one(c, *local(&e, -0x2A), 0x80, 1);
                push_byte(&e, *local(&e, -0x2A));
                push_byte(&e, 24);
                push_byte(&e, 15);
                push_local(&e, -0x22B);
                push_byte(&e, *local(&e, -0x12B));
                CALL(0x0A96, 0x0C3B, 0);
                CALL(0x0A9C, 0x0626, 1);
            }
        } else {
            subtract_flags(c, key, 8, 0x80);
            if (key != 8)
                goto check_exit;
            subtract_flags(c, *local(&e, -0x12A), 0, 0x80);
            if (*local(&e, -0x12A) == 0)
                goto check_exit;
            push_local(&e, -0x22B);
            push_local(&e, -0x12A);
            c->ax = 1;
            push(&e, c->ax);
            set_al(c, *local(&e, -0x12A));
            zero_ah(c);
            c->ax = (uint16_t)step_by_one(c, c->ax, 0x8000, 0);
            push(&e, c->ax);
            CALL(0x0AC4, 0x0B57, 0);
            push_local(&e, -0x12A);
            c->ax = 255;
            push(&e, c->ax);
            CALL(0x0AD3, 0x0B25, 0);
            row_clear_args(&e, *local(&e, -0x2A), 1);
            CALL(0x0AE6, 0x05EB, 1);
            *local(&e, -0x2A) = (uint8_t)step_by_one(c, *local(&e, -0x2A), 0x80, 0);
        }
check_exit:
        key = *local(&e, -0x12B);
        subtract_flags(c, key, 13, 0x80);
        if (key == 13)
            break;
        subtract_flags(c, key, 27, 0x80);
        if (key == 27)
            break;
    }

    row_clear_args(&e, 0, 40);
    CALL(0x0B0A, 0x05EB, 1);
    set_al(c, *local(&e, -0x12A));
    *local(&e, -0x12C) = (uint8_t)c->ax;
    set_al(c, 1);
    subtract_flags(c, 1, *local(&e, -0x12C), 0x80);
    if (*local(&e, -0x12C) != 0) {
        *local(&e, -0x2A) = 1;
        for (;;) {
            set_al(c, *local(&e, -0x2A));
            zero_ah(c);
            c->di = c->ax;
            set_al(c, *local(&e, (int)c->di - 0x12A));
            push(&e, c->ax);
            CALL(0x0B31, 0x182A, 0);
            c->dx = (uint16_t)((c->dx & 0xFF00u) | (uint8_t)c->ax);
            set_al(c, *local(&e, -0x2A));
            zero_ah(c);
            c->di = c->ax;
            *local(&e, (int)c->di - 0x12A) = (uint8_t)c->dx;
            set_al(c, *local(&e, -0x2A));
            subtract_flags(c, (uint8_t)c->ax, *local(&e, -0x12C), 0x80);
            if ((uint8_t)c->ax == *local(&e, -0x12C))
                break;
            *local(&e, -0x2A) = (uint8_t)step_by_one(c, *local(&e, -0x2A), 0x80, 1);
        }
    }

    push_local(&e, -0x12A);
    push_far_arg(&e, 0x0E);
    c->ax = 40;
    push(&e, c->ax);
    CALL(0x0B5B, 0x0B25, 0);
    c->sp = c->bp;
    c->bp = word(&e, c->ss, c->sp);
    c->ip = word(&e, c->ss, (uint16_t)(c->sp + 2u));
    c->cs = word(&e, c->ss, (uint16_t)(c->sp + 4u));
    c->sp = (uint16_t)(c->sp + 14u);
    return PR_R0709_0BF5_RETURNED;
}
