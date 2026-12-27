/* Recreate the existing optional reports independently of the oracle. */
#include "map.h"
#include "portable_abi.h"
#include <string.h>

static MapView view_of(uint8_t tag, const uint8_t *buffer)
{
    return (MapView){tag, buffer, buffer ? buffer + 256 : NULL,
                     buffer ? buffer + 768 : NULL};
}

/* Both sides zero the whole report (including padding) before writing. */
#define COMMON_REPORT(r, p, q) do {                              \
    (r)->in_range = map_in_grid((p).x, (p).y);                   \
    (r)->returned_zero = (q).source == MAP_GATE;                 \
    (r)->wrapped_x = (p).x != (q).used.x;                        \
    (r)->wrapped_y = (p).y != (q).used.y;                        \
    if (!(r)->returned_zero) {                                   \
        (r)->x_used = (q).used.x;                                \
        (r)->y_used = (q).used.y;                                \
    }                                                            \
    (r)->read = (q).source == MAP_READ;                          \
} while (0)

pr_u3bd_nibble_status trial_047b(const pr_u3bd_nibble_state *s, uint8_t x, uint8_t y,
                                  uint8_t selector, uint8_t *result, pr_u3bd_nibble_report *r)
{
    if (r) memset(r, 0, sizeof *r);
    if (!s || !result) return PR_U3BD_NIBBLE_ARGUMENT;
    PartyPosition p = {(int8_t)x, (int8_t)y, selector};
    MapView view = view_of(s->map_id, s->buffer);
    MapQuery q = map_nibble(&view, p, s->frame_residue);
    pr_u3bd_nibble_status got = q.source == MAP_MISSING ? PR_U3BD_NIBBLE_ARGUMENT :
                                q.source == MAP_RESIDUE ? PR_U3BD_NIBBLE_UNSPECIFIED :
                                PR_U3BD_NIBBLE_OK;
    if (r) {
        COMMON_REPORT(r, p, q);
        r->residue_returned = q.source == MAP_RESIDUE;
        if (r->read || q.source == MAP_MISSING) {
            r->offset = (selector >= 4 ? 256 : 0) + q.used.y * 16 + q.used.x;
            r->high_nibble = !(selector & 2);
        }
    }
    if (got != PR_U3BD_NIBBLE_ARGUMENT) *result = q.value;
    return got;
}

pr_u3bd_field_status trial_0350(const pr_u3bd_field_state *s, uint8_t x, uint8_t y,
                                 uint8_t selector, uint8_t *result, pr_u3bd_field_report *r)
{
    if (r) memset(r, 0, sizeof *r);
    if (!s || !result) return PR_U3BD_FIELD_ARGUMENT;
    PartyPosition p = {(int8_t)x, (int8_t)y, selector};
    MapView view = view_of(s->map_id, s->buffer);
    MapQuery q = map_field(&view, p, s->entry2_frame_residue);
    pr_u3bd_field_status got = q.source == MAP_MISSING ? PR_U3BD_FIELD_ARGUMENT : PR_U3BD_FIELD_OK;
    if (r) {
        COMMON_REPORT(r, p, q);
        r->nibble = q.nibble;
        r->nibble_from_residue = q.source == MAP_RESIDUE;
        r->defaulted = q.source == MAP_RESIDUE || q.source == MAP_ZERO_NIBBLE;
        if (r->read) {
            r->offset = 768 + q.used.y * 16 + q.used.x;
            r->shift = selector;
        }
    }
    if (got == PR_U3BD_FIELD_OK) *result = q.value;
    return got;
}
