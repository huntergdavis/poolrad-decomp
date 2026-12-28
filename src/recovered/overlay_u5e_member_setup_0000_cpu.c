/* SUPERSEDED for OVL_005E_0000 by src/game/combat/initialize_character_combat_runtime_fields.c; kept for its own tests and audits. */ /* GAME.OVR U5E [0000,0123); docs/re/U5E_MEMBER_SETUP_0000_CPU.md. */
#include "poolrad/recovered/overlay_u5e_member_setup_0000_cpu.h"
#include "poolrad/recovered/overlay_u5e_entry2_0123.h"
#include "poolrad/recovered/overlay_u5e_half_0e52.h"
#include "poolrad/recovered/overlay_u9e_entry8_fullstate_compose_0de3.h"
#include "poolrad/recovered/overlay_u9e_sidecar_groups_02fa_cpu.h"
#include "poolrad/recovered/resident_00ba_character_0bb8_cpu.h"

#include <string.h>

#define MASK (PR_U9E_0160_RAM_SIZE - 1u)

typedef struct {
    uint8_t *ram;
    size_t size;
    pr_u9e_0160_cpu *cpu;
    const pr_u5e_setup_io *io;
} setup_frame;

typedef struct {
    const pr_u5e_setup_io *io;
    pr_u5e_setup_status status;
} entry2_group;

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & MASK;
}

static uint16_t word_at(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8u));
}

static void put_word(uint8_t *ram, size_t at, uint16_t value)
{
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static size_t local(const pr_u9e_0160_cpu *cpu, int offset)
{
    return physical(cpu->ss, (uint16_t)(cpu->bp + offset));
}

static void load_far(const uint8_t *ram, pr_u9e_0160_cpu *cpu, size_t at)
{
    cpu->di = word_at(ram, at);
    cpu->es = word_at(ram, (at + 2u) & MASK);
}

static size_t field(const pr_u9e_0160_cpu *cpu, unsigned offset)
{
    return physical(cpu->es, (uint16_t)(cpu->di + offset));
}

static size_t member_field(setup_frame *frame, unsigned offset)
{
    load_far(frame->ram, frame->cpu, local(frame->cpu, 6));
    return field(frame->cpu, offset);
}

static size_t child_field(setup_frame *frame, unsigned offset)
{
    load_far(frame->ram, frame->cpu, local(frame->cpu, -5));
    return field(frame->cpu, offset);
}

static uint16_t subtract_flags(pr_u9e_0160_cpu *cpu, uint16_t left, uint16_t right,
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

static void compare_byte(pr_u9e_0160_cpu *cpu, uint8_t left, uint8_t right)
{
    (void)subtract_flags(cpu, left, right, 0xFFu, 0x80u);
}

static void set_al(pr_u9e_0160_cpu *cpu, uint8_t value)
{
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | value);
}

static uint16_t sign_extend_byte(uint8_t value)
{
    return (uint16_t)(value | ((value & 0x80u) != 0u ? 0xFF00u : 0u));
}

static void push_word(setup_frame *frame, uint16_t value)
{
    pr_u9e_0160_cpu *cpu = frame->cpu;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    put_word(frame->ram, physical(cpu->ss, cpu->sp), value);
}

static uint16_t pop_word(setup_frame *frame)
{
    pr_u9e_0160_cpu *cpu = frame->cpu;
    const uint16_t value = word_at(frame->ram, physical(cpu->ss, cpu->sp));

    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}

static void push_member(setup_frame *frame)
{
    push_word(frame, word_at(frame->ram, local(frame->cpu, 8)));
    push_word(frame, word_at(frame->ram, local(frame->cpu, 6)));
}

static int resolve_stub(const uint8_t *ram, uint16_t *segment, uint16_t offset,
                        uint16_t entry)
{
    const size_t at = physical(*segment, offset);

    if (ram[at] != 0xEAu || word_at(ram, (at + 1u) & MASK) != entry)
        return 0;
    *segment = word_at(ram, (at + 3u) & MASK);
    return 1;
}

static int enter_far(setup_frame *frame, uint16_t site, uint16_t target, uint16_t entry)
{
    pr_u9e_0160_cpu *cpu = frame->cpu;
    const size_t at = physical(cpu->cs, site);
    uint16_t segment;

    cpu->ip = site;
    if (frame->ram[at] != 0x9Au || word_at(frame->ram, (at + 1u) & MASK) != target)
        return 0;
    segment = word_at(frame->ram, (at + 3u) & MASK);
    if (entry != 0u && !resolve_stub(frame->ram, &segment, target, entry))
        return 0;

    push_word(frame, cpu->cs);
    push_word(frame, (uint16_t)(site + 5u));
    cpu->cs = segment;
    cpu->ip = entry != 0u ? entry : target;
    return 1;
}

static int enter_near(setup_frame *frame, uint16_t site, uint16_t target)
{
    pr_u9e_0160_cpu *cpu = frame->cpu;
    const uint16_t next = (uint16_t)(site + 3u);
    const size_t at = physical(cpu->cs, site);

    push_word(frame, cpu->cs);
    cpu->ip = site;
    if (frame->ram[at] != 0xE8u ||
        word_at(frame->ram, (at + 1u) & MASK) != (uint16_t)(target - next))
        return 0;
    push_word(frame, next);
    cpu->ip = target;
    return 1;
}

static pr_u5e_setup_status expected_return(const pr_u9e_0160_cpu *cpu,
                                           uint16_t segment, uint16_t offset)
{
    return cpu->cs == segment && cpu->ip == offset ? PR_U5E_SETUP_RETURNED : PR_U5E_SETUP_TRANSFER;
}

static pr_u5e_setup_status run_group(uint8_t *ram, size_t size, pr_u9e_0160_cpu *cpu,
                                     const pr_u5e_setup_io *io)
{
    const pr_u9e_0160_status status = pr_u9e_sidecar_groups_02fa_cpu(
        ram, size, cpu, io->sidecar_layout, io->sidecar_limits, NULL);

    switch (status) {
    case PR_U9E_0160_OK: return PR_U5E_SETUP_RETURNED;
    case PR_U9E_0160_CODE: return PR_U5E_SETUP_CODE;
    case PR_U9E_0160_TRANSFER: return PR_U5E_SETUP_TRANSFER;
    case PR_U9E_0160_PENDING: return PR_U5E_SETUP_PENDING;
    case PR_U9E_0160_LIMIT: return PR_U5E_SETUP_LIMIT;
    default: return PR_U5E_SETUP_CALLEE_STOP;
    }
}

static int entry2_group_call(void *context, uint8_t *ram, size_t size, pr_u5e_0123_cpu *cpu)
{
    entry2_group *group = context;
    pr_u9e_0160_cpu inner;
    uint16_t segment = cpu->cs;

    if (!resolve_stub(ram, &segment, cpu->ip, 0x02FAu)) {
        group->status = PR_U5E_SETUP_CODE;
        return 0;
    }
    _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (entry 2 group)");
    memcpy(&inner, cpu, sizeof inner);
    inner.cs = segment;
    inner.ip = 0x02FAu;
    group->status = run_group(ram, size, &inner, group->io);
    memcpy(cpu, &inner, sizeof inner);
    return group->status == PR_U5E_SETUP_RETURNED;
}

static pr_u5e_setup_status call_entry2(setup_frame *frame)
{
    pr_u9e_0160_cpu *cpu = frame->cpu;
    const uint16_t caller = cpu->cs;
    entry2_group group = {frame->io, PR_U5E_SETUP_RETURNED};
    pr_u5e_0123_io io = {
        word_at(frame->ram, physical(caller, 0x017Bu)), entry2_group_call, &group
    };
    pr_u5e_0123_cpu inner;
    pr_u5e_0123_status status;

    push_member(frame);
    if (!enter_near(frame, 0x010Eu, 0x0123u))
        return PR_U5E_SETUP_CODE;
    _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (entry 2)");
    memcpy(&inner, cpu, sizeof inner);
    status = pr_u5e_entry2_0123(frame->ram, frame->size, &inner, &io);
    memcpy(cpu, &inner, sizeof inner);
    if (group.status != PR_U5E_SETUP_RETURNED)
        return group.status;
    if (status == PR_U5E_0123_TRANSFER)
        return PR_U5E_SETUP_TRANSFER;
    if (status != PR_U5E_0123_RETURNED)
        return PR_U5E_SETUP_CALLEE_STOP;
    return expected_return(cpu, caller, 0x0111u);
}

static pr_u5e_setup_status call_half(setup_frame *frame)
{
    pr_u9e_0160_cpu *cpu = frame->cpu;
    const uint16_t caller = cpu->cs;
    pr_u5e_0e52_cpu inner;
    pr_u5e_0e52_status status;

    set_al(cpu, frame->ram[physical(cpu->ds, 0x681Au)]);
    push_word(frame, cpu->ax);
    if (!enter_near(frame, 0x0068u, 0x0E52u))
        return PR_U5E_SETUP_CODE;
    _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (half)");
    memcpy(&inner, cpu, sizeof inner);
    status = pr_u5e_half_0e52(frame->ram, frame->size, &inner);
    memcpy(cpu, &inner, sizeof inner);
    if (status != PR_U5E_0E52_OK)
        return PR_U5E_SETUP_CALLEE_STOP;
    return expected_return(cpu, caller, 0x006Bu);
}

static pr_u5e_setup_status call_modifier(setup_frame *frame)
{
    pr_u9e_0160_cpu *cpu = frame->cpu;
    const uint16_t caller = cpu->cs;
    size_t budget = frame->io->modifier_steps;
    pr_res00ba_cpu inner;
    pr_res00ba_status status;

    push_member(frame);
    if (!enter_far(frame, 0x0092u, 0x1168u, 0u))
        return PR_U5E_SETUP_CODE;
    _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (modifier)");
    memcpy(&inner, cpu, sizeof inner);
    status = pr_res00ba_helpers_cpu(frame->ram, frame->size, &inner, &budget);
    memcpy(cpu, &inner, sizeof inner);
    if (status == PR_RES00BA_LIMIT)
        return PR_U5E_SETUP_LIMIT;
    if (status != PR_RES00BA_OK)
        return PR_U5E_SETUP_CALLEE_STOP;
    return expected_return(cpu, caller, 0x0097u);
}

static pr_u5e_setup_status call_dice(setup_frame *frame)
{
    pr_u9e_0160_cpu *cpu = frame->cpu;
    const uint16_t caller = cpu->cs;
    pr_u9e_entry8_compose_cpu inner;
    pr_u9e_entry8_compose_status status;

    cpu->ax = sign_extend_byte((uint8_t)cpu->ax);
    push_word(frame, cpu->ax);
    set_al(cpu, 1u);
    push_word(frame, cpu->ax);
    set_al(cpu, 6u);
    push_word(frame, cpu->ax);
    if (!enter_far(frame, 0x009Fu, 0x0048u, 0x0DE3u))
        return PR_U5E_SETUP_CODE;
    _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (dice)");
    memcpy(&inner, cpu, sizeof inner);
    status = pr_u9e_entry8_fullstate_compose_0de3(
        frame->ram, frame->size, &inner, frame->io->dice_system_calls);
    memcpy(cpu, &inner, sizeof inner);
    if (status == PR_U9E_ENTRY8_COMPOSE_LIMIT)
        return PR_U5E_SETUP_LIMIT;
    if (status == PR_U9E_ENTRY8_COMPOSE_SYSTEM_TRANSFER ||
        status == PR_U9E_ENTRY8_COMPOSE_RETURN_TRANSFER)
        return PR_U5E_SETUP_TRANSFER;
    if (status != PR_U9E_ENTRY8_COMPOSE_RETURNED)
        return PR_U5E_SETUP_CALLEE_STOP;
    return expected_return(cpu, caller, 0x00A4u);
}

static pr_u5e_setup_status set_child_roll(setup_frame *frame)
{
    pr_u9e_0160_cpu *cpu = frame->cpu;
    uint8_t *ram = frame->ram;
    uint8_t value = ram[member_field(frame, 0x10Du)];
    pr_u5e_setup_status status;

    compare_byte(cpu, value, 0u);
    if (value == 0u) {
        ram[child_field(frame, 3u)] = 0u;
        return PR_U5E_SETUP_RETURNED;
    }
    status = call_modifier(frame);
    if (status != PR_U5E_SETUP_RETURNED)
        return status;
    status = call_dice(frame);
    if (status != PR_U5E_SETUP_RETURNED)
        return status;

    cpu->dx = pop_word(frame);
    cpu->ax = (uint16_t)((uint8_t)cpu->ax + cpu->dx);
    ram[child_field(frame, 3u)] = (uint8_t)cpu->ax;
    value = ram[child_field(frame, 3u)];
    if (value == 0u || (value & 0x80u) != 0u)
        ram[child_field(frame, 3u)] = 1u;

    value = ram[member_field(frame, 0x10Eu)];
    cpu->ax = (uint16_t)(sign_extend_byte(value) + 1u);
    load_far(ram, cpu, physical(cpu->ds, 0x49D6u));
    cpu->ax &= word_at(ram, field(cpu, 0x596u));
    if ((uint8_t)cpu->ax != 0u)
        ram[child_field(frame, 3u)] -= 6u;
    value = ram[child_field(frame, 3u)];
    compare_byte(cpu, value, 0u);
    if ((value & 0x80u) == 0u) {
        value = ram[child_field(frame, 3u)];
        compare_byte(cpu, value, 0x14u);
        if (value <= 0x14u)
            return PR_U5E_SETUP_RETURNED;
    }
    ram[child_field(frame, 3u)] = 0u;
    return PR_U5E_SETUP_RETURNED;
}

pr_u5e_setup_status pr_u5e_member_setup_0000_cpu(
    uint8_t *ram, size_t size, pr_u9e_0160_cpu *cpu, const pr_u5e_setup_io *io)
{
    setup_frame frame = {ram, size, cpu, io};
    pr_u5e_setup_status status;
    uint16_t caller;
    size_t at;

    if (!ram || size != PR_U9E_0160_RAM_SIZE || !cpu || !io || cpu->ip != 0u)
        return PR_U5E_SETUP_ARGUMENT;

    push_word(&frame, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = subtract_flags(cpu, cpu->sp, 6u, 0xFFFFu, 0x8000u);
    at = member_field(&frame, 0x108u);
    load_far(ram, cpu, at);
    put_word(ram, local(cpu, -5), cpu->di);
    put_word(ram, local(cpu, -3), cpu->es);
    ram[child_field(&frame, 0u)] = 0u;
    ram[child_field(&frame, 1u)] = 1u;
    ram[child_field(&frame, 2u)] = 1u;
    ram[child_field(&frame, 8u)] = 0u;
    ram[child_field(&frame, 4u)] = 2u;

    caller = cpu->cs;
    push_member(&frame);
    if (!enter_near(&frame, 0x0042u, 0x0D23u))
        return PR_U5E_SETUP_CODE;
    if (!io->prepare_member || io->prepare_member(io->context, ram, size, cpu))
        return PR_U5E_SETUP_HOST_STOP;
    status = expected_return(cpu, caller, 0x0045u);
    if (status != PR_U5E_SETUP_RETURNED)
        return status;

    set_al(cpu, ram[member_field(&frame, 0xA2u)]);
    ram[physical(cpu->ds, 0x681Au)] = (uint8_t)cpu->ax;
    ram[physical(cpu->ds, 0x681Du)] = 0u;
    set_al(cpu, 0x12u);
    push_word(&frame, cpu->ax);
    push_member(&frame);
    if (!enter_far(&frame, 0x005Eu, 0x002Fu, 0x02FAu))
        return PR_U5E_SETUP_CODE;
    status = run_group(ram, size, cpu, io);
    if (status != PR_U5E_SETUP_RETURNED)
        return status;
    status = expected_return(cpu, caller, 0x0063u);
    if (status != PR_U5E_SETUP_RETURNED)
        return status;
    status = call_half(&frame);
    if (status != PR_U5E_SETUP_RETURNED)
        return status;
    ram[member_field(&frame, 0x114u)] = (uint8_t)cpu->ax;
    set_al(cpu, ram[member_field(&frame, 0x6Bu)]);
    ram[child_field(&frame, 5u)] = (uint8_t)cpu->ax;
    status = set_child_roll(&frame);
    if (status != PR_U5E_SETUP_RETURNED)
        return status;
    status = call_entry2(&frame);
    if (status != PR_U5E_SETUP_RETURNED)
        return status;
    at = member_field(&frame, 0x108u);
    load_far(ram, cpu, at);
    ram[field(cpu, 6u)] = (uint8_t)cpu->ax;

    cpu->sp = cpu->bp;
    cpu->bp = pop_word(&frame);
    at = physical(cpu->ss, cpu->sp);
    cpu->ip = word_at(ram, at);
    cpu->cs = word_at(ram, (at + 2u) & MASK);
    cpu->sp = (uint16_t)(cpu->sp + 8u);
    return PR_U5E_SETUP_RETURNED;
}
