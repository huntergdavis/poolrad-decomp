#include "dispatch_frame.h"
#include <stdlib.h>

typedef struct {
    Frame frame;
    MapDoorMenu field;
} MoveFrame;

static uint8_t read_move(void *ctx, MapMoveByte field)
{
    Frame *f = ctx;
    cpu *c = f->c;
    switch (field) {
    case MOVE_MODE: set_al(c, rd8(f->m, c->ds, 0x49fa)); return get_al(c);
    case MOVE_RESULT: return frame_byte(f->m, c, -1);
    case MOVE_BASH_ENABLED: return rd8(f->m, c->ds, PR_IS_BASH_MENU_OPTION_ENABLED);
    case MOVE_PICK_ENABLED: return rd8(f->m, c->ds, PR_IS_LOCK_PICKING_AVAILABLE);
    case MOVE_KNOCK_ENABLED: return rd8(f->m, c->ds, 0x6de0);
    default: abort();
    }
}

static void write_move(void *ctx, MapMoveByte field, uint8_t value)
{
    Frame *f = ctx;
    cpu *c = f->c;
    switch (field) {
    case MOVE_RESULT: frame_store8(f->m, c, -1, value); break;
    case MOVE_PICK_ENABLED: wr8(f->m, c->ds, PR_IS_LOCK_PICKING_AVAILABLE, value); break;
    case MOVE_FIRST_MARKER: wr8(f->m, c->ds, 0x6b00, value); break;
    case MOVE_SECOND_MARKER: wr8(f->m, c->ds, 0x6b05, value); break;
    default: abort();
    }
}

static uint16_t counter(void *ctx)
{
    Frame *f = ctx;
    uint16_t at = window_address(f, 0x49d6, 0x592);
    uint16_t word = read_word(f, f->c->es, at);
    cmp16(f->c, word, 0xff);
    return word;
}

static void begin_menu(void *ctx, MapDoorMenu field)
{
    MoveFrame *state = ctx;
    state->field = field;
    frame_store8(state->frame.m, state->frame.c, -0x2b, 0);
}

static bool offer(void *ctx, MapMenuPart part)
{
    /* Return sites for load, append, truncating store. The prefix only
     * stores, without first loading the temporary. */
    static const struct { uint16_t load, append, store; } sites[2][4] = {
        {{0, 0, 0xdd3}, {0xdf5, 0xdff, 0xe0d}, {0xe2f, 0xe39, 0xe47}, {0xe57, 0xe61, 0xe6f}},
        {{0, 0, 0xf12}, {0xf34, 0xf3e, 0xf4c}, {0xf6e, 0xf78, 0xf86}, {0xf96, 0xfa0, 0xfae}}
    };
    static const uint16_t literal[] = {0xd4c, 0xd51, 0xd57, 0xd5e};
    Frame *f = ctx;
    MapDoorMenu block = ((MoveFrame *)ctx)->field;
    if (part != OFFER_BASH) {
        local_arg(f, 0x12c);
        local_arg(f, 0x2b);
        if (!outside(f, 0xaf8, 0xb0b, sites[block][part].load)) return false;
    }
    address_arg(f, f->c->cs, literal[part]);
    if (part != OFFER_BASH && !outside(f, 0xaf8, 0xb98, sites[block][part].append)) return false;
    local_arg(f, 0x2b);
    f->c->ax = 0x28;
    push(f, f->c->ax);
    return outside(f, 0xaf8, 0xb25, sites[block][part].store);
}

static bool only_end(void *ctx, bool *equal)
{
    Frame *f = ctx;
    bool second = ((MoveFrame *)ctx)->field == MENU_FIELD_THREE;
    local_arg(f, 0x2b);
    address_arg(f, f->c->cs, 0xd5e);
    if (!outside(f, 0xaf8, 0xc10, second ? 0xfbd : 0xe7e)) return false;
    *equal = flag_z(f->c);
    return true;
}

static bool service(void *ctx, MapMoveCall call, uint8_t *reply)
{
    Frame *f = ctx;
    cpu *c = f->c;
    bool second = ((MoveFrame *)ctx)->field == MENU_FIELD_THREE;
    switch (call) {
    case MOVE_FIELD:
        party_args(f);
        if (!outside(f, 0x3d5, 0x2f, 0xda3)) return false;
        break;
    case MOVE_CHECK_PICK:
    case MOVE_CHECK_KNOCK:
        byte_arg(f, call == MOVE_CHECK_PICK ? 6 : 5);
        if (!local_call(f, 0x236, call == MOVE_CHECK_KNOCK ? 0xf5a : second ? 0xf20 : 0xde1))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        break;
    case MOVE_FIND_KNOCK:
        byte_arg(f, 0x1f);
        if (!local_call(f, 0x5ee, 0xe1b)) return false;
        c->ax = or16(c, c->ax, c->dx);
        *reply = c->ax != 0;
        return true;
    case MOVE_CLEAR:
        party_args(f);
        return local_call(f, 0, second ? 0xfcf : 0xe90);
    case MOVE_PROMPT:
        local_arg(f, 0x35);
        address_arg(f, c->cs, 0xd64);
        if (!outside(f, 0xaf8, 0xb0b, second ? 0xfe0 : 0xea1)) return false;
        local_arg(f, 0x2b);
        input_args(f, false);
        if (!outside(f, 0x3c5, 0x2a, second ? 0xffe : 0xebf)) return false;
        frame_store8(f->m, c, -0x2c, get_al(c));
        set_al(c, frame_byte(f->m, c, -0x2c));
        break;
    case MOVE_BASH:
        if (!local_call(f, 0x294, second ? 0x100c : 0xecd)) return false;
        break;
    case MOVE_PICK:
        if (!local_call(f, 0x4df, 0xeda)) return false;
        break;
    case MOVE_KNOCK:
        if (!local_call(f, 0x648, second ? 0x1024 : 0xee7)) return false;
        break;
    case MOVE_COMMIT: return local_call(f, 0x73b, 0x1031);
    case MOVE_BLOCKED:
        push(f, read_word(f, c->ds, 0x2622));
        return outside(f, 0x8ae, 0xdc, 0x103c);
    case MOVE_TILE_STEP: return local_call(f, 0x818, 0x1069);
    case MOVE_GRID_DISPLAY: return outside(f, 0xba, 0x290b, 0x1041);
    case MOVE_TILE_DISPLAY: return outside(f, 0xba, 0x290b, 0x106e);
    case MOVE_FINISH_BUFFER:
        address_arg(f, c->ds, 0x6abe);
        return outside(f, 0x3d0, 0x2f, 0x1085);
    case MOVE_RELEASE_FIRST:
    case MOVE_RELEASE_SECOND:
        address_arg(f, c->ds, call == MOVE_RELEASE_FIRST ? 0x6b01 : 0x6b06);
        return outside(f, 0x464, 0x2595, call == MOVE_RELEASE_FIRST ? 0x108f : 0x1099);
    default: abort();
    }
    *reply = get_al(c);
    return true;
}

static void run(machine *m, cpu *c)
{
    MoveFrame state = {.frame = pair_frame(m, c)};
    Frame *f = &state.frame;
    MapMoveOps ops = {f, read_move, write_move, counter, clear_counter, begin_menu,
                      offer, only_end, service, observe_byte};
    push(f, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x12c);
    if (!map_dispatch_movement(&ops)) return;
    c->sp = c->bp;
    finish(f);
}

DOS16_HANDLER(typed_move, 0x0d6d, run)
