/* OVL_0038_1699 (GAME.OVR unit 38h): member of the family "roll dice, then call near 15EB with the record
 * pointer and the result" (docs/readable/FAMILY_TEMPLATE.md). Dice 2 and 8, no bonus, mode byte 0.
 * Original: src/recovered/overlay_u38_handler_1699_dos16.c. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"
#include "poolrad/readable/family_u38_entries.h"

DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_NEAR(15EB)

U38_DICE_THEN_NEAR_ENTRY(ovl_0038_1699, 0x1699u, call_near_15EB, 2, 8, 0, 0, 0, 0x16AD, 0x16B7, 0x0C, 10)
