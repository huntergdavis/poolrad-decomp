#include "input.h"
#include <stdlib.h>
#include <string.h>

struct pr_lr_pad {
    struct pr_lr_pad *next;
    unsigned port;
    uint16_t buttons;
    uint8_t direction;
    bool selected, connected;
};

static int poll(void *user, pr_event *out)
{
    pr_lr_input *s = user;
    if (s->next == s->count)
        return 0;
    *out = s->events[s->next++];
    return 1;
}

static void push(pr_lr_input *s, pr_event e)
{
    if (s->next == s->count)
        s->next = s->count = 0;
    if (s->count == s->capacity) {
        size_t cap = s->capacity ? s->capacity * 2u : 32u;
        pr_event *next;
        if (cap < s->capacity || cap > SIZE_MAX / sizeof *next ||
            !(next = realloc(s->events, cap * sizeof *next))) {
            s->failed = 1;
            return;
        }
        s->events = next;
        s->capacity = cap;
    }
    s->events[s->count++] = e;
}

int pr_lr_input_select(pr_lr_input *s, unsigned port, unsigned device)
{
    pr_lr_pad **link = &s->pads;
    if (port == UINT32_MAX)
        return 0; /* connection ID port + 1 must be nonzero */
    while (*link && (*link)->port < port)
        link = &(*link)->next;
    if (!*link || (*link)->port != port) {
        pr_lr_pad *p = calloc(1, sizeof *p);
        if (!p)
            return 0;
        p->port = port;
        p->next = *link;
        *link = p;
    }
    (*link)->selected = (device & RETRO_DEVICE_MASK) == RETRO_DEVICE_JOYPAD;
    return 1;
}

int pr_lr_input_default(pr_lr_input *s)
{
    return (s->pads && s->pads->port == 0u) || pr_lr_input_select(s, 0, RETRO_DEVICE_JOYPAD);
}

static uint16_t read_pad(retro_input_state_t state, unsigned port)
{
    uint16_t mask = 0;
    unsigned i;
    if (state)
        for (i = 0; i <= RETRO_DEVICE_ID_JOYPAD_R3; ++i)
            if (state(port, RETRO_DEVICE_JOYPAD, 0, i))
                mask |= (uint16_t)(1u << i);
    return mask;
}

static unsigned pressed(uint16_t mask, unsigned button)
{
    return (mask >> button) & 1u;
}

static uint8_t direction(uint16_t mask)
{
    static const uint8_t directions[3][3] = {
        {PR_DIR_NW, PR_DIR_N, PR_DIR_NE}, {PR_DIR_W, PR_DIR_NEUTRAL, PR_DIR_E},
        {PR_DIR_SW, PR_DIR_S, PR_DIR_SE},
    };
    unsigned x = 1u + pressed(mask, RETRO_DEVICE_ID_JOYPAD_RIGHT) - pressed(mask, RETRO_DEVICE_ID_JOYPAD_LEFT);
    unsigned y = 1u + pressed(mask, RETRO_DEVICE_ID_JOYPAD_DOWN) - pressed(mask, RETRO_DEVICE_ID_JOYPAD_UP);
    return directions[y][x];
}

void pr_lr_input_sample(pr_lr_input *s, retro_input_state_t state)
{
    static const uint16_t buttons[] = {
        [RETRO_DEVICE_ID_JOYPAD_B] = PR_PAD_SOUTH,
        [RETRO_DEVICE_ID_JOYPAD_A] = PR_PAD_EAST,
        [RETRO_DEVICE_ID_JOYPAD_Y] = PR_PAD_WEST,
        [RETRO_DEVICE_ID_JOYPAD_X] = PR_PAD_NORTH,
        [RETRO_DEVICE_ID_JOYPAD_SELECT] = PR_PAD_SELECT,
        [RETRO_DEVICE_ID_JOYPAD_START] = PR_PAD_START,
        [RETRO_DEVICE_ID_JOYPAD_L] = PR_PAD_L,
        [RETRO_DEVICE_ID_JOYPAD_R] = PR_PAD_R,
        [RETRO_DEVICE_ID_JOYPAD_L2] = PR_PAD_LT,
        [RETRO_DEVICE_ID_JOYPAD_R2] = PR_PAD_RT,
        [RETRO_DEVICE_ID_JOYPAD_L3] = PR_PAD_L_STICK,
        [RETRO_DEVICE_ID_JOYPAD_R3] = PR_PAD_R_STICK,
    };
    pr_lr_pad *p;
    for (p = s->pads; p; p = p->next) {
        uint32_t id = (uint32_t)p->port + 1u;
        uint16_t now, changed;
        uint8_t dir;
        unsigned i;
        if (p->selected != p->connected) {
            push(s, (pr_event){.type = p->selected ? PR_EVENT_PAD_CONNECT : PR_EVENT_PAD_DISCONNECT,
                               .device = id, .pad_kind = PR_PAD_GAMEPAD});
            p->connected = p->selected;
            p->buttons = 0;
            p->direction = PR_DIR_NEUTRAL;
        }
        if (!p->connected)
            continue;
        now = read_pad(state, p->port);
        dir = direction(now);
        if (dir != p->direction) {
            push(s, (pr_event){.type = PR_EVENT_PAD_DIRECTION, .device = id, .direction = dir});
            p->direction = dir;
        }
        changed = now ^ p->buttons;
        for (i = 0; i < sizeof buttons / sizeof buttons[0]; ++i)
            if (buttons[i] && pressed(changed, i))
                push(s, (pr_event){.type = PR_EVENT_PAD_BUTTON, .device = id,
                    .button = buttons[i], .down = (uint8_t)pressed(now, i)});
        p->buttons = now;
    }
}

static uint16_t keycode(unsigned key)
{
    if (key >= 0x20u && key <= 0x7eu)
        return (uint16_t)key;
    if (key >= RETROK_F1 && key <= RETROK_F10)
        return (uint16_t)(PR_KEY_F1 + key - RETROK_F1);
    switch (key) {
    case RETROK_BACKSPACE: return PR_KEY_BACKSPACE;
    case RETROK_TAB: return PR_KEY_TAB;
    case RETROK_RETURN: case RETROK_KP_ENTER: return PR_KEY_ENTER;
    case RETROK_ESCAPE: return PR_KEY_ESCAPE;
    case RETROK_UP: return PR_KEY_UP;
    case RETROK_DOWN: return PR_KEY_DOWN;
    case RETROK_LEFT: return PR_KEY_LEFT;
    case RETROK_RIGHT: return PR_KEY_RIGHT;
    case RETROK_HOME: return PR_KEY_HOME;
    case RETROK_END: return PR_KEY_END;
    case RETROK_PAGEUP: return PR_KEY_PAGE_UP;
    case RETROK_PAGEDOWN: return PR_KEY_PAGE_DOWN;
    case RETROK_INSERT: return PR_KEY_INSERT;
    case RETROK_DELETE: return PR_KEY_DELETE;
    case RETROK_KP5: return PR_KEY_KEYPAD_CENTER;
    default: return PR_KEY_NONE;
    }
}

void pr_lr_input_key(pr_lr_input *s, bool down, unsigned key, uint32_t text, uint16_t mods)
{
    uint16_t code = keycode(key);
    uint8_t mapped = (uint8_t)(((mods & RETROKMOD_SHIFT) ? PR_MOD_SHIFT : 0) |
                               ((mods & RETROKMOD_CTRL) ? PR_MOD_CTRL : 0) |
                               ((mods & RETROKMOD_ALT) ? PR_MOD_ALT : 0));
    if (code)
        push(s, (pr_event){.type = PR_EVENT_KEY, .key = code, .down = down, .mods = mapped});
    if (down && text && text <= UINT32_C(0x10ffff) && (text < 0xd800u || text > 0xdfffu))
        push(s, (pr_event){.type = PR_EVENT_TEXT, .codepoint = text});
}

void pr_lr_input_reset(pr_lr_input *s)
{
    pr_lr_pad *p;
    s->service = (pr_input){.user = s, .poll_event = poll};
    s->count = s->next = 0;
    s->failed = 0;
    for (p = s->pads; p; p = p->next) {
        p->connected = false;
        p->buttons = 0;
        p->direction = PR_DIR_NEUTRAL;
    }
}

void pr_lr_input_close(pr_lr_input *s)
{
    while (s->pads) {
        pr_lr_pad *next = s->pads->next;
        free(s->pads);
        s->pads = next;
    }
    free(s->events);
    memset(s, 0, sizeof *s);
}
