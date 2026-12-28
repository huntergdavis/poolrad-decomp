#include "internal.h"
#include <string.h>

bool map_up_clamp(int candidate, bool high, uint8_t *coordinate)
{
    if (high ? candidate <= 15 : candidate >= 0) return false;
    *coordinate = high ? 15 : 0;
    return true;
}

static void flag(uint8_t *window, bool set)
{
    window[PR_U68_UP_FLAG_OFFSET] = set;
    window[PR_U68_UP_FLAG_OFFSET + 1] = 0;
}

/* 0068:068D is a preflight, not a movement commit. In-range candidates
 * do not replace the party position. Retain the nested field report. */
pr_u68_up_status map_preflight_up_grid_boundary(pr_u68_up_state *s, pr_u68_up_report *report)
{
    pr_u68_up_report scratch;
    pr_u68_up_report *r = report ? report : &scratch;
    memset(r, 0, sizeof *r);
    if (!s || !s->window1 || s->window1_size < PR_U68_UP_WINDOW1_MIN_SIZE)
        return PR_U68_UP_ARGUMENT;

    r->x_in = (int8_t)s->party_x;
    r->y_in = (int8_t)s->party_y;
    r->facing = s->facing;
    flag(s->window1, false);
    if (pr_u3bd_entry3(&s->field, s->party_x, s->party_y, s->facing,
                       &r->lookup, &r->field) != PR_U3BD_FIELD_OK)
        return PR_U68_UP_ARGUMENT;
    return map_apply_up_boundary(s, r);
}

pr_u68_up_status map_apply_up_boundary(pr_u68_up_state *s, pr_u68_up_report *r)
{
    if (!r->lookup) {
        r->skipped = 1;
        return PR_U68_UP_OK;
    }
    unsigned dy = s->facing + PR_U68_UP_DY_SKEW;
    if (!s->direction_table || dy >= s->direction_table_size) return PR_U68_UP_ARGUMENT;
    r->dx = (int8_t)s->direction_table[s->facing];
    r->dy = (int8_t)s->direction_table[dy];
    r->x_candidate = r->x_in + r->dx;
    r->y_candidate = r->y_in + r->dy;
    r->clamped_x_high = map_up_clamp(r->x_candidate, true, &s->party_x);
    r->clamped_x_low = map_up_clamp(r->x_candidate, false, &s->party_x);
    if (r->clamped_x_high || r->clamped_x_low) flag(s->window1, true);
    r->clamped_y_high = map_up_clamp(r->y_candidate, true, &s->party_y);
    r->clamped_y_low = map_up_clamp(r->y_candidate, false, &s->party_y);
    if (r->clamped_y_high || r->clamped_y_low) flag(s->window1, true);
    r->flag_set = s->window1[PR_U68_UP_FLAG_OFFSET] == 1 &&
                  s->window1[PR_U68_UP_FLAG_OFFSET + 1] == 0;
    return PR_U68_UP_OK;
}
