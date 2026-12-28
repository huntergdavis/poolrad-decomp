/* OVL_0086_2764, GAME.OVR unit 86h [2764h,2888h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(00BA, 26C2)
DOS16_CALL_FAR(00B0, 006B)
DOS16_CALL_NEAR(08C3)
DOS16_CALL_FAR(00B0, 002F)

/* Positive stack frame offsets and DS addresses used more than once. */
enum {
    ARG_PTR_6   = 0x06,
    ARG_BYTE_A  = 0x0A,
    ARG_BYTE_C  = 0x0C,
    DS_BYTE_6820 = 0x6820,
    DS_TABLE_6C91 = 0x6C91,
    DS_BYTE_6C94 = 0x6C94
};

/* Negative frame offsets from BP (subtract from c->bp as uint16_t). */
/* Compute index = (uint16_t)(byte at bp-0x2b) * 4 into DI, updating AX/DI/FLAGS. */
static uint16_t table_index(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, frame_below(c, 0x2B)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    return c->di;
}

/* Clear the far pointer entry at ds:[di + 0x6c91]. */
static void clear_table_entry(machine *m, cpu *c)
{
    uint16_t di = table_index(m, c);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ds, (uint16_t)(di + DS_TABLE_6C91), c->ax);
    wr16(m, c->ds, (uint16_t)(di + DS_TABLE_6C91 + 2), c->ax);
}

static bool body(machine *m, cpu *c)
{
    /* Copy 0x28 bytes from far ptr [bp+6] to ss:[bp-0x29]. */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR_6));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->di = frame_below(c, 0x29);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 0x0028;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x277D))
        return false;

    /* Set ds:0x6820 to 1 and call 00BA:26C2 with byte ds:0x681b. */
    wr8(m, c->ds, DS_BYTE_6820, 1);
    set_al(c, rd8(m, c->ds, PR_CURRENT_SPELL_ID));
    push16(m, c, c->ax);
    if (!call_00BA_26C2(m, c, 0x278B))
        return false;

    wr8(m, c->ss, frame_below(c, 0x2A), get_al(c));
    uint8_t count1 = rd8(m, c->ds, DS_BYTE_6C94);
    set_al(c, count1);
    wr8(m, c->ss, frame_below(c, 0x2C), count1);

    /* First loop over 1..[bp-0x2c], testing es:[di+0x10e] against [bp+0x0a]. */
    set_al(c, 1);
    uint8_t limit1 = rd8(m, c->ss, frame_below(c, 0x2C));
    cmp8(c, 1, limit1);
    if (1 <= limit1) {
        wr8(m, c->ss, frame_below(c, 0x2B), 1);
        for (;;) {
            uint16_t di = table_index(m, c);
            c->di = les(m, c, c->ds, (uint16_t)(di + DS_TABLE_6C91));
            uint8_t b = rd8(m, c->es, (uint16_t)(c->di + 0x10E));
            set_al(c, b);
            uint8_t arg_a = rd8(m, c->ss, (uint16_t)(c->bp + ARG_BYTE_A));
            cmp8(c, b, arg_a);
            if (b != arg_a) {
                clear_table_entry(m, c);
            } else {
                uint8_t rem = rd8(m, c->ss, frame_below(c, 0x2A));
                cmp8(c, rem, 0);
                if (rem == 0) {
                    clear_table_entry(m, c);
                } else {
                    wr8(m, c->ss, frame_below(c, 0x2A), dec8(c, rem));
                    uint16_t di2 = table_index(m, c);
                    push16(m, c, rd16(m, c->ds, (uint16_t)(di2 + DS_TABLE_6C91 + 2)));
                    push16(m, c, rd16(m, c->ds, (uint16_t)(di2 + DS_TABLE_6C91)));
                    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_BYTE_C)));
                    push16(m, c, c->ax);
                    if (!call_00B0_006B(m, c, 0x27E4))
                        return false;
                    set_al(c, or8(c, get_al(c), get_al(c)));
                    if (get_al(c) != 0)
                        clear_table_entry(m, c);
                }
            }

            uint8_t cur = rd8(m, c->ss, frame_below(c, 0x2B));
            set_al(c, cur);
            uint8_t lim = rd8(m, c->ss, frame_below(c, 0x2C));
            cmp8(c, cur, lim);
            if (cur == lim)
                break;
            wr8(m, c->ss, frame_below(c, 0x2B), inc8(c, cur));
        }
    }

    /* Call near 08C3 with ds:0x681b, four zero bytes, and ss:[bp-0x29]. */
    set_al(c, rd8(m, c->ds, PR_CURRENT_SPELL_ID));
    push16(m, c, c->ax);
    for (int i = 0; i < 4; i++) {
        set_al(c, 0);
        push16(m, c, c->ax);
    }
    c->di = frame_below(c, 0x29);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_near_08C3(m, c, 0x2835))
        return false;

    /* Second loop over 1..[bp-0x2c]: call 00B0:002F for non-null entries. */
    uint8_t count2 = rd8(m, c->ds, DS_BYTE_6C94);
    set_al(c, count2);
    wr8(m, c->ss, frame_below(c, 0x2C), count2);
    set_al(c, 1);
    uint8_t limit2 = rd8(m, c->ss, frame_below(c, 0x2C));
    cmp8(c, 1, limit2);
    if (1 <= limit2) {
        wr8(m, c->ss, frame_below(c, 0x2B), 1);
        for (;;) {
            uint16_t di = table_index(m, c);
            c->ax = rd16(m, c->ds, (uint16_t)(di + DS_TABLE_6C91));
            c->ax = or16(c, c->ax, rd16(m, c->ds, (uint16_t)(di + DS_TABLE_6C91 + 2)));
            if (c->ax != 0) {
                set_al(c, 0x12);
                push16(m, c, c->ax);
                uint16_t di2 = table_index(m, c);
                push16(m, c, rd16(m, c->ds, (uint16_t)(di2 + DS_TABLE_6C91 + 2)));
                push16(m, c, rd16(m, c->ds, (uint16_t)(di2 + DS_TABLE_6C91)));
                if (!call_00B0_002F(m, c, 0x287A))
                    return false;
            }

            uint8_t cur = rd8(m, c->ss, frame_below(c, 0x2B));
            set_al(c, cur);
            uint8_t lim = rd8(m, c->ss, frame_below(c, 0x2C));
            cmp8(c, cur, lim);
            if (cur == lim)
                break;
            wr8(m, c->ss, frame_below(c, 0x2B), inc8(c, cur));
        }
    }

    return true;
}

static void ovl_0086_2764(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x2C);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_filter_targets_with_quota_and_dispatch_remaining_entries, 0x2764u, ovl_0086_2764)
