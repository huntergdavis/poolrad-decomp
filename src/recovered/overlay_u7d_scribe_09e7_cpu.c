/* GAME.OVR U7D [09E7,0B0A); docs/re/U7D_SCRIBE_09E7_CPU.md. */
#include "poolrad/recovered/overlay_u7d_scribe_09e7_cpu.h"
#include "poolrad/recovered/overlay_u86_record_predicate_323d.h"

#include "overlay_loaded_stubs.h"

#include <string.h>

#define MASK (PR_SYSTEM_LEAF_RAM_SIZE - 1u)

typedef struct {
    uint8_t *ram;
    size_t size;
    pr_u7d_09e7_cpu *cpu;
    pr_u7d_09e7_host host;
    void *context;
} scribe_frame;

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

static size_t local(const pr_u7d_09e7_cpu *cpu, int offset)
{
    return physical(cpu->ss, (uint16_t)(cpu->bp + offset));
}

static uint16_t subtract_flags(pr_u7d_09e7_cpu *cpu, uint16_t left, uint16_t right,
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

static uint16_t add_flags(pr_u7d_09e7_cpu *cpu, uint16_t left, uint16_t right)
{
    const uint32_t wide = (uint32_t)left + right;
    const uint16_t result = (uint16_t)wide;

    (void)subtract_flags(cpu, result, 0u, 0xFFFFu, 0x8000u);
    if (wide > 0xFFFFu) cpu->flags |= 0x0001u;
    if (((left ^ right ^ result) & 0x10u) != 0u) cpu->flags |= 0x0010u;
    if (((left ^ result) & (right ^ result) & 0x8000u) != 0u) cpu->flags |= 0x0800u;
    return result;
}

static void push_word(scribe_frame *frame, uint16_t value)
{
    pr_u7d_09e7_cpu *cpu = frame->cpu;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    put_word(frame->ram, physical(cpu->ss, cpu->sp), value);
}

static void push_pair(scribe_frame *frame, int offset)
{
    push_word(frame, word_at(frame->ram, local(frame->cpu, offset + 2)));
    push_word(frame, word_at(frame->ram, local(frame->cpu, offset)));
}

static void load_es_di(scribe_frame *frame, int offset)
{
    pr_u7d_09e7_cpu *cpu = frame->cpu;
    const size_t at = local(cpu, offset);

    cpu->di = word_at(frame->ram, at);
    cpu->es = word_at(frame->ram, (at + 2u) & MASK);
}

static void load_node(scribe_frame *frame, int pointer_offset, uint16_t link_offset)
{
    pr_u7d_09e7_cpu *cpu = frame->cpu;
    uint8_t *ram = frame->ram;

    load_es_di(frame, pointer_offset);
    cpu->ax = word_at(ram, physical(cpu->es, (uint16_t)(cpu->di + link_offset)));
    cpu->dx = word_at(ram, physical(cpu->es, (uint16_t)(cpu->di + link_offset + 2u)));
    put_word(ram, local(cpu, -8), cpu->ax);
    put_word(ram, local(cpu, -6), cpu->dx);
}

static size_t indexed_slot(scribe_frame *frame)
{
    pr_u7d_09e7_cpu *cpu = frame->cpu;

    cpu->ax = frame->ram[local(cpu, -2)];
    load_es_di(frame, -8);
    cpu->di = add_flags(cpu, cpu->di, cpu->ax);
    return physical(cpu->es, (uint16_t)(cpu->di + 0x3Bu));
}

static void set_al(pr_u7d_09e7_cpu *cpu, uint8_t value)
{
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | value);
}

static pr_u7d_09e7_status call_host(scribe_frame *frame, uint16_t site)
{
    if (!frame->host || frame->host(frame->context, site, frame->ram, frame->size, frame->cpu))
        return PR_U7D_09E7_HOST_STOP;
    return PR_U7D_09E7_RETURNED;
}

static pr_u7d_09e7_status call_predicate(scribe_frame *frame, uint16_t caller, uint16_t site)
{
    pr_u7d_09e7_cpu *cpu = frame->cpu;
    pr_u86_323d_cpu predicate;
    pr_u86_323d_status status;
    uint16_t callee_cs;

    if (!pr_overlay_stub_target(frame->ram, caller, site, 0x003Eu, 0x323Du, &callee_cs))
        return PR_U7D_09E7_PENDING_DISPATCH;
    cpu->cs = callee_cs;
    cpu->ip = 0x323Du;
    _Static_assert(sizeof(predicate) == sizeof(*cpu), "CPU layout (record predicate)");
    memcpy(&predicate, cpu, sizeof predicate);
    status = pr_u86_record_predicate_323d(frame->ram, frame->size, &predicate);
    memcpy(cpu, &predicate, sizeof predicate);
    return status == PR_U86_323D_OK ? PR_U7D_09E7_RETURNED : PR_U7D_09E7_CALLEE_STOP;
}

static pr_u7d_09e7_status call_far(scribe_frame *frame, uint16_t site, uint16_t target)
{
    pr_u7d_09e7_cpu *cpu = frame->cpu;
    const uint16_t caller = cpu->cs;
    const uint16_t next = (uint16_t)(site + 5u);
    const size_t at = physical(caller, site);
    pr_u7d_09e7_status status = PR_U7D_09E7_RETURNED;
    uint16_t segment;

    cpu->ip = site;
    if (frame->ram[at] != 0x9Au || word_at(frame->ram, (at + 1u) & MASK) != target)
        return PR_U7D_09E7_CODE;
    segment = word_at(frame->ram, (at + 3u) & MASK);
    push_word(frame, caller);
    push_word(frame, next);
    cpu->cs = segment;
    cpu->ip = target;
    if (target == 0x003Eu) {
        status = call_predicate(frame, caller, site);
    } else if (target == 0x0B0Bu) {
        if (pr_system_strload_0b0b(frame->ram, frame->size, cpu) != PR_SYSTEM_LEAF_RETURNED)
            return PR_U7D_09E7_CALLEE_STOP;
    } else {
        status = call_host(frame, site);
    }
    if (status != PR_U7D_09E7_RETURNED)
        return status;
    return cpu->cs == caller && cpu->ip == next ? PR_U7D_09E7_RETURNED : PR_U7D_09E7_TRANSFER;
}

static pr_u7d_09e7_status redraw_rest_time(scribe_frame *frame)
{
    pr_u7d_09e7_cpu *cpu = frame->cpu;
    const uint16_t caller = cpu->cs;
    const size_t at = physical(caller, 0x0AB9u);
    pr_u7d_09e7_status status;

    set_al(cpu, 0);
    push_word(frame, cpu->ax);
    push_word(frame, caller);
    cpu->ip = 0x0AB9u;
    if (frame->ram[at] != 0xE8u || word_at(frame->ram, (at + 1u) & MASK) != 0xFB34u)
        return PR_U7D_09E7_CODE;
    push_word(frame, 0x0ABCu);
    cpu->ip = 0x05F0u;
    status = call_host(frame, 0x0AB9u);
    if (status != PR_U7D_09E7_RETURNED)
        return status;
    return cpu->cs == caller && cpu->ip == 0x0ABCu ? PR_U7D_09E7_RETURNED : PR_U7D_09E7_TRANSFER;
}

static uint8_t spell_id(scribe_frame *frame)
{
    const size_t slot = indexed_slot(frame);

    return (uint8_t)(frame->ram[slot] & 0x7Fu);
}

static void lookup_pending(scribe_frame *frame)
{
    pr_u7d_09e7_cpu *cpu = frame->cpu;
    const uint8_t id = spell_id(frame);

    cpu->cx = (uint16_t)((cpu->cx & 0xFF00u) | 4u);
    cpu->di = (uint16_t)(16u * id);
    cpu->ax = frame->ram[physical(cpu->ds, (uint16_t)(cpu->di + 0x31FBu))];
    frame->ram[local(cpu, -4)] = (uint8_t)cpu->ax;
}

static pr_u7d_09e7_status announce_scribing(scribe_frame *frame)
{
    pr_u7d_09e7_cpu *cpu = frame->cpu;
    pr_u7d_09e7_status status;

    push_pair(frame, 0x0A);
    cpu->di = (uint16_t)(cpu->bp - 0x14u);
    push_word(frame, cpu->ss);
    push_word(frame, cpu->di);
    cpu->di = 0x09DBu;
    push_word(frame, cpu->cs);
    push_word(frame, cpu->di);
    status = call_far(frame, 0x0ACCu, 0x0B0Bu);
    if (status != PR_U7D_09E7_RETURNED)
        return status;
    set_al(cpu, frame->ram[local(cpu, -3)]);
    push_word(frame, cpu->ax);
    return call_far(frame, 0x0AD5u, 0x0048u);
}

static pr_u7d_09e7_status scribe_pending(scribe_frame *frame)
{
    pr_u7d_09e7_cpu *cpu = frame->cpu;
    uint8_t *ram = frame->ram;
    const uint8_t id = spell_id(frame);
    pr_u7d_09e7_status status;

    ram[local(cpu, -3)] = id;
    cpu->ax = ram[local(cpu, -3)];
    load_es_di(frame, 0x0A);
    cpu->di = add_flags(cpu, cpu->di, cpu->ax);
    ram[physical(cpu->es, (uint16_t)(cpu->di + 0x32u))] = 1;
    push_pair(frame, 0x0A);
    push_pair(frame, -8);
    set_al(cpu, ram[local(cpu, -3)]);
    push_word(frame, cpu->ax);
    status = call_far(frame, 0x0AB0u, 0x0043u);
    if (status != PR_U7D_09E7_RETURNED)
        return status;
    status = redraw_rest_time(frame);
    if (status != PR_U7D_09E7_RETURNED)
        return status;
    status = announce_scribing(frame);
    if (status != PR_U7D_09E7_RETURNED)
        return status;

    load_es_di(frame, 6);
    ram[physical(cpu->es, cpu->di)] = 1;
    return PR_U7D_09E7_RETURNED;
}

static pr_u7d_09e7_status scan_slots(scribe_frame *frame, size_t *slot_limit)
{
    pr_u7d_09e7_cpu *cpu = frame->cpu;
    uint8_t *ram = frame->ram;

    for (;;) {
        const uint8_t index = ram[local(cpu, -2)];
        uint8_t result, slot;

        (void)subtract_flags(cpu, index, 3u, 0xFFu, 0x80u);
        if (index > 3u)
            return PR_U7D_09E7_RETURNED;
        result = ram[local(cpu, -4)];
        (void)subtract_flags(cpu, result, 0u, 0xFFu, 0x80u);
        if (result != 0u)
            return PR_U7D_09E7_RETURNED;
        if (*slot_limit == 0u) {
            cpu->ip = 0x0A40u;
            return PR_U7D_09E7_LIMIT;
        }
        --*slot_limit;

        slot = ram[indexed_slot(frame)];
        if (slot > 0x80u) {
            load_es_di(frame, 6);
            if (ram[physical(cpu->es, cpu->di)] != 0u) {
                lookup_pending(frame);
            } else {
                const pr_u7d_09e7_status status = scribe_pending(frame);

                if (status != PR_U7D_09E7_RETURNED)
                    return status;
            }
        }
        ram[local(cpu, -2)]++;
    }
}

static pr_u7d_09e7_status walk_nodes(scribe_frame *frame, size_t node_limit, size_t slot_limit)
{
    pr_u7d_09e7_cpu *cpu = frame->cpu;
    uint8_t *ram = frame->ram;

    load_node(frame, 0x0A, 0xC8u);
    for (;;) {
        pr_u7d_09e7_status status;
        uint8_t result;

        cpu->ax = (uint16_t)(word_at(ram, local(cpu, -8)) | word_at(ram, local(cpu, -6)));
        (void)subtract_flags(cpu, cpu->ax, 0u, 0xFFFFu, 0x8000u);
        if (cpu->ax == 0u)
            return PR_U7D_09E7_RETURNED;
        result = ram[local(cpu, -4)];
        (void)subtract_flags(cpu, result, 0u, 0xFFu, 0x80u);
        if (result != 0u)
            return PR_U7D_09E7_RETURNED;
        if (node_limit == 0u) {
            cpu->ip = 0x0A18u;
            return PR_U7D_09E7_LIMIT;
        }
        --node_limit;

        ram[local(cpu, -2)] = 1;
        push_pair(frame, -8);
        status = call_far(frame, 0x0A22u, 0x003Eu);
        if (status != PR_U7D_09E7_RETURNED)
            return status;
        if ((uint8_t)cpu->ax != 0u) {
            status = scan_slots(frame, &slot_limit);
            if (status != PR_U7D_09E7_RETURNED)
                return status;
        }
        load_node(frame, -8, 0x2Au);
    }
}

pr_u7d_09e7_status pr_u7d_scribe_09e7_cpu(uint8_t *ram, size_t ram_size,
                                         pr_u7d_09e7_cpu *cpu, size_t node_limit,
                                         size_t slot_limit, pr_u7d_09e7_host host,
                                         void *context)
{
    scribe_frame frame = {ram, ram_size, cpu, host, context};
    pr_u7d_09e7_status status;
    uint16_t ret_sp;

    if (!ram || ram_size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu ||
        cpu->ip != 0x09E7u || cpu->sp < 0x0040u || cpu->sp > 0xFFF4u)
        return PR_U7D_09E7_ARGUMENT;

    push_word(&frame, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->sp - 0x14u);
    ram[local(cpu, -4)] = 0;
    status = walk_nodes(&frame, node_limit, slot_limit);
    if (status != PR_U7D_09E7_RETURNED)
        return status;

    ram[local(cpu, -1)] = ram[local(cpu, -4)];
    set_al(cpu, ram[local(cpu, -1)]);
    ret_sp = (uint16_t)(cpu->bp + 2u);
    cpu->bp = word_at(ram, local(cpu, 0));
    cpu->ip = word_at(ram, physical(cpu->ss, ret_sp));
    cpu->cs = word_at(ram, physical(cpu->ss, (uint16_t)(ret_sp + 2u)));
    cpu->sp = (uint16_t)(ret_sp + 12u);
    return PR_U7D_09E7_RETURNED;
}
