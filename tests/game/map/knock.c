#include "internal.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int knock_suite(void);
static unsigned calls;

/* The stored suite has at most two distinct, independent 64 KiB segments. */
pr_u68_clear_status check_knock(pr_u68_far head, const pr_u68_mutable_segment_view *views,
                               size_t count, pr_u68_segment_view *readers, size_t capacity,
                               pr_u68_far *visited, size_t limit, uint16_t *ax)
{
    static uint8_t copy[2][65536];
    pr_u68_mutable_segment_view segments[2];
    pr_u68_segment_view read[2] = {0};
    pr_u68_far seen[4] = {0};
    assert(count <= 2 && capacity <= 2 && limit <= 4);
    for (size_t i = 0; i < count; ++i) {
        assert(views[i].size == sizeof copy[i]);
        memcpy(copy[i], views[i].bytes, sizeof copy[i]);
        segments[i] = (pr_u68_mutable_segment_view){views[i].selector, copy[i], sizeof copy[i]};
    }
    for (size_t i = 0; i < capacity; ++i) readers[i] = read[i];
    for (size_t i = 0; i < limit; ++i) visited[i] = seen[i];
    MapKnockList list = {views ? segments : NULL, count, readers ? read : NULL, capacity,
                         visited ? seen : NULL, limit};
    uint16_t result = ax ? *ax : 0;
    pr_u68_clear_status got = map_consume_knock_slot_for_door_k_action(list, head, ax ? &result : NULL);
    pr_u68_clear_status want = pr_u68_record_clear(head, views, count, readers, capacity,
                                                  visited, limit, ax);
    assert(want == got && (!ax || result == *ax));
    for (size_t i = 0; i < count; ++i) assert(!memcmp(copy[i], views[i].bytes, sizeof copy[i]));
    for (size_t i = 0; i < capacity; ++i) {
        assert(read[i].size == readers[i].size && read[i].selector == readers[i].selector);
        if (readers[i].bytes) assert(i < count && readers[i].bytes == views[i].bytes && read[i].bytes == copy[i]);
        else assert(!read[i].bytes);
    }
    for (size_t i = 0; i < limit; ++i)
        assert(seen[i].offset == visited[i].offset && seen[i].segment == visited[i].segment);
    ++calls;
    return want;
}

int main(void)
{
    assert(!knock_suite());
    printf("0648 portable: %u comparisons\n", calls);
}
