/* OVL_0038_0058, GAME.OVR unit 38h [0058h,010Dh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_FAR(00B0, 0061)
DOS16_CALL_FAR(00B0, 002F)
DOS16_CALL_FAR(03E0, 0075)
DOS16_CALL_FAR(0709, 0DBE)
DOS16_CALL_FAR(00BA, 17E3)
DOS16_CALL_FAR(00BA, 0767)

/*
 * OVL_0038_0058 (entry IP 0058h, retf 0xa -- five argument words).
 *
 * Prologue: push bp; bp = sp; sub sp, 0x2Ah (42 bytes of locals; the
 * local buffer starts at bp-0x29). Then:
 *  1. call_0AF8_0B25 -- a string/format helper over the far pointer at
 *     [bp+6], the local buffer (SS:bp-0x29) and length 0x28.
 *  2. call_00BA_16EC -- the record ([bp+0xE],[bp+0xC]), the buffer,
 *     0x0A and 0.
 *  3. Read the record state byte at ES:[di+0x10C]. If it is 6, 7 or 8,
 *     skip to the epilogue; otherwise stamp
 *     0x10C = AL, 0x10D = 0, 0x11B = 0 and run the two 00B0 helpers
 *     (0061 then 002F with 0x0D). Then JNE 00E9: when the state byte at
 *     ES:[di+0x10D] is 0 the 03E0:0075 call runs first, but 0709:0DBE and
 *     00BA:17E3 run on BOTH paths.
 *  4. If DS:49F3h != 5, call 00BA:0767 with the far pointer stored at
 *     DS:5D92h.
 * Epilogue: mov sp, bp; pop bp; retf 0xa.
 */

/* Frame slots (relative to bp). */
enum { SRC_STRING = 0x06, ITEM = 0x0C, RECORD = 0x0E, MODE = 0x0A,
       BUFFER = 0x29 };           /* lea di, [bp - 0x29] */

/* Push the far pointer stored in the frame: segment first, then offset. */
static void push_frame_pointer(machine *m, cpu *c, uint16_t slot)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot)));
}

/* MOV AL,v; PUSH AX (high byte keeps whatever AH held). */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* CMP AL, n -- leaves the comparison flags whatever way we branch. */
static bool al_equals(cpu *c, uint8_t n)
{
    uint8_t al = get_al(c);
    sub8(c, al, n);
    return al == n;
}

/* Between prologue and epilogue. False = a callee did not come back. */
static bool body(machine *m, cpu *c)
{
    /* --- 005E: string helper over [bp+6] and the local buffer --- */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + SRC_STRING));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp - BUFFER);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 0x0028;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x0071))
        return false;

    /* --- 0071: the record-processing helper --- */
    push_frame_pointer(m, c, ITEM);   /* [bp+0xE],[bp+0xC]: pointer slot is 0xC */
    c->di = (uint16_t)(c->bp - BUFFER);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    push_al(m, c, 0x0A);
    push_al(m, c, 0x00);
    if (!call_00BA_16EC(m, c, 0x0087))
        return false;

    /* --- 0087: read the record's state byte; 6, 7 and 8 end here --- */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ITEM));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x10C)));
    bool skip = al_equals(c, 7) || al_equals(c, 6) ||
                al_equals(c, 8);   /* JNE 9D: the rest runs only when AL is not 6, 7 or 8 */
    if (skip)
        return true;                    /* flags of CMP AL,8 survive */

    /* --- 009D: stamp the record fields, re-reading the pointer each time --- */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + MODE)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ITEM));
    wr8(m, c->es, (uint16_t)(c->di + 0x10C), get_al(c));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ITEM));
    wr8(m, c->es, (uint16_t)(c->di + 0x10D), 0);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ITEM));
    wr8(m, c->es, (uint16_t)(c->di + 0x11B), 0);

    push_frame_pointer(m, c, ITEM);   /* [bp+0xE],[bp+0xC]: pointer slot is 0xC */
    if (!call_00B0_0061(m, c, 0x00C5))
        return false;

    push_al(m, c, 0x0D);
    push_frame_pointer(m, c, ITEM);   /* [bp+0xE],[bp+0xC]: pointer slot is 0xC */
    if (!call_00B0_002F(m, c, 0x00D3))
        return false;

    /* --- 00D3: the 03E0:0075 call only happens when state byte 0x10D is 0. --- */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ITEM));
    uint8_t state = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
    sub8(c, state, 0);                    /* CMP byte ..., 0 */
    if (state == 0) {
        push_frame_pointer(m, c, ITEM);   /* [bp+0xE],[bp+0xC] */
        if (!call_03E0_0075(m, c, 0x00E9))
            return false;
    }                                       /* JNE 00E9: skips only the call above */

    if (!call_0709_0DBE(m, c, 0x00EE))
        return false;
    if (!call_00BA_17E3(m, c, 0x00F3))
        return false;

    /* --- 00F3: DS:49F3h selects the 00BA:0767 call --- */
    uint8_t mode = rd8(m, c->ds, 0x49F3);
    sub8(c, mode, 5);                     /* CMP byte ..., 5 */
    if (mode == 5)
        return true;                    /* JE -> 0107: flags survive */

    push16(m, c, rd16(m, c->ds, 0x5D94));
    push16(m, c, rd16(m, c->ds, 0x5D92));
    return call_00BA_0767(m, c, 0x0107);
}

static void ovl_0038_0058(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x2A);      /* sub sp, 0x2a: sp AND flags matter */

    if (!body(m, c))
        return;                         /* a callee did not come back */

    c->sp = c->bp;                      /* mov sp, bp: drop the locals */
    c->bp = pop16(m, c);
    retf(m, c, 10);
}

DOS16_HANDLER(pr_ovl_0038_0058, 0x0058u, ovl_0038_0058)
