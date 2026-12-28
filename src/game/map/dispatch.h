/* Private comparison interfaces. The context owns live fields, including
 * existing local bytes. A service may change them; false stops immediately. */
#ifndef POOLRAD_MAP_DISPATCH_H
#define POOLRAD_MAP_DISPATCH_H

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef enum { MAP_INACTIVE, MAP_GRID, MAP_TILE } MapKeySet;

/* Optional predicate observer for the test frame's arithmetic residue.
 * Observer results never decide a route. */
typedef void (*MapCompareByte)(void *, uint8_t, uint8_t);

static inline int map_order(void *ctx, MapCompareByte observe, uint8_t a, uint8_t b)
{
    if (observe) observe(ctx, a, b);
    return (int)a - (int)b;
}

static inline MapKeySet map_key_set(void *ctx, MapCompareByte observe, uint8_t selector)
{
    if (!map_order(ctx, observe, selector, 1)) return MAP_GRID;
    if (map_order(ctx, observe, selector, 2) >= 0 &&
        map_order(ctx, observe, selector, 4) <= 0) return MAP_TILE;
    return MAP_INACTIVE;
}

typedef enum {
    KEY_MODE, KEY_PREVIOUS_MODE, KEY_DONE, KEY_EXTENDED, KEY_SAVED,
    KEY_VIEW, KEY_BUSY, KEY_FACING, KEY_WALL, KEY_MESSAGE_CLEAR
} MapKeyField;

typedef enum {
    KEY_BANNER, KEY_BANNERS_READY, KEY_PROMPT, KEY_INPUT, KEY_DRAW,
    KEY_NOTICE_TEXT, KEY_NOTICE, KEY_CAST, KEY_VIEW_PARTY, KEY_CLOCK,
    KEY_UP, KEY_TURN_SOUND, KEY_LOOKUP_WALL, KEY_OTHER, KEY_REFRESH_MEMBER,
    KEY_DISPLAY, KEY_CLEAR_MESSAGE
} MapKeyCall;

typedef struct {
    void *ctx;
    uint8_t (*read)(void *, MapKeyField);
    void (*write)(void *, MapKeyField, uint8_t);
    void (*clear_counter)(void *);
    bool (*view_allowed)(void *);
    uint16_t (*search)(void *);
    void (*store_search)(void *, uint16_t value);
    void (*sync_clock)(void *);
    void (*turn)(void *, uint8_t from, uint8_t delta, uint8_t facing);
    /* Argument: banner index, turn delta or fallback key. Reply is used
     * only for input and wall queries. Input also supplies KEY_EXTENDED. */
    bool (*call)(void *, MapKeySet, MapKeyCall, uint8_t arg, uint8_t *reply);
    MapCompareByte compare;
} MapKeyOps;

/* Requires operations for every reached path, and a defined KEY_SAVED even without input.
 * An accepted prompt loop has no artificial iteration limit. */
bool map_dispatch_exploration_keys(const MapKeyOps *, uint8_t *result);

typedef enum { MENU_FIELD_TWO, MENU_FIELD_THREE } MapDoorMenu;
typedef enum {
    MOVE_MODE, MOVE_RESULT, MOVE_BASH_ENABLED, MOVE_PICK_ENABLED, MOVE_KNOCK_ENABLED,
    MOVE_FIRST_MARKER, MOVE_SECOND_MARKER
} MapMoveByte;
typedef enum { OFFER_BASH, OFFER_PICK, OFFER_KNOCK, OFFER_END } MapMenuPart;
typedef enum {
    MOVE_FIELD, MOVE_CHECK_PICK, MOVE_FIND_KNOCK, MOVE_CHECK_KNOCK,
    MOVE_CLEAR, MOVE_PROMPT, MOVE_BASH, MOVE_PICK, MOVE_KNOCK,
    MOVE_COMMIT, MOVE_BLOCKED, MOVE_TILE_STEP, MOVE_GRID_DISPLAY, MOVE_TILE_DISPLAY,
    MOVE_FINISH_BUFFER, MOVE_RELEASE_FIRST, MOVE_RELEASE_SECOND
} MapMoveCall;

typedef struct {
    void *ctx;
    uint8_t (*read)(void *, MapMoveByte);
    void (*write)(void *, MapMoveByte, uint8_t);
    uint16_t (*counter)(void *);
    void (*clear_counter)(void *);
    void (*begin_menu)(void *, MapDoorMenu);
    bool (*offer)(void *, MapMenuPart);
    bool (*only_end)(void *, bool *equal);
    /* Replies are bytes except MOVE_FIND_KNOCK: nonzero for a non-nil
     * record. No reply is required on refusal or for a void service. */
    bool (*call)(void *, MapMoveCall, uint8_t *reply);
    MapCompareByte compare;
} MapMoveOps;

bool map_dispatch_movement(const MapMoveOps *);

#endif
