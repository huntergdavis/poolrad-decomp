/* Compile only the existing test objects with their entry names redirected.
 * The reference and draft each get their own backing bytes. */
#include "internal.h"
#include "poolrad/recovered/overlay_u68_field_clear_0000.h"
#include "poolrad/recovered/overlay_u68_map_update.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

int clear_suite(void);
int set_suite(void);
static unsigned clears, sets, clear_errors, set_errors;
static uint8_t copy[65537];

static bool same(int status, MapStatus actual, const pr_u68_0000_report *r,
                 MapDoorChange change, const uint8_t *expected, size_t count)
{
    if (status != (int)actual) return false;
    if (r && (r->touched != change.touched || r->address != change.offset ||
              r->before != change.before || r->after != change.after))
        return false;
    return !count || !memcmp(expected, copy, count);
}

pr_u68_0000_status check_clear(pr_u68_0000_state *s, uint8_t x, uint8_t y,
                                uint8_t selector, pr_u68_0000_report *r)
{
    /* The suite's oversized view describes a shorter allocation. Never
     * copy its claimed length. Use independent canaries for the draft. */
    const size_t n = s && s->segment && s->segment_size <= 65536 ? s->segment_size : 0;
    if (n) memcpy(copy, s->segment, n);
    if (!n) memset(copy, 0xa5, sizeof copy);
    copy[n] = 0xa5;
    MapSegment view = {0};
    if (s) view = (MapSegment){s->segment ? copy : NULL, s->segment_size, s->offset};
    MapDoorChange change = {true, 99, 1, 2};
    MapPoint point = {(int8_t)x, (int8_t)y};
    MapStatus got = map_clear_door_direction_field(view, point, selector, r ? &change : NULL);
    pr_u68_0000_status ref = pr_u68_0000(s, x, y, selector, r);
    assert(same(ref, got, r, change, s ? s->segment : NULL, n));
    assert(copy[n] == 0xa5);
    if (!n)
        for (size_t i = 0; i < sizeof copy; ++i) assert(copy[i] == 0xa5);
    ++clears;
    clear_errors += ref == PR_U68_0000_ARGUMENT;
    return ref;
}

pr_u68_map_update_status check_set(uint8_t x, uint8_t y, uint8_t selector,
                                   uint16_t base, uint8_t *bytes, size_t size)
{
    size_t n = bytes ? size : 0;
    assert(n <= sizeof copy);
    if (n) memcpy(copy, bytes, n);
    if (n < sizeof copy) copy[n] = 0xa5;
    MapSegment view = {bytes ? copy : NULL, size, base};
    MapStatus got = map_set_door_state_to_one(view, (MapPoint){(int8_t)x, (int8_t)y}, selector);
    pr_u68_map_update_status ref = pr_u68_map_update(x, y, selector, base, bytes, size);
    assert(same(ref, got, NULL, (MapDoorChange){0}, bytes, n));
    assert(n == sizeof copy || copy[n] == 0xa5);
    ++sets;
    set_errors += ref == PR_U68_MAP_UPDATE_ARGUMENT;
    return ref;
}

static void controls(void)
{
    uint8_t expected[] = {0xff, 0xfc};
    memcpy(copy, expected, sizeof expected);
    pr_u68_0000_report r = {1, 1, 0xff, 0xfc};
    MapDoorChange c = {true, 1, 0xff, 0xfc};
    assert(same(0, MAP_OK, &r, c, expected, 2));
    assert(!same(0, MAP_ARGUMENT, &r, c, expected, 2));
    assert(!same(1, MAP_OK, NULL, c, expected, 2));
    r.touched = 0;
    assert(!same(0, MAP_OK, &r, c, expected, 2));
    r.touched = 1;
    r.address++;
    assert(!same(0, MAP_OK, &r, c, expected, 2));
    r.address--;
    r.before--;
    assert(!same(0, MAP_OK, &r, c, expected, 2));
    r.before++;
    r.after++;
    assert(!same(0, MAP_OK, &r, c, expected, 2));
    r.after--;
    copy[1]++;
    assert(!same(0, MAP_OK, &r, c, expected, 2));
    copy[1]--;
    copy[0]--;
    assert(!same(1, MAP_ARGUMENT, NULL, c, expected, 2));
}

int main(void)
{
    assert(!clear_suite() && !set_suite());
    printf("0000 suite %u; 0109 suite %u\n", clears, sets);
    static uint8_t bytes[65537];
    memset(bytes, 0xff, sizeof bytes);
    pr_u68_0000_state s = {bytes, 65536, 0};
    pr_u68_0000_report r;
    check_clear(&s, 0xff, 0xff, 4, NULL);
    check_clear(NULL, 0, 0, 7, &r);
    s.segment_size = 65537;
    check_clear(&s, 0, 0, 7, &r);
    check_set(15, 15, 6, 0xfc00, bytes, sizeof bytes);
    check_set(0x80, 0, 0, 0, bytes, sizeof bytes);
    controls();
    printf("0000 total %u (%u errors); 0109 total %u (%u errors); 8 mutants rejected\n",
           clears, clear_errors, sets, set_errors);
    return 0;
}
