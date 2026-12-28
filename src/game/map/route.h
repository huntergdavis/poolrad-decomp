#ifndef POOLRAD_PRIVATE_MAP_ROUTE_H
#define POOLRAD_PRIVATE_MAP_ROUTE_H

#include "poolrad/game/map_route.h"
#include "internal.h"
#include "dispatch.h"

typedef struct {
    pr_map_binding binding;
    pr_map_result status;
    uint8_t *ds, *geo, *w0, *w1, *member;
    MapSegment segment;
    uint16_t ss;
} MapRoute;

int map_area_call(void *, uint16_t, uint16_t, uint8_t *, cpu *);
bool map_eligible(MapRoute *, uint8_t, uint8_t *);
bool map_roll(MapRoute *, uint8_t, uint8_t, uint8_t *);
pr_u68_far map_member_view(MapRoute *, pr_u68_mutable_segment_view *);
bool map_find_knock(MapRoute *, pr_u68_far *);

#ifdef POOLRAD_TYPED_MAPS
typedef struct {
    MapRoute *route;
    machine *machine;
    cpu *edge;
    uint8_t key, done, ext, result;
    uint8_t prompt[256], menu[41], work[256];
} MapBoundary;
bool map_completed(MapBoundary *, bool);
static inline const uint8_t *map_literal(MapBoundary *b, unsigned offset)
{
    return b->machine->ram + 16u * b->route->binding.area_cs + offset;
}
bool map_route_up(MapRoute *);
bool map_route_field(MapRoute *, uint8_t *);
bool map_route_pick(MapRoute *, uint8_t *);
bool map_route_bash(MapRoute *, uint8_t *);
bool map_route_knock(MapRoute *, uint8_t *);
bool map_route_clear(MapRoute *);
bool map_route_step(MapBoundary *);
#endif
#endif
