#include "internal.h"
#include <string.h>

int map_bash_signed_byte(uint8_t value)
{
    return value < 128 ? value : (int)value - 256;
}

/* A one requires equality, not <= : an injected zero must fail. */
static MapBashRule die(uint8_t limit)
{
    return (MapBashRule){limit == 1 ? BASH_EQUAL : BASH_AT_MOST, limit == 7 ? 8 : 6, limit};
}

static MapBashRule rule(bool special, uint8_t type, uint8_t value)
{
    if (special) {
        if (type == 0x12) {
            if (value >= 0x5b && value <= 0x63) return die(1);
            if (value == 0x64) return die(2);
        }
        if (type == 0x13 || type == 0x14) return die(3);
        if (type == 0x15 || type == 0x16) return die(4);
        if (type == 0x17) return die(5);
        if (type == 0x18) return die(7);
        if (type == 0x19) return (MapBashRule){.test = BASH_PASS};
        return (MapBashRule){.test = BASH_DISABLE};
    }
    if (type >= 3 && type <= 7) return die(1);
    if (type >= 8 && type <= 15) return die(2);
    if (type == 0x10 || type == 0x11) return die(3);
    if (type == 0x12) {
        if (value <= 0x32) return die(3);
        if (value <= 0x63) return die(4);
        if (value == 0x64) return die(5);
    }
    return (MapBashRule){.test = BASH_SKIP};
}

pr_u68_roll_gate_status map_bash_sequence(const MapBashOps *ops, pr_u68_roll_gate_report *report)
{
    pr_u68_roll_gate_report local;
    pr_u68_roll_gate_report *r = report ? report : &local;
    memset(r, 0, sizeof *r);
    if (!ops) return PR_U68_ROLL_ARGUMENT;
    void *ctx = ops->context;

    while (ops->pending(ctx)) {
        pr_u68_roll_gate_status status = ops->select(ctx);
        if (status != PR_U68_ROLL_OK) return status;
        ++r->nodes;
        uint8_t field;
        if (!ops->field(ctx, &field)) return PR_U68_ROLL_ARGUMENT;
        if (r->nodes == 1) r->first_entry3 = field;
        uint8_t type = ops->member_byte(ctx, PR_U68_ROLL_TYPE_OFFSET);
        uint8_t value = type == 0x12 ? ops->member_byte(ctx, PR_U68_ROLL_VALUE_OFFSET) : 0;
        MapBashRule check = rule(field == 3, type, value);
        if (check.test == BASH_DISABLE) {
            ops->disable(ctx);
            ++r->cleared_6dde;
        } else if (check.test == BASH_PASS) {
            ops->succeed(ctx);
        } else if (check.test != BASH_SKIP) {
            uint8_t roll;
            if (!ops->roll(ctx, check, &roll)) return PR_U68_ROLL_HOOK;
            ++r->rolls;
            if (check.test == BASH_EQUAL ? roll == check.limit : roll <= check.limit)
                ops->succeed(ctx);
        }
        status = ops->advance(ctx);
        if (status != PR_U68_ROLL_OK) return status;
    }

    if (ops->found(ctx)) {
        pr_u68_roll_gate_status status = ops->mark(ctx, false);
        if (status != PR_U68_ROLL_OK) return status;
        ++r->marks;
        status = ops->mark(ctx, true);
        if (status != PR_U68_ROLL_OK) return status;
        ++r->marks;
    }
    return PR_U68_ROLL_OK;
}

typedef struct {
    pr_u68_roll_gate_state *party;
    pr_u68_far cursor;
    const pr_u68_segment_view *selected;
    size_t seen;
    bool found;
} Scan;

static bool pending(void *ctx)
{
    Scan *s = ctx;
    return (s->cursor.segment || s->cursor.offset) && !s->found;
}

static pr_u68_roll_gate_status select_member(void *ctx)
{
    Scan *s = ctx;
    pr_u68_roll_gate_state *p = s->party;
    if (!p->views || !p->view_count || !p->visited || !p->visited_capacity)
        return PR_U68_ROLL_ARGUMENT;
    for (size_t i = 0; i < s->seen; ++i) {
        pr_u68_far prior = p->visited[i];
        if (prior.segment == s->cursor.segment && prior.offset == s->cursor.offset)
            return PR_U68_ROLL_CYCLE;
    }
    if (s->seen == p->visited_capacity) return PR_U68_ROLL_CAPACITY;
    p->visited[s->seen++] = s->cursor;
    for (size_t i = 0; i < p->view_count; ++i) {
        const pr_u68_segment_view *v = &p->views[i];
        if (v->selector != s->cursor.segment) continue;
        if (!v->bytes || v->size < PR_U68_ROLL_SEGMENT_SIZE) break;
        s->selected = v;
        return PR_U68_ROLL_OK;
    }
    return PR_U68_ROLL_ARGUMENT;
}

static bool query(void *ctx, uint8_t *value)
{
    Scan *s = ctx;
    pr_u68_roll_gate_state *p = s->party;
#ifdef POOLRAD_TYPED_MAPS
    MapData map = {p->field.buffer, 1024, p->field.map_id};
    MapPoint at = {(int8_t)p->party_x, (int8_t)p->party_y};
    MapDoor door = map_effective_door_state(map, at, p->facing, p->field.entry2_frame_residue);
    if (door.state.source == MAP_MISSING) return false;
    *value = door.state.value;
    return true;
#else
    return pr_u3bd_entry3(&p->field, p->party_x, p->party_y, p->facing, value, NULL)
        == PR_U3BD_FIELD_OK;
#endif
}

static uint8_t member_byte(void *ctx, uint16_t offset)
{
    Scan *s = ctx;
    return s->selected->bytes[(uint16_t)(s->cursor.offset + offset)];
}

static void disable(void *ctx)
{
    Scan *s = ctx;
    s->party->ds_6dde = 0;
}

static bool roll(void *ctx, MapBashRule check, uint8_t *result)
{
    Scan *s = ctx;
    pr_u68_roll_gate_hooks *h = &s->party->hooks;
    if (!h->roll_9e_entry8) return false;
    *result = h->roll_9e_entry8(h->ctx, check.sides, 1);
    return true;
}

static void succeed(void *ctx)
{
    Scan *s = ctx;
    s->found = true;
}

static uint16_t link_word(const uint8_t *bytes, uint16_t at)
{
    return bytes[at] | bytes[at + 1] << 8;
}

static pr_u68_roll_gate_status advance(void *ctx)
{
    Scan *s = ctx;
    uint16_t off = s->cursor.offset + PR_U68_ROLL_NEXT_OFFSET;
    uint16_t seg = off + 2;
    /* Host views cannot represent a word extending past the segment. */
    if (off == 0xffff || seg == 0xffff) return PR_U68_ROLL_ARGUMENT;
    s->cursor.offset = link_word(s->selected->bytes, off);
    s->cursor.segment = link_word(s->selected->bytes, seg);
    return PR_U68_ROLL_OK;
}

static bool found(void *ctx)
{
    Scan *s = ctx;
    return s->found;
}

static pr_u68_roll_gate_status mark(void *ctx, bool adjacent)
{
    Scan *s = ctx;
    pr_u68_roll_gate_state *p = s->party;
    uint8_t x = p->party_x, y = p->party_y, facing = p->facing;
    if (adjacent) {
        if (!p->direction_table || p->direction_table_size < (size_t)facing + 10)
            return PR_U68_ROLL_ARGUMENT;
        x = (uint8_t)(map_bash_signed_byte(x) + map_bash_signed_byte(p->direction_table[facing]));
        y = (uint8_t)(map_bash_signed_byte(y) + map_bash_signed_byte(p->direction_table[facing + 9]));
        facing = (facing + 4) % 8;
    } else if (!p->hooks.mark_0109) {
        return PR_U68_ROLL_HOOK;
    }
    p->hooks.mark_0109(p->hooks.ctx, x, y, facing);
    return PR_U68_ROLL_OK;
}

pr_u68_roll_gate_status map_bash_door(pr_u68_roll_gate_state *party, uint8_t *al,
                                      pr_u68_roll_gate_report *report)
{
    Scan scan = {.party = party};
    if (party) scan.cursor = party->head;
    const MapBashOps ops = {&scan, pending, select_member, query, member_byte, disable,
                            roll, succeed, advance, found, mark};
    pr_u68_roll_gate_status status = map_bash_sequence(party && al ? &ops : NULL, report);
    if (status == PR_U68_ROLL_OK) *al = scan.found;
    return status;
}
