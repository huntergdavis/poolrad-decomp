/* OVL_005E_2908, GAME.OVR unit 5Eh [2908h,298Ah).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00BA, 23B7)
DOS16_CALL_NEAR(0123)

/* Frame slots used by this routine: the words at bp-7 and bp-5, the bytes
   at bp-3, bp-2 and bp-1, and the two argument words at bp+6 and bp+8. */
static const int M7 = -7;
static const int M5 = -5;
static const int M3 = -3;
static const int M2 = -2;
static const int M1 = -1;
static const int P6 = 6;
static const int P8 = 8;

static uint16_t frame(cpu *c, int delta)
{
    return (uint16_t)(c->bp + delta);
}

/* PUSH word [bp + 8] then word [bp + 6]: the far pointer held in the frame,
   segment word first, then offset; feeds the lcall at 292Dh. */
static void push_frame_far(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, frame(c, P8)));
    push16(m, c, rd16(m, c->ss, frame(c, P6)));
}

/* PUSH word [bp - 5] then word [bp - 7]: the same two slots in the other
   order; feeds the near call at 294Eh. */
static void push_pair_far(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, frame(c, M5)));
    push16(m, c, rd16(m, c->ss, frame(c, M7)));
}

/* LES DI, PTR [bp - 7]: DI becomes the word there, ES the word after it. */
static void pair_pointer(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, frame(c, M7));
}

/* The loop from the pair read at 291Fh back to 291Fh. Returns false only when
   a callee did not come back. */
static bool loop(machine *m, cpu *c)
{
    for (;;) {
        c->ax = rd16(m, c->ss, frame(c, M7));
        c->ax = or16(c, c->ax, rd16(m, c->ss, frame(c, M5)));
        if (c->ax == 0)
            break;

        push_frame_far(m, c);
        if (!call_00BA_23B7(m, c, 0x2932))
            return false;

        pair_pointer(m, c);
        uint8_t probe = rd8(m, c->es, (uint16_t)(c->di + 0x10E));
        cmp8(c, get_al(c), probe);
        if (get_al(c) == probe) {
            /* Only now is the byte at es:[di + 10Dh] tested, and the near call
               is made only when it is not zero. */
            uint8_t gate = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
            cmp8(c, gate, 0);
            if (gate != 0) {
                push_pair_far(m, c);
                if (!call_near_0123(m, c, 0x2951))
                    return false;

                /* AH is cleared, AX shifts right one, AL is kept at bp-3. */
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->ax = shr16(c, c->ax, 1);
                wr8(m, c->ss, frame(c, M3), get_al(c));

                set_al(c, rd8(m, c->ss, frame(c, M3)));
                uint8_t previous = rd8(m, c->ss, frame(c, M2));
                cmp8(c, get_al(c), previous);
                if (get_al(c) > previous) {
                    /* JBE at 295Eh keeps bp-2; only a larger AL replaces it. */
                    set_al(c, rd8(m, c->ss, frame(c, M3)));
                    wr8(m, c->ss, frame(c, M2), get_al(c));
                }
            }
        }

        /* 2966h: the pair is read again from the pointer at bp-7 and stored back. */
        pair_pointer(m, c);
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
        wr16(m, c->ss, frame(c, M7), c->ax);
        wr16(m, c->ss, frame(c, M5), c->dx);
    }
    return true;
}

static void ovl_005e_2908(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 8);       /* SUB SP,8 leaves FLAGS that reach the first call */
    wr8(m, c->ss, frame(c, M2), 0);
    c->ax = rd16(m, c->ds, 0x5D96);
    c->dx = rd16(m, c->ds, 0x5D98);
    wr16(m, c->ss, frame(c, M7), c->ax);
    wr16(m, c->ss, frame(c, M5), c->dx);

    if (!loop(m, c))
        return;                     /* a callee did not come back: change nothing more */

    /* 297Bh: bp-2 is copied to bp-1, then read back into AL. */
    set_al(c, rd8(m, c->ss, frame(c, M2)));
    wr8(m, c->ss, frame(c, M1), get_al(c));
    set_al(c, rd8(m, c->ss, frame(c, M1)));

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_find_max_halved_value_of_eligible_party_members, 0x2908u, ovl_005e_2908)
