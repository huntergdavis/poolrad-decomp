#include "dos16.h"

/* Loads the far pointer at [BP+arg_off], reads byte ES:[DI+2Eh], shifts it left 4,
 * and returns the DS offset (index << 4) + 5582h. */
static uint16_t entry_addr(machine *m, cpu *c, uint16_t arg_off)
{
    c->di = les(m, c, c->ss, arg_off);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x2Eu)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_cl(c, 4u);
    c->di = shl16(c, c->di, get_cl(c));
    return (uint16_t)(c->di + 0x5582u);
}

static void ovl_0086_323d(machine *m, cpu *c)
{
    uint16_t arg_ptr_lo, arg_ptr_hi, res_off;
    uint8_t val;

    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2u);

    arg_ptr_lo = (uint16_t)(c->bp + 6u);
    arg_ptr_hi = (uint16_t)(c->bp + 8u);
    res_off = (uint16_t)(c->bp - 1u);

    /* Reject a null far pointer at [BP+6]. */
    c->ax = rd16(m, c->ss, arg_ptr_lo);
    c->ax = or16(c, c->ax, rd16(m, c->ss, arg_ptr_hi));
    if (c->ax != 0u) {
        /* Check that DS:[entry+5582h] is strictly greater than 0Ah and less than 0Eh. */
        val = rd8(m, c->ds, entry_addr(m, c, arg_ptr_lo));
        cmp8(c, val, 0x0Au);
        if (val > 0x0Au) {
            val = rd8(m, c->ds, entry_addr(m, c, arg_ptr_lo));
            cmp8(c, val, 0x0Eu);
            wr8(m, c->ss, res_off, val < 0x0Eu ? 1u : 0u);
        } else {
            wr8(m, c->ss, res_off, 0u);
        }
    } else {
        wr8(m, c->ss, res_off, 0u);
    }

    set_al(c, rd8(m, c->ss, res_off));
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4u);
}

DOS16_HANDLER(pr_test_nonnull_record_table_byte_between_10_and_14, 0x323Du, ovl_0086_323d)
