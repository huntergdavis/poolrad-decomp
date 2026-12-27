#include "internal.h"
#include <assert.h>

static pr_u68_roll_gate_status compare_bash(pr_u68_roll_gate_state *, uint8_t *, pr_u68_roll_gate_report *);
#define main bash_suite
#define pr_u68_roll_gate compare_bash
#include "../../recovered/test_overlay_u68_roll_gate_0294.c"
#undef pr_u68_roll_gate
#undef main

static unsigned comparisons;

static pr_u68_roll_gate_status compare_bash(pr_u68_roll_gate_state *s, uint8_t *al,
                                            pr_u68_roll_gate_report *report)
{
    static uint8_t before[65536], after[65536];
    pr_u68_roll_gate_state other;
    pr_u68_roll_gate_report got;
    H hooks;
    pr_u68_far visited[8];
    H *log = s ? s->hooks.ctx : NULL;
    if (s) {
        other = *s;
        assert(s->visited_capacity <= 8);
        memcpy(visited, s->visited, sizeof visited);
        other.visited = visited;
        memcpy(&hooks, log, sizeof hooks);
        other.hooks.ctx = &hooks;
        if (log->map) memcpy(before, log->map, sizeof before);
    }
    uint8_t value = 0xa5;
    if (al) *al = value;
    pr_u68_roll_gate_status status = map_bash_door(s ? &other : NULL, al ? &value : NULL,
                                                   report ? &got : NULL);
    if (log && log->map) {
        memcpy(after, log->map, sizeof after);
        memcpy(log->map, before, sizeof before);
    }
    pr_u68_roll_gate_status expected = pr_u68_roll_gate(s, al, report);
    assert(status == expected);
    if (al) assert(value == *al);
    if (report) assert(!memcmp(report, &got, sizeof got));
    if (s) {
        assert(other.ds_6dde == s->ds_6dde && !memcmp(&hooks, log, sizeof hooks));
        assert(!memcmp(visited, s->visited, sizeof visited));
        if (log->map) assert(!memcmp(after, log->map, sizeof after));
    }
    ++comparisons;
    return expected;
}

int main(void)
{
    assert(!bash_suite());
    pr_u68_roll_gate_state party;
    pr_u68_roll_gate_report report;
    H log;
    uint8_t map[1024], table[265] = {0}, result;
    pr_u68_segment_view view;
    pr_u68_far visited[8] = {0};
    for (unsigned special = 0; special < 2; ++special) {
        make_buffer(map, 15, 4, 6, special ? 3 : 2);
        for (unsigned kind = 0; kind < 256; ++kind) {
            for (unsigned subtype = 0; subtype < 256; ++subtype) {
                init(&party, &log, map, &view, visited, table);
                put_node(0, kind, subtype, 1);
                log.nscript = 1;
                log.script[0] = (uint8_t)(kind + subtype);
                compare_bash(&party, &result, &report);
            }
        }
    }
    make_buffer(map, 15, 4, 6, 3);
    for (unsigned off = 0xfef9; off <= 0xfefb; off += 2) {
        init(&party, &log, map, &view, visited, table);
        party.head.offset = off;
        seg[off + 0x10] = 0x19;
        assert(compare_bash(&party, &result, &report) == PR_U68_ROLL_ARGUMENT);
        assert(!report.marks && result == 0xa5);
    }
    printf("0294 portable: %u comparisons\n", comparisons);
}
