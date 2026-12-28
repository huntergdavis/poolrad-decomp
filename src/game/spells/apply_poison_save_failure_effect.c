/* OVL_0038_1545, GAME.OVR unit 38h [1545h,15DEh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00B0, 0043)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_FAR(0709, 0DBE)
DOS16_CALL_FAR(00B0, 0052)
DOS16_CALL_NEAR(0058)

/* Global slots holding the record far pointer this routine passes to its calls that take a record. */
enum { REC_SEG = 0x6828, REC_OFF = 0x6826 };

/* PUSH word ptr [6828h]; PUSH word ptr [6826h]: segment word first, then offset.
 * Both words are re-read from memory at every site, since callees may change them. */
static void push_record_pointer(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ds, REC_SEG));
    push16(m, c, rd16(m, c->ds, REC_OFF));
}

/* PUSH seg; PUSH off: a far pointer passed as two argument words. */
static void push_far_pointer(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    push16(m, c, seg);
    push16(m, c, off);
}

/* MOV AL,value; PUSH AX. AX is pushed whole, so AH keeps whatever it held. */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* The body between the prologue and the epilogue. Returns false when a callee
 * never came back, in which case the epilogue must not run. */
static bool body(machine *m, cpu *c)
{
    /* 154B-1562: follow the frame's record pointer and stash its two words. */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x08));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x0A));
    c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x0C));
    wr16(m, c->ds, REC_OFF, c->ax);
    wr16(m, c->ds, REC_SEG, c->dx);

    /* 1562-1571: the lookup call. */
    push_record_pointer(m, c);
    push_al(m, c, 0);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 6)));
    push16(m, c, c->ax);
    if (!call_00B0_0043(m, c, 0x1576))
        return false;

    /* 1576: OR AL,AL keeps AL and sets ZF; JNE at 1578 skips to the epilogue. */
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0)
        return true;

    /* 157A-158C: first string call, with the frame slot at bp-0xc. */
    push_record_pointer(m, c);
    c->di = (uint16_t)(c->bp - 0x0C);
    push_far_pointer(m, c, c->ss, c->di);
    c->di = 0x152F;
    push_far_pointer(m, c, c->cs, c->di);
    if (!call_0AF8_0B0B(m, c, 0x1591))
        return false;

    /* 1591-15A1: two more calls, no arguments for the second. */
    push_al(m, c, 0x0A);
    push_al(m, c, 0);
    if (!call_00BA_16EC(m, c, 0x159C))
        return false;
    if (!call_0709_0DBE(m, c, 0x15A1))
        return false;

    /* 15A1-15B5: the write call. */
    push_record_pointer(m, c);
    push_al(m, c, 0x37);
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    push_al(m, c, 0xFF);
    push_al(m, c, 0);
    if (!call_00B0_0052(m, c, 0x15BA))
        return false;

    /* 15BA-15D5: second string call with the slot at bp-0xa, then the local call. */
    push_record_pointer(m, c);
    push_al(m, c, 6);
    c->di = (uint16_t)(c->bp - 0x0A);
    push_far_pointer(m, c, c->ss, c->di);
    c->di = 0x153B;
    push_far_pointer(m, c, c->cs, c->di);
    if (!call_0AF8_0B0B(m, c, 0x15D4))
        return false;
    return call_near_0058(m, c, 0x15D8);
}

static void ovl_0038_1545(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0C); /* SUB SP,0C sets FLAGS that reach the first call */

    if (!body(m, c))
        return; /* a callee did not come back: change nothing more */

    c->sp = c->bp; /* 15D8: MOV SP,BP drops the locals */
    c->bp = pop16(m, c);
    retf(m, c, 6);
}

DOS16_HANDLER(pr_apply_poison_save_failure_effect, 0x1545u, ovl_0038_1545)
