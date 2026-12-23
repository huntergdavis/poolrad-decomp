/* OVL_0038_0A65, GAME.OVR unit 38h [0A65h,0B11h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_FAR(00BA, 0BB8)
DOS16_CALL_FAR(00BA, 09E3)

/* Offsets in this routine's stack frame. */
enum { REC = 0x0C };

/* PUSH word [bp+N+2] ; PUSH word [bp+N] -- far pointer, segment word first. */
static void push_frame_pointer(machine *m, cpu *c, uint16_t slot)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot)));
}

/* MOV AL,value ; PUSH AX (AH keeps whatever it held). */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* les di, ptr [bp + 0xc] ; les di, ptr es:[di + 0x108] -- DI = rec^.rec^ */
static void load_inner(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + REC));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
}

static bool body(machine *m, cpu *c)
{
    /* if rec^.rec^.used <> 0 then report the pointer to the runtime */
    load_inner(m, c);
    uint8_t used = rd8(m, c->es, (uint16_t)(c->di + 2));
    cmp8(c, used, 0);
    if (used != 0) {
        push_frame_pointer(m, c, REC);
        c->di = (uint16_t)(c->bp - 0x0C);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = 0x0A59;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x0A8F))
            return false;
        push_al(m, c, 0x0A);
        push_al(m, c, 0x01);
        if (!call_00BA_16EC(m, c, 0x0A9A))
            return false;
    }

    /* clear both marks on rec^ */
    load_inner(m, c);
    wr8(m, c->es, (uint16_t)(c->di + 2), 0);
    load_inner(m, c);
    wr8(m, c->es, (uint16_t)(c->di + 1), 0);

    push_frame_pointer(m, c, REC);
    if (!call_00BA_0BB8(m, c, 0x0ABF))
        return false;

    /* at 0ABF: if rec^.key <= '$' then rec^.key := '2' else rec^.key := rec^.key - 2 */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + REC));
    uint8_t key = rd8(m, c->es, (uint16_t)(c->di + 0x112));
    cmp8(c, key, 0x34);
    if (key <= 0x34) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + REC));
        wr8(m, c->es, (uint16_t)(c->di + 0x112), 0x32);
    } else {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + REC));
        uint16_t here = (uint16_t)(c->di + 0x112);
        wr8(m, c->es, here, sub8(c, rd8(m, c->es, here), 2));
    }

    /* copy rec^.key into rec^.prev */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + REC));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x112)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + REC));
    wr8(m, c->es, (uint16_t)(c->di + 0x111), get_al(c));

    /* if this is the current pointer (5d92/5d94) then hand it to 00BA:09E3 */
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + REC));
    c->dx = rd16(m, c->ss, (uint16_t)(c->bp + REC + 2));
    uint16_t curseg = rd16(m, c->ds, 0x5D94);
    cmp16(c, c->dx, curseg);
    if (c->dx != curseg)
        return true;
    uint16_t curoff = rd16(m, c->ds, 0x5D92);
    cmp16(c, c->ax, curoff);
    if (c->ax != curoff)
        return true;

    push_frame_pointer(m, c, REC);
    return call_00BA_09E3(m, c, 0x0B0B);
}

static void ovl_0038_0a65(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0C);   /* SUB SP,12 sets FLAGS that survive to the first call */
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 10);
}

DOS16_HANDLER(pr_ovl_0038_0a65, 0x0A65u, ovl_0038_0a65)
