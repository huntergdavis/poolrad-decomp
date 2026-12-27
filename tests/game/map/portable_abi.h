#ifndef MAP_PORTABLE_ABI_H
#define MAP_PORTABLE_ABI_H

#include "poolrad/recovered/overlay_u3bd_field.h"
#include "poolrad/recovered/overlay_u3bd_nibble.h"

pr_u3bd_nibble_status trial_047b(const pr_u3bd_nibble_state *s, uint8_t x, uint8_t y,
                                 uint8_t selector, uint8_t *result, pr_u3bd_nibble_report *r);
pr_u3bd_field_status trial_0350(const pr_u3bd_field_state *s, uint8_t x, uint8_t y,
                                 uint8_t selector, uint8_t *result, pr_u3bd_field_report *r);

#endif
