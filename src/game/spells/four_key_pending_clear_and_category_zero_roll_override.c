/* OVL_0038_2E08: effect 125 tries four latch keys, then sets DS:6816
 * to 100 if DS:682A is zero. Ignores all five caller argument words
 * and returns no explicit result. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

/* DS:6816 - byte set to 100 when DS:682A is zero */
/* DS:682A - byte tested after all four calls */

DOS16_CALL_NEAR(0000)

/* +0000 clears DS:6817 and DS:6818 if the key is zero or matches DS:6817. */
static bool clear_latch_for_key(machine *m, cpu *c, uint8_t key, uint16_t return_ip)
{
    push_byte_arg(m, c, key); /* Retain AH from the preceding operation. */
    return call_near_0000(m, c, return_ip);
}

static bool try_latch_keys(machine *m, cpu *c)
{
    /* A match does not stop the sequence; only a call that does not come back as expected does. */
    return clear_latch_for_key(m, c, 0x0B, 0x2E12)
        && clear_latch_for_key(m, c, 0x35, 0x2E19)
        && clear_latch_for_key(m, c, 0x34, 0x2E20)
        && clear_latch_for_key(m, c, 0x37, 0x2E27);
}

static void ovl_0038_2e08(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!try_latch_keys(m, c))
        return;

    uint8_t gate = rd8(m, c->ds, PR_SAVING_THROW_CATEGORY);
    cmp8(c, gate, 0);
    if (gate == 0)
        wr8(m, c->ds, PR_SAVING_THROW_ROLL, 100);

    c->bp = pop16(m, c);
    retf(m, c, 10);
}

DOS16_HANDLER(pr_four_key_pending_clear_and_category_zero_roll_override, 0x2E08u, ovl_0038_2e08)
