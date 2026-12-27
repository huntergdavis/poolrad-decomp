#include "internal.h"
#include <string.h>

static void wrap(uint8_t *coordinate, unsigned *low, unsigned *high)
{
    if (*coordinate >= 128) {
        *coordinate = 15;
        *low = 1;
    } else if (*coordinate > 15) {
        *coordinate = 0;
        *high = 1;
    }
}

static void reached(pr_u68_step_report *r, pr_u68_step_call call, uint16_t site)
{
    r->calls[r->call_count++] = call;
    r->stop_offset = site;
}

/* Both byte additions precede either wrap. A failed second read leaves
 * the raw X sum, not a wrapped X or an unchanged pair. */
pr_u68_step_status map_commit_sequence(const MapCommitOps *ops, pr_u68_step_report *report)
{
    pr_u68_step_report local;
    pr_u68_step_report *r = report ? report : &local;
    memset(r, 0, sizeof *r);
    r->stop_offset = 0x073b;
    if (!ops) return PR_U68_STEP_ARGUMENT;

    void *ctx = ops->context;
    reached(r, PR_U68_STEP_CALL_RESIDENT, 0x0742);
    if (!ops->resident(ctx)) return PR_U68_STEP_HOOK;
    uint8_t *x = ops->axis(ctx, false);
    uint8_t *y = ops->axis(ctx, true);
    r->x_in = *x;
    r->y_in = *y;
    uint8_t delta;
    r->stop_offset = 0x074e;
    if (!ops->direction(ctx, false, &delta)) return PR_U68_STEP_ARGUMENT;
    r->dx = (int8_t)delta;
    *x += delta;
    r->x_sum = *x;
    r->stop_offset = 0x075d;
    if (!ops->direction(ctx, true, &delta)) return PR_U68_STEP_ARGUMENT;
    r->dy = (int8_t)delta;
    *y += delta;
    r->y_sum = *y;
    wrap(x, &r->wrapped_x_low, &r->wrapped_x_high);
    wrap(y, &r->wrapped_y_low, &r->wrapped_y_high);
    r->x_out = *x;
    r->y_out = *y;

    reached(r, PR_U68_STEP_CALL_ENTRY2, 0x07a1);
    if (!ops->wall(ctx, &r->entry2)) return PR_U68_STEP_LOOKUP;
    reached(r, PR_U68_STEP_CALL_FILL, 0x07b5);
    if (!ops->fill(ctx)) return PR_U68_STEP_HOOK;
    reached(r, PR_U68_STEP_CALL_ENTRY4, 0x07c2);
    if (!ops->cell(ctx, &r->entry4)) return PR_U68_STEP_LOOKUP;
    r->stop_offset = 0x07ce;
    if (!ops->window_bit(ctx, &r->window_bit)) return PR_U68_STEP_ARGUMENT;
    r->u7d_first = 1;
    r->u7d_second = r->window_bit ? 2 : 1;
    reached(r, PR_U68_STEP_CALL_U7D_ENTRY1, r->window_bit ? 0x07e0 : 0x07ed);
    if (!ops->clock(ctx, r->u7d_first, r->u7d_second)) return PR_U68_STEP_HOOK;
    r->stop_offset = 0x07f4;
    return PR_U68_STEP_OK;
}

static bool resident(void *ctx)
{
    pr_u68_step_state *s = ctx;
    const pr_u68_step_hooks *h = s->hooks;
    return h && h->resident_8ae_00dc && !h->resident_8ae_00dc(h->ctx, s->word_2628);
}

static uint8_t *axis(void *ctx, bool y)
{
    pr_u68_step_state *s = ctx;
    return y ? &s->party_y : &s->party_x;
}

static bool direction(void *ctx, bool y, uint8_t *delta)
{
    pr_u68_step_state *s = ctx;
    unsigned index = s->facing + (y ? PR_U68_STEP_DY_SKEW : 0);
    if (!s->direction_table || index >= s->direction_table_size) return false;
    *delta = s->direction_table[index];
    return true;
}

/* Keep the portable subreports, including the unwritten wall local. */
static bool wall(void *ctx, pr_u3bd_nibble_report *report)
{
    pr_u68_step_state *s = ctx;
    pr_u3bd_nibble_state map = {.map_id = s->map_id, .buffer = s->buffer,
                                .frame_residue = s->entry2_frame_residue};
    uint8_t value;
    if (pr_u3bd_entry2(&map, s->party_x, s->party_y, s->facing, &value, report)
        == PR_U3BD_NIBBLE_ARGUMENT) return false;
    s->lookup_b0 = value;
    return true;
}

static bool fill(void *ctx)
{
    pr_u68_step_state *s = ctx;
    memset(s->ds_6dde, PR_U68_STEP_FILL_VALUE, PR_U68_STEP_FILL_COUNT);
    return true;
}

static bool cell(void *ctx, pr_u3bd_cell_report *report)
{
    pr_u68_step_state *s = ctx;
    pr_u3bd_cell_state map = {.map_id = s->map_id, .buffer = s->buffer};
    uint8_t value;
    if (pr_u3bd_entry4(&map, s->party_x, s->party_y, &value, report) != PR_U3BD_CELL_OK)
        return false;
    s->lookup_b1 = value;
    return true;
}

static bool window_bit(void *ctx, unsigned *bit)
{
    pr_u68_step_state *s = ctx;
    if (!s->window1 || s->window1_size < PR_U68_STEP_WINDOW1_MIN_SIZE) return false;
    *bit = s->window1[PR_U68_STEP_WINDOW1_BIT_OFFSET] & 1;
    return true;
}

static bool clock_call(void *ctx, uint16_t first, uint16_t second)
{
    pr_u68_step_state *s = ctx;
    const pr_u68_step_hooks *h = s->hooks;
    return h && h->u7d_entry1 && !h->u7d_entry1(h->ctx, first, second);
}

pr_u68_step_status map_commit_wrapped_party_step(pr_u68_step_state *s, pr_u68_step_report *report)
{
    const MapCommitOps ops = {s, resident, axis, direction, wall, fill, cell, window_bit, clock_call};
    return map_commit_sequence(s ? &ops : NULL, report);
}
