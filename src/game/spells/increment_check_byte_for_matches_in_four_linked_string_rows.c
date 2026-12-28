/* OVL_0038_0679: GAME.OVR 38h [0679h,06E4h). Pointer chain, gates and string table:
 * docs/re/U38_STRING_MATCH_CPU.md. */
#include "dos16.h"
#include "ds_names.h"

DOS16_CALL_FAR(0AF8, 0C10)

enum {
    ARG_POINTER = 0x0C,
    DS_STRING = 0x6826,
    DS_TABLE = 0x0332,
    LAST_SLOT = 4
};

static void select_string(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_POINTER));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x0A));
    c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x0C));
    wr16(m, c->ds, DS_STRING, c->ax);
    wr16(m, c->ds, DS_STRING + 2, c->dx);
}

static bool gate_is_one(machine *m, cpu *c, uint16_t field)
{
    c->di = les(m, c, c->ds, DS_STRING);
    uint8_t value = rd8(m, c->es, (uint16_t)(c->di + field));
    cmp8(c, value, 1);
    return value == 1;
}

static bool count_matches(machine *m, cpu *c)
{
    uint16_t local_index = (uint16_t)(c->bp - 1);
    wr8(m, c->ss, local_index, 1);
    for (;;) {
        /* Reload both operands: the previous comparison can change memory. */
        c->di = les(m, c, c->ds, DS_STRING);
        push16(m, c, c->es);
        push16(m, c, c->di);
        c->ax = rd8(m, c->ss, local_index);
        set_cl(c, 4);
        c->di = add16(c, (uint16_t)(c->ax << 4), DS_TABLE);
        push16(m, c, c->ds);
        push16(m, c, c->di);
        if (!call_0AF8_0C10(m, c, 0x06D2))
            return false;

        if (/* FLAGS: ZF returned by 0AF8:0C10 (equality) */ flag_z(c)) {
            uint8_t count = rd8(m, c->ds, PR_MODIFIED_CHECK_ROLL);
            wr8(m, c->ds, PR_MODIFIED_CHECK_ROLL, inc8(c, count));
        }

        uint8_t index = rd8(m, c->ss, local_index);
        cmp8(c, index, LAST_SLOT);
        if (index == LAST_SLOT)
            return true;
        wr8(m, c->ss, local_index, inc8(c, rd8(m, c->ss, local_index)));
    }
}

static void match_string(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2);

    select_string(m, c);
    if (gate_is_one(m, c, 0x9F) && gate_is_one(m, c, 0x6C)) {
        if (!count_matches(m, c))
            return;
    }

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 10);
}

DOS16_HANDLER(pr_increment_check_byte_for_matches_in_four_linked_string_rows, 0x0679, match_string)
