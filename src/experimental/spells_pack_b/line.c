#include "internal.h"

/* The line services exchange a start/end tuple. Write each coordinate in
 * order: a caller-owned backing binding can alias another exchanged field. */
enum { START_X, START_Y, END_X, END_Y };

static bool outbound(BContext *c)
{
    int x = sb(state(c, B_POSITION_X));
    if (!set_word(c, B_RAY_OUTBOUND, START_X, (uint16_t)x))
        return false;
    int y = sb(state(c, B_POSITION_Y));
    if (!set_word(c, B_RAY_OUTBOUND, START_Y, (uint16_t)y))
        return false;

    int length = state(c, B_RAY_REMAINING);
    int direction = sb(state(c, B_RAY_DIRECTION));
    int from = sb(state(c, B_RAY_SOURCE_X));
    x = sb(state(c, B_POSITION_X));
    int result = sb(state(c, B_POSITION_X)) + (x - from) * direction * length;
    if (!set_word(c, B_RAY_OUTBOUND, END_X, (uint16_t)result))
        return false;
    length = state(c, B_RAY_REMAINING);
    direction = sb(state(c, B_RAY_DIRECTION));
    from = sb(state(c, B_RAY_SOURCE_Y));
    y = sb(state(c, B_POSITION_Y));
    result = sb(state(c, B_POSITION_Y)) + (y - from) * direction * length;
    return set_word(c, B_RAY_OUTBOUND, END_Y, (uint16_t)result);
}

static bool clear_line(BContext *c, BLabel line)
{
    return invoke(c, B_CLEAR_LINE, (BRequest){.amount=26,.label=line}, 0);
}

static bool sample(BContext *c, BLabel phase, uint8_t first, uint8_t second)
{
    return invoke(c, B_SAMPLE_CELL, (BRequest){.a=first,.b=second,.label=phase}, 0);
}

static bool step_outbound(BContext *c)
{
    uint16_t x = word(c, B_RAY_OUTBOUND, nil(), START_X);
    uint16_t end = word(c, B_RAY_OUTBOUND, nil(), END_X);
    if (x == end) {
        uint16_t y = word(c, B_RAY_OUTBOUND, nil(), START_Y);
        end = word(c, B_RAY_OUTBOUND, nil(), END_Y);
        if (y == end)
            return good(c);
    }

    while (walk(c)) {
        BReply result;
        if (!invoke(c, B_ADVANCE_LINE, (BRequest){.label=B_OUTBOUND}, &result) ||
            !set(c, B_RAY_OK, result.byte))
            return false;
        uint8_t y = state(c, B_RAY_CY), x_now = state(c, B_RAY_CX);
        if (!sample(c, B_OUTBOUND, y, x_now))
            return false;
        if (!state(c, B_RAY_OK))
            return good(c);
        uint8_t cell = state(c, B_RAY_CELL_B);
        if (cell && cell != state(c, B_RAY_CELL_A))
            return good(c);
        const uint8_t code = state(c, B_RAY_CELL_CODE);
        if (!code || read_cell(c, B_RAY_CATEGORY, nil(), code).byte > 1)
            return good(c);
        uint8_t step = state(c, B_RAY_STEP);
        if (step >= state(c, B_RAY_REMAINING))
            return good(c);
    }
    return false;
}

static bool inbound(BContext *c)
{
    uint8_t y = state(c, B_RAY_CY);
    if (!set(c, B_POSITION_X, y))
        return false;
    uint8_t x = state(c, B_RAY_CX);
    if (!set(c, B_POSITION_Y, x) || !clear_line(c, B_INBOUND))
        return false;
    if (!set_word(c, B_RAY_INBOUND, START_X, (uint16_t)sb(state(c, B_POSITION_X))) ||
        !set_word(c, B_RAY_INBOUND, START_Y, (uint16_t)sb(state(c, B_POSITION_Y))) ||
        !set_word(c, B_RAY_INBOUND, END_X, (uint16_t)sb(state(c, B_RAY_SOURCE_X))) ||
        !set_word(c, B_RAY_INBOUND, END_Y, (uint16_t)sb(state(c, B_RAY_SOURCE_Y))) ||
        !label(c, B_OPEN_LINE, B_INBOUND))
        return false;
    while (walk(c)) {
        BReply result;
        if (!invoke(c, B_ADVANCE_LINE, (BRequest){.label=B_INBOUND}, &result))
            return false;
        if (!result.byte)
            break;
    }
    if (state(c, B_RAY_FLAG) && state(c, B_RAY_DISTANCE) <= 8) {
        uint8_t step = state(c, B_RAY_STEP);
        if (!set(c, B_RAY_STEP, (uint8_t)(step + 8u)))
            return false;
    }
    int direction = sb(state(c, B_RAY_DIRECTION));
    return set(c, B_RAY_DIRECTION, (uint8_t)(-direction)) &&
           set(c, B_RAY_FLAG, 0) && set(c, B_RAY_CELL_A, 0);
}

static bool trace_segment(BContext *c)
{
    if (!clear_line(c, B_OUTBOUND) || !outbound(c) || !label(c, B_OPEN_LINE, B_OUTBOUND))
        return false;
    while (walk(c)) {
        uint8_t previous_y = state(c, B_RAY_CY);
        if (!set(c, B_RAY_PREV_Y, previous_y))
            return false;
        uint8_t previous_x = state(c, B_RAY_CX);
        if (!set(c, B_RAY_PREV_X, previous_x) || !step_outbound(c))
            return false;

        uint8_t cell = state(c, B_RAY_CELL_B);
        if (!set(c, B_RAY_CELL_A, cell))
            return false;
        if (!state(c, B_RAY_CELL_CODE) && !set(c, B_RAY_REMAINING, 0))
            return false;
        previous_y = state(c, B_RAY_PREV_Y);
        previous_x = state(c, B_RAY_PREV_X);
        uint8_t y = state(c, B_RAY_CY), x = state(c, B_RAY_CX);
        if (!invoke(c, B_SHOW_LINE,
                    (BRequest){.a=previous_y,.b=previous_x,.c=y,.d=x,.key=4,.value=0x32}, 0))
            return false;

        y = state(c, B_RAY_CY);
        x = state(c, B_RAY_CX);
        uint8_t first = state(c, B_INPUT_B), second = state(c, B_INPUT_A);
        if (!invoke(c, B_APPLY_LINE, (BRequest){.a=y,.b=x,.c=first,.d=second}, 0))
            return false;
        if (state(c, B_RAY_HIT) && !inbound(c))
            return false;
        const uint8_t step = state(c, B_RAY_STEP), remaining = state(c, B_RAY_REMAINING);
        if (!set(c, B_RAY_REMAINING, step < remaining ? (uint8_t)(remaining - step) : 0))
            return false;
        if (state(c, B_RAY_HIT) || !state(c, B_RAY_REMAINING))
            return good(c);
    }
    return false;
}

bool bp_86_295b(BContext *c)
{
    if (!invoke(c, B_BEGIN_LINE, (BRequest){.key=0x13}, 0))
        return false;
    uint8_t x = state(c, B_POSITION_X), y = state(c, B_POSITION_Y);
    if (!sample(c, B_ORIGIN, x, y) || !set(c, B_RAY_DIRECTION, 1))
        return false;
    BReply origin;
    if (!invoke(c, B_CASTING_X, (BRequest){.subject=binding(c, B_ACTIVE)}, &origin) ||
        !set(c, B_RAY_SOURCE_X, origin.byte) ||
        !invoke(c, B_CASTING_Y, (BRequest){.subject=binding(c, B_ACTIVE)}, &origin) ||
        !set(c, B_RAY_SOURCE_Y, origin.byte))
        return false;
    uint8_t flag = state(c, B_GATE);
    if (!set(c, B_RAY_FLAG, flag))
        return false;
    uint8_t source_x = state(c, B_RAY_SOURCE_X);
    x = state(c, B_POSITION_X);
    if (source_x == x) {
        uint8_t source_y = state(c, B_RAY_SOURCE_Y);
        y = state(c, B_POSITION_Y);
        if (source_y == y)
            return good(c);
    }
    uint8_t length = state(c, B_INPUT_C);
    if (!set(c, B_RAY_REMAINING, (uint8_t)(2u * length)) || !set(c, B_EFFECT_BUSY, 1))
        return false;
    while (state(c, B_RAY_REMAINING) != 0) {
        if (!walk(c) || !trace_segment(c))
            return false;
    }
    return set(c, B_EFFECT_BUSY, 0);
}
