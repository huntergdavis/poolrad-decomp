#include "internal.h"
#include <string.h>

/* Return the matching interval's upper bound (zero means no match).
 * The frame adapter also uses it to reconstruct the last comparison. */
uint8_t map_blocked_tile_limit(uint8_t tile)
{
    static const uint8_t ranges[][2] = {
        {0x4e, 0x4e}, {0x7e, 0x80}, {0x82, 0x84}, {0xa8, 0xac}, {0xae, 0xb3},
        {0xbc, 0xbc}, {0xdd, 0xde}, {0xe1, 0xe9}, {0xf5, 0xf5}
    };
    for (size_t i = 0; i < sizeof ranges / sizeof ranges[0]; ++i) {
        if (tile < ranges[i][0]) break;
        if (tile <= ranges[i][1]) return ranges[i][1];
    }
    return 0;
}

static void clamp(uint8_t *position, uint8_t maximum)
{
    if (*position >= 128) *position = 0;
    else if (*position > maximum) *position = maximum;
}

static uint8_t candidate(const MapTileOps *ops, bool y)
{
    int delta = (int8_t)ops->direction(ops->context, y);
    uint16_t coordinate = ops->window(ops->context, y ? PR_U68_0818_Y_WORD : PR_U68_0818_X_WORD);
    return (uint8_t)(coordinate + delta);
}

pr_u68_0818_status map_tile_sequence(const MapTileOps *ops, pr_u68_0818_report *report)
{
    pr_u68_0818_report local;
    pr_u68_0818_report *r = report ? report : &local;
    memset(r, 0, sizeof *r);
    if (!ops) return PR_U68_0818_ARGUMENT;

    void *ctx = ops->context;
    *ops->x = candidate(ops, false);
    *ops->y = candidate(ops, true);
    r->x_raw = *ops->x;
    r->y_raw = *ops->y;
    clamp(ops->x, PR_U68_0818_X_MAX);
    clamp(ops->y, PR_U68_0818_Y_MAX);
    r->x = *ops->x;
    r->y = *ops->y;

    uint8_t base;
    if (!ops->column_base(ctx, &base)) return PR_U68_0818_ARGUMENT;
    *ops->column = (uint8_t)(*ops->x + base);
    int column = (int8_t)*ops->column;
    uint16_t address = (uint16_t)(0x3648 + 44 * *ops->y + column);
    if (!ops->tile(ctx, address, &r->tile)) return PR_U68_0818_ARGUMENT;
    r->column = *ops->column;
    r->tile_address = address;
    r->blocked = map_blocked_tile_limit(r->tile) != 0;
    if (r->blocked) return PR_U68_0818_OK;

    r->special = (r->tile >= 0x66 && r->tile <= 0x6c) || r->tile == 0x72;
    if (r->special && !ops->window(ctx, PR_U68_0818_FLAG_WORD)) {
        r->flag_word_zero = 1;
        return ops->message(ctx, PR_U68_0818_MESSAGE_COLOR);
    }

    /* Only the portable view preflights a missing hook. An interrupted
     * machine clock call leaves both writes in place. Reload Y after X. */
    if (!ops->can_move(ctx)) return PR_U68_0818_HOOK;
    ops->store(ctx, PR_U68_0818_X_WORD, (uint16_t)(int8_t)*ops->x);
    ops->store(ctx, PR_U68_0818_Y_WORD, (uint16_t)(int8_t)*ops->y);
    r->moved = 1;
    return ops->clock(ctx, PR_U68_0818_CLOCK_N, PR_U68_0818_CLOCK_IDX, r->special)
        ? PR_U68_0818_OK : PR_U68_0818_HOOK;
}

static uint8_t direction(void *ctx, bool y)
{
    pr_u68_0818_state *s = ctx;
    return s->direction_table[s->facing + (y ? 9 : 0)];
}

static uint16_t window(void *ctx, uint16_t offset)
{
    pr_u68_0818_state *s = ctx;
    return s->window0[offset] | s->window0[offset + 1] << 8;
}

static bool read_ds(void *ctx, uint16_t address, uint8_t *value)
{
    pr_u68_0818_state *s = ctx;
    if (address >= s->ds_size) return false;
    *value = s->ds[address];
    return true;
}

static bool column_base(void *ctx, uint8_t *base)
{
    pr_u68_0818_state *s = ctx;
    return read_ds(ctx, PR_U68_0818_COLUMN_TABLE_DS + s->selector, base);
}

static pr_u68_0818_status message(void *ctx, uint8_t color)
{
    pr_u68_0818_state *s = ctx;
    if (!s->message || s->message[0] > PR_U68_0818_MESSAGE_MAX) return PR_U68_0818_MESSAGE;
    if (!s->message_hook) return PR_U68_0818_HOOK;
    s->message_hook(s->ctx, s->message, color);
    return PR_U68_0818_OK;
}

static bool can_move(void *ctx)
{
    pr_u68_0818_state *s = ctx;
    return s->clock_hook != NULL;
}

static void store(void *ctx, uint16_t offset, uint16_t value)
{
    pr_u68_0818_state *s = ctx;
    s->window0[offset] = (uint8_t)value;
    s->window0[offset + 1] = (uint8_t)(value >> 8);
}

static bool clock_call(void *ctx, uint8_t n, uint8_t index, bool special)
{
    (void)special;
    pr_u68_0818_state *s = ctx;
    s->clock_hook(s->ctx, n, index);
    return true;
}

pr_u68_0818_status map_try_tile_map_step(pr_u68_0818_state *s, pr_u68_0818_report *report)
{
    uint8_t x, y, column;
    const MapTileOps ops = {s, &x, &y, &column, direction, window, column_base, read_ds,
                            message, can_move, store, clock_call};
    bool valid = s && s->window0 && s->window0_size >= PR_U68_0818_WINDOW0_MIN_SIZE &&
                 s->direction_table && s->direction_table_size >= (size_t)s->facing + 10 && s->ds;
    return map_tile_sequence(valid ? &ops : NULL, report);
}
