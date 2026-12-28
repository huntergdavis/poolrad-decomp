/* OVL_005E_1085, GAME.OVR unit 5Eh [1085h,1130h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00B0, 002F)

/* PUSH word [off + 2] ; PUSH word [off] -- far pointer, segment word first. */
static void push_far(machine *m, cpu *c, uint16_t off)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(off + 2)));
    push16(m, c, rd16(m, c->ss, off));
}

/* MOV AL,value ; PUSH AX (AH keeps whatever it held). */
/* Everything before 1127; false = a callee never returned. */
static bool body(machine *m, cpu *c)
{
    uint16_t flag = (uint16_t)(c->bp - 1);
    wr8(m, c->ss, flag, 0);

    /* if (offset | segment) = 0 then jump to 1127 */
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + 6));
    c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp + 8)));
    if (c->ax == 0)
        return true;

    /* 109A: is this the same pointer as the one at bp+6 / bp+8? */
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + 0x0A));
    c->dx = rd16(m, c->ss, (uint16_t)(c->bp + 0x0C));
    bool same = false;
    uint16_t seg8 = rd16(m, c->ss, (uint16_t)(c->bp + 8));
    cmp16(c, c->dx, seg8);
    if (c->dx == seg8) {
        uint16_t off6 = rd16(m, c->ss, (uint16_t)(c->bp + 6));
        cmp16(c, c->ax, off6);
        same = (c->ax == off6);
    }
    if (same) {
        wr8(m, c->ss, flag, 1);
        return true;                              /* jmp 1127 */
    }

    /* 10B0: clear DS:681E, then call 00B0:002F with 1 and the pointer at bp+6 */
    wr8(m, c->ds, PR_IS_TARGET_VETOED, 0);
    push_byte_arg(m, c, 0x01);
    push_far(m, c, (uint16_t)(c->bp + 6));
    if (!call_00B0_002F(m, c, 0x10C3))
        return false;

    uint8_t byte681e = rd8(m, c->ds, PR_IS_TARGET_VETOED);
    cmp8(c, byte681e, 0);
    if (byte681e == 0) {
        /* DS:681E still 0. 10CA: save the pointer at +0Ah behind +108h of the record at bp+0Ah, store the
         * pointer from bp+6 there, and call 00B0:002F with 0 and the record */
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0A));
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x0A));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x0C));
        wr16(m, c->ss, (uint16_t)(c->bp - 5), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - 3), c->dx);

        c->ax = rd16(m, c->ss, (uint16_t)(c->bp + 6));
        c->dx = rd16(m, c->ss, (uint16_t)(c->bp + 8));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0A));
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        wr16(m, c->es, (uint16_t)(c->di + 0x0A), c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 0x0C), c->dx);

        push_byte_arg(m, c, 0x00);
        push_far(m, c, (uint16_t)(c->bp + 0x0A));
        if (!call_00B0_002F(m, c, 0x1104))
            return false;

        /* 1104: put the saved pointer back */
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 5));
        c->dx = rd16(m, c->ss, (uint16_t)(c->bp - 3));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0A));
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        wr16(m, c->es, (uint16_t)(c->di + 0x0A), c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 0x0C), c->dx);
    }

    /* 111A: local = 1 when DS:681E is 0, else 0 */
    uint8_t g = rd8(m, c->ds, PR_IS_TARGET_VETOED);
    cmp8(c, g, 0);
    set_al(c, 0);
    if (g == 0)
        c->ax = inc16(c, c->ax);
    wr8(m, c->ss, flag, get_al(c));
    return true;
}

static void ovl_005e_1085(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 6);   /* SUB SP,6 */
    if (!body(m, c))
        return;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));   /* 1127: MOV AL,BYTE [bp-1] */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_probe_with_temporary_linked_pointer_and_restore_on_return, 0x1085u, ovl_005e_1085)
