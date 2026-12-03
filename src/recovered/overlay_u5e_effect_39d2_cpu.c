/* GAME.OVR U5E [39D2,3A86); docs/re/U5E_EFFECT_39D2_CPU.md. */
#include "poolrad/recovered/overlay_u5e_effect_39d2_cpu.h"
#include "poolrad/recovered/system_string_leaves_cpu.h"

#include <string.h>

#define MASK (PR_RES_2637_RAM_SIZE - 1u)

typedef struct {
    uint8_t *ram;
    size_t size;
    pr_res_2637_cpu *cpu;
    pr_u5e_39d2_host host;
    void *context;
} effect_frame;

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & MASK;
}

static uint16_t word_at(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8u));
}

static size_t local(const pr_res_2637_cpu *cpu, int offset)
{
    return physical(cpu->ss, (uint16_t)(cpu->bp + offset));
}

static size_t field(const pr_res_2637_cpu *cpu, unsigned offset)
{
    return physical(cpu->es, (uint16_t)(cpu->di + offset));
}

static void load_far(effect_frame *frame, size_t at)
{
    frame->cpu->di = word_at(frame->ram, at);
    frame->cpu->es = word_at(frame->ram, (at + 2u) & MASK);
}

static uint16_t subtract_flags(pr_res_2637_cpu *cpu, uint16_t left, uint16_t right,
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

static void push_word(effect_frame *frame, uint16_t value)
{
    pr_res_2637_cpu *cpu = frame->cpu;
    size_t at;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    frame->ram[at] = (uint8_t)value;
    frame->ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static void push_byte(effect_frame *frame, uint8_t value)
{
    frame->cpu->ax = (uint16_t)((frame->cpu->ax & 0xFF00u) | value);
    push_word(frame, frame->cpu->ax);
}

static void push_actor(effect_frame *frame)
{
    push_word(frame, word_at(frame->ram, local(frame->cpu, 14)));
    push_word(frame, word_at(frame->ram, local(frame->cpu, 12)));
}

static void load_actor_child(effect_frame *frame)
{
    load_far(frame, local(frame->cpu, 12));
    load_far(frame, field(frame->cpu, 0x108u));
}

static pr_u5e_39d2_status check_return(const pr_res_2637_cpu *cpu, uint16_t cs, uint16_t ip)
{
    return cpu->cs == cs && cpu->ip == ip ? PR_U5E_39D2_RETURNED : PR_U5E_39D2_TRANSFER;
}

static pr_u5e_39d2_status call_far(effect_frame *frame, uint16_t site, uint16_t target)
{
    pr_res_2637_cpu *cpu = frame->cpu;
    const uint16_t caller = cpu->cs;
    const uint16_t next = (uint16_t)(site + 5u);
    const size_t at = physical(caller, site);
    uint16_t segment;

    cpu->ip = site;
    if (frame->ram[at] != 0x9Au || word_at(frame->ram, (at + 1u) & MASK) != target)
        return PR_U5E_39D2_CODE;
    segment = word_at(frame->ram, (at + 3u) & MASK);

    push_word(frame, caller);
    push_word(frame, next);
    cpu->cs = segment;
    cpu->ip = target;

    if (target == 0x0B0Bu) {
        pr_system_leaf_cpu inner;
        pr_system_leaf_status status;

        _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (StrLoad)");
        memcpy(&inner, cpu, sizeof inner);
        status = pr_system_strload_0b0b(frame->ram, frame->size, &inner);
        memcpy(cpu, &inner, sizeof inner);
        if (status != PR_SYSTEM_LEAF_RETURNED)
            return PR_U5E_39D2_CALLEE_STOP;
    } else if (target == 0x2637u) {
        if (pr_res_00ba_target_reset_2637_cpu(frame->ram, frame->size, cpu) != PR_RES_2637_OK)
            return PR_U5E_39D2_CALLEE_STOP;
    } else if (!frame->host || frame->host(frame->context, site, frame->ram, frame->size, cpu)) {
        return PR_U5E_39D2_HOST_STOP;
    }

    return check_return(cpu, caller, next);
}

static pr_u5e_39d2_status call_attack(effect_frame *frame)
{
    pr_res_2637_cpu *cpu = frame->cpu;
    const uint16_t caller = cpu->cs;
    const size_t site = physical(caller, 0x3A6Fu);

    push_actor(frame);
    load_actor_child(frame);
    push_word(frame, word_at(frame->ram, field(cpu, 12u)));
    push_word(frame, word_at(frame->ram, field(cpu, 10u)));
    push_byte(frame, 0u);
    cpu->ax = 0u;
    cpu->dx = 0u;
    (void)subtract_flags(cpu, 0u, 0u, 0xFFu, 0x80u);
    push_word(frame, cpu->dx);
    push_word(frame, cpu->ax);
    cpu->di = (uint16_t)(cpu->bp - 1u);
    push_word(frame, cpu->ss);
    push_word(frame, cpu->di);
    push_word(frame, caller);

    cpu->ip = 0x3A6Fu;
    if (frame->ram[site] != 0xE8u ||
        word_at(frame->ram, (site + 1u) & MASK) != (uint16_t)(0x1884u - 0x3A72u))
        return PR_U5E_39D2_CODE;
    push_word(frame, 0x3A72u);
    cpu->ip = 0x1884u;
    if (!frame->host || frame->host(frame->context, 0x3A6Fu, frame->ram, frame->size, cpu))
        return PR_U5E_39D2_HOST_STOP;
    return check_return(cpu, caller, 0x3A72u);
}

static pr_u5e_39d2_status apply_effect(effect_frame *frame)
{
    static const struct { uint16_t offset; uint8_t value; } changes[] = {
        {0x114u, 2u}, {0x116u, 2u}, {0x118u, 4u}, {0x113u, 0u}
    };
    pr_res_2637_cpu *cpu = frame->cpu;
    pr_u5e_39d2_status status;

    load_actor_child(frame);
    frame->ram[field(cpu, 4u)] = 2u;
    for (size_t i = 0; i < sizeof(changes) / sizeof(changes[0]); ++i) {
        load_far(frame, local(cpu, 12));
        frame->ram[field(cpu, changes[i].offset)] = changes[i].value;
    }

    push_actor(frame);
    cpu->di = (uint16_t)(cpu->bp - 10u);
    push_word(frame, cpu->ss);
    push_word(frame, cpu->di);
    cpu->di = 0x39C9u;
    push_word(frame, cpu->cs);
    push_word(frame, cpu->di);
    status = call_far(frame, 0x3A3Au, 0x0B0Bu);
    if (status != PR_U5E_39D2_RETURNED)
        return status;

    push_byte(frame, 0x0Au);
    push_byte(frame, 1u);
    status = call_far(frame, 0x3A45u, 0x16ECu);
    if (status != PR_U5E_39D2_RETURNED)
        return status;

    status = call_attack(frame);
    if (status != PR_U5E_39D2_RETURNED)
        return status;
    push_actor(frame);
    status = call_far(frame, 0x3A78u, 0x2637u);
    if (status != PR_U5E_39D2_RETURNED)
        return status;
    frame->ram[local(cpu, -1)] = (uint8_t)cpu->ax;
    return PR_U5E_39D2_RETURNED;
}

pr_u5e_39d2_status pr_u5e_effect_39d2_cpu(
    uint8_t *ram, size_t size, pr_res_2637_cpu *cpu, pr_u5e_39d2_host host, void *context)
{
    effect_frame frame = {ram, size, cpu, host, context};
    pr_u5e_39d2_status status;
    size_t at;

    if (!ram || size != PR_RES_2637_RAM_SIZE || !cpu || cpu->ip != 0x39D2u)
        return PR_U5E_39D2_ARGUMENT;

    push_word(&frame, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->sp - 10u);
    if (subtract_flags(cpu, ram[physical(cpu->ds, 0x6823u)], 2u, 0xFFu, 0x80u) == 0u) {
        load_actor_child(&frame);
        load_far(&frame, field(cpu, 10u));
        if (subtract_flags(cpu, ram[field(cpu, 0x10Du)], 0u, 0xFFu, 0x80u) != 0u) {
            status = apply_effect(&frame);
            if (status != PR_U5E_39D2_RETURNED)
                return status;
        }
    }

    cpu->sp = cpu->bp;
    cpu->bp = word_at(ram, physical(cpu->ss, cpu->sp));
    cpu->sp = (uint16_t)(cpu->sp + 2u);
    at = physical(cpu->ss, cpu->sp);
    cpu->ip = word_at(ram, at);
    cpu->cs = word_at(ram, (at + 2u) & MASK);
    cpu->sp = (uint16_t)(cpu->sp + 14u);
    return PR_U5E_39D2_RETURNED;
}
