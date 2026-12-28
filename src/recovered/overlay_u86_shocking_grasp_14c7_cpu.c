/* SUPERSEDED for OVL_0086_14C7 by src/game/spells/shocking_grasp_spell_wrapper.c; kept for its own tests and audits. */ /* GAME.OVR U86 [14C7,150E); docs/re/U86_SHOCKING_GRASP_14C7_CPU.md. */
#include "poolrad/recovered/overlay_u86_shocking_grasp_14c7_cpu.h"
#include "poolrad/recovered/resident_00ba_class_value_26c2_cpu.h"
#include "poolrad/recovered/system_string_leaves_cpu.h"

#include "overlay_loaded_stubs.h"

#include <string.h>

#define MASK (PR_RES_26C2_RAM_SIZE - 1u)

typedef struct {
    uint8_t *ram;
    size_t size;
    pr_u86_14c7_cpu *cpu;
    unsigned max_system_calls;
} grasp_frame;

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & MASK;
}

static uint16_t word_at(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8u));
}

static uint16_t subtract_flags(pr_u86_14c7_cpu *cpu, uint16_t left, uint16_t right,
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

static uint16_t add_flags(pr_u86_14c7_cpu *cpu, uint16_t left, uint16_t right)
{
    const uint32_t wide = (uint32_t)left + right;
    const uint16_t result = (uint16_t)wide;

    (void)subtract_flags(cpu, result, 0u, 0xFFFFu, 0x8000u);
    if (wide > 0xFFFFu) cpu->flags |= 0x0001u;
    if (((left ^ right ^ result) & 0x10u) != 0u) cpu->flags |= 0x0010u;
    if (((left ^ result) & (right ^ result) & 0x8000u) != 0u) cpu->flags |= 0x0800u;
    return result;
}

static void push_word(grasp_frame *frame, uint16_t value)
{
    pr_u86_14c7_cpu *cpu = frame->cpu;
    size_t at;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    frame->ram[at] = (uint8_t)value;
    frame->ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static uint16_t pop_word(grasp_frame *frame)
{
    pr_u86_14c7_cpu *cpu = frame->cpu;
    const uint16_t value = word_at(frame->ram, physical(cpu->ss, cpu->sp));

    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}

static void push_byte(grasp_frame *frame, uint8_t value)
{
    pr_u86_14c7_cpu *cpu = frame->cpu;

    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | value);
    push_word(frame, cpu->ax);
}

static pr_u86_14c7_status class_value(grasp_frame *frame)
{
    pr_res_26c2_cpu inner;
    pr_res_26c2_status status;

    _Static_assert(sizeof(inner) == sizeof(*frame->cpu), "CPU layout (class value)");
    memcpy(&inner, frame->cpu, sizeof inner);
    status = pr_res_00ba_26c2_cpu(frame->ram, frame->size, &inner);
    memcpy(frame->cpu, &inner, sizeof inner);
    return status == PR_RES_26C2_OK ? PR_U86_14C7_RETURNED : PR_U86_14C7_CALLEE_STOP;
}

static pr_u86_14c7_status roll_dice(grasp_frame *frame, uint16_t caller, uint16_t site)
{
    pr_u86_14c7_cpu *cpu = frame->cpu;
    pr_roll_chain_diagnostic diagnostic = {-1, -1};
    pr_roll_chain_status status;
    uint16_t callee_cs;

    if (!pr_overlay_stub_target(frame->ram, caller, site, 0x004Du, 0x0E2Eu, &callee_cs))
        return PR_U86_14C7_PENDING_DISPATCH;
    cpu->cs = callee_cs;
    cpu->ip = 0x0E2Eu;
    status = pr_u9e_roll_latch_0e2e_cpu(frame->ram, frame->size, cpu,
                                       frame->max_system_calls, &diagnostic);
    if (status == PR_ROLL_CHAIN_CODE)
        return PR_U86_14C7_CODE;
    if (status == PR_ROLL_CHAIN_TRANSFER ||
        diagnostic.dice_status == PR_U9E_ENTRY8_COMPOSE_SYSTEM_TRANSFER ||
        diagnostic.dice_status == PR_U9E_ENTRY8_COMPOSE_RETURN_TRANSFER)
        return PR_U86_14C7_TRANSFER;
    if (diagnostic.dice_status == PR_U9E_ENTRY8_COMPOSE_LIMIT)
        return PR_U86_14C7_LIMIT;
    return status == PR_ROLL_CHAIN_RETURNED ? PR_U86_14C7_RETURNED : PR_U86_14C7_CALLEE_STOP;
}

static pr_u86_14c7_status load_message(grasp_frame *frame)
{
    pr_system_leaf_cpu inner;
    pr_system_leaf_status status;

    _Static_assert(sizeof(inner) == sizeof(*frame->cpu), "CPU layout (StrLoad)");
    memcpy(&inner, frame->cpu, sizeof inner);
    status = pr_system_strload_0b0b(frame->ram, frame->size, &inner);
    memcpy(frame->cpu, &inner, sizeof inner);
    return status == PR_SYSTEM_LEAF_RETURNED ? PR_U86_14C7_RETURNED : PR_U86_14C7_CALLEE_STOP;
}

static pr_u86_14c7_status call_far(grasp_frame *frame, uint16_t site, uint16_t target)
{
    pr_u86_14c7_cpu *cpu = frame->cpu;
    const uint16_t caller = cpu->cs;
    const uint16_t next = (uint16_t)(site + 5u);
    const size_t at = physical(caller, site);
    pr_u86_14c7_status status;
    uint16_t segment;

    cpu->ip = site;
    if (frame->ram[at] != 0x9Au || word_at(frame->ram, (at + 1u) & MASK) != target)
        return PR_U86_14C7_CODE;
    segment = word_at(frame->ram, (at + 3u) & MASK);
    push_word(frame, caller);
    push_word(frame, next);
    cpu->cs = segment;
    cpu->ip = target;
    if (target == 0x26C2u)
        status = class_value(frame);
    else if (target == 0x004Du)
        status = roll_dice(frame, caller, site);
    else
        status = load_message(frame);

    if (status != PR_U86_14C7_RETURNED)
        return status;
    return cpu->cs == caller && cpu->ip == next ? PR_U86_14C7_RETURNED : PR_U86_14C7_TRANSFER;
}

static pr_u86_14c7_status apply_to_targets(grasp_frame *frame, pr_u86_14c7_host host, void *context)
{
    pr_u86_14c7_cpu *cpu = frame->cpu;
    const uint16_t caller = cpu->cs;
    const size_t at = physical(caller, 0x1507u);

    push_word(frame, caller);
    cpu->ip = 0x1507u;
    if (frame->ram[at] != 0xE8u || word_at(frame->ram, (at + 1u) & MASK) != 0xF3B9u)
        return PR_U86_14C7_CODE;
    push_word(frame, 0x150Au);
    cpu->ip = 0x08C3u;
    if (!host || host(context, frame->ram, frame->size, cpu))
        return PR_U86_14C7_HOST_STOP;
    return cpu->cs == caller && cpu->ip == 0x150Au ? PR_U86_14C7_RETURNED : PR_U86_14C7_TRANSFER;
}

pr_u86_14c7_status pr_u86_shocking_grasp_14c7_cpu(
    uint8_t *ram, size_t ram_size, pr_u86_14c7_cpu *cpu, unsigned max_system_calls,
    pr_u86_14c7_host host, void *context)
{
    grasp_frame frame = {ram, ram_size, cpu, max_system_calls};
    pr_u86_14c7_status status;
    uint16_t ret_ip, ret_cs;

    if (!ram || ram_size != PR_RES_26C2_RAM_SIZE || !cpu ||
        cpu->ip != 0x14C7u || cpu->sp < 0x0034u || cpu->sp > 0xFFFCu)
        return PR_U86_14C7_ARGUMENT;

    push_word(&frame, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = subtract_flags(cpu, cpu->sp, 2u, 0xFFFFu, 0x8000u);
    push_byte(&frame, ram[physical(cpu->ds, 0x681Bu)]);
    push_byte(&frame, 0);
    push_byte(&frame, 0);
    push_byte(&frame, ram[physical(cpu->ds, 0x681Bu)]);
    status = call_far(&frame, 0x14DBu, 0x26C2u);
    if (status != PR_U86_14C7_RETURNED)
        return status;

    cpu->ax &= 0xFFu;
    (void)subtract_flags(cpu, 0u, 0u, 0xFFu, 0x80u);
    push_word(&frame, cpu->ax);
    push_byte(&frame, 1);
    push_byte(&frame, 8);
    status = call_far(&frame, 0x14E9u, 0x004Du);
    if (status != PR_U86_14C7_RETURNED)
        return status;

    cpu->ax &= 0xFFu;
    cpu->dx = pop_word(&frame);
    cpu->ax = add_flags(cpu, cpu->ax, cpu->dx);
    push_word(&frame, cpu->ax);
    push_byte(&frame, 0x0Cu);
    cpu->di = (uint16_t)(cpu->bp - 1u);
    push_word(&frame, cpu->ss);
    push_word(&frame, cpu->di);
    cpu->di = 0x14C6u;
    push_word(&frame, cpu->cs);
    push_word(&frame, cpu->di);
    status = call_far(&frame, 0x1501u, 0x0B0Bu);
    if (status != PR_U86_14C7_RETURNED)
        return status;
    status = apply_to_targets(&frame, host, context);
    if (status != PR_U86_14C7_RETURNED)
        return status;

    cpu->sp = cpu->bp;
    cpu->bp = pop_word(&frame);
    ret_ip = pop_word(&frame);
    ret_cs = pop_word(&frame);
    cpu->ip = ret_ip;
    cpu->cs = ret_cs;
    return PR_U86_14C7_RETURNED;
}
