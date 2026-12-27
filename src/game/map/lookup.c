/* Typed forms of OVL_03BD_031F, 047B and 0350. The meaning of the
 * selectors outside their role in these packed reads is unknown. */
#include "map.h"

bool map_in_grid(int8_t x, int8_t y)
{
    return x >= 0 && x < 16 && y >= 0 && y < 16;
}

static int8_t edge(int8_t coordinate)
{
    if (coordinate < 0) return 15;
    if (coordinate > 15) return 0;
    return coordinate;
}

static bool locate(const MapView *view, PartyPosition *p)
{
    if (map_in_grid(p->x, p->y)) return true;
    if (view->byte_84dc == 0 || view->byte_84dc == 10) return false;
    p->x = edge(p->x);
    p->y = edge(p->y);
    return true;
}

static unsigned cell(PartyPosition p)
{
    return 16u * (unsigned)p.y + (unsigned)p.x;
}

MapQuery map_nibble(const MapView *view, PartyPosition p, uint8_t residue)
{
    if (!locate(view, &p))
        return (MapQuery){p, MAP_GATE, 0, 0};

    if (p.facing > 6 || (p.facing & 1))
        return (MapQuery){p, MAP_RESIDUE, residue, residue};

    const uint8_t *page = p.facing < 4 ? view->page0 : view->page1;
    if (!page)
        return (MapQuery){p, MAP_MISSING, 0, 0};

    uint8_t packed = page[cell(p)];
    uint8_t nibble = (p.facing & 2) ? packed & 15 : packed >> 4;
    return (MapQuery){p, MAP_READ, nibble, nibble};
}

MapQuery map_field(const MapView *view, PartyPosition p, uint8_t residue)
{
    if (!locate(view, &p))
        return (MapQuery){p, MAP_GATE, 0, 0};

    MapQuery q = map_nibble(view, p, residue);
    if (q.source == MAP_MISSING) return q;
    if (q.source == MAP_RESIDUE || !q.nibble) {
        if (q.source == MAP_READ) q.source = MAP_ZERO_NIBBLE;
        q.value = 1;
    } else if (!view->page3) {
        q.source = MAP_MISSING;
    } else {
        q.value = (view->page3[cell(p)] >> p.facing) & 3;
    }
    return q;
}
