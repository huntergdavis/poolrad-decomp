/* Typed trial only. See docs/re/MAP_TYPED_TRIAL.md for the evidence boundary. */
#ifndef POOLRAD_GAME_MAP_H
#define POOLRAD_GAME_MAP_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    int8_t x, y;
    uint8_t facing;
} PartyPosition;

/* Unknown meanings: gate byte, packed nibbles and two-bit fields.
 * Each non-null page points at 256 bytes. Page 2 is never read. */
typedef struct {
    uint8_t byte_84dc;
    const uint8_t *page0, *page1, *page3;
} MapView;

typedef enum {
    MAP_GATE,         /* out of range and no wrap */
    MAP_RESIDUE,      /* unmatched selector: explicit fallback byte */
    MAP_ZERO_NIBBLE,  /* 0350 default on a zero nibble */
    MAP_READ,
    MAP_MISSING       /* required page unavailable */
} MapSource;

typedef struct {
    PartyPosition used;
    MapSource source;
    uint8_t nibble, value;
} MapQuery;

bool map_in_grid(int8_t x, int8_t y);                                      /* 031F */
MapQuery map_nibble(const MapView *view, PartyPosition p, uint8_t residue); /* 047B */
MapQuery map_field(const MapView *view, PartyPosition p, uint8_t residue);  /* 0350 */

/* Unknown record type and fields. Links are opaque identities, zero ends
 * the list. Keep the selected record separate from the traversal cursor:
 * outside calls can change either, the result byte, or the view. */
typedef uint32_t MapLink;
typedef struct {
    uint8_t byte_10, byte_16;
} MapFields;

typedef struct {
    MapView view;
    PartyPosition party;
    uint8_t residue;
    MapLink current, selected;
    uint8_t found;
    uint8_t *byte_6dde;
    const uint8_t *indexed_2736, *indexed_273f; /* 256 bytes each; meaning unknown */
} MapScan;

typedef struct {
    void *context;
    MapFields (*fields)(void *, MapLink);
    MapLink (*next)(void *, MapLink);
    bool (*call_00b0_0048)(void *, uint8_t, uint8_t, uint8_t *result);
    bool (*call_0109)(void *, int16_t x, int16_t y, uint8_t facing);
} MapAccess;

typedef enum { SCAN_COMPLETE, SCAN_MISSING_PAGE, SCAN_STOPPED } ScanStatus;

/* 0294: start at current. On completion the result is scan->found.
 * Access functions and data pointers must be valid when reached. */
ScanStatus map_scan(MapScan *scan, const MapAccess *access);

#endif
