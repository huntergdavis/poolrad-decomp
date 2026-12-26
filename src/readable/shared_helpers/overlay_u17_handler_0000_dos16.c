/* OVL_0017_0000, GAME.OVR unit 17h [0000h,004Ah).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0709, 0C3F)
DOS16_CALL_FAR(0A40, 02FD)
DOS16_CALL_FAR(0899, 0104)

/* Frame slots of this routine: the argument word at bp+6, the two words stored
   at bp-4 and bp-2, and the two compared words at bp-8 and bp-6. */
static const int P6 = 6;
static const int M2 = -2;
static const int M4 = -4;
static const int M6 = -6;
static const int M8 = -8;

/* The tests at 2Ah and 31h. True when they leave the loop (JG, or JAE when
   DX matches the word at bp-6); false sends control to the call at 36h (JL). */
static bool leaves_loop(machine *m, cpu *c)
{
    uint16_t high = rd16(m, c->ss, frame_address(c, M6));
    cmp16(c, c->dx, high);
    if ((int16_t)c->dx > (int16_t)high)
        return true;                     /* JG at 2Dh */
    if ((int16_t)c->dx < (int16_t)high)
        return false;                    /* JL at 2Fh */
    uint16_t low = rd16(m, c->ss, frame_address(c, M8));
    cmp16(c, c->ax, low);
    return c->ax >= low;                 /* JAE at 34h: CF clear */
}

/* Everything between the prologue and the epilogue. False when a callee
   did not come back. */
static bool body(machine *m, cpu *c)
{
    if (!call_0709_0C3F(m, c, 0x000B))
        return false;
    wr16(m, c->ss, frame_address(c, M4), c->ax);
    wr16(m, c->ss, frame_address(c, M2), c->dx);

    /* AX = 64h, multiplied by the word at bp+6 into DX:AX; DX is cleared, then
       AX and DX are added back to the two words just stored (ADC uses CF). */
    c->ax = 0x64;
    mul16(c, rd16(m, c->ss, frame_address(c, P6)));
    c->dx = xor16(c, c->dx, c->dx);
    c->ax = add16(c, c->ax, rd16(m, c->ss, frame_address(c, M4)));
    c->dx = adc16(c, c->dx, rd16(m, c->ss, frame_address(c, M2)));
    wr16(m, c->ss, frame_address(c, M8), c->ax);
    wr16(m, c->ss, frame_address(c, M6), c->dx);

    for (;;) {
        if (!call_0709_0C3F(m, c, 0x002A))
            return false;
        if (leaves_loop(m, c))
            break;

        /* The call at 36h runs, and the loop repeats only while AL is zero. */
        if (!call_0A40_02FD(m, c, 0x003B))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0)
            break;                      /* JE at 3Dh */
    }

    return call_0899_0104(m, c, 0x0044);
}

static void ovl_0017_0000(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 8);       /* SUB SP,8 sets FLAGS that reach the first call */

    if (!body(m, c))
        return;                     /* a callee did not come back: change nothing more */

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 2);
}

DOS16_HANDLER(pr_ovl_0017_0000, 0x0000u, ovl_0017_0000)
