/* OVL_0038_30A5, slot 132: use the mode at BP+6 and far item and
 * actor pointers at BP+8 and BP+0Ch. On a zero mode byte and a low
 * nibble mismatch, clear item +34h and pass the new high nibble to
 * 007F with the actor. Set DS:6821 only after that call returns. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

/* DS:49F3 - byte compared with 5 before calling 00BA:2B88 */
/* DS:6819 - byte set to 8 before the DS:49F3 test */
/* DS:6821 - byte set to 1 after 007F */

DOS16_CALL_FAR(00BA, 2B88)
DOS16_CALL_FAR(00B0, 007F)

enum {
    ARG_MODE = 6,
    ARG_ITEM_OFF = 8,
    ARG_ITEM_SEG = 0xA,
    ARG_ACTOR = 0xC,
    ITEM_OFF = -4,
    ITEM_SEG = -2,
    HIGH_NIBBLE = -5,
    FIELD_34 = 0x34,   /* UNKNOWN: FIELD_34 - item byte cleared on mismatch */
    FIELD_3D = 0x3D,   /* UNKNOWN: FIELD_3D - item byte supplying the comparison and call nibbles */
    FIELD_A0 = 0xA0,   /* UNKNOWN: FIELD_A0 - actor byte compared with the item's low nibble */
};

static bool item_needs_update(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, ARG_ITEM_OFF);
    c->dx = frame_word(m, c, ARG_ITEM_SEG);
    frame_store16(m, c, ITEM_OFF, c->ax);
    frame_store16(m, c, ITEM_SEG, c->dx);

    uint8_t mode = frame_byte(m, c, ARG_MODE);
    cmp8(c, mode, 0);
    if (mode != 0)
        return false;

    dos16_les_di_read_al(m, c, c->ss, frame_address(c, ITEM_OFF), FIELD_3D);
    set_al(c, and8(c, get_al(c), 0x0F));
    c->di = les(m, c, c->ss, frame_address(c, ARG_ACTOR));
    uint8_t actor_a0 = rd8(m, c->es, (uint16_t)(c->di + FIELD_A0));
    cmp8(c, get_al(c), actor_a0);
    return get_al(c) != actor_a0;
}

static bool update_item_and_actor(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, frame_address(c, ITEM_OFF));
    wr8(m, c->es, (uint16_t)(c->di + FIELD_34), 0);

    /* The clear can alias the saved pointer. Read +3Dh through it again. */
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, ITEM_OFF), FIELD_3D);
    clear_ah(c);
    set_cl(c, 4);
    c->ax = shr16(c, c->ax, get_cl(c));
    frame_store8(m, c, HIGH_NIBBLE, get_al(c));

    wr8(m, c->ds, PR_DAMAGE_EFFECT_FLAGS, 8);
    uint8_t byte_49f3 = rd8(m, c->ds, PR_GAME_MODE);
    cmp8(c, byte_49f3, 5);
    /* UNKNOWN: call_00BA_2B88 - no stack arguments, only called when DS:49F3 is 5; no result tested */
    if (byte_49f3 == 5 && !call_00BA_2B88(m, c, 0x30FB))
        return false;

    push_frame_far_pointer(m, c, ARG_ACTOR);
    push_byte_arg(m, c, frame_byte(m, c, HIGH_NIBBLE));
    PUSH_BYTE_ARGS(m, c, 0, 0);
    /* UNKNOWN: call_00B0_007F - actor and three AX words with AL = saved nibble, 0, 0; no result tested */
    if (!call_00B0_007F(m, c, 0x3110))
        return false;
    wr8(m, c->ds, PR_IS_CHARACTER_VIEW_REDRAW_PENDING, 1);
    return true;
}

static void ovl_0038_30a5(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 6);
    if (item_needs_update(m, c) && !update_item_and_actor(m, c))
        return;
    LEAVE_FRAME(m, c, 0xA);
}

DOS16_HANDLER(pr_clear_item_byte_and_dispatch_actor_update_on_nibble_mismatch, 0x30A5u, ovl_0038_30a5)
