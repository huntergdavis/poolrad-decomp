#include "dos16.h"
DOS16_CALL_NEAR(263D)

static void load_inner_pointer(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6u));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108u));
}

static void ovl_005e_17f6(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2u);
    const uint16_t arg = (uint16_t)(c->bp + 6u);
    const uint16_t returned_byte = (uint16_t)(c->bp - 2u);
    const uint16_t remainder = (uint16_t)(c->bp - 1u);

    load_inner_pointer(m, c);
    const uint16_t counter = (uint16_t)(c->di + 0x0fu);
    wr8(m, c->es, counter, inc8(c, rd8(m, c->es, counter)));

    /* Callee effects are UNKNOWN here; the caller uses its returned AL. */
    push16(m, c, rd16(m, c->ss, (uint16_t)(arg + 2u)));
    push16(m, c, rd16(m, c->ss, arg));
    push16(m, c, rd16(m, c->ss, (uint16_t)(arg + 6u)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(arg + 4u)));
    if (!call_near_263D(m, c, 0x1818u)) return;
    wr8(m, c->ss, returned_byte, get_al(c));

    load_inner_pointer(m, c);
    const int base = rd8(m, c->es, (uint16_t)(c->di + 9u));
    const int lhs = rd8(m, c->ss, returned_byte);
    wr8(m, c->ss, remainder, (uint8_t)((lhs - base + 8) % 8));

    /* An unsigned remainder above 4 folds via 8-value; FFh becomes 9. */
    const uint8_t before_fold = rd8(m, c->ss, remainder);
    if (before_fold > 4u) {
        const uint8_t value = rd8(m, c->ss, remainder);
        wr8(m, c->ss, remainder, (uint8_t)(8u - value));
    }

    const uint8_t folded = rd8(m, c->ss, remainder);
    load_inner_pointer(m, c);
    const uint8_t old = rd8(m, c->es, (uint16_t)(c->di + 0x12u));
    const uint16_t sum = add16(c, old, folded);
    c->cx = 8u;
    c->ax = (uint16_t)(sum % 8u);
    c->dx = (uint16_t)(sum / 8u);
    load_inner_pointer(m, c);
    wr8(m, c->es, (uint16_t)(c->di + 0x12u), get_al(c));

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 8u);
}

DOS16_HANDLER(pr_accumulate_folded_linked_direction_delta, 0x17F6u, ovl_005e_17f6)
