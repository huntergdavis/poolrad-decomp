#include "poolrad/input_map.h"

uint32_t pr_input_action(const pr_input_binding *bindings, size_t count,
                         const pr_event *event)
{
    uint16_t control;
    size_t i;

    if (!bindings || !event)
        return 0;
    switch (event->type) {
    case PR_EVENT_KEY:
        if (!event->down || !event->key)
            return 0;
        control = event->key;
        break;
    case PR_EVENT_POINTER:
    case PR_EVENT_PAD_BUTTON:
        if (!event->down || !event->button)
            return 0;
        control = event->button;
        break;
    case PR_EVENT_PAD_DIRECTION:
        if (event->direction == PR_DIR_NEUTRAL)
            return 0;
        control = event->direction;
        break;
    default:
        return 0;
    }

    for (i = 0; i < count; ++i) {
        const pr_input_binding *b = &bindings[i];
        if (b->event != event->type || b->control != control)
            continue;
        if (b->event == PR_EVENT_KEY &&
            (event->mods & b->mods_mask) != b->mods_value)
            continue;
        if ((b->event == PR_EVENT_PAD_BUTTON || b->event == PR_EVENT_PAD_DIRECTION) &&
            b->device && b->device != event->device)
            continue;
        if (b->event == PR_EVENT_POINTER) {
            if (b->pointer != event->pointer)
                continue;
            if (b->area.w && b->area.h &&
                ((int32_t)event->x < b->area.x ||
                 (int32_t)event->x >= (int32_t)b->area.x + b->area.w ||
                 (int32_t)event->y < b->area.y ||
                 (int32_t)event->y >= (int32_t)b->area.y + b->area.h))
                continue;
        }
        return b->action;
    }
    return 0;
}

uint32_t pr_text_pick(const uint32_t *glyphs, size_t count, size_t *selection,
                      pr_pick_action action)
{
    if (!glyphs || !count || !selection)
        return 0;
    if (*selection >= count)
        *selection = 0;
    switch (action) {
    case PR_PICK_PREVIOUS:
        *selection = *selection ? *selection - 1 : count - 1;
        break;
    case PR_PICK_NEXT:
        *selection = *selection == count - 1 ? 0 : *selection + 1;
        break;
    case PR_PICK_CHOOSE:
        return glyphs[*selection];
    }
    return 0;
}
