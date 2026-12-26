/* OVL_0038_165D (GAME.OVR unit 38h): member of the family "call near 1545 with the record pointer and
 * one byte" (docs/readable/FAMILY_TEMPLATE.md). Original: src/recovered/overlay_u38_handler_165d_dos16.c. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"
#include "poolrad/readable/family_u38_entries.h"

DOS16_CALL_NEAR(1545)

U38_RECORD_VALUE_ENTRY(ovl_0038_165d, 0x165Du, call_near_1545, 0, 0x166D, 0x00C, 0x0A)
