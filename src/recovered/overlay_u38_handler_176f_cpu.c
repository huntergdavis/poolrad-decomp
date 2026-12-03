/* GAME.OVR U38 [176F,18B5), [1A19,1A4C), [1A4C,1A7F), and [1AAA,1B91).
 * Evidence: docs/re/U38_HANDLER_176F_CPU.md, docs/re/U38_HANDLER_1A19_CPU.md,
 * docs/re/U38_HANDLER_1A4C_CPU.md, and docs/re/U38_HANDLER_1AAA_CPU.md. */
#include "poolrad/recovered/overlay_u38_handler_176f_cpu.h"

#include "poolrad/recovered/overlay_u9e_entry9_roll_latch_0e2e.h"
#include "poolrad/recovered/resident_00ba_target_reset_2637_cpu.h"
#include "poolrad/recovered/resident_00ba_zero_test_23b7_cpu.h"
#include "poolrad/recovered/system_string_leaves_cpu.h"

#include <string.h>

#define RAM_MASK (PR_U38_001F_RAM_SIZE - 1u)
#define ARITH_FLAGS 0x08D5u

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & RAM_MASK;
}

static uint16_t read_word(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & RAM_MASK] << 8u));
}

static void write_word(uint8_t *ram, size_t at, uint16_t value)
{
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & RAM_MASK] = (uint8_t)(value >> 8u);
}

static void push16(uint8_t *ram, pr_u38_001f_cpu *cpu, uint16_t value)
{
    cpu->sp = (uint16_t)(cpu->sp - 2u);
    write_word(ram, physical(cpu->ss, cpu->sp), value);
}

static uint16_t pop16(const uint8_t *ram, pr_u38_001f_cpu *cpu)
{
    uint16_t value = read_word(ram, physical(cpu->ss, cpu->sp));
    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}

static size_t frame(const pr_u38_001f_cpu *cpu, int offset)
{
    return physical(cpu->ss, (uint16_t)(cpu->bp + offset));
}

static void load_far(const uint8_t *ram, pr_u38_001f_cpu *cpu, size_t at)
{
    cpu->di = read_word(ram, at);
    cpu->es = read_word(ram, (at + 2u) & RAM_MASK);
}

static size_t field(const pr_u38_001f_cpu *cpu, uint16_t offset)
{
    return physical(cpu->es, (uint16_t)(cpu->di + offset));
}

static void push_record(uint8_t *ram, pr_u38_001f_cpu *cpu, int offset)
{
    push16(ram, cpu, read_word(ram, frame(cpu, offset + 2)));
    push16(ram, cpu, read_word(ram, frame(cpu, offset)));
}

static void push_target(uint8_t *ram, pr_u38_001f_cpu *cpu)
{
    push16(ram, cpu, read_word(ram, physical(cpu->ds, 0x6828u)));
    push16(ram, cpu, read_word(ram, physical(cpu->ds, 0x6826u)));
}

static void push_al(uint8_t *ram, pr_u38_001f_cpu *cpu, uint8_t value)
{
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | value);
    push16(ram, cpu, cpu->ax);
}

static uint16_t subtract_flags(pr_u38_001f_cpu *cpu, uint16_t left,
                               uint16_t right, uint16_t mask, uint16_t sign)
{
    uint16_t result = (uint16_t)((left - right) & mask);
    uint16_t flags = (uint16_t)(cpu->flags & ~ARITH_FLAGS);
    uint8_t parity = (uint8_t)result;

    parity ^= (uint8_t)(parity >> 4u);
    parity ^= (uint8_t)(parity >> 2u);
    parity ^= (uint8_t)(parity >> 1u);
    if ((parity & 1u) == 0u)
        flags |= 0x0004u;
    if (left < right)
        flags |= 0x0001u;
    if (((left ^ right ^ result) & 0x0010u) != 0u)
        flags |= 0x0010u;
    if (result == 0u)
        flags |= 0x0040u;
    if ((result & sign) != 0u)
        flags |= 0x0080u;
    if (((left ^ right) & (left ^ result) & sign) != 0u)
        flags |= 0x0800u;
    cpu->flags = flags;
    return result;
}

static int both_marked(const uint8_t *ram, pr_u38_001f_cpu *cpu)
{
    load_far(ram, cpu, frame(cpu, 0x0C));
    if (subtract_flags(cpu, ram[field(cpu, 0x010Du)], 0u, 0xFFu, 0x80u) == 0u)
        return 0;
    load_far(ram, cpu, physical(cpu->ds, 0x6826u));
    return subtract_flags(cpu, ram[field(cpu, 0x010Du)], 0u, 0xFFu, 0x80u) != 0u;
}

static void enter_call(uint8_t *ram, pr_u38_001f_cpu *cpu,
                       uint16_t site, uint16_t target_ip)
{
    uint16_t target_cs = read_word(ram, physical(cpu->cs, (uint16_t)(site + 3u)));
    push16(ram, cpu, cpu->cs);
    push16(ram, cpu, (uint16_t)(site + 5u));
    cpu->cs = target_cs;
    cpu->ip = target_ip;
}

static pr_u38_176f_status check_return(const pr_u38_001f_cpu *cpu, int stopped,
                                       uint16_t caller_cs, uint16_t site)
{
    if (stopped)
        return PR_U38_176F_CALLEE_STOP;
    if (cpu->cs != caller_cs || cpu->ip != (uint16_t)(site + 5u))
        return PR_U38_176F_TRANSFER;
    return PR_U38_176F_RETURNED;
}

static pr_u38_176f_status call_host(uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
                                   pr_u38_176f_call call, void *context,
                                   uint16_t site, uint16_t target_ip)
{
    uint16_t caller_cs = cpu->cs;
    enter_call(ram, cpu, site, target_ip);
    return check_return(cpu, !call || call(context, site, ram, size, cpu),
                        caller_cs, site);
}

static void push_remove_item(uint8_t *ram, pr_u38_001f_cpu *cpu)
{
    push_record(ram, cpu, 0x0C);
    push_al(ram, cpu, 0x4Bu);
    push_record(ram, cpu, 8);
}

static pr_u38_176f_status load_window_string(uint8_t *ram, size_t size,
                                            pr_u38_001f_cpu *cpu)
{
    uint16_t caller_cs = cpu->cs;
    pr_system_leaf_cpu load;
    pr_system_leaf_status result;

    push_record(ram, cpu, 0x0C);
    cpu->di = (uint16_t)(cpu->bp - 0x13u);
    push16(ram, cpu, cpu->ss);
    push16(ram, cpu, cpu->di);
    cpu->di = 0x175Eu;
    push16(ram, cpu, cpu->cs);
    push16(ram, cpu, cpu->di);
    enter_call(ram, cpu, 0x181Fu, 0x0B0Bu);
    _Static_assert(sizeof(load) == sizeof(*cpu), "CPU layout (SYSTEM StrLoad)");
    memcpy(&load, cpu, sizeof load);
    result = pr_system_strload_0b0b(ram, size, &load);
    memcpy(cpu, &load, sizeof load);
    return check_return(cpu, result != PR_SYSTEM_LEAF_RETURNED, caller_cs, 0x181Fu);
}

static pr_u38_176f_status reset_target(uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu)
{
    uint16_t caller_cs = cpu->cs;
    pr_res_2637_cpu reset;
    pr_res_2637_status result;

    push_record(ram, cpu, 0x0C);
    enter_call(ram, cpu, 0x185Fu, 0x2637u);
    _Static_assert(sizeof(reset) == sizeof(*cpu), "CPU layout (resident target reset)");
    memcpy(&reset, cpu, sizeof reset);
    result = pr_res_00ba_target_reset_2637_cpu(ram, size, &reset);
    memcpy(cpu, &reset, sizeof reset);
    return check_return(cpu, result != PR_RES_2637_OK, caller_cs, 0x185Fu);
}

pr_u38_176f_status pr_u38_handler_176f_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
    pr_u38_176f_call call, void *context)
{
    pr_u38_176f_status status;
    size_t item_charge;

    if (!ram || size != PR_U38_001F_RAM_SIZE || !cpu || cpu->ip != 0x176Fu)
        return PR_U38_176F_ARGUMENT;

    push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->sp - 0x14u);
    load_far(ram, cpu, frame(cpu, 8));
    cpu->di = (uint16_t)(4u * ram[field(cpu, 3u)]);
    cpu->ax = read_word(ram, physical(cpu->ds, (uint16_t)(cpu->di + 0x65B9u)));
    cpu->dx = read_word(ram, physical(cpu->ds, (uint16_t)(cpu->di + 0x65BBu)));
    write_word(ram, physical(cpu->ds, 0x6826u), cpu->ax);
    write_word(ram, physical(cpu->ds, 0x6828u), cpu->dx);
    /* The first CMP replaces arithmetic flags from the prologue. */
    if (subtract_flags(cpu, ram[frame(cpu, 6)], 0u, 0xFFu, 0x80u) != 0u ||
        !both_marked(ram, cpu)) {
        push_target(ram, cpu);
        push_al(ram, cpu, 0x3Au);
        cpu->ax = 0u;
        cpu->dx = 0u;
        cpu->flags = (uint16_t)((cpu->flags & ~ARITH_FLAGS) | 0x0044u);
        push16(ram, cpu, cpu->dx);
        push16(ram, cpu, cpu->ax);
        status = call_host(ram, size, cpu, call, context, 0x17C1u, 0x002Au);
        if (status != PR_U38_176F_RETURNED)
            return status;
        if (subtract_flags(cpu, ram[frame(cpu, 6)], 0u, 0xFFu, 0x80u) == 0u) {
            load_far(ram, cpu, frame(cpu, 8));
            ram[field(cpu, 4u)] = 0u;
            push_remove_item(ram, cpu);
            status = call_host(ram, size, cpu, call, context, 0x17E3u, 0x002Au);
            if (status != PR_U38_176F_RETURNED)
                return status;
        }
        if (both_marked(ram, cpu)) {
            load_far(ram, cpu, frame(cpu, 0x0C));
            load_far(ram, cpu, field(cpu, 0x0108u));
            ram[field(cpu, 0x10u)] = 1u;
        }
        goto finish;
    }

    status = load_window_string(ram, size, cpu);
    if (status != PR_U38_176F_RETURNED)
        return status;
    push_al(ram, cpu, 0x0Au);
    push_al(ram, cpu, 1u);
    status = call_host(ram, size, cpu, call, context, 0x182Au, 0x16ECu);
    if (status != PR_U38_176F_RETURNED)
        return status;

    push_al(ram, cpu, 1u);
    push_al(ram, cpu, 4u);
    status = call_host(ram, size, cpu, call, context, 0x1835u, 0x004Du);
    if (status != PR_U38_176F_RETURNED)
        return status;
    ram[frame(cpu, -2)] = (uint8_t)cpu->ax;
    ram[physical(cpu->ds, 0x6819u)] = 0u;
    push_target(ram, cpu);
    push_al(ram, cpu, ram[frame(cpu, -2)]);
    push_al(ram, cpu, 0u);
    push_al(ram, cpu, 0u);
    status = call_host(ram, size, cpu, call, context, 0x1854u, 0x007Fu);
    if (status != PR_U38_176F_RETURNED)
        return status;

    status = reset_target(ram, size, cpu);
    if (status != PR_U38_176F_RETURNED)
        return status;
    ram[frame(cpu, -1)] = (uint8_t)cpu->ax;
    load_far(ram, cpu, physical(cpu->ds, 0x6826u));
    if (subtract_flags(cpu, ram[field(cpu, 0x010Du)], 0u, 0xFFu, 0x80u) != 0u) {
        cpu->dx = ram[frame(cpu, -2)];
        load_far(ram, cpu, frame(cpu, 8));
        cpu->ax = (uint16_t)(read_word(ram, field(cpu, 1u)) >> 4u);
        cpu->cx = (uint16_t)((cpu->cx & 0xFF00u) | 4u);
        (void)subtract_flags(cpu, cpu->ax, cpu->dx, 0xFFFFu, 0x8000u);
        if (cpu->ax > cpu->dx) {
            cpu->ax = (uint16_t)(ram[frame(cpu, -2)] << 4u);
            load_far(ram, cpu, frame(cpu, 8));
            item_charge = field(cpu, 1u);
            write_word(ram, item_charge,
                       subtract_flags(cpu, read_word(ram, item_charge), cpu->ax,
                                      0xFFFFu, 0x8000u));
            goto finish;
        }
    }
    push_remove_item(ram, cpu);
    status = call_host(ram, size, cpu, call, context, 0x18AAu, 0x002Au);
    if (status != PR_U38_176F_RETURNED)
        return status;

finish:
    cpu->sp = cpu->bp;
    cpu->bp = pop16(ram, cpu);
    cpu->ip = pop16(ram, cpu);
    cpu->cs = pop16(ram, cpu);
    cpu->sp = (uint16_t)(cpu->sp + 10u);
    return PR_U38_176F_RETURNED;
}

static pr_u38_176f_status roll_effect(uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
                                      unsigned max_system_calls, uint16_t call_site)
{
    const uint16_t caller_cs = cpu->cs;
    const size_t site = physical(caller_cs, call_site);
    size_t stub;
    pr_roll_chain_cpu inner;
    pr_roll_chain_status status;

    cpu->ip = call_site;
    if (ram[site] != 0x9Au || read_word(ram, (site + 1u) & RAM_MASK) != 0x004Du)
        return PR_U38_176F_CODE;
    stub = physical(read_word(ram, (site + 3u) & RAM_MASK), 0x004Du);
    if (ram[stub] != 0xEAu || read_word(ram, (stub + 1u) & RAM_MASK) != 0x0E2Eu)
        return PR_U38_176F_CODE;

    push16(ram, cpu, caller_cs);
    push16(ram, cpu, (uint16_t)(call_site + 5u));
    cpu->cs = read_word(ram, (stub + 3u) & RAM_MASK);
    cpu->ip = 0x0E2Eu;
    _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (roll latch)");
    memcpy(&inner, cpu, sizeof inner);
    status = pr_u9e_roll_latch_0e2e_cpu(ram, size, &inner, max_system_calls, NULL);
    memcpy(cpu, &inner, sizeof inner);
    if (status == PR_ROLL_CHAIN_TRANSFER)
        return PR_U38_176F_TRANSFER;
    return check_return(cpu, status != PR_ROLL_CHAIN_RETURNED, caller_cs, call_site);
}

typedef struct {
    uint16_t entry;
    uint8_t effect_state;
    uint8_t dice_count;
    uint8_t dice_sides;
} roll_effect_entry;

/* These two original bodies differ only in the state, count and sides. */
static pr_u38_176f_status run_roll_and_effect(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
    unsigned max_system_calls, pr_u38_176f_call effect, void *context,
    const roll_effect_entry *body)
{
    pr_u38_176f_status status;

    if (!ram || size != PR_U38_001F_RAM_SIZE || !cpu || cpu->ip != body->entry ||
        cpu->sp < 0x40u || cpu->sp > 0xFFF2u)
        return PR_U38_176F_ARGUMENT;

    push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    ram[physical(cpu->ds, 0x6819u)] = body->effect_state;
    load_far(ram, cpu, frame(cpu, 0x0C));
    load_far(ram, cpu, field(cpu, 0x0108u));
    push16(ram, cpu, read_word(ram, field(cpu, 0x000Cu)));
    push16(ram, cpu, read_word(ram, field(cpu, 0x000Au)));
    push_al(ram, cpu, body->dice_count);
    push_al(ram, cpu, body->dice_sides);
    status = roll_effect(ram, size, cpu, max_system_calls, (uint16_t)(body->entry + 0x1Eu));
    if (status != PR_U38_176F_RETURNED)
        return status;

    push16(ram, cpu, cpu->ax);
    push_al(ram, cpu, 0u);
    push_al(ram, cpu, 0u);
    status = call_host(ram, size, cpu, effect, context, (uint16_t)(body->entry + 0x2Au), 0x007Fu);
    if (status != PR_U38_176F_RETURNED)
        return status;

    cpu->bp = pop16(ram, cpu);
    cpu->ip = pop16(ram, cpu);
    cpu->cs = pop16(ram, cpu);
    cpu->sp = (uint16_t)(cpu->sp + 10u);
    return PR_U38_176F_RETURNED;
}

pr_u38_176f_status pr_u38_handler_1a19_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
    unsigned max_system_calls, pr_u38_176f_call effect, void *context)
{
    static const roll_effect_entry body = {
        .entry = 0x1A19u, .effect_state = 9u, .dice_count = 2u, .dice_sides = 10u
    };
    return run_roll_and_effect(ram, size, cpu, max_system_calls, effect, context, &body);
}

pr_u38_176f_status pr_u38_handler_1a4c_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
    unsigned max_system_calls, pr_u38_176f_call effect, void *context)
{
    static const roll_effect_entry body = {
        .entry = 0x1A4Cu, .effect_state = 0x10u, .dice_count = 1u, .dice_sides = 4u
    };
    return run_roll_and_effect(ram, size, cpu, max_system_calls, effect, context, &body);
}

static pr_u38_176f_status test_record(uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu)
{
    const uint16_t caller_cs = cpu->cs;
    pr_res_23b7_cpu inner;
    pr_res_23b7_status status;

    push_record(ram, cpu, 0x0C);
    enter_call(ram, cpu, 0x1ADCu, 0x23B7u);
    _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (resident zero test)");
    memcpy(&inner, cpu, sizeof inner);
    status = pr_res_00ba_zero_test_23b7_cpu(ram, size, &inner);
    memcpy(cpu, &inner, sizeof inner);
    if (status == PR_RES_23B7_TRANSFER)
        return PR_U38_176F_TRANSFER;
    return check_return(cpu, status != PR_RES_23B7_RETURNED, caller_cs, 0x1ADCu);
}

static uint8_t notification_key(pr_u38_001f_cpu *cpu, uint8_t value)
{
    (void)subtract_flags(cpu, value, 0u, 0xFFu, 0x80u);
    if ((value & 0x80u) == 0u) {
        (void)subtract_flags(cpu, value, 3u, 0xFFu, 0x80u);
        if (value <= 3u)
            return 0x34u;
    }
    if (subtract_flags(cpu, value, 4u, 0xFFu, 0x80u) == 0u)
        return 2u;
    if (subtract_flags(cpu, value, 5u, 0xFFu, 0x80u) == 0u)
        return 2u;
    return 0u;
}

static pr_u38_176f_status notify_record(uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
                                        pr_u38_176f_call call, void *context, uint8_t key)
{
    const uint16_t caller_cs = cpu->cs;
    const uint16_t copy_site = key == 0x34u ? 0x1B34u : 0x1B6Bu;
    const uint16_t literal = key == 0x34u ? 0x1A7Fu : 0x1A96u;
    const uint16_t local = key == 0x34u ? 0x1Cu : 0x19u;
    pr_system_leaf_cpu inner;
    pr_system_leaf_status result;
    pr_u38_176f_status status;

    push_record(ram, cpu, -4);
    push_al(ram, cpu, key);
    cpu->ax = 0u;
    cpu->flags = (uint16_t)((cpu->flags & ~ARITH_FLAGS) | 0x0044u);
    push16(ram, cpu, cpu->ax);
    push_al(ram, cpu, 0x0Cu);
    push_al(ram, cpu, 0u);
    push_al(ram, cpu, 1u);
    push_al(ram, cpu, ram[frame(cpu, -5)]);
    cpu->di = (uint16_t)(cpu->bp - local);
    push16(ram, cpu, cpu->ss);
    push16(ram, cpu, cpu->di);
    cpu->di = literal;
    push16(ram, cpu, cpu->cs);
    push16(ram, cpu, cpu->di);
    enter_call(ram, cpu, copy_site, 0x0B0Bu);
    _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (SYSTEM StrLoad)");
    memcpy(&inner, cpu, sizeof inner);
    result = pr_system_strload_0b0b(ram, size, &inner);
    memcpy(cpu, &inner, sizeof inner);
    status = check_return(cpu, result != PR_SYSTEM_LEAF_RETURNED, caller_cs, copy_site);
    if (status != PR_U38_176F_RETURNED)
        return status;
    return call_host(ram, size, cpu, call, context, (uint16_t)(copy_site + 5u), 0x0084u);
}

static pr_u38_176f_status visit_record(uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
                                       pr_u38_176f_call call, void *context)
{
    pr_u38_176f_status status;
    uint8_t kind, key;

    load_far(ram, cpu, frame(cpu, -4));
    if (subtract_flags(cpu, ram[field(cpu, 0x010Du)], 0u, 0xFFu, 0x80u) == 0u)
        return PR_U38_176F_RETURNED;

    status = test_record(ram, size, cpu);
    if (status != PR_U38_176F_RETURNED)
        return status;
    load_far(ram, cpu, frame(cpu, -4));
    if (subtract_flags(cpu, (uint8_t)cpu->ax, ram[field(cpu, 0x010Eu)], 0xFFu, 0x80u) != 0u)
        return PR_U38_176F_RETURNED;

    push_record(ram, cpu, -4);
    push_al(ram, cpu, 4u);
    push_al(ram, cpu, 0u);
    status = call_host(ram, size, cpu, call, context, 0x1AFAu, 0x0043u);
    if (status != PR_U38_176F_RETURNED)
        return status;
    ram[frame(cpu, -5)] = (uint8_t)cpu->ax;
    load_far(ram, cpu, frame(cpu, -4));
    kind = ram[field(cpu, 0x0073u)];
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | kind);
    key = notification_key(cpu, kind);
    if (key == 0u)
        return PR_U38_176F_RETURNED;
    return notify_record(ram, size, cpu, call, context, key);
}

pr_u38_176f_status pr_u38_handler_1aaa_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
    size_t max_records, pr_u38_176f_call call, void *context)
{
    pr_u38_176f_status status;

    if (!ram || size != PR_U38_001F_RAM_SIZE || !cpu || cpu->ip != 0x1AAAu)
        return PR_U38_176F_ARGUMENT;

    push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->sp - 0x1Cu);
    cpu->ax = read_word(ram, physical(cpu->ds, 0x5D96u));
    cpu->dx = read_word(ram, physical(cpu->ds, 0x5D98u));
    write_word(ram, frame(cpu, -4), cpu->ax);
    write_word(ram, frame(cpu, -2), cpu->dx);

    for (;;) {
        cpu->ax = (uint16_t)(read_word(ram, frame(cpu, -4)) | read_word(ram, frame(cpu, -2)));
        /* Subtracting zero gives the stored flags of OR AX,[BP-2]. */
        if (subtract_flags(cpu, cpu->ax, 0u, 0xFFFFu, 0x8000u) == 0u)
            break;
        if (max_records == 0u) {
            cpu->ip = 0x1AC8u;
            return PR_U38_176F_LIMIT;
        }
        --max_records;
        status = visit_record(ram, size, cpu, call, context);
        if (status != PR_U38_176F_RETURNED)
            return status;
        load_far(ram, cpu, frame(cpu, -4));
        cpu->ax = read_word(ram, field(cpu, 0x0104u));
        cpu->dx = read_word(ram, field(cpu, 0x0106u));
        write_word(ram, frame(cpu, -4), cpu->ax);
        write_word(ram, frame(cpu, -2), cpu->dx);
    }

    cpu->sp = cpu->bp;
    cpu->bp = pop16(ram, cpu);
    cpu->ip = pop16(ram, cpu);
    cpu->cs = pop16(ram, cpu);
    cpu->sp = (uint16_t)(cpu->sp + 10u);
    return PR_U38_176F_RETURNED;
}
