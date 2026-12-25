/* OVL_005E_0123 (GAME.OVR unit 5Eh [0123h,0191h)): a combat routine with one far-pointer
 * argument (a character record, bp+6). No meaning is documented for it, so it keeps its
 * address as its name. It builds a clamped byte from character bytes +11Ch and +10Eh and
 * the word +6E4h behind DS:49D6, publishes the doubled byte at DS:681A and calls 00B0:002F.
 * Readable form of src/recovered/overlay_u5e_handler_0123_dos16.c; same machine code
 * (tools/readable/same_code.py). Names: docs/readable/NAMES.md. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"
#include "poolrad/recovered/names.h"

DOS16_CALL_FAR(00B0, 002F)

/* Frame: the argument and the locals. Two bytes of locals; the result byte at bp-1. */
enum { ARG_CHARACTER = 6, LOCAL_VALUE = -2, LOCAL_RESULT = -1, LOCALS = 2 };
enum { WORD_6E4h = 0x6E4, CLAMP_MAX = 0x60, CALL_ARGUMENT_12h = 0x12 };

/* Everything between prologue and epilogue. False = a callee never returned. */
static bool body(machine *m, cpu *c)
{
    /* The value starts as character byte +11Ch. */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_CHARACTER));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + PR_CHAR_FIELD_11Ch)));
    wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_VALUE), get_al(c));

    /* If character byte +10Eh is zero, the low byte of the word at +6E4h behind DS:49D6 is
     * added to it. */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_CHARACTER));
    uint8_t field = rd8(m, c->es, (uint16_t)(c->di + PR_CHAR_FIELD_10Eh));
    cmp8(c, field, 0);
    if (field == 0) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_VALUE)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = les(m, c, c->ds, PR_DS_49D6);
        c->ax = add16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + WORD_6E4h)));
        wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_VALUE), get_al(c));
    }

    /* DS:681D is set while the call runs. The value is clamped to 1..60h: anything below
     * 1 or above 60h becomes 1 (an unsigned byte, so 0 is the only value below 1). */
    wr8(m, c->ds, PR_DS_681D, 1);
    uint8_t v = rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_VALUE));
    cmp8(c, v, 1);
    if (v < 1) {
        wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_VALUE), 1);
    } else {
        cmp8(c, v, CLAMP_MAX);
        if (v > CLAMP_MAX)
            wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_VALUE), 1);
    }

    /* The clamped value doubled goes to DS:681A (MOV AL; XOR AH,AH; SHL AX,1). */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_VALUE)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = shl16(c, c->ax, 1);
    wr8(m, c->ds, PR_DS_681A, get_al(c));

    /* 00B0:002F with 12h and the argument pointer (segment word bp+8, offset word bp+6). */
    push_al(m, c, CALL_ARGUMENT_12h);
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_CHARACTER + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_CHARACTER)));
    if (!call_00B0_002F(m, c, 0x017D))
        return false;

    /* DS:681D is cleared; DS:681A (as the callee left it) goes through the result byte to AL. */
    wr8(m, c->ds, PR_DS_681D, 0);
    set_al(c, rd8(m, c->ds, PR_DS_681A));
    wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_RESULT), get_al(c));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_RESULT)));
    return true;
}

static void routine_005E_0123(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, LOCALS);
    if (!body(m, c))
        return;
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_ovl_005e_0123, 0x0123u, routine_005E_0123)
