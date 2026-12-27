/* OVL_001C_0B52: ECL IF family, no stack arguments. Advance the script PC,
 * then use the latched opcode to select a comparison byte. A zero byte
 * skips the following statement. Nonzero and unmatched opcodes fall through. */
#include "dos16.h"

DOS16_CALL_FAR(002B, 008E)

enum {
    ECL_PC = 0x49ED,
    COMPARE_EQUAL = 0x6F78,
    COMPARE_NOT_EQUAL = 0x6F79,
    COMPARE_LESS = 0x6F7A,
    COMPARE_GREATER = 0x6F7B,
    COMPARE_LESS_EQUAL = 0x6F7C,
    COMPARE_GREATER_EQUAL = 0x6F7D,
    ECL_OPCODE = 0x6F7F
};

static bool skip_if_false(machine *m, cpu *c)
{
    static const struct {
        uint8_t opcode;
        uint16_t comparison_offset;
        uint16_t skip_return_ip;
    } predicates[] = {
        { 0x16, COMPARE_EQUAL,         0x0B6C },
        { 0x17, COMPARE_NOT_EQUAL,     0x0B7E },
        { 0x18, COMPARE_LESS,          0x0B90 },
        { 0x19, COMPARE_GREATER,       0x0BA2 },
        { 0x1A, COMPARE_LESS_EQUAL,    0x0BB4 },
        { 0x1B, COMPARE_GREATER_EQUAL, 0x0BC6 }
    };

    /* Keep the ordered opcode comparisons, including the last one on a miss. */
    set_al(c, rd8(m, c->ds, ECL_OPCODE));
    for (unsigned i = 0; i < sizeof predicates / sizeof predicates[0]; ++i) {
        cmp8(c, get_al(c), predicates[i].opcode);
        if (get_al(c) != predicates[i].opcode)
            continue;

        uint8_t result = rd8(m, c->ds, predicates[i].comparison_offset);
        cmp8(c, result, 0);
        if (result != 0)
            return true;
        return call_002B_008E(m, c, predicates[i].skip_return_ip);
    }
    return true;
}

static void ovl_001c_0b52(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    wr16(m, c->ds, ECL_PC, inc16(c, rd16(m, c->ds, ECL_PC)));
    if (!skip_if_false(m, c))
        return;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_001c_0b52, 0x0B52u, ovl_001c_0b52)
