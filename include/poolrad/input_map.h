#ifndef POOLRAD_INPUT_MAP_H
#define POOLRAD_INPUT_MAP_H

#include "poolrad/platform.h"

#ifdef __cplusplus
extern "C" {
#endif

/* First matching binding wins; action IDs belong only to the calling core.
 * All actions are impulses (press, repeat or direction change), not held
 * state. Pad lifecycle and committed text are handled separately. */
struct pr_input_binding {
    uint8_t event;     /* KEY, POINTER, PAD_BUTTON or PAD_DIRECTION */
    uint8_t pointer;   /* POINTER: mouse or touch */
    uint16_t control;  /* key, changed pointer button, pad button or direction */
    uint32_t device;   /* PAD: 0 matches every ID */
    uint8_t mods_mask, mods_value; /* KEY: compare only the masked modifiers */
    pr_rect area;      /* POINTER: either zero extent matches the whole frame */
    uint32_t action;   /* 0: unbound (can shadow a later binding) */
};

uint32_t pr_input_action(const pr_input_binding *bindings, size_t count,
                         const pr_event *event);

/* Keyboard-free text composition: the core displays a caller-supplied glyph
 * list and current selection. Bind any navigation device to prev/next/choose
 * (plus backspace/finish as core actions). Choose yields the same scalar as
 * PR_EVENT_TEXT; the caller owns the name buffer and validation. */
typedef enum { PR_PICK_PREVIOUS, PR_PICK_NEXT, PR_PICK_CHOOSE } pr_pick_action;
uint32_t pr_text_pick(const uint32_t *glyphs, size_t count, size_t *selection,
                      pr_pick_action action);

#ifdef __cplusplus
}
#endif
#endif
