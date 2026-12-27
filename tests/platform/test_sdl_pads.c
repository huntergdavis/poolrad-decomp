/* Native SDL queue -> the same translator used by the window host. */
#include "sdl_host.h"
#if defined(PR_USE_SDL3)
#include <SDL3/SDL_main.h>
#endif

#undef NDEBUG
#include <assert.h>
#include <stdio.h>

#if defined(PR_USE_SDL3) || SDL_VERSION_ATLEAST(2, 0, 14)
static pr_sdl_pad *pads;

static pr_event next_for(uint32_t device, uint8_t kind)
{
    SDL_Event raw;
    SDL_PumpEvents();
    while (SDL_PeepEvents(&raw, 1, SDL_GETEVENT, PR_SDLEV(FIRSTEVENT, FIRST),
                          PR_SDLEV(LASTEVENT, LAST)) == 1) {
        pr_event e = {0};
        if (pr_sdl_pad_event(&pads, &raw, &e) && e.device == device && e.type == kind)
            return e;
    }
    fprintf(stderr, "missing translated event %u for device %u\n", (unsigned)kind, (unsigned)device);
    assert(0);
    return (pr_event){0};
}
#endif

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;
#if defined(PR_USE_SDL3) || SDL_VERSION_ATLEAST(2, 0, 14)
    SDL_Joystick *a, *b;
    uint32_t id_a, id_b;
    pr_event e;
#if defined(PR_USE_SDL3)
    SDL_VirtualJoystickDesc desc;
    SDL_JoystickID va, vb;
    assert(SDL_Init(SDL_INIT_GAMEPAD));
    SDL_INIT_INTERFACE(&desc);
    desc.type = SDL_JOYSTICK_TYPE_UNKNOWN;
    desc.naxes = 2;
    desc.nbuttons = 1;
    va = SDL_AttachVirtualJoystick(&desc);
    assert(va != 0);
    a = SDL_OpenJoystick(va);
    assert(a);
    id_a = (uint32_t)va;
#else
    int va, vb;
    assert(SDL_Init(SDL_INIT_GAMECONTROLLER) == 0);
    va = SDL_JoystickAttachVirtual(SDL_JOYSTICK_TYPE_UNKNOWN, 2, 1, 0);
    assert(va >= 0);
    a = SDL_JoystickOpen(va);
    assert(a);
    assert(SDL_JoystickInstanceID(a) >= 0);
    id_a = (uint32_t)SDL_JoystickInstanceID(a) + 1u;
#endif
    e = next_for(id_a, PR_EVENT_PAD_CONNECT);
    assert(e.pad_kind == PR_PAD_JOYSTICK);
#if defined(PR_USE_SDL3)
    vb = SDL_AttachVirtualJoystick(&desc);
    assert(vb && (b = SDL_OpenJoystick(vb)) != NULL);
    id_b = (uint32_t)vb;
#else
    vb = SDL_JoystickAttachVirtual(SDL_JOYSTICK_TYPE_UNKNOWN, 2, 1, 0);
    assert(vb >= 0 && (b = SDL_JoystickOpen(vb)) != NULL);
    assert(SDL_JoystickInstanceID(b) >= 0);
    id_b = (uint32_t)SDL_JoystickInstanceID(b) + 1u;
#endif
    assert(id_a != id_b);
    e = next_for(id_b, PR_EVENT_PAD_CONNECT);
    assert(e.pad_kind == PR_PAD_JOYSTICK);
#if defined(PR_USE_SDL3)
    assert(SDL_SetJoystickVirtualAxis(a, 0, 24000));
    SDL_UpdateJoysticks();
#else
    assert(SDL_JoystickSetVirtualAxis(a, 0, 24000) == 0);
    SDL_JoystickUpdate();
#endif
    e = next_for(id_a, PR_EVENT_PAD_DIRECTION);
    assert(e.direction == PR_DIR_E);
#if defined(PR_USE_SDL3)
    assert(SDL_DetachVirtualJoystick(vb));
    SDL_CloseJoystick(b);
#else
    assert(SDL_JoystickDetachVirtual(vb) == 0);
    SDL_JoystickClose(b);
#endif
    (void)next_for(id_b, PR_EVENT_PAD_DISCONNECT);
#if defined(PR_USE_SDL3)
    assert(SDL_SetJoystickVirtualButton(a, 0, true));
    SDL_UpdateJoysticks();
#else
    assert(SDL_JoystickSetVirtualButton(a, 0, 1) == 0);
    SDL_JoystickUpdate();
#endif
    e = next_for(id_a, PR_EVENT_PAD_BUTTON);
    assert(e.down && e.button == PR_PAD_RAW_BASE);
#if defined(PR_USE_SDL3)
    assert(SDL_DetachVirtualJoystick(va));
    SDL_CloseJoystick(a);
#else
    assert(SDL_JoystickDetachVirtual(va) == 0);
    SDL_JoystickClose(a);
#endif
    (void)next_for(id_a, PR_EVENT_PAD_DISCONNECT);
    pr_sdl_pad_close_all(&pads);
    SDL_Quit();
    puts("SDL virtual joysticks: two connections, direction, button and two disconnects passed");
    return 0;
#else
    puts("SDL2 is too old for the virtual-joystick test");
    return 77;
#endif
}
