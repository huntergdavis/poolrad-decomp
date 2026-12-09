/* GAME.OVR U1C [0A09,0A9F); docs/re/U1C_PRINT_0A09_CPU.md. */
#include "poolrad/recovered/overlay_u1c_print_0a09_cpu.h"
#include "poolrad/recovered/overlay_u25_loader_0000.h"
#include "poolrad/recovered/overlay_u25_slot_value_0136.h"
#include "poolrad/recovered/system_strstore_fullstate_0b25.h"

#include <string.h>

#define MASK (PR_RES_1037_RAM_SIZE - 1u)

typedef struct {
    pr_bus *bus;
    uint8_t *ram;
    size_t size;
    pr_u1c_0a09_cpu *cpu;
    const pr_u1c_0a09_limits *limits;
    pr_u1c_0a09_diagnostic *diagnostic;
} print_frame;

_Static_assert(sizeof(pr_u25_0000_cpu) == sizeof(pr_u1c_0a09_cpu), "CPU layout (loader)");
_Static_assert(sizeof(pr_u25_slot_value_cpu) == sizeof(pr_u1c_0a09_cpu), "CPU layout (slot value)");
_Static_assert(sizeof(pr_system_0b25_cpu) == sizeof(pr_u1c_0a09_cpu), "CPU layout (StrStore)");
_Static_assert(sizeof(pr_r0709_printer_0768_regs) == sizeof(pr_u1c_0a09_cpu), "CPU layout (printer)");
_Static_assert(sizeof(pr_r0709_0bf5_cpu) == sizeof(pr_u1c_0a09_cpu), "CPU layout (prompt)");

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & MASK;
}

static uint16_t word_at(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8u));
}

static uint16_t subtract_flags(pr_u1c_0a09_cpu *cpu, uint16_t left, uint16_t right,
                               uint16_t mask, uint16_t sign)
{
    const uint16_t result = (uint16_t)((left - right) & mask);
    uint16_t flags = (uint16_t)(cpu->flags & ~0x08D5u);
    uint8_t parity = (uint8_t)result;

    parity ^= (uint8_t)(parity >> 4u);
    parity ^= (uint8_t)(parity >> 2u);
    parity ^= (uint8_t)(parity >> 1u);
    if ((parity & 1u) == 0u) flags |= 0x0004u;
    if (left < right) flags |= 0x0001u;
    if (((left ^ right ^ result) & 0x10u) != 0u) flags |= 0x0010u;
    if (result == 0u) flags |= 0x0040u;
    if ((result & sign) != 0u) flags |= 0x0080u;
    if (((left ^ right) & (left ^ result) & sign) != 0u) flags |= 0x0800u;
    cpu->flags = flags;
    return result;
}

static void push_word(print_frame *frame, uint16_t value)
{
    pr_u1c_0a09_cpu *cpu = frame->cpu;
    size_t at;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    frame->ram[at] = (uint8_t)value;
    frame->ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static void push_byte(print_frame *frame, uint8_t value)
{
    pr_u1c_0a09_cpu *cpu = frame->cpu;

    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | value);
    push_word(frame, cpu->ax);
}

static void store_ds(print_frame *frame, uint16_t offset, uint8_t value)
{
    frame->ram[physical(frame->cpu->ds, offset)] = value;
}

/* Run the 0768 printer, completing each window-full prompt with 0BF5. */
static pr_u1c_0a09_status printer(print_frame *frame)
{
    pr_u1c_0a09_cpu *cpu = frame->cpu;
    const pr_u1c_0a09_limits *limits = frame->limits;
    size_t prompts = 0u;

    for (;;) {
        pr_r0709_printer_0768_regs inner;
        pr_r0709_printer_diagnostic diag;
        pr_r0709_printer_status status;
        pr_r0709_0bf5_cpu prompt;
        pr_r0709_0bf5_diagnostic prompt_diag;
        pr_r0709_0bf5_status prompt_status;
        uint16_t text, sp;

        memcpy(&inner, cpu, sizeof inner);
        status = pr_r0709_printer_0768_cpu(frame->bus, frame->size, &inner, &limits->printer, &diag);
        memcpy(cpu, &inner, sizeof inner);
        frame->diagnostic->callee_status = (int)status;
        if (status == PR_R0709_PRINTER_RETURNED)
            return PR_U1C_0A09_RETURNED;
        if (status == PR_R0709_PRINTER_LIMIT)
            return PR_U1C_0A09_LIMIT;
        if (status != PR_R0709_PRINTER_STOP_BF5)
            return PR_U1C_0A09_CALLEE_STOP;
        if (prompts == limits->max_prompts)
            return PR_U1C_0A09_LIMIT;
        ++prompts;

        text = cpu->cs;
        sp = cpu->sp;
        memcpy(&prompt, cpu, sizeof prompt);
        prompt_status = pr_r0709_msgbox_0bf5(frame->bus, frame->size, &prompt, limits->prompt_env, &prompt_diag);
        memcpy(cpu, &prompt, sizeof prompt);
        frame->diagnostic->callee_status = (int)prompt_status;
        if (prompt_status != PR_R0709_0BF5_RETURNED)
            return PR_U1C_0A09_CALLEE_STOP;
        if (cpu->cs != text || cpu->ip != 0x0999u || cpu->sp != (uint16_t)(sp + 10u))
            return PR_U1C_0A09_TRANSFER;
    }
}

static pr_u1c_0a09_status call_far(print_frame *frame, uint16_t site, uint16_t target)
{
    pr_u1c_0a09_cpu *cpu = frame->cpu;
    uint8_t *ram = frame->ram;
    const uint16_t caller = cpu->cs;
    const uint16_t next = (uint16_t)(site + 5u);
    const size_t at = physical(caller, site);
    pr_u1c_0a09_status result = PR_U1C_0A09_RETURNED;
    uint16_t segment, entry = target;

    cpu->ip = site;
    if (ram[at] != 0x9Au || word_at(ram, (at + 1u) & MASK) != target)
        return PR_U1C_0A09_CODE;
    segment = word_at(ram, (at + 3u) & MASK);
    push_word(frame, caller);
    push_word(frame, next);
    cpu->cs = segment;
    cpu->ip = target;
    frame->diagnostic->site = site;
    frame->diagnostic->callee_status = -1;

    if (site == 0x0A13u || site == 0x0A32u) {
        /* The loaded overlay stub is a far JMP to the resident U25 entry. */
        const size_t stub = physical(segment, target);
        const uint16_t want = site == 0x0A13u ? 0x0000u : 0x0136u;

        if (ram[stub] != 0xEAu || word_at(ram, (stub + 1u) & MASK) != want)
            return PR_U1C_0A09_CODE;
        cpu->cs = word_at(ram, (stub + 3u) & MASK);
        cpu->ip = entry = want;
    }

    if (entry == 0x0000u) {
        const size_t system = physical(caller, 0x0A49u);
        pr_u25_0000_cpu inner;
        pr_u25_0000_status status;

        memcpy(&inner, cpu, sizeof inner);
        status = pr_u25_load_operands_0000(ram, frame->size, &inner, word_at(ram, system),
                                           frame->limits->max_operands,
                                           frame->limits->max_string_iterations);
        memcpy(cpu, &inner, sizeof inner);
        frame->diagnostic->callee_status = (int)status;
        if (status == PR_U25_0000_OPERAND_LIMIT || status == PR_U25_0000_STRING_LIMIT)
            return PR_U1C_0A09_LIMIT;
        if (status == PR_U25_0000_TRANSFER)
            return PR_U1C_0A09_TRANSFER;
        if (status != PR_U25_0000_OK)
            return PR_U1C_0A09_CALLEE_STOP;
    } else if (entry == 0x0136u) {
        pr_u25_slot_value_cpu inner;
        pr_u25_slot_value_status status;

        memcpy(&inner, cpu, sizeof inner);
        status = pr_u25_slot_value_0136(ram, frame->size, &inner);
        memcpy(cpu, &inner, sizeof inner);
        frame->diagnostic->callee_status = (int)status;
        if (status == PR_U25_SLOT_VALUE_TRANSFER)
            return PR_U1C_0A09_TRANSFER;
        if (status != PR_U25_SLOT_VALUE_OK)
            return PR_U1C_0A09_CALLEE_STOP;
    } else if (entry == 0x1073u) {
        const pr_res_1073_status status = pr_res_00ba_1073_cpu(frame->bus, frame->size, cpu, NULL, NULL);

        frame->diagnostic->callee_status = (int)status;
        if (status == PR_RES_1073_CODE)
            return PR_U1C_0A09_CODE;
        if (status == PR_RES_1073_TRANSFER)
            return PR_U1C_0A09_TRANSFER;
        if (status != PR_RES_1073_OK)
            return PR_U1C_0A09_CALLEE_STOP;
    } else if (entry == 0x0B25u) {
        pr_system_0b25_cpu inner;
        pr_system_0b25_status status;

        memcpy(&inner, cpu, sizeof inner);
        status = pr_system_strstore_0b25(ram, frame->size, &inner);
        memcpy(cpu, &inner, sizeof inner);
        frame->diagnostic->callee_status = (int)status;
        if (status != PR_SYSTEM_0B25_RETURNED)
            return PR_U1C_0A09_CALLEE_STOP;
    } else {
        result = printer(frame);
        if (result != PR_U1C_0A09_RETURNED)
            return result;
    }
    return cpu->cs == caller && cpu->ip == next ? PR_U1C_0A09_RETURNED : PR_U1C_0A09_TRANSFER;
}

static pr_u1c_0a09_status print_window(print_frame *frame, uint16_t site, uint8_t clear)
{
    pr_u1c_0a09_cpu *cpu = frame->cpu;

    push_byte(frame, 0x01u);
    push_byte(frame, 0x11u);
    push_byte(frame, 0x26u);
    push_byte(frame, 0x16u);
    push_byte(frame, 0x0Au);
    push_byte(frame, clear);
    cpu->di = 0x70C8u;
    push_word(frame, cpu->ds);
    push_word(frame, cpu->di);
    return call_far(frame, site, 0x0768u);
}

static pr_u1c_0a09_status run_print(print_frame *frame)
{
    pr_u1c_0a09_cpu *cpu = frame->cpu;
    uint8_t *ram = frame->ram;
    pr_u1c_0a09_status status;
    size_t at;

    push_word(frame, cpu->bp);                                            /* 0A09 */
    cpu->bp = cpu->sp;                                                    /* 0A0A */
    cpu->sp = subtract_flags(cpu, cpu->sp, 0x0100u, 0xFFFFu, 0x8000u);    /* 0A0C */
    push_byte(frame, 0x01u);                                              /* 0A10 */
    status = call_far(frame, 0x0A13u, 0x002Au);
    if (status != PR_U1C_0A09_RETURNED)
        return status;
    store_ds(frame, 0x84E4u, 0x00u);                                      /* 0A18 */
    store_ds(frame, 0x4A00u, 0x01u);                                      /* 0A1D */
    (void)subtract_flags(cpu, ram[physical(cpu->ds, 0x7006u)], 0x80u, 0xFFu, 0x80u);
    if ((cpu->flags & 0x0001u) != 0u) {                                   /* 0A27 JAE */
        cpu->di = (uint16_t)(cpu->bp - 0x0100u);                          /* 0A29 */
        push_word(frame, cpu->ss);
        push_word(frame, cpu->di);
        push_byte(frame, 0x01u);
        status = call_far(frame, 0x0A32u, 0x0025u);
        if (status != PR_U1C_0A09_RETURNED)
            return status;
        push_word(frame, cpu->ax);                                        /* 0A37 */
        status = call_far(frame, 0x0A38u, 0x1073u);
        if (status != PR_U1C_0A09_RETURNED)
            return status;
        cpu->di = 0x70C8u;                                                /* 0A3D */
        push_word(frame, cpu->ds);
        push_word(frame, cpu->di);
        cpu->ax = 0x00FFu;
        push_word(frame, cpu->ax);
        status = call_far(frame, 0x0A46u, 0x0B25u);
        if (status != PR_U1C_0A09_RETURNED)
            return status;
    }
    (void)subtract_flags(cpu, ram[physical(cpu->ds, 0x6F7Fu)], 0x11u, 0xFFu, 0x80u);
    if ((cpu->flags & 0x0040u) != 0u) {                                   /* 0A50 JNE */
        status = print_window(frame, 0x0A69u, 0x00u);
    } else {
        store_ds(frame, 0x5E25u, 0x11u);                                  /* 0A70 */
        store_ds(frame, 0x5E24u, 0x01u);
        status = print_window(frame, 0x0A91u, 0x01u);
    }
    if (status != PR_U1C_0A09_RETURNED)
        return status;
    store_ds(frame, 0x4A00u, 0x00u);                                      /* 0A96 */
    cpu->sp = cpu->bp;                                                    /* 0A9B */
    cpu->bp = word_at(ram, physical(cpu->ss, cpu->sp));
    cpu->sp = (uint16_t)(cpu->sp + 2u);
    at = physical(cpu->ss, cpu->sp);                                      /* 0A9E */
    cpu->ip = word_at(ram, at);
    cpu->cs = word_at(ram, (at + 2u) & MASK);
    cpu->sp = (uint16_t)(cpu->sp + 4u);
    return PR_U1C_0A09_RETURNED;
}

/* 00BA:1073's ordinary segment rule, the strictest among the callees. */
static int ordinary(uint16_t segment)
{
    return segment < 0x9000u || segment >= 0xB000u;
}

pr_u1c_0a09_status pr_u1c_print_0a09_bus_cpu(
    pr_bus *bus, size_t size, pr_u1c_0a09_cpu *cpu,
    const pr_u1c_0a09_limits *limits, pr_u1c_0a09_diagnostic *diagnostic)
{
    pr_u1c_0a09_diagnostic ignored;
    print_frame frame;

    if (!diagnostic)
        diagnostic = &ignored;
    *diagnostic = (pr_u1c_0a09_diagnostic){-1, -1};
    if (!bus || !bus->ram || !bus->ega || size != PR_RES_1037_RAM_SIZE || !cpu || !limits ||
        !limits->prompt_env || cpu->ip != 0x0A09u || cpu->sp < 0x0416u || cpu->sp > 0xFFFCu ||
        !ordinary(cpu->cs) || !ordinary(cpu->ds) || !ordinary(cpu->ss))
        return PR_U1C_0A09_ARGUMENT;
    frame = (print_frame){.bus=bus, .ram=bus->ram, .size=size, .cpu=cpu,
                          .limits=limits, .diagnostic=diagnostic};
    return run_print(&frame);
}
