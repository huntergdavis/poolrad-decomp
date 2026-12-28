#include "internal.h"

/* 03BD:031F, low-byte predicate only. See U3BD_IN_GRID_031F.md. */
bool map_is_in_map_grid(MapPoint point)
{
    return (uint8_t)point.x < 16 && (uint8_t)point.y < 16;
}
