/* GAME.OVR U7D [0925,09DB); docs/re/U7D_MEMORIZE_0925_CPU.md. */
#include "poolrad/recovered/overlay_u7d_memorize_0925_cpu.h"

#define MASK (PR_SYSTEM_LEAF_RAM_SIZE - 1u)

typedef struct {
    uint8_t *ram;
    size_t size;
    pr_u7d_0925_cpu *cpu;
    pr_u7d_0925_host host;
    void *context;
} memorize_frame;

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & MASK;
}

static uint16_t word_at(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8u));
}

static size_t local(const pr_u7d_0925_cpu *cpu, int offset)
{
    return physical(cpu->ss, (uint16_t)(cpu->bp + offset));
}

static uint16_t subtract_flags(pr_u7d_0925_cpu *cpu, uint16_t left, uint16_t right,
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

static uint16_t add_flags(pr_u7d_0925_cpu *cpu, uint16_t left, uint16_t right)
{
    const uint32_t wide = (uint32_t)left + right;
    const uint16_t result = (uint16_t)wide;

    (void)subtract_flags(cpu, result, 0u, 0xFFFFu, 0x8000u);
    if (wide > 0xFFFFu) cpu->flags |= 0x0001u;
    if (((left ^ right ^ result) & 0x10u) != 0u) cpu->flags |= 0x0010u;
    if (((left ^ result) & (right ^ result) & 0x8000u) != 0u) cpu->flags |= 0x0800u;
    return result;
}

static void push_word(memorize_frame *frame, uint16_t value)
{
    pr_u7d_0925_cpu *cpu = frame->cpu;
    size_t at;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    frame->ram[at] = (uint8_t)value;
    frame->ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static void load_es_di(memorize_frame *frame, int offset)
{
    pr_u7d_0925_cpu *cpu = frame->cpu;
    const size_t at = local(cpu, offset);

    cpu->di = word_at(frame->ram, at);
    cpu->es = word_at(frame->ram, (at + 2u) & MASK);
}

static size_t indexed_slot(memorize_frame *frame)
{
    pr_u7d_0925_cpu *cpu = frame->cpu;

    cpu->ax = frame->ram[local(cpu, -3)];
    load_es_di(frame, 0x0A);
    cpu->di = add_flags(cpu, cpu->di, cpu->ax);
    return physical(cpu->es, (uint16_t)(cpu->di + 0x17u));
}

static void set_al(pr_u7d_0925_cpu *cpu, uint8_t value)
{
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | value);
}

static pr_u7d_0925_status check_host_return(memorize_frame *frame, uint16_t site,
                                             uint16_t caller, uint16_t next)
{
    pr_u7d_0925_cpu *cpu = frame->cpu;

    if (!frame->host || frame->host(frame->context, site, frame->ram, frame->size, cpu))
        return PR_U7D_0925_HOST_STOP;
    return cpu->cs == caller && cpu->ip == next ? PR_U7D_0925_RETURNED : PR_U7D_0925_TRANSFER;
}

static pr_u7d_0925_status call_far(memorize_frame *frame, uint16_t site, uint16_t target)
{
    pr_u7d_0925_cpu *cpu = frame->cpu;
    const uint16_t caller = cpu->cs;
    const uint16_t next = (uint16_t)(site + 5u);
    const size_t at = physical(caller, site);
    uint16_t segment;

    cpu->ip = site;
    if (frame->ram[at] != 0x9Au || word_at(frame->ram, (at + 1u) & MASK) != target)
        return PR_U7D_0925_CODE;
    segment = word_at(frame->ram, (at + 3u) & MASK);
    push_word(frame, caller);
    push_word(frame, next);
    cpu->cs = segment;
    cpu->ip = target;
    if (target != 0x0B0Bu)
        return check_host_return(frame, site, caller, next);
    if (pr_system_strload_0b0b(frame->ram, frame->size, cpu) != PR_SYSTEM_LEAF_RETURNED)
        return PR_U7D_0925_CALLEE_STOP;
    return cpu->cs == caller && cpu->ip == next ? PR_U7D_0925_RETURNED : PR_U7D_0925_TRANSFER;
}

static pr_u7d_0925_status redraw_rest_time(memorize_frame *frame)
{
    pr_u7d_0925_cpu *cpu = frame->cpu;
    const uint16_t caller = cpu->cs;
    const size_t at = physical(caller, 0x0993u);

    set_al(cpu, 0);
    push_word(frame, cpu->ax);
    push_word(frame, caller);
    cpu->ip = 0x0993u;
    if (frame->ram[at] != 0xE8u || word_at(frame->ram, (at + 1u) & MASK) != 0xFC5Au)
        return PR_U7D_0925_CODE;
    push_word(frame, 0x0996u);
    cpu->ip = 0x05F0u;
    return check_host_return(frame, 0x0993u, caller, 0x0996u);
}

static void lookup_pending(memorize_frame *frame)
{
    pr_u7d_0925_cpu *cpu = frame->cpu;
    const size_t slot = indexed_slot(frame);
    const uint8_t id = (uint8_t)(frame->ram[slot] & 0x7Fu);

    cpu->cx = (uint16_t)((cpu->cx & 0xFF00u) | 4u);
    cpu->di = (uint16_t)(16u * id);
    cpu->ax = frame->ram[physical(cpu->ds, (uint16_t)(cpu->di + 0x31FBu))];
    frame->ram[local(cpu, -2)] = (uint8_t)cpu->ax;
}

static pr_u7d_0925_status memorize_pending(memorize_frame *frame)
{
    pr_u7d_0925_cpu *cpu = frame->cpu;
    uint8_t *ram = frame->ram;
    const size_t slot = indexed_slot(frame);
    pr_u7d_0925_status status;
    size_t live_slot;

    ram[slot] = (uint8_t)subtract_flags(cpu, ram[slot], 0x80u, 0xFFu, 0x80u);
    status = redraw_rest_time(frame);
    if (status != PR_U7D_0925_RETURNED)
        return status;

    push_word(frame, word_at(ram, local(cpu, 0x0C)));
    push_word(frame, word_at(ram, local(cpu, 0x0A)));
    cpu->di = (uint16_t)(cpu->bp - 0x11u);
    push_word(frame, cpu->ss);
    push_word(frame, cpu->di);
    cpu->di = 0x0917u;
    push_word(frame, cpu->cs);
    push_word(frame, cpu->di);
    status = call_far(frame, 0x09A6u, 0x0B0Bu);
    if (status != PR_U7D_0925_RETURNED)
        return status;

    live_slot = indexed_slot(frame);
    set_al(cpu, ram[live_slot]);
    push_word(frame, cpu->ax);
    status = call_far(frame, 0x09BAu, 0x0048u);
    if (status != PR_U7D_0925_RETURNED)
        return status;

    load_es_di(frame, 6);
    ram[physical(cpu->es, cpu->di)] = 1;
    return PR_U7D_0925_RETURNED;
}

pr_u7d_0925_status pr_u7d_memorize_0925_cpu(uint8_t *ram, size_t ram_size,
                                           pr_u7d_0925_cpu *cpu, size_t slot_limit,
                                           pr_u7d_0925_host host, void *context)
{
    memorize_frame frame = {ram, ram_size, cpu, host, context};
    uint16_t ret_sp;

    if (!ram || ram_size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu ||
        cpu->ip != 0x0925u || cpu->sp < 0x0040u || cpu->sp > 0xFFF4u)
        return PR_U7D_0925_ARGUMENT;

    push_word(&frame, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->sp - 0x12u);
    ram[local(cpu, -2)] = 0;
    ram[local(cpu, -3)] = 0;

    for (;;) {
        const uint8_t index = ram[local(cpu, -3)];
        uint8_t result, slot;

        (void)subtract_flags(cpu, index, 0x14u, 0xFFu, 0x80u);
        if (index > 0x14u)
            break;
        result = ram[local(cpu, -2)];
        (void)subtract_flags(cpu, result, 0u, 0xFFu, 0x80u);
        if (result != 0u)
            break;
        if (slot_limit == 0u) {
            cpu->ip = 0x0945u;
            return PR_U7D_0925_LIMIT;
        }
        --slot_limit;

        slot = ram[indexed_slot(&frame)];
        if (slot > 0x7Fu) {
            load_es_di(&frame, 6);
            if (ram[physical(cpu->es, cpu->di)] != 0u) {
                lookup_pending(&frame);
            } else {
                const pr_u7d_0925_status status = memorize_pending(&frame);

                if (status != PR_U7D_0925_RETURNED)
                    return status;
            }
        }
        ram[local(cpu, -3)]++;
    }

    ram[local(cpu, -1)] = ram[local(cpu, -2)];
    set_al(cpu, ram[local(cpu, -1)]);
    ret_sp = (uint16_t)(cpu->bp + 2u);
    cpu->bp = word_at(ram, local(cpu, 0));
    cpu->ip = word_at(ram, physical(cpu->ss, ret_sp));
    cpu->cs = word_at(ram, physical(cpu->ss, (uint16_t)(ret_sp + 2u)));
    cpu->sp = (uint16_t)(ret_sp + 12u);
    return PR_U7D_0925_RETURNED;
}
