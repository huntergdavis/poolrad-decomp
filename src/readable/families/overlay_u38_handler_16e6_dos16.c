/* OVL_0038_16E6 (GAME.OVR unit 38h): member of the family "roll dice, then call near 15EB with the record
 * pointer and the result" (docs/readable/FAMILY_TEMPLATE.md). Dice 1 and 9, bonus +0Ah, mode byte 0FEh.
 * Original: src/recovered/overlay_u38_handler_16e6_dos16.c. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"
#include "poolrad/readable/family_u38_entries.h"

DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_NEAR(15EB)

U38_DICE_THEN_NEAR_ENTRY(ovl_0038_16e6, 0x16E6u, call_near_15EB, 1, 9, 1, 0x000A, 0xFE, 0x16FA, 0x1707, 0x0C, 10)
