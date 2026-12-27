/* Exercise scan.c without a substituted symbol or any ABI adapter. */
#include "map.h"
#include <assert.h>
#include <stdio.h>

typedef struct {
    MapScan scan;
    unsigned calls, stop;
    uint8_t response;
    MapFields record;
} Test;

static MapFields fields(void *ctx, MapLink link)
{
    assert(link == 1);
    return ((Test *)ctx)->record;
}

static MapLink next(void *ctx, MapLink link)
{
    (void)ctx;
    assert(link == 1);
    return 0;
}

static bool pair(void *ctx, uint8_t a, uint8_t b, uint8_t *value)
{
    Test *t = ctx;
    assert(!t->calls && a == 1 && b == 6);
    *value = t->response;
    return ++t->calls != t->stop;
}

static bool position(void *ctx, int16_t x, int16_t y, uint8_t facing)
{
    Test *t = ctx;
    if (++t->calls == 2) {
        assert(x == -1 && y == 16 && facing == 2);
        t->scan.party = (PartyPosition){-128, 127, 255};
    } else {
        assert(t->calls == 3 && x == -256 && y == 254 && facing == 3);
    }
    return t->calls != t->stop;
}

int main(void)
{
    uint8_t low[256] = {0}, high[256] = {0}, flag = 99;
    uint8_t dx[256] = {0}, dy[256] = {0};
    dx[255] = 128;
    dy[255] = 127;
    low[15] = 1;
    high[15] = 3 << 2;
    Test t = {.record = {0x12, 0x5b}, .response = 1};
    MapAccess access = {&t, fields, next, pair, position};
    MapScan initial = {.view = {1, low, NULL, high}, .party = {-1, 16, 2},
                       .residue = 0xa5, .current = 1, .byte_6dde = &flag,
                       .indexed_2736 = dx, .indexed_273f = dy};
    for (unsigned stop = 0; stop <= 3; ++stop) {
        t.scan = initial;
        t.calls = 0;
        t.stop = stop;
        assert(map_scan(&t.scan, &access) == (stop ? SCAN_STOPPED : SCAN_COMPLETE));
        assert(t.calls == (stop ? stop : 3));
        assert(t.scan.found == (stop != 1));
    }

    t.stop = t.calls = t.response = 0;
    t.scan = initial;
    assert(map_scan(&t.scan, &access) == SCAN_COMPLETE && !t.scan.found && t.calls == 1);
    t.calls = 0;
    t.scan = initial;
    t.scan.view.page3 = NULL;
    assert(map_scan(&t.scan, &access) == SCAN_MISSING_PAGE && t.calls == 0);
    t.scan.view.page0 = NULL;
    assert(map_scan(&t.scan, &access) == SCAN_MISSING_PAGE && t.calls == 0);
    t.scan.party.facing = 255;
    t.record.byte_10 = 0;
    assert(map_scan(&t.scan, &access) == SCAN_COMPLETE && !t.scan.found && flag == 99);
    t.scan = initial;
    assert(map_scan(&t.scan, &access) == SCAN_COMPLETE && !t.scan.found && flag == 0);
    puts("0294 direct (no ABI interposition): 9 scenarios passed");
    return 0;
}
