/* Test only. Two fixed record segments, disjoint from stack, code and
 * globals. Reconstruct discarded search frames before the portable call.
 * Only the selected implementation can write a record or supply AX. */
#include "internal.h"
#include "poolrad/recovered/overlay_u68_record_scan.h"

static void enter(machine *m, cpu *c, uint16_t back, unsigned locals)
{
    push16(m, c, c->cs);
    push16(m, c, back);
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp -= locals;
}

static void leave(machine *m, cpu *c, unsigned args)
{
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, args);
}

static uint16_t scan(machine *m, cpu *c, pr_u68_far node, uint16_t back)
{
    uint16_t index;
    uint8_t *segment = m->ram + dos16_at(node.segment, 0);
    if (pr_find_byte_index_in_twenty_one_record_slots(segment, 65536, node.offset, 0x1f, &index) != PR_U68_RECORD_SCAN_OK)
        return 0xffff;
    push_byte_arg(m, c, 0x1f);
    push16(m, c, node.segment);
    push16(m, c, node.offset);
    enter(m, c, back, 2);
    frame_store8(m, c, -2, index == 255 ? 21 : index);
    frame_store8(m, c, -1, index);
    leave(m, c, 6);
    return index;
}

int knock_cpu(uint8_t *ram, size_t size, cpu *c, bool typed)
{
    if (!ram || size != PR_DOS16_RAM_SIZE || !c || c->ss != 0xe000 ||
        c->ds != 0x3000 || c->sp != 0x8000 || c->ip != 0x0648) return 1;
    machine mem = {ram, NULL, NULL, PR_DOS16_OK}, *m = &mem;
    pr_u68_mutable_segment_view segments[] = {
        {0x1111, ram + 0x11110, 65536}, {0x2222, ram + 0x22220, 65536}
    };
    pr_u68_segment_view read[2];
    pr_u68_far seen[2], head = {rd16(m, c->ds, 0x5d96), rd16(m, c->ds, 0x5d98)};
    MapKnockList list = {segments, 2, read, 2, seen, 2};
    pr_u68_far node = head;
    ENTER_FRAME(m, c, 6);
    push_byte_arg(m, c, 0x1f);
    enter(m, c, 0x655, 8);
    for (unsigned n = 0; node.segment || node.offset; ++n) {
        if (n >= 2 || (node.segment != 0x1111 && node.segment != 0x2222)) return 1;
        c->ax = node.offset | node.segment;
        if (scan(m, c, node, 0x617) != 255) break;
        c->es = node.segment;
        c->di = node.offset;
        node.offset = rd16(m, c->es, c->di + 0x104);
        node.segment = rd16(m, c->es, c->di + 0x106);
    }
    for (int local = -8; local <= -4; local += 4) {
        frame_store16(m, c, local, node.offset);
        frame_store16(m, c, local + 2, node.segment);
    }
    leave(m, c, 2);
    frame_store16(m, c, -5, node.offset);
    frame_store16(m, c, -3, node.segment);
    c->dx = node.segment;
    c->ax = or16(c, node.offset, node.segment);
    if (c->ax) {
        uint16_t index = scan(m, c, node, 0x670);
        c->di = add16(c, node.offset, index);
        c->es = node.segment;
    }
    uint16_t result;
    pr_u68_clear_status status = typed ?
        map_consume_knock_slot_for_door_k_action(list, head, &result) :
        pr_u68_record_clear(head, segments, 2, read, 2, seen, 2, &result);
    if (status != PR_U68_CLEAR_OK) return 1;
    c->ax = result;
    frame_store8(m, c, -1, result);
    leave(m, c, 0);
    return 0;
}
