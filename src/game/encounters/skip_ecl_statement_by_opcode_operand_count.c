/* OVL_0025_1EA6, GAME.OVR [1EA6h,1FB1h). Script PC, opcode latch
 * and operand prefetch contract: docs/re/U25_SKIP_1EA6.md. */
#include "dos16.h"

DOS16_CALL_NEAR(0000)

enum { SCRIPT_PTR = 0x49DE, SCRIPT_PC = 0x49ED, SCRIPT_BASE = 0x6700, OPCODE_LATCH = 0x6F7F };

static uint8_t fetch_opcode(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ds, SCRIPT_PC);
    c->di = les(m, c, c->ds, SCRIPT_PTR);
    c->di = add16(c, c->di, c->ax);
    uint8_t opcode = rd8(m, c->es, (uint16_t)(c->di + SCRIPT_BASE));
    wr8(m, c->ds, OPCODE_LATCH, opcode);
    set_al(c, rd8(m, c->ds, OPCODE_LATCH));
    return get_al(c);
}

/* Stop at the first match so the loader sees that comparison's FLAGS. */
static bool matches(cpu *c, uint8_t opcode, const uint8_t *group, size_t length)
{
    for (size_t i = 0; i < length; ++i) {
        cmp8(c, opcode, group[i]);
        if (opcode == group[i])
            return true;
    }
    return false;
}

static bool prefetch(machine *m, cpu *c, uint8_t count, uint16_t return_ip)
{
    /* The high byte of the PC still occupies AH in the count word. */
    set_al(c, count);
    push16(m, c, c->ax);
    return call_near_0000(m, c, return_ip);
}

static bool skip_statement(machine *m, cpu *c, uint8_t opcode)
{
    static const uint8_t one[] = {
        0x01, 0x02, 0x0A, 0x0E, 0x11, 0x12, 0x1D, 0x20,
        0x2D, 0x32, 0x34, 0x36, 0x38, 0x39, 0x3C
    };
    static const uint8_t two[] = {0x03, 0x08, 0x09, 0x0C, 0x0F, 0x10, 0x1F, 0x22};
    static const uint8_t three_more[] = {0x0B, 0x21, 0x28, 0x2A, 0x2F, 0x30, 0x35, 0x37, 0x3B};
    static const uint8_t four[] = {0x14, 0x23};
    static const uint8_t six[] = {0x1E, 0x2C};

    if (matches(c, opcode, one, sizeof one))
        return prefetch(m, c, 1, 0x1F00);
    if (matches(c, opcode, two, sizeof two))
        return prefetch(m, c, 2, 0x1F2A);

    /* Range members reach the loader with FLAGS from the upper bound,
     * not from an equality test. */
    cmp8(c, opcode, 4);
    if (opcode >= 4) {
        cmp8(c, opcode, 7);
        if (opcode <= 7)
            return prefetch(m, c, 3, 0x1F60);
    }
    if (matches(c, opcode, three_more, sizeof three_more))
        return prefetch(m, c, 3, 0x1F60);
    if (matches(c, opcode, four, sizeof four))
        return prefetch(m, c, 4, 0x1F71);
    cmp8(c, opcode, 0x2E);
    if (opcode == 0x2E)
        return prefetch(m, c, 5, 0x1F7E);
    if (matches(c, opcode, six, sizeof six))
        return prefetch(m, c, 6, 0x1F8F);
    cmp8(c, opcode, 0x27);
    if (opcode == 0x27)
        return prefetch(m, c, 8, 0x1F9C);
    cmp8(c, opcode, 0x29);
    if (opcode == 0x29)
        return prefetch(m, c, 14, 0x1FA9);

    uint16_t pc = rd16(m, c->ds, SCRIPT_PC);
    wr16(m, c->ds, SCRIPT_PC, inc16(c, pc));
    return true;
}

static void ovl_0025_1ea6(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    uint8_t opcode = fetch_opcode(m, c);
    if (!skip_statement(m, c, opcode))
        return;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_skip_ecl_statement_by_opcode_operand_count, 0x1EA6u, ovl_0025_1ea6)
