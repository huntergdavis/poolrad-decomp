#include "sample.h"
#include "poolrad/recovered/overlay_u3bd_field.h"
#include "poolrad/recovered/overlay_u3bd_nibble.h"
#include "poolrad/recovered/overlay_u3bd_lookup_fullstate.h"

int field_suite(void);
int nibble_suite(void);
static unsigned fields, walls, field_errors, wall_errors, residues;

static bool same_wall(pr_u3bd_nibble_report a, pr_u3bd_nibble_report b)
{
    return SAME_LOCATION(a, b) && a.read == b.read && a.offset == b.offset &&
           a.high_nibble == b.high_nibble && a.residue_returned == b.residue_returned;
}

static bool same_field(pr_u3bd_field_report a, pr_u3bd_field_report b)
{
    return SAME_LOCATION(a, b) && a.nibble == b.nibble &&
           a.nibble_from_residue == b.nibble_from_residue && a.read == b.read &&
           a.offset == b.offset && a.shift == b.shift && a.defaulted == b.defaulted;
}

pr_u3bd_nibble_status check_wall(const pr_u3bd_nibble_state *s, uint8_t x, uint8_t y,
                                 uint8_t selector, uint8_t *out, pr_u3bd_nibble_report *report)
{
    uint8_t ref = 0xa5, got = 0xa5;
    pr_u3bd_nibble_report expected, r = {0};
    int status = PR_U3BD_NIBBLE_ARGUMENT;
    if (s && out) {
        MapSample q = map_wall_nibble(data(s->buffer, s->map_id), point(x, y),
                                      selector, s->frame_residue);
        LOCATION(r, q, x, y);
        r.offset = q.offset;
        r.read = q.source == MAP_FETCHED;
        r.high_nibble = (r.read || q.source == MAP_MISSING) && (selector == 0 || selector == 4);
        r.residue_returned = q.source == MAP_RESIDUE;
        if (q.source != MAP_MISSING) {
            got = q.value;
            status = r.residue_returned ? PR_U3BD_NIBBLE_UNSPECIFIED : PR_U3BD_NIBBLE_OK;
        }
    }
    pr_u3bd_nibble_status original = pr_u3bd_entry2(s, x, y, selector, out ? &ref : NULL,
                                                    report ? &expected : NULL);
    assert(same_value(original, status, ref, got));
    if (report) {
        assert(same_wall(expected, r));
        *report = r;
    }
    if (status != PR_U3BD_NIBBLE_ARGUMENT) *out = got;
    ++walls;
    wall_errors += status == PR_U3BD_NIBBLE_ARGUMENT;
    residues += status == PR_U3BD_NIBBLE_UNSPECIFIED;
    return original;
}

pr_u3bd_field_status check_field(const pr_u3bd_field_state *s, uint8_t x, uint8_t y,
                                 uint8_t selector, uint8_t *out, pr_u3bd_field_report *report)
{
    uint8_t ref = 0xa5, got = 0xa5;
    pr_u3bd_field_report expected, r = {0};
    int status = PR_U3BD_FIELD_ARGUMENT;
    if (s && out) {
        MapDoor q = map_effective_door_state(data(s->buffer, s->map_id), point(x, y),
                                             selector, s->entry2_frame_residue);
        LOCATION(r, q.state, x, y);
        r.nibble = q.wall.value;
        r.nibble_from_residue = q.wall.source == MAP_RESIDUE;
        r.defaulted = q.state.source == MAP_DEFAULTED;
        r.read = q.state.source == MAP_FETCHED;
        r.offset = q.state.offset;
        if (r.read) r.shift = selector;
        if (q.state.source != MAP_MISSING) {
            got = q.state.value;
            status = PR_U3BD_FIELD_OK;
        }
    }
    pr_u3bd_field_status original = pr_u3bd_entry3(s, x, y, selector, out ? &ref : NULL,
                                                   report ? &expected : NULL);
    assert(same_value(original, status, ref, got));
    if (report) {
        assert(same_field(expected, r));
        *report = r;
    }
    if (status == PR_U3BD_FIELD_OK) *out = got;
    ++fields;
    field_errors += status == PR_U3BD_FIELD_ARGUMENT;
    return original;
}

static void saved_bp_overlap(void)
{
    /* Minimal reproduction of the saved-BP collision. The page
     * pointee, not the pointer words, is at SS:SP-2. */
    static uint8_t ram[PR_U3BD_LOOKUP_RAM_SIZE];
    pr_u3bd_lookup_cpu cpu = {.ip = 0x047b, .ds = 0x3000, .ss = 0xe000,
                              .sp = 0x8000, .bp = 0xa505};
    ram[0x36a5c] = 0xfe;
    ram[0x36a5d] = 0x7f;
    ram[0x36a5f] = 0xe0;
    ram[0xe8004] = 2; /* selector; x and y are zero */
    MapSample early = map_wall_nibble(data(ram + 0xe7ffe, 0), point(0, 0), 2, 0);
    assert(pr_u3bd_nibble_047b_fullstate(ram, sizeof ram, &cpu) == PR_U3BD_LOOKUP_OK);
    assert(ram[0xe7ffe] == 5 && (uint8_t)cpu.ax == 5);
    assert(early.source == MAP_FETCHED && early.value == 0);
    puts("047B saved-BP overlap: full-state AL=5; early typed sample=0 (expected mismatch)");
}

static void controls(void)
{
    pr_u3bd_field_report f = {0}, g = {0};
    pr_u3bd_nibble_report a = {0}, b = {0};
    assert(same_field(f, g) && same_wall(a, b));
#define REJECT(compare, left, right, field) do { \
    (right).field++;                             \
    assert(!compare(left, right));                \
    (right).field--;                             \
} while (0)
    REJECT(same_wall, a, b, high_nibble);
    REJECT(same_wall, a, b, residue_returned);
    REJECT(same_wall, a, b, offset);
    REJECT(same_wall, a, b, read);
    REJECT(same_field, f, g, nibble);
    REJECT(same_field, f, g, nibble_from_residue);
    REJECT(same_field, f, g, defaulted);
    REJECT(same_field, f, g, shift);
    REJECT(same_field, f, g, offset);
    REJECT(same_field, f, g, read);
#undef REJECT
    assert(!same_value(PR_U3BD_NIBBLE_UNSPECIFIED, PR_U3BD_NIBBLE_OK, 0, 0));
    assert(!same_value(PR_U3BD_FIELD_ARGUMENT, PR_U3BD_FIELD_ARGUMENT, 0xa5, 0));
    assert(!same_value(PR_U3BD_NIBBLE_ARGUMENT, PR_U3BD_NIBBLE_OK, 0xa5, 0xa5));
    assert(!same_value(PR_U3BD_FIELD_OK, PR_U3BD_FIELD_OK, 1, 3));
    /* No portable analogue for a short view. Page 3 is needed only
     * after a nonzero recognized nibble. */
    uint8_t page[256] = {0};
    MapData map = {page, sizeof page, 3};
    assert(map_effective_door_state(map, point(0, 0), 0, 0).state.source == MAP_DEFAULTED);
    page[0] = 0x10;
    assert(map_effective_door_state(map, point(0, 0), 0, 0).state.source == MAP_MISSING);
    assert(map_wall_nibble(map, point(0, 0), 4, 0).source == MAP_MISSING);
}

int main(void)
{
    assert(!nibble_suite() && !field_suite());
    controls();
    saved_bp_overlap();
    printf("047B: %u comparisons (%u errors, %u residue); 0350: %u comparisons (%u errors); "
           "14 mutants rejected\n", walls, wall_errors, residues, fields, field_errors);
    return 0;
}
