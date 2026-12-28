#include "dos16.h" /* OVL_006F_032F: Step 4 stable address. */

/* Each access reloads the stack index and the argument's far pointer.
 * A prior destination write can alias either stack slot. */
static void indexed_argument(machine *m, cpu *c, uint16_t argument, bool indirect)
{
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 4u));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + argument));
    if (indirect)
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x13u));
    c->di = add16(c, c->di, c->ax);
}

static void combine_bytes(machine *m, cpu *c, bool indirect)
{
    const uint16_t field = indirect ? 0u : 0x17u;
    indexed_argument(m, c, 10u, indirect);
    set_dl(c, rd8(m, c->es, (uint16_t)(c->di + field)));
    indexed_argument(m, c, 6u, indirect);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + field)));
    set_al(c, indirect ? and8(c, get_al(c), get_dl(c)) : or8(c, get_al(c), get_dl(c)));
    set_dl(c, get_al(c));
    indexed_argument(m, c, 6u, indirect);
    wr8(m, c->es, (uint16_t)(c->di + field), get_dl(c));
}

static void combine_range(machine *m, cpu *c, bool direct, bool indirect)
{
    const uint16_t index = (uint16_t)(c->bp - 4u);
    const uint16_t limit = (uint16_t)(c->bp - 6u);
    c->ax = xor16(c, c->ax, c->ax);
    const uint16_t first_limit = rd16(m, c->ss, limit);
    cmp16(c, c->ax, first_limit);
    if (c->ax > first_limit) return;
    wr16(m, c->ss, index, c->ax);
    for (;;) {
        if (direct) combine_bytes(m, c, false);
        if (indirect) combine_bytes(m, c, true);
        c->ax = rd16(m, c->ss, index);
        const uint16_t current_limit = rd16(m, c->ss, limit);
        cmp16(c, c->ax, current_limit);
        if (c->ax == current_limit) break;
        wr16(m, c->ss, index, inc16(c, rd16(m, c->ss, index)));
    }
}

static void ovl_006f_032f(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 6u);
    const uint16_t limit = (uint16_t)(c->bp - 6u);

    set_al(c, rd8(m, c->ds, 0x4a1eu));
    const uint8_t mode = get_al(c);
    cmp8(c, mode, 0u);
    if (mode != 0u) cmp8(c, mode, 2u);
    if (mode == 0u || mode == 2u) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + 10u));
        c->ax = dec16(c, rd16(m, c->es, (uint16_t)(c->di + 0x11u)));
        wr16(m, c->ss, limit, c->ax);
        combine_range(m, c, true, true);
    } else {
        cmp8(c, mode, 1u);
        if (mode == 1u) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + 10u));
            c->ax = dec16(c, rd16(m, c->es, (uint16_t)(c->di + 0x11u)));
            wr16(m, c->ss, limit, c->ax);
            combine_range(m, c, true, false);

            c->di = les(m, c, c->ds, 0x5eb2u);
            c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x11u));
            c->ax = shr16(c, c->ax, 1u);
            c->ax = shr16(c, c->ax, 1u);
            c->ax = dec16(c, c->ax);
            wr16(m, c->ss, (uint16_t)(c->bp - 2u), c->ax);
            c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 2u));
            wr16(m, c->ss, limit, c->ax);
            combine_range(m, c, false, true);
        }
    }

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 8u);
}

DOS16_HANDLER(pr_merge_picture_bytes_with_primary_or_and_auxiliary_and, 0x032Fu, ovl_006f_032f)
