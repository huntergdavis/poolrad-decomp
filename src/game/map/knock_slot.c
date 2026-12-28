#include "internal.h"
#include "poolrad/recovered/overlay_u68_record_scan.h"

/* 0068:0648. Synchronous segment views, separate caller-owned scratch.
 * A second scan is intentional: its index is not tested for another miss. */
pr_u68_clear_status map_consume_knock_slot_for_door_k_action(MapKnockList list,
                                                            pr_u68_far head, uint16_t *used)
{
    if (!used) return PR_U68_CLEAR_ARGUMENT;
    if (!head.offset && !head.segment) {
        *used = 0;
        return PR_U68_CLEAR_OK;
    }
    if (!list.count || !list.segments || !list.readers || list.reader_capacity < list.count)
        return PR_U68_CLEAR_ARGUMENT;
    for (size_t i = 0; i < list.count; ++i) {
        const pr_u68_mutable_segment_view *s = &list.segments[i];
        list.readers[i] = (pr_u68_segment_view){s->selector, s->bytes, s->size};
    }

    enum { KNOCK = 0x1f };
    pr_u68_far node;
    switch (pr_find_first_linked_record_with_matching_byte(head, list.readers, list.count, KNOCK, &node,
                               list.visited, list.visit_capacity)) {
    case PR_U68_LIST_CYCLE: return PR_U68_CLEAR_CYCLE;
    case PR_U68_LIST_CAPACITY: return PR_U68_CLEAR_CAPACITY;
    case PR_U68_LIST_OK: break;
    default: return PR_U68_CLEAR_ARGUMENT;
    }
    if (!node.offset && !node.segment) {
        *used = 0;
        return PR_U68_CLEAR_OK;
    }
    for (size_t i = 0; i < list.count; ++i) {
        const pr_u68_mutable_segment_view *s = &list.segments[i];
        if (s->selector != node.segment) continue;
        uint16_t index;
        if (pr_find_byte_index_in_twenty_one_record_slots(s->bytes, s->size, node.offset, KNOCK, &index) != PR_U68_RECORD_SCAN_OK)
            return PR_U68_CLEAR_ARGUMENT;
        s->bytes[(uint16_t)(node.offset + PR_U68_RECORD_SCAN_START + index)] = 0;
        *used = 1;
        return PR_U68_CLEAR_OK;
    }
    return PR_U68_CLEAR_ARGUMENT;
}
