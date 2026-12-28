#include "dispatch_frame.h"
#include <stdlib.h>

static uint8_t read_key_field(void *ctx, MapKeyField field)
{
    Frame *f = ctx;
    cpu *c = f->c;
    switch (field) {
    case KEY_MODE: set_al(c, rd8(f->m, c->ds, 0x49fa)); return get_al(c);
    case KEY_PREVIOUS_MODE: return rd8(f->m, c->ds, 0x49f9);
    case KEY_DONE: return frame_byte(f->m, c, -2);
    case KEY_EXTENDED: return frame_byte(f->m, c, -4);
    case KEY_SAVED: set_al(c, frame_byte(f->m, c, -3)); return get_al(c);
    case KEY_VIEW: return rd8(f->m, c->ds, 0x6aac);
    case KEY_BUSY: {
        uint16_t at = window_address(f, 0x5d92, 0x10c);
        return rd8(f->m, c->es, at);
    }
    case KEY_FACING: return rd8(f->m, c->ds, PR_PARTY_FACING);
    case KEY_MESSAGE_CLEAR: return rd8(f->m, c->ds, PR_IS_MESSAGE_AREA_CLEARED);
    default: abort();
    }
}

static void write_key_field(void *ctx, MapKeyField field, uint8_t value)
{
    Frame *f = ctx;
    cpu *c = f->c;
    switch (field) {
    case KEY_PREVIOUS_MODE: wr8(f->m, c->ds, 0x49f9, value); break;
    case KEY_DONE: frame_store8(f->m, c, -2, value); break;
    case KEY_SAVED: frame_store8(f->m, c, -3, value); break;
    case KEY_VIEW:
        set_al(c, 0);
        if (value) c->ax = inc16(c, c->ax);
        wr8(f->m, c->ds, 0x6aac, value);
        break;
    case KEY_FACING: wr8(f->m, c->ds, PR_PARTY_FACING, value); break;
    case KEY_WALL: wr8(f->m, c->ds, PR_FACING_MAP_NIBBLE, value); break;
    case KEY_MESSAGE_CLEAR: wr8(f->m, c->ds, PR_IS_MESSAGE_AREA_CLEARED, value); break;
    default: abort();
    }
}

static bool view_allowed(void *ctx)
{
    Frame *f = ctx;
    uint16_t at = window_address(f, 0x49d2, 0x1f6);
    uint16_t word = read_word(f, f->c->es, at);
    cmp16(f->c, word, 0);
    return word == 0;
}

static uint16_t search(void *ctx)
{
    Frame *f = ctx;
    cpu *c = f->c;
    uint16_t at = window_address(f, 0x49d6, 0x594);
    return read_word(f, c->es, at);
}

static void store_search(void *ctx, uint16_t value)
{
    Frame *f = ctx;
    cpu *c = f->c;
    c->ax = or16(c, value, 0); /* logical result flags for both XOR and OR */
    uint16_t at = window_address(f, 0x49d6, 0x594);
    write_word(f, c->es, at, c->ax);
}

static void sync_clock(void *ctx)
{
    Frame *f = ctx;
    cpu *c = f->c;
    c->ax = read_word(f, c->ds, 0x49e5);
    write_word(f, c->ds, 0x49ed, c->ax);
}

static void turn(void *ctx, uint8_t from, uint8_t delta, uint8_t facing)
{
    Frame *f = ctx;
    cpu *c = f->c;
    c->ax = from;
    if (delta == 2) {
        c->ax = inc16(c, c->ax);
        c->ax = inc16(c, c->ax);
    } else c->ax = add16(c, c->ax, delta);
    c->cx = 8;
    c->dx = c->ax / 8;
    c->ax = facing;
    wr8(f->m, c->ds, PR_PARTY_FACING, facing);
}

static bool text(Frame *f, unsigned local, uint16_t literal, uint16_t resume)
{
    local_arg(f, local);
    address_arg(f, f->c->cs, literal);
    return outside(f, 0x0af8, 0x0b0b, resume);
}

static bool service(void *ctx, MapKeySet set, MapKeyCall call, uint8_t arg, uint8_t *reply)
{
    Frame *f = ctx;
    cpu *c = f->c;
    bool grid = set == MAP_GRID;
    switch (call) {
    case KEY_BANNER: {
        static const uint16_t copy[] = {0xbd0, 0xbea, 0xc04}, draw[] = {0xbdb, 0xbf5, 0xc0f};
        if (!text(f, 0x37, 0x984, copy[arg])) return false;
        byte_arg(f, arg);
        byte_arg(f, 9 + arg);
        return outside(f, 0x3e9, 0x34, draw[arg]);
    }
    case KEY_BANNERS_READY: return outside(f, 0xba, 0x2b5e, 0xc14);
    case KEY_PROMPT: return text(f, 0x33, 0x97a, grid ? 0x9b7 : 0xc27);
    case KEY_INPUT:
        address_arg(f, c->ds, grid ? 0x4b6 : 0x4df);
        input_args(f, true);
        if (!outside(f, 0x3c5, 0x2a, grid ? 0x9d5 : 0xc45)) return false;
        *reply = get_al(c);
        return true;
    case KEY_DRAW:
        party_args(f);
        return outside(f, 0x3d5, 0x39, !arg ? 0xa12 : arg == 4 ? 0xaf7 : arg == 6 ? 0xb3e : 0xb83);
    case KEY_NOTICE_TEXT: return text(f, 0x3b, 0x97b, 0xa23);
    case KEY_NOTICE: byte_arg(f, 14); return outside(f, 0x709, 0xd68, 0xa2b);
    case KEY_CAST: return outside(f, 0x75, 0x2a, grid ? 0xa42 : 0xc5a);
    case KEY_VIEW_PARTY:
        local_arg(f, 0x2e);
        return outside(f, 0x85, 0x39, grid ? 0xa52 : 0xc6a);
    case KEY_CLOCK:
        byte_arg(f, 1);
        byte_arg(f, 2);
        return outside(f, 0x8c, 0x25, grid ? 0xa9d : 0xcb5);
    case KEY_UP: return local_call(f, 0x68d, 0xab5);
    case KEY_TURN_SOUND:
        push(f, read_word(f, c->ds, 0x2628));
        return outside(f, 0x8ae, 0xdc, arg == 6 ? 0xb19 : 0xb5e);
    case KEY_LOOKUP_WALL:
        party_args(f);
        if (!outside(f, 0x3d5, 0x2a, arg == 4 ? 0xae3 : arg == 6 ? 0xb2a : 0xb6f)) return false;
        *reply = get_al(c);
        return true;
    case KEY_OTHER: byte_arg(f, arg); return outside(f, 0x85, 0x52, grid ? 0xb8e : 0xcfd);
    case KEY_REFRESH_MEMBER:
        push(f, read_word(f, c->ds, 0x5d94));
        push(f, read_word(f, c->ds, 0x5d92));
        return outside(f, 0xba, 0x767, grid ? 0xb9b : 0xd0a);
    case KEY_DISPLAY: return outside(f, 0xba, 0x290b, grid ? 0xba0 : 0xd13);
    case KEY_CLEAR_MESSAGE:
        byte_arg(f, 1);
        byte_arg(f, 0x11);
        byte_arg(f, 0x26);
        byte_arg(f, 0x16);
        return outside(f, 0x3f1, 0x137, 0xd3a);
    }
    abort();
}

static void run(machine *m, cpu *c)
{
    Frame f = pair_frame(m, c);
    MapKeyOps ops = {&f, read_key_field, write_key_field, clear_counter, view_allowed,
                     search, store_search, sync_clock, turn, service, observe_byte};
    push(&f, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x3c);
    uint8_t result;
    if (!map_dispatch_exploration_keys(&ops, &result)) return;
    frame_store8(m, c, -1, result);
    set_al(c, frame_byte(m, c, -1));
    c->sp = c->bp;
    finish(&f);
}

DOS16_HANDLER(typed_keys, 0x0989, run)
