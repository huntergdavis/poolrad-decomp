/* OVL_007F_0A01: GAME.OVR 7Fh [0A01h,0A7Dh). Ordered writes, signed index and modes:
 * docs/re/U7F_RESOURCE_SUBTRACT_0A01.md. */
#include "dos16.h"
#include "ds_names.h"

DOS16_CALL_NEAR(0020)

enum {
    ARG_INDEX = 6, ARG_AMOUNT = 8, ARG_RECORD = 10,
    RECORD_VALUES = 0x88, DS_TOTALS = 0x67F4
};

static uint16_t signed_index(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_INDEX)));
    cbw(c);
    return c->ax;
}

static size_t record_value_address(machine *m, cpu *c)
{
    uint16_t index = signed_index(m, c);
    c->ax = shl16(c, index, 1);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_RECORD));
    c->di = add16(c, c->di, c->ax);
    return dos16_at(c->es, (uint16_t)(c->di + RECORD_VALUES));
}

static void subtract_indexed_value(machine *m, cpu *c)
{
    /* The offset wraps, but the word itself is physically contiguous,
     * even if its low byte is at offset FFFFh. */
    size_t lo = record_value_address(m, c);
    size_t hi = (lo + 1) & (PR_DOS16_RAM_SIZE - 1u);
    uint16_t value = (uint16_t)(m->ram[lo] | m->ram[hi] << 8);
    uint16_t amount = rd16(m, c->ss, (uint16_t)(c->bp + ARG_AMOUNT));
    c->dx = (uint16_t)(value - amount);
    lo = record_value_address(m, c);
    hi = (lo + 1) & (PR_DOS16_RAM_SIZE - 1u);
    m->ram[lo] = (uint8_t)c->dx;
    m->ram[hi] = (uint8_t)(c->dx >> 8);
    /* The call sees the address calculation's flags, not the subtraction's. */
}

static bool should_update_total(machine *m, cpu *c)
{
    uint8_t mode = rd8(m, c->ds, PR_GAME_MODE);
    cmp8(c, mode, 6);
    if (mode == 6)
        return true;
    mode = rd8(m, c->ds, PR_GAME_MODE);
    cmp8(c, mode, 1);
    return mode == 1;
}

static void add_to_total(machine *m, cpu *c)
{
    uint16_t amount = rd16(m, c->ss, (uint16_t)(c->bp + ARG_AMOUNT));
    uint16_t index = signed_index(m, c);
    uint16_t off = (uint16_t)(DS_TOTALS + 4u * index);
    uint16_t low = rd16(m, c->ds, off);
    uint16_t high = rd16(m, c->ds, (uint16_t)(off + 2));
    c->cx = add16(c, low, amount);
    c->dx = adc16(c, high, 0);
    c->bx = c->dx;

    /* Reload the index before the stores; the final doubling supplies FLAGS. */
    index = signed_index(m, c);
    c->di = shl16(c, index, 1);
    c->di = shl16(c, c->di, 1);
    off = (uint16_t)(DS_TOTALS + c->di);
    wr16(m, c->ds, off, c->cx);
    wr16(m, c->ds, (uint16_t)(off + 2), c->bx);
}

static void subtract_resource(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    subtract_indexed_value(m, c);

    /* Reread the frame after the indexed write: it may alias an argument. */
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_RECORD + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_RECORD)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_AMOUNT)));
    if (!call_near_0020(m, c, 0x0A36))
        return;

    if (should_update_total(m, c))
        add_to_total(m, c);
    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_debit_record_resource_and_conditionally_pool_amount, 0x0A01, subtract_resource)
