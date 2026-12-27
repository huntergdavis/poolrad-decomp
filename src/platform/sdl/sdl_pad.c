#include "sdl_host.h"
#include <stdlib.h>

#if defined(PR_USE_SDL3)
typedef SDL_Gamepad pr_gamepad;
#define pad_axis gaxis
#define pad_button gbutton
#define open_pad SDL_OpenGamepad
#define close_pad SDL_CloseGamepad
#define pad_stick SDL_GetGamepadJoystick
#define is_pad SDL_IsGamepad
#define open_stick SDL_OpenJoystick
#define close_stick SDL_CloseJoystick
#define stick_id SDL_GetJoystickID
static uint32_t device_id(SDL_JoystickID id) { return (uint32_t)id; }
#else
typedef SDL_GameController pr_gamepad;
#define pad_axis caxis
#define pad_button cbutton
#define open_pad SDL_GameControllerOpen
#define close_pad SDL_GameControllerClose
#define pad_stick SDL_GameControllerGetJoystick
#define is_pad SDL_IsGameController
#define open_stick SDL_JoystickOpen
#define close_stick SDL_JoystickClose
#define stick_id SDL_JoystickInstanceID
static uint32_t device_id(SDL_JoystickID id) { return id < 0 ? 0u : (uint32_t)id + 1u; }
#endif

struct pr_sdl_pad {
    pr_sdl_pad *next;
    pr_gamepad *gamepad;
    SDL_Joystick *stick;
    uint32_t id;
    int16_t x, y;
    uint8_t dpad, hat, direction;
    uint8_t triggers;
};

static void close_device(pr_sdl_pad *p)
{
    if (p->gamepad)
        close_pad(p->gamepad);
    else
        close_stick(p->stick);
    free(p);
}

void pr_sdl_pad_close_all(pr_sdl_pad **pads)
{
    while (*pads) {
        pr_sdl_pad *p = *pads;
        *pads = p->next;
        close_device(p);
    }
}

#if defined(PR_USE_SDL3)
static int connect(pr_sdl_pad **pads, SDL_JoystickID which, pr_event *out)
#else
static int connect(pr_sdl_pad **pads, int which, pr_event *out)
#endif
{
    pr_sdl_pad *p, *it;
    pr_gamepad *g = is_pad(which) ? open_pad(which) : NULL;
    SDL_Joystick *j = g ? pad_stick(g) : open_stick(which);
    uint32_t id = j ? device_id(stick_id(j)) : 0;
    for (it = *pads; it && it->id != id; it = it->next)
        ;
    p = id && !it ? calloc(1, sizeof *p) : NULL;
    if (!p) {
        if (g)
            close_pad(g);
        else if (j)
            close_stick(j);
        return 0;
    }
    p->next = *pads;
    p->gamepad = g;
    p->stick = j;
    p->id = id;
    *pads = p;
    out->type = PR_EVENT_PAD_CONNECT;
    out->device = id;
    out->pad_kind = g ? PR_PAD_GAMEPAD : PR_PAD_JOYSTICK;
    return 1;
}

static uint16_t standard_button(unsigned b)
{
    switch (b) {
    case PR_PAD_ENUM(BUTTON_SOUTH, BUTTON_A): return PR_PAD_SOUTH;
    case PR_PAD_ENUM(BUTTON_EAST, BUTTON_B): return PR_PAD_EAST;
    case PR_PAD_ENUM(BUTTON_WEST, BUTTON_X): return PR_PAD_WEST;
    case PR_PAD_ENUM(BUTTON_NORTH, BUTTON_Y): return PR_PAD_NORTH;
    case PR_PAD_ENUM(BUTTON_LEFT_SHOULDER, BUTTON_LEFTSHOULDER): return PR_PAD_L;
    case PR_PAD_ENUM(BUTTON_RIGHT_SHOULDER, BUTTON_RIGHTSHOULDER): return PR_PAD_R;
    case PR_PAD_ENUM(BUTTON_BACK, BUTTON_BACK): return PR_PAD_SELECT;
    case PR_PAD_ENUM(BUTTON_START, BUTTON_START): return PR_PAD_START;
    case PR_PAD_ENUM(BUTTON_LEFT_STICK, BUTTON_LEFTSTICK): return PR_PAD_L_STICK;
    case PR_PAD_ENUM(BUTTON_RIGHT_STICK, BUTTON_RIGHTSTICK): return PR_PAD_R_STICK;
    case PR_PAD_ENUM(BUTTON_GUIDE, BUTTON_GUIDE): return PR_PAD_GUIDE;
    default: return 0;
    }
}

static uint8_t dpad_bit(unsigned b)
{
    switch (b) {
    case PR_PAD_ENUM(BUTTON_DPAD_UP, BUTTON_DPAD_UP): return SDL_HAT_UP;
    case PR_PAD_ENUM(BUTTON_DPAD_DOWN, BUTTON_DPAD_DOWN): return SDL_HAT_DOWN;
    case PR_PAD_ENUM(BUTTON_DPAD_LEFT, BUTTON_DPAD_LEFT): return SDL_HAT_LEFT;
    case PR_PAD_ENUM(BUTTON_DPAD_RIGHT, BUTTON_DPAD_RIGHT): return SDL_HAT_RIGHT;
    default: return 0;
    }
}

static int direction(pr_sdl_pad *p, pr_event *out)
{
    static const uint8_t dirs[3][3] = {
        {PR_DIR_NW, PR_DIR_N, PR_DIR_NE}, {PR_DIR_W, PR_DIR_NEUTRAL, PR_DIR_E},
        {PR_DIR_SW, PR_DIR_S, PR_DIR_SE},
    };
    unsigned digital = p->gamepad ? p->dpad : p->hat;
    int dx, dy;
    uint8_t dir;
    if (digital) {
        dx = !!(digital & SDL_HAT_RIGHT) - !!(digital & SDL_HAT_LEFT);
        dy = !!(digital & SDL_HAT_DOWN) - !!(digital & SDL_HAT_UP);
    } else {
        dx = (p->x > 12000) - (p->x < -12000);
        dy = (p->y > 12000) - (p->y < -12000);
    }
    dir = dirs[dy + 1][dx + 1];
    if (dir == p->direction)
        return 0;
    p->direction = dir;
    out->type = PR_EVENT_PAD_DIRECTION;
    out->direction = dir;
    return 1;
}

static int emit_button(pr_event *out, uint16_t button, int down)
{
    if (!button)
        return 0;
    out->type = PR_EVENT_PAD_BUTTON;
    out->button = button;
    out->down = (uint8_t)down;
    return 1;
}

int pr_sdl_pad_event(pr_sdl_pad **pads, const SDL_Event *event, pr_event *out)
{
    uint32_t id;
    pr_sdl_pad **link, *p;
    uint32_t kind = event->type;

    switch (kind) {
    case PR_SDLEV(JOYDEVICEADDED, JOYSTICK_ADDED):
        return connect(pads, event->jdevice.which, out);
    case PR_SDLEV(JOYDEVICEREMOVED, JOYSTICK_REMOVED):
        id = device_id(event->jdevice.which);
        break;
    case PR_SDLEV(CONTROLLERAXISMOTION, GAMEPAD_AXIS_MOTION):
        id = device_id(event->pad_axis.which);
        break;
    case PR_SDLEV(CONTROLLERBUTTONDOWN, GAMEPAD_BUTTON_DOWN):
    case PR_SDLEV(CONTROLLERBUTTONUP, GAMEPAD_BUTTON_UP):
        id = device_id(event->pad_button.which);
        break;
    case PR_SDLEV(JOYAXISMOTION, JOYSTICK_AXIS_MOTION):
        id = device_id(event->jaxis.which);
        break;
    case PR_SDLEV(JOYHATMOTION, JOYSTICK_HAT_MOTION):
        id = device_id(event->jhat.which);
        break;
    case PR_SDLEV(JOYBUTTONDOWN, JOYSTICK_BUTTON_DOWN):
    case PR_SDLEV(JOYBUTTONUP, JOYSTICK_BUTTON_UP):
        id = device_id(event->jbutton.which);
        break;
    default: return 0;
    }
    for (link = pads; *link && (*link)->id != id; link = &(*link)->next)
        ;
    p = *link;
    if (!p)
        return 0;
    out->device = id;
    switch (kind) {
    case PR_SDLEV(JOYDEVICEREMOVED, JOYSTICK_REMOVED):
        *link = p->next;
        close_device(p);
        out->type = PR_EVENT_PAD_DISCONNECT;
        return 1;
    case PR_SDLEV(CONTROLLERAXISMOTION, GAMEPAD_AXIS_MOTION): {
        unsigned axis = event->pad_axis.axis;
        int16_t value = event->pad_axis.value;
        if (!p->gamepad)
            return 0;
        if (axis == PR_PAD_ENUM(AXIS_LEFTX, AXIS_LEFTX))
            p->x = value;
        else if (axis == PR_PAD_ENUM(AXIS_LEFTY, AXIS_LEFTY))
            p->y = value;
        else if (axis == PR_PAD_ENUM(AXIS_LEFT_TRIGGER, AXIS_TRIGGERLEFT) ||
                 axis == PR_PAD_ENUM(AXIS_RIGHT_TRIGGER, AXIS_TRIGGERRIGHT)) {
            uint8_t bit = axis == PR_PAD_ENUM(AXIS_LEFT_TRIGGER, AXIS_TRIGGERLEFT) ? 1 : 2;
            int down = value > 12000;
            if (!!(p->triggers & bit) == down)
                return 0;
            p->triggers ^= bit;
            return emit_button(out, bit == 1 ? PR_PAD_LT : PR_PAD_RT, down);
        } else {
            return 0;
        }
        return direction(p, out);
    }
    case PR_SDLEV(CONTROLLERBUTTONDOWN, GAMEPAD_BUTTON_DOWN):
    case PR_SDLEV(CONTROLLERBUTTONUP, GAMEPAD_BUTTON_UP): {
        unsigned b = event->pad_button.button;
        int down = kind == PR_SDLEV(CONTROLLERBUTTONDOWN, GAMEPAD_BUTTON_DOWN);
        uint8_t bit = dpad_bit(b);
        if (!p->gamepad)
            return 0;
        if (!bit)
            return emit_button(out, standard_button(b), down);
        p->dpad = down ? (uint8_t)(p->dpad | bit) : (uint8_t)(p->dpad & ~bit);
        return direction(p, out);
    }
    case PR_SDLEV(JOYAXISMOTION, JOYSTICK_AXIS_MOTION):
        if (p->gamepad || event->jaxis.axis > 1)
            return 0;
        if (event->jaxis.axis == 0)
            p->x = event->jaxis.value;
        else
            p->y = event->jaxis.value;
        return direction(p, out);
    case PR_SDLEV(JOYHATMOTION, JOYSTICK_HAT_MOTION):
        if (p->gamepad || event->jhat.hat)
            return 0;
        p->hat = event->jhat.value;
        return direction(p, out);
    default: /* raw joystick button edge */
        return !p->gamepad && emit_button(out, (uint16_t)(PR_PAD_RAW_BASE + event->jbutton.button),
                                          kind == PR_SDLEV(JOYBUTTONDOWN, JOYSTICK_BUTTON_DOWN));
    }
}
