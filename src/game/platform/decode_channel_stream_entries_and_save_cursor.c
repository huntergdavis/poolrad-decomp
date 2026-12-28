/* RES_08AE_160B: advance the timer driver's channel at DS:SI, using the
 * stream offset in [SI+2]. Commands change fields and stream position;
 * entries set the tick count. Save the continuation (zero when stopped)
 * and return near. No outside calls or ports here; flat RAM only, no
 * device latches, interrupt timing or audio output. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    CHANNELS_LEFT = 0x01D9, CHANNEL_STRIDE = 0x01DA,
    SAVED_CHANNEL = 0x0201, CHANNEL_BASE = 0x0203, VALUE_TABLE = 0x0205,
    RETURN_POSITION = 0x0207,
    /* UNKNOWN: DS_0209 - byte array, slot 4 minus channels left cleared at zero ticks */
    DS_0209 = 0x0209,
    COMMAND_TABLE = 0x0221
};

/* Channel word offsets from SI or the selected channel base in DI. */
enum {
    TICKS = 0, STREAM = 2,
    /* Resolved: PR_CHANNEL_BASELINE_WORD - Selected driver-channel baseline word initialized from biased-index lookup. */
    PR_CHANNEL_BASELINE_WORD = 4,
    /* Resolved: PR_CHANNEL_CURRENT_OUTPUT_WORD - Selected driver-channel current output word seeded with the same lookup result as baseline. */
    PR_CHANNEL_CURRENT_OUTPUT_WORD = 8,
    TICK_MULTIPLIER = 0x0E, INDEX_BIAS = 0x12, SECOND_TICKS = 0x14,
    /* Resolved: PR_CHANNEL_ENTRY_TABLE_OFF - Selected driver's channel entry-table offset word reset to zero. */
    PR_CHANNEL_ENTRY_TABLE_OFF = 0x18,
    /* Resolved: PR_CHANNEL_ENTRY_ADVANCE_COUNTDOWN - Selected driver channel's entry-table advance countdown initialized to one. */
    PR_CHANNEL_ENTRY_ADVANCE_COUNTDOWN = 0x1A
};

enum {
    RESET_FIELDS = 0xFA, RESUME_STREAM = 0xFB, CALL_STREAM = 0xFC,
    SELECT_AND_RESET = 0xFD, COUNTED_JUMP = 0xFE, SET_FIELD = 0xFF
};

static void clear_high_index(cpu *c)
{
    uint8_t high = (uint8_t)(c->bx >> 8);
    c->bx = (uint16_t)((sub8(c, high, high) << 8) | get_bl(c));
}

static void multiply_byte(cpu *c, uint8_t factor)
{
    c->ax = (uint16_t)(get_al(c) * factor);
    bool high = get_ah(c) != 0;
    dos16_flags(c, get_al(c), 0x80, high, false, high);
}

static void next_tag(machine *m, cpu *c)
{
    set_bl(c, rd8(m, c->ds, c->di));
    c->di = inc16(c, c->di);
}

/* Only FA..FF reach this point. The six words at DS:0221 are live:
 * if one was redirected to another supported command, follow that one.
 * For any other target at +162A, return 0 to report a transfer without
 * following the jump. IP stays at entry (160Bh); CS is unchanged.
 * The unsupported dispatch does not touch SP or access the stack. */
static uint8_t command_selector(machine *m, cpu *c)
{
    static const uint16_t targets[] = {0x164E, 0x16AC, 0x16B3, 0x1645, 0x162E, 0x167F};
    uint8_t selector = get_bl(c);
    clear_high_index(c);
    set_bl(c, sub8(c, selector, RESET_FIELDS));
    set_bl(c, add8(c, get_bl(c), get_bl(c)));
    uint16_t target = rd16(m, c->ds, (uint16_t)(COMMAND_TABLE + c->bx));
    if (target == targets[selector - RESET_FIELDS])
        return selector;
    for (size_t i = 0; i < sizeof targets / sizeof targets[0]; ++i)
        if (targets[i] == target)
            return (uint8_t)(RESET_FIELDS + i);
    return 0;
}

/* The holes are live too: leave ticks, stream, multiplier and second
 * tick counter alone. No combined stores across adjacent fields. */
static void reset_fields(machine *m, cpu *c)
{
    c->bx = sub16(c, c->bx, c->bx);
    for (unsigned field = 4; field <= 0x24; field += 2) {
        if (field != TICK_MULTIPLIER && field != SECOND_TICKS)
            wr16(m, c->ds, (uint16_t)(c->si + field), c->bx);
    }
}

static void counted_jump(machine *m, cpu *c)
{
    next_tag(m, c);
    c->bx = get_bl(c);
    c->ax = rd16(m, c->ds, c->di);
    c->di = add16(c, c->di, 2);

    /* Zero jumps unconditionally. Only decrementing 1 to 0 falls through. */
    uint16_t counter = (uint16_t)(c->si + c->bx);
    uint16_t count = rd16(m, c->ds, counter);
    cmp16(c, count, 0);
    if (count != 0) {
        uint16_t remaining = dec16(c, rd16(m, c->ds, counter));
        wr16(m, c->ds, counter, remaining);
        if (remaining == 0)
            return;
    }
    c->di = c->ax;
}

static bool set_field_ends_stream(machine *m, cpu *c)
{
    next_tag(m, c);
    c->bx = get_bl(c);
    c->ax = rd16(m, c->ds, c->di);
    c->di = inc16(c, c->di);
    c->di = inc16(c, c->di);
    wr16(m, c->ds, (uint16_t)(c->si + c->bx), c->ax);
    cmp8(c, get_bl(c), TICKS);
    return get_bl(c) == TICKS;
}

/* Split the biased index: a twelve-word table indexed by the remainder,
 * then shift the word by the low byte of the quotient. */
static void load_shifted_value(machine *m, cpu *c)
{
    c->cx = 0xFF;
    uint16_t before;
    do {
        set_cl(c, inc8(c, get_cl(c)));
        before = c->ax;
        c->ax = sub16(c, before, 12);
    } while (before >= 12);
    c->ax = add16(c, c->ax, 12);

    c->bx = c->ax;
    c->bx = add16(c, c->bx, c->bx);
    cmp16(c, c->di, 0x0457); /* Both outcomes at +1724 lead to +1726. */
    c->bx = add16(c, c->bx, rd16(m, c->ds, VALUE_TABLE));
    c->ax = rd16(m, c->ds, c->bx);
    c->ax = shr16(c, c->ax, get_cl(c));
    wr16(m, c->ds, (uint16_t)(c->di + PR_CHANNEL_BASELINE_WORD), c->ax);
    wr16(m, c->ds, (uint16_t)(c->di + PR_CHANNEL_CURRENT_OUTPUT_WORD), c->ax);
}

static void update_base_channel(machine *m, cpu *c)
{
    c->cx = rd16(m, c->ds, c->si);
    wr16(m, c->ds, c->di, c->cx);
    wr16(m, c->ds, (uint16_t)(c->di + SECOND_TICKS), c->cx);
    c->ax = add16(c, c->ax, rd16(m, c->ds, (uint16_t)(c->di + INDEX_BIAS)));
    wr16(m, c->ds, (uint16_t)(c->di + PR_CHANNEL_ENTRY_TABLE_OFF), 0);
    wr16(m, c->ds, (uint16_t)(c->di + PR_CHANNEL_ENTRY_ADVANCE_COUNTDOWN), 1);
    load_shifted_value(m, c);
}

/* BL is the tag. DI points to the index byte and its following duration.
 * Keep the stack round trip: the stream or a selected field can alias it. */
static void apply_entry(machine *m, cpu *c)
{
    push16(m, c, c->di);
    set_al(c, get_bl(c));
    set_cl(c, 5);
    set_al(c, shr8(c, get_al(c), get_cl(c)));
    set_cl(c, get_al(c));
    multiply_byte(c, rd8(m, c->ds, CHANNEL_STRIDE));
    c->ax = add16(c, c->ax, rd16(m, c->ds, CHANNEL_BASE));
    c->di = c->ax;
    c->bx = pop16(m, c);
    push16(m, c, c->bx);

    /* Read the word at [SI+0Eh], but test and multiply by AL alone.
     * AL of zero or one leaves the duration byte unchanged. */
    c->ax = rd16(m, c->ds, (uint16_t)(c->si + TICK_MULTIPLIER));
    cmp8(c, get_al(c), 1);
    if (get_al(c) <= 1) {
        clear_ah(c);
        set_al(c, rd8(m, c->ds, (uint16_t)(c->bx + 1)));
    } else {
        multiply_byte(c, rd8(m, c->ds, (uint16_t)(c->bx + 1)));
    }
    wr16(m, c->ds, c->si, c->ax);

    set_al(c, rd8(m, c->ds, c->bx));
    c->ax = and16(c, c->ax, 0x7F);
    cmp16(c, c->ax, 0x7F);
    if (c->ax != 0x7F) {
        cmp8(c, get_cl(c), 0);
        if (get_cl(c) == 0)
            update_base_channel(m, c);
    }
    c->di = pop16(m, c);
}

static void read_entry_group(machine *m, cpu *c)
{
    for (;;) {
        apply_entry(m, c);
        /* Test bit 7 on a fresh read after all writes. Following tags in
         * this group are data even when they are in the command range. */
        set_al(c, rd8(m, c->ds, c->di));
        c->di = inc16(c, c->di);
        c->di = inc16(c, c->di);
        set_al(c, and8(c, get_al(c), 0x80));
        if (get_al(c) != 0)
            return;
        next_tag(m, c);
    }
}

static void save_continuation(machine *m, cpu *c)
{
    /* An indexed word store could have changed even the saved SI. */
    c->si = rd16(m, c->ds, SAVED_CHANNEL);
    uint16_t ticks = rd16(m, c->ds, c->si);
    cmp16(c, ticks, 0);
    if (ticks == 0) {
        set_bl(c, 4);
        set_bl(c, sub8(c, get_bl(c), rd8(m, c->ds, CHANNELS_LEFT)));
        clear_high_index(c);
        wr8(m, c->ds, (uint16_t)(DS_0209 + c->bx), 0);
        c->di = 0;
    }
    wr16(m, c->ds, (uint16_t)(c->si + STREAM), c->di);
}

static void advance_channel(machine *m, cpu *c)
{
    c->di = rd16(m, c->ds, (uint16_t)(c->si + STREAM));
    cmp16(c, c->di, 0);
    if (c->di == 0) {
        retn(m, c, 0);
        return;
    }

    wr16(m, c->ds, SAVED_CHANNEL, c->si);
    for (;;) {
        next_tag(m, c);
        cmp8(c, get_bl(c), RESET_FIELDS);
        if (get_bl(c) < RESET_FIELDS) {
            read_entry_group(m, c);
            break;
        }

        switch (command_selector(m, c)) {
        case RESET_FIELDS:
            reset_fields(m, c);
            break;
        case RESUME_STREAM:
            c->di = rd16(m, c->ds, RETURN_POSITION);
            break;
        case CALL_STREAM:
            c->ax = rd16(m, c->ds, c->di);
            c->di = add16(c, c->di, 2);
            wr16(m, c->ds, RETURN_POSITION, c->di);
            c->di = c->ax;
            break;
        case SELECT_AND_RESET:
            c->si = rd16(m, c->ds, c->di);
            c->di = add16(c, c->di, 2);
            c->si = add16(c, c->si, rd16(m, c->ds, CHANNEL_BASE));
            reset_fields(m, c);
            break;
        case COUNTED_JUMP:
            counted_jump(m, c);
            break;
        case SET_FIELD:
            if (!set_field_ends_stream(m, c))
                continue;
            save_continuation(m, c);
            retn(m, c, 0);
            return;
        default:
            m->status = PR_DOS16_TRANSFER;
            return;
        }
    }
    save_continuation(m, c);
    retn(m, c, 0);
}

DOS16_HANDLER(pr_decode_channel_stream_entries_and_save_cursor, 0x160B, advance_channel)
