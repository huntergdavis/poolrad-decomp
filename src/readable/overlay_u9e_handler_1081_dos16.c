/* OVL_009E_1081 (GAME.OVR unit 9Eh [1081h,10E4h), stub 00B0:006B): remove_effect_with_message.
 * Arguments: the effect number (bp+6) and the record (far pointer, bp+8). If the record's
 * effect list has a node with that number, the text "is Cured" is passed to 00BA:16EC, the
 * node is removed and 1 is returned; otherwise 0.
 * Readable form of src/recovered/overlay_u9e_handler_1081_dos16.c; same machine code
 * (tools/readable/same_code.py). Names: docs/readable/NAMES.md. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"
#include "poolrad/recovered/names.h"

DOS16_CALL_FAR(00BA, 2199)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_NEAR(0026)

/* Frame offsets relative to BP. */
static const uint16_t ARG_EFFECT = 0x0006;  /* byte: the effect number */
static const uint16_t ARG_RECORD = 0x0008;  /* far pointer: the record */
static const uint16_t LOCAL_RESULT = (uint16_t)(-0x0001); /* byte: 1 when a node was removed */
static const uint16_t LOCAL_NODE = (uint16_t)(-0x0005);   /* far pointer written by the search */
static const uint16_t LOCAL_TEXT = (uint16_t)(-0x000E);   /* 9 bytes: the Pascal string */

static bool body(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_RESULT), 0);

    /* Search the record's effect list for the effect number. */
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_RECORD + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_RECORD)));
    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_EFFECT)));
    c->di = (uint16_t)(c->bp + LOCAL_NODE);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_effect_list_find(m, c, 0x109F))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (!flag_z(c)) {
        /* Found: copy "is Cured" into the local text. */
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_RECORD + 2)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_RECORD)));
        c->di = (uint16_t)(c->bp + LOCAL_TEXT);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        push_cs_pointer(m, c, PR_LITERAL_IS_CURED);
        if (!call_str_load(m, c, 0x10B8))
            return false;

        /* Hand the text to 00BA:16EC: two byte-valued words, 0Ah and 1. */
        push_al(m, c, 0x0A);
        push_al(m, c, 1);
        if (!call_00BA_16EC(m, c, 0x10C3))
            return false;

        /* Remove the node that the search found. */
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_RECORD + 2)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_RECORD)));
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_EFFECT)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + LOCAL_NODE + 2)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + LOCAL_NODE)));
        if (!call_near_effect_list_remove(m, c, 0x10D7))
            return false;

        wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_RESULT), 1);
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_RESULT)));
    return true;
}

static void remove_effect_with_message(machine *m, cpu *c)
{
    enter_frame(m, c, 0x000E);
    if (!body(m, c))
        return;
    leave_frame(m, c, 6);
}

DOS16_HANDLER(pr_ovl_009e_1081, 0x1081u, remove_effect_with_message)
