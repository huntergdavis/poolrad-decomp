/* U002F [0FFF,10AF). See docs/re/U2F_BANDAGE_0FFF_CPU.md. */
#include "poolrad/recovered/overlay_u2f_bandage_0fff_cpu.h"
#include "poolrad/recovered/system_string_leaves_cpu.h"

#define MASK (PR_SYSTEM_LEAF_RAM_SIZE - 1u)

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4) + offset) & MASK;
}

static uint16_t word_at(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8));
}

static void put_word(uint8_t *ram, size_t at, uint16_t value)
{
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static uint16_t parity_flag(uint8_t value)
{
    value ^= (uint8_t)(value >> 4u);
    value ^= (uint8_t)(value >> 2u);
    value ^= (uint8_t)(value >> 1u);
    return (value & 1u) == 0u ? 0x0004u : 0u;
}

typedef struct {
    uint8_t *ram;
    pr_system_leaf_cpu *cpu;
} bandage_frame;

static void bandage_flags(pr_system_leaf_cpu *cpu, uint16_t result, uint16_t sign,
                        int carry, int auxiliary, int overflow)
{
    uint16_t flags = (uint16_t)((cpu->flags & ~0x08D5u) | parity_flag((uint8_t)result));

    if (carry) flags |= 0x0001u;
    if (auxiliary) flags |= 0x0010u;
    if (result == 0u) flags |= 0x0040u;
    if ((result & sign) != 0u) flags |= 0x0080u;
    if (overflow) flags |= 0x0800u;
    cpu->flags = flags;
}

static uint16_t bandage_subtract(pr_system_leaf_cpu *cpu, uint16_t left, uint16_t right,
                               uint16_t mask, uint16_t sign)
{
    const uint16_t result = (uint16_t)((left - right) & mask);

    bandage_flags(cpu, result, sign, left < right, ((left ^ right ^ result) & 0x10u) != 0u,
                ((left ^ right) & (left ^ result) & sign) != 0u);
    return result;
}

static size_t bandage_local(const pr_system_leaf_cpu *cpu, unsigned distance)
{
    return physical(cpu->ss, (uint16_t)(cpu->bp - distance));
}

static void bandage_push(bandage_frame *frame, uint16_t value)
{
    pr_system_leaf_cpu *cpu = frame->cpu;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    put_word(frame->ram, physical(cpu->ss, cpu->sp), value);
}

static void load_far(bandage_frame *frame, size_t at)
{
    frame->cpu->di = word_at(frame->ram, at);
    frame->cpu->es = word_at(frame->ram, (at + 2u) & MASK);
}

static size_t member_at(bandage_frame *frame, uint16_t displacement)
{
    load_far(frame, bandage_local(frame->cpu, 5u));
    return physical(frame->cpu->es, (uint16_t)(frame->cpu->di + displacement));
}

static size_t linked_at(bandage_frame *frame, uint16_t displacement)
{
    load_far(frame, member_at(frame, 0x0108u));
    return physical(frame->cpu->es, (uint16_t)(frame->cpu->di + displacement));
}

static int byte_equal(pr_system_leaf_cpu *cpu, uint8_t left, uint8_t right)
{
    return bandage_subtract(cpu, left, right, 0xFFu, 0x80u) == 0u;
}

static int enter_call(bandage_frame *frame, uint16_t site, uint16_t target)
{
    pr_system_leaf_cpu *cpu = frame->cpu;
    size_t at = physical(cpu->cs, site);
    uint16_t segment;

    cpu->ip = site;
    if (frame->ram[at] != 0x9Au || word_at(frame->ram, (at + 1u) & MASK) != target)
        return 0;
    segment = word_at(frame->ram, (at + 3u) & MASK);
    bandage_push(frame, cpu->cs);
    bandage_push(frame, (uint16_t)(site + 5u));
    cpu->cs = segment;
    cpu->ip = target;
    return 1;
}

static pr_u2f_bandage_status notify(bandage_frame *frame,
                                    pr_u2f_bandage_display display, void *context)
{
    pr_system_leaf_cpu *cpu = frame->cpu;
    uint8_t *ram = frame->ram;
    uint16_t caller = cpu->cs;

    cpu->ip = 0x1066u;
    if (cpu->sp < 0x10u || cpu->sp > 0xFFFEu) return PR_U2F_BANDAGE_FRAME;
    bandage_push(frame, word_at(ram, bandage_local(cpu, 3u)));
    bandage_push(frame, word_at(ram, bandage_local(cpu, 5u)));
    cpu->di = (uint16_t)(cpu->bp - 0x12u);
    bandage_push(frame, cpu->ss);
    bandage_push(frame, cpu->di);
    cpu->di = 0x0FF3u;
    bandage_push(frame, caller);
    bandage_push(frame, cpu->di);
    if (!enter_call(frame, 0x1076u, 0x0B0Bu)) return PR_U2F_BANDAGE_CODE;
    if (pr_system_strload_0b0b(ram, PR_SYSTEM_LEAF_RAM_SIZE, cpu) != PR_SYSTEM_LEAF_RETURNED)
        return PR_U2F_BANDAGE_CALLEE_STOP;
    if (cpu->cs != caller || cpu->ip != 0x107Bu) return PR_U2F_BANDAGE_TRANSFER;

    cpu->ip = 0x107Bu;
    if (cpu->sp < 8u || cpu->sp > 0xFFF8u) return PR_U2F_BANDAGE_FRAME;
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x0Au);
    bandage_push(frame, cpu->ax);
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 1u);
    bandage_push(frame, cpu->ax);
    if (!enter_call(frame, 0x1081u, 0x16ECu)) return PR_U2F_BANDAGE_CODE;
    if (!display || display(context, ram, PR_SYSTEM_LEAF_RAM_SIZE, cpu))
        return PR_U2F_BANDAGE_CALLEE_STOP;
    return cpu->cs == caller && cpu->ip == 0x1086u
        ? PR_U2F_BANDAGE_RETURNED : PR_U2F_BANDAGE_TRANSFER;
}

pr_u2f_bandage_status pr_u2f_bandage_0fff_cpu(
    uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu, size_t max_members,
    pr_u2f_bandage_display display, void *context)
{
    bandage_frame frame = {ram, cpu};
    uint16_t ret_ip;

    if (!ram || !cpu || size != PR_SYSTEM_LEAF_RAM_SIZE || cpu->ip != 0x0FFFu ||
        cpu->sp < 0x14u || cpu->sp > 0xFFFAu)
        return PR_U2F_BANDAGE_ARGUMENT;

    bandage_push(&frame, cpu->bp);
    cpu->bp = cpu->sp;
    /* OR AX at +1019 overwrites the local-allocation SUB flags. */
    cpu->sp = (uint16_t)(cpu->sp - 0x12u);
    ram[bandage_local(cpu, 6u)] = 0u;
    cpu->ax = word_at(ram, physical(cpu->ds, 0x5D96u));
    cpu->dx = word_at(ram, physical(cpu->ds, 0x5D98u));

    for (;;) {
        put_word(ram, bandage_local(cpu, 5u), cpu->ax);
        put_word(ram, bandage_local(cpu, 3u), cpu->dx);
        cpu->ax = word_at(ram, bandage_local(cpu, 5u));
        cpu->ax |= word_at(ram, bandage_local(cpu, 3u));
        bandage_flags(cpu, cpu->ax, 0x8000u, 0, 0, 0);
        if (cpu->ax == 0u) break;

        cpu->ip = 0x1021u;
        if (max_members == 0u) return PR_U2F_BANDAGE_LIMIT;
        --max_members;
        if (byte_equal(cpu, ram[linked_at(&frame, 0x13u)], 0u) &&
            byte_equal(cpu, ram[member_at(&frame, 0x010Eu)], 0u) &&
            byte_equal(cpu, ram[member_at(&frame, 0x010Cu)], 5u)) {
            size_t mode = physical(cpu->ss, (uint16_t)(cpu->bp + 6u));
            ram[bandage_local(cpu, 6u)] = 1u;
            if (!byte_equal(cpu, ram[mode], 0u)) {
                pr_u2f_bandage_status status;
                ram[member_at(&frame, 0x010Cu)] = 4u;
                ram[linked_at(&frame, 0x0Eu)] = 0u;
                status = notify(&frame, display, context);
                if (status != PR_U2F_BANDAGE_RETURNED) return status;
                ram[physical(cpu->ss, (uint16_t)(cpu->bp + 6u))] = 0u;
            }
        }
        (void)member_at(&frame, 0u);
        cpu->ax = word_at(ram, physical(cpu->es, (uint16_t)(cpu->di + 0x0104u)));
        cpu->dx = word_at(ram, physical(cpu->es, (uint16_t)(cpu->di + 0x0106u)));
    }

    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | ram[bandage_local(cpu, 6u)]);
    ram[bandage_local(cpu, 1u)] = (uint8_t)cpu->ax;
    cpu->sp = cpu->bp;
    cpu->ip = 0x10ABu;
    if (cpu->sp > 0xFFF8u) return PR_U2F_BANDAGE_FRAME;
    cpu->bp = word_at(ram, physical(cpu->ss, cpu->sp));
    ret_ip = word_at(ram, physical(cpu->ss, (uint16_t)(cpu->sp + 2u)));
    cpu->cs = word_at(ram, physical(cpu->ss, (uint16_t)(cpu->sp + 4u)));
    cpu->ip = ret_ip;
    cpu->sp = (uint16_t)(cpu->sp + 8u);
    return PR_U2F_BANDAGE_RETURNED;
}
