#include "dos16.h"
#define DOS16_SEG_25F3 0x2345u
#define DOS16_SEG_2608 0x2345u
#define DOS16_SEG_261E 0x2345u
DOS16_CALL_FAR(0AF8, 0254)

static uint16_t slot_ptr_off(const cpu *c) { return (uint16_t)(c->bp + 6u); }
static uint16_t saved_ptr_off(const cpu *c) { return (uint16_t)(c->bp - 6u); }
static uint16_t size_off(const cpu *c) { return (uint16_t)(c->bp - 2u); }

static void res_0464_2595(machine *m, cpu *c)
{
    uint16_t slot, saved, size;

    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 6u);

    slot = slot_ptr_off(c);
    saved = saved_ptr_off(c);
    size = size_off(c);

    /* Test the far pointer stored at the address passed in [BP+6] */
    c->di = les(m, c, c->ss, slot);
    c->ax = rd16(m, c->es, c->di);
    c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 2u)));
    if (c->ax != 0u) {
        /* Copy the target far pointer to [BP-6] */
        c->di = les(m, c, c->ss, slot);
        c->di = les(m, c, c->es, c->di);
        wr16(m, c->ss, saved, c->di);
        wr16(m, c->ss, (uint16_t)(saved + 2u), c->es);

        /* Compute [BP-2] = (uint16_t)es:[di+8] * es:[di+0x11] */
        c->di = les(m, c, c->ss, saved);
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 8u)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = les(m, c, c->ss, saved);
        mul16(c, rd16(m, c->es, (uint16_t)(c->di + 0x11u)));
        wr16(m, c->ss, size, c->ax);

        /* If far pointer at es:[di+0x13] is non-null, call 0AF8:0254 on it */
        c->di = les(m, c, c->ss, saved);
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x13u));
        c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0x15u)));
        if (c->ax != 0u) {
            uint8_t mode = rd8(m, c->ds, 0x4A1Eu);
            cmp8(c, mode, 1u);
            if (mode == 1u) {
                c->di = les(m, c, c->ss, saved);
                push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0x15u)));
                push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0x13u)));
                c->ax = rd16(m, c->ss, size);
                c->ax = shr16(c, c->ax, 1u);
                c->ax = shr16(c, c->ax, 1u);
                push16(m, c, c->ax);
                if (!call_0AF8_0254(m, c, 0x25F5u))
                    return;
            } else {
                c->di = les(m, c, c->ss, saved);
                push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0x15u)));
                push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0x13u)));
                push16(m, c, rd16(m, c->ss, size));
                if (!call_0AF8_0254(m, c, 0x260Au))
                    return;
            }
        }

        /* Call 0AF8:0254 with *([BP+6]) and ([BP-2] + 0x17) */
        c->di = les(m, c, c->ss, slot);
        push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 2u)));
        push16(m, c, rd16(m, c->es, c->di));
        c->ax = add16(c, rd16(m, c->ss, size), 0x17u);
        push16(m, c, c->ax);
        if (!call_0AF8_0254(m, c, 0x2620u))
            return;

        /* Clear the far pointer at [BP+6] */
        c->di = les(m, c, c->ss, slot);
        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->es, c->di, c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 2u), c->ax);
    }

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4u);
}

DOS16_HANDLER(pr_res_0464_2595, 0x2595u, res_0464_2595)
