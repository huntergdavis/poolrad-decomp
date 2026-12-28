/* OVL_0038_1276: compare the live member's Pascal string with two CS
 * literals when byte +9Fh is 1. Either match subtracts four from DS:6822
 * once. All five caller words are unused and discarded on return. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

/* DS:6822 - byte decreased by four on a match. */

DOS16_CALL_FAR(0AF8, 0C10)

#define compare_pascal_strings call_0AF8_0C10

enum {
    PR_CHARACTER_CREATURE_TYPE = 0x9F, /* Resolved: PR_CHARACTER_CREATURE_TYPE - Active character creature-type code required for two-literal predicate. */
    FIRST_LITERAL = 0x1268,
    SECOND_LITERAL = 0x1270
};

static bool compare_member_to_literal(machine *m, cpu *c, uint16_t literal, uint16_t return_ip)
{
    /* Earlier pushes can change the live member pointer through aliasing. */
    dos16_les_di_push_pointer(m, c, c->ds, PR_LIVE_MEMBER_PTR);
    push_cs_pointer(m, c, literal);
    return compare_pascal_strings(m, c, return_ip);
}

static bool member_matches(machine *m, cpu *c)
{
    load_live_member(m, c);
    uint8_t byte_9f = rd8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_CREATURE_TYPE));
    cmp8(c, byte_9f, 1);
    if (byte_9f != 1)
        return false;

    if (!compare_member_to_literal(m, c, FIRST_LITERAL, 0x1295))
        return false;
    /* FLAGS: this caller branches on the ZF that the comparator returns. */
    if (flag_z(c))
        return true;

    if (!compare_member_to_literal(m, c, SECOND_LITERAL, 0x12A7))
        return false;
    /* FLAGS: use the second comparison's ZF, not the first one's. */
    return flag_z(c);
}

static void ovl_0038_1276(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    bool matched = member_matches(m, c);
    if (m->status != PR_DOS16_OK)
        return;
    if (matched)
        wr8(m, c->ds, PR_MODIFIED_CHECK_ROLL, sub8(c, rd8(m, c->ds, PR_MODIFIED_CHECK_ROLL), 4));

    c->bp = pop16(m, c);
    retf(m, c, 0x0A);
}

DOS16_HANDLER(pr_subtract_four_on_active_member_match_to_either_literal, 0x1276u, ovl_0038_1276)
