#include "sample.h"
#include "poolrad/recovered/overlay_u3bd_cell.h"

int cell_suite(void);
static unsigned calls, errors;

static bool same_report(pr_u3bd_cell_report a, pr_u3bd_cell_report b)
{
    return SAME_LOCATION(a, b) && a.offset == b.offset;
}

pr_u3bd_cell_status check_cell(const pr_u3bd_cell_state *s, uint8_t x, uint8_t y,
                               uint8_t *out, pr_u3bd_cell_report *report)
{
    uint8_t ref = 0xa5, got = 0xa5;
    pr_u3bd_cell_report expected, r = {0};
    int status = PR_U3BD_CELL_ARGUMENT;
    if (s && out) {
        MapSample q = map_lookup_geo_quarter2_cell_byte(data(s->buffer, s->map_id), point(x, y));
        LOCATION(r, q, x, y);
        r.offset = q.offset;
        if (q.source != MAP_MISSING) {
            got = q.value;
            status = PR_U3BD_CELL_OK;
        }
    }
    pr_u3bd_cell_status original = pr_u3bd_entry4(s, x, y, out ? &ref : NULL,
                                                   report ? &expected : NULL);
    assert(same_value(original, status, ref, got));
    if (report) {
        assert(same_report(expected, r));
        *report = r;
    }
    if (status == PR_U3BD_CELL_OK) *out = got;
    ++calls;
    errors += status == PR_U3BD_CELL_ARGUMENT;
    return original;
}

int main(void)
{
    assert(!cell_suite());
    uint8_t bytes[512] = {0};
    assert(map_lookup_geo_quarter2_cell_byte((MapData){bytes, sizeof bytes, 3}, point(0, 0)).source == MAP_MISSING);
    pr_u3bd_cell_report a = {0}, b = {0};
    assert(same_report(a, b));
    b.offset++;
    assert(!same_report(a, b));
    b = a;
    b.wrapped_y++;
    assert(!same_report(a, b));
    assert(!same_value(0, 1, 0, 0));
    assert(!same_value(1, 1, 0xa5, 0));
    assert(!same_value(0, 0, 1, 2));
    printf("057A: %u comparisons (%u errors); 5 mutants rejected\n", calls, errors);
    return 0;
}
