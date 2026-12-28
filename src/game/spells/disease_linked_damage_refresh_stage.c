/* OVL_0038_1168, GAME.OVR unit 38h [1168h,11F9h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"

DOS16_CALL_NEAR(001F)
DOS16_CALL_FAR(00B0, 007F)
DOS16_CALL_FAR(00BA, 0767)
DOS16_CALL_FAR(00BA, 2199)
DOS16_CALL_FAR(00B0, 0052)

/* OVL_0038_1168 - Turbo Pascal routine, 5 argument words (a far pointer at
 * bp+0Ch), 4 bytes of locals. Asks local routine 001Fh, then depending on
 * AL and record field 11Bh calls 00B0:007F / 00BA:0767 or 00BA:2199 /
 * 00B0:0052 with the caller's pointer. */

/* PUSH the word stored at a frame slot. */
static void push_frame_word(machine *m, cpu *c, uint16_t slot)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot)));
}

/* PUSH the caller's far pointer: segment word bp+0Eh first. */
static void push_caller_pointer(machine *m, cpu *c)
{
    push_frame_word(m, c, 0x0E);
    push_frame_word(m, c, 0x0C);
}

/* MOV AL,value; PUSH AX (AX is pushed whole). */
static void push_al(machine *m, cpu *c, uint8_t v)
{
    set_al(c, v);
    push16(m, c, c->ax);
}

/* Everything between prologue and epilogue. False = callee never returned. */
static bool body(machine *m, cpu *c)
{
    /* local routine 001Fh with the pointer, 2Ch, field 3 and 0Ah */
    push_caller_pointer(m, c);
    push_al(m, c, 0x2C);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 8));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 3)));
    push16(m, c, c->ax);
    c->ax = 0x0A;
    push16(m, c, c->ax);
    if (!call_near_001F(m, c, 0x1187))
        return false;

    /* OR AL,AL; JE ends the routine when zero */
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0)
        return true;

    /* field 11Bh of the record at bp+0Ch; JBE (<=1) goes to the 2199 path */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
    uint8_t field = rd8(m, c->es, (uint16_t)(c->di + 0x11B));
    cmp8(c, field, 1);
    if (field > 1) {
        /* flag 6819h off; 00B0:007F with 1,0,0; if 49F3h isn't 5, 00BA:0767 */
        wr8(m, c->ds, PR_DAMAGE_EFFECT_FLAGS, 0);
        push_caller_pointer(m, c);
        push_al(m, c, 1);
        push_al(m, c, 0);
        push_al(m, c, 0);
        if (!call_00B0_007F(m, c, 0x11AF))
            return false;
        uint8_t mode = rd8(m, c->ds, PR_GAME_MODE);
        cmp8(c, mode, 5);
        if (mode != 5) {
            push16(m, c, rd16(m, c->ds, 0x5D94));
            push16(m, c, rd16(m, c->ds, 0x5D92));
            if (!call_00BA_0767(m, c, 0x11C3))
                return false;
        }
        return true;                    /* JMP to 11F3h */
    }

    /* 11C5h, field 11Bh is 0 or 1: 00BA:2199 with the pointer, 1Fh and the local at bp-4 */
    push_caller_pointer(m, c);
    push_al(m, c, 0x1F);
    c->di = (uint16_t)(c->bp - 4);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_00BA_2199(m, c, 0x11D8))
        return false;

    /* OR AL,AL; JNE ends it; otherwise 00B0:0052 with 1Fh,0,FFh,0 */
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0) {
        push_caller_pointer(m, c);
        push_al(m, c, 0x1F);
        c->ax = xor16(c, c->ax, c->ax);   /* XOR AX,AX */
        push16(m, c, c->ax);
        push_al(m, c, 0xFF);
        push_al(m, c, 0);
        if (!call_00B0_0052(m, c, 0x11F3))
            return false;
    }
    return true;
}

static void ovl_0038_1168(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 4);          /* SUB SP,4: the first call sees these FLAGS */
    if (!body(m, c))
        return;                            /* a callee did not come back */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 10);                        /* five argument words */
}

DOS16_HANDLER(pr_disease_linked_damage_refresh_stage, 0x1168u, ovl_0038_1168)
