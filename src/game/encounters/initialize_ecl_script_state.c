#include "dos16.h"
#include "ds_names.h"
DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_NEAR(0000)
DOS16_CALL_NEAR(06AF)

/*
 * OVL_0025_01B6
 *
 * Initializes global state bytes and buffers, clears fields under ds:0x49d6
 * and ds:0x49d2, populates five word slots at 0x49e3..0x49eb via near calls
 * 0x0000 and 0x06AF, and if byte [0x49f8] is zero clears two word tables;
 * otherwise resets [0x49f8] to zero.
 */
static void ovl_0025_01b6(machine *m, cpu *c)
{
    uint16_t bp = (uint16_t)(c->sp - 2u);

    push16(m, c, c->bp);
    c->bp = bp;
    c->sp = sub16(c, c->sp, 4u);

    wr8(m, c->ds, PR_HAS_SCRIPT_PICTURE_REQUEST, 0u);
    wr8(m, c->ds, PR_IS_EXIT_BOX_REDRAW_PENDING, 0u);
    wr8(m, c->ds, PR_HAS_CHARACTER_REFRESH_ZERO_STORE, 0u);
    wr8(m, c->ds, PR_HAS_PARTY_REFRESH_ZERO_STORE, 0u);
    wr8(m, c->ds, 0x6f68u, 0x41u);
    wr8(m, c->ds, 0x6f69u, 9u);
    wr8(m, c->ds, 0x84e5u, 1u);

    c->di = 0x84c8u;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    c->ax = 2u;
    push16(m, c, c->ax);
    set_al(c, 0u);
    push16(m, c, c->ax);
    if (!call_0AF8_16A8(m, c, 0x01f0u)) {
        return;
    }

    wr8(m, c->ds, PR_MONSTER_PICTURE_SLOT, 8u);
    wr16(m, c->ds, 0x49edu, 0x9900u);
    wr8(m, c->ds, 0x70c6u, 0u);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ds, 0x6f70u, c->ax);
    wr16(m, c->ds, 0x6f72u, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ds, 0x6f74u, c->ax);
    wr16(m, c->ds, 0x6f76u, c->ax);

    c->di = 0x6f78u;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    c->ax = 6u;
    push16(m, c, c->ax);
    set_al(c, 0u);
    push16(m, c, c->ax);
    if (!call_0AF8_16A8(m, c, 0x0221u)) {
        return;
    }

    c->di = les(m, c, c->ds, 0x49d6u);
    wr16(m, c->es, (uint16_t)(c->di + 0x5c2u), 0x00ffu);
    c->di = les(m, c, c->ds, 0x49d6u);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 0x5a4u), c->ax);
    c->di = les(m, c, c->ds, 0x49d6u);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 0x5a6u), c->ax);

    c->di = les(m, c, c->ds, 0x49d2u);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 0x1cau), c->ax);

    static const uint16_t slots[5] = { 0x49e3u, 0x49e5u, 0x49e7u, 0x49e9u, 0x49ebu };
    static const uint16_t ret0[5] = { 0x0254u, 0x026au, 0x0280u, 0x0296u, 0x02acu };
    static const uint16_t ret1[5] = { 0x0260u, 0x0276u, 0x028cu, 0x02a2u, 0x02b8u };
    for (int i = 0; i < 5; i++) {
        set_al(c, 1u);
        push16(m, c, c->ax);
        if (!call_near_0000(m, c, ret0[i])) {
            return;
        }
        set_al(c, rd8(m, c->ds, 0x7086u));
        push16(m, c, c->ax);
        set_al(c, rd8(m, c->ds, 0x7046u));
        push16(m, c, c->ax);
        if (!call_near_06AF(m, c, ret1[i])) {
            return;
        }
        wr16(m, c->ds, slots[i], c->ax);
    }

    c->di = les(m, c, c->ds, 0x49d2u);
    wr16(m, c->es, (uint16_t)(c->di + 0x1ccu), 1u);

    uint8_t byte_49f8 = rd8(m, c->ds, 0x49f8u);
    cmp8(c, byte_49f8, 0u);
    if (byte_49f8 == 0u) {
        wr16(m, c->ss, (uint16_t)(bp - 3u), 1u);
        for (;;) {
            c->ax = rd16(m, c->ss, (uint16_t)(bp - 3u));
            c->ax = add16(c, c->ax, 0x49ffu);
            c->ax = shl16(c, c->ax, 1u);
            c->di = les(m, c, c->ds, 0x49d2u);
            c->di = add16(c, c->di, c->ax);
            c->ax = xor16(c, c->ax, c->ax);
            wr16(m, c->es, (uint16_t)(c->di + 0x6e00u), c->ax);
            uint16_t index = rd16(m, c->ss, (uint16_t)(bp - 3u));
            cmp16(c, index, 0x20u);
            if (index == 0x20u) {
                break;
            }
            wr16(m, c->ss, (uint16_t)(bp - 3u), inc16(c, rd16(m, c->ss, (uint16_t)(bp - 3u))));
        }

        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->ss, (uint16_t)(bp - 3u), c->ax);
        for (;;) {
            c->ax = rd16(m, c->ss, (uint16_t)(bp - 3u));
            c->ax = add16(c, c->ax, 0x6e79u);
            c->ax = shl16(c, c->ax, 1u);
            c->di = les(m, c, c->ds, 0x49d6u);
            c->di = add16(c, c->di, c->ax);
            c->ax = xor16(c, c->ax, c->ax);
            wr16(m, c->es, (uint16_t)(c->di + 0x2a00u), c->ax);
            uint16_t index = rd16(m, c->ss, (uint16_t)(bp - 3u));
            cmp16(c, index, 9u);
            if (index == 9u) {
                break;
            }
            wr16(m, c->ss, (uint16_t)(bp - 3u), inc16(c, rd16(m, c->ss, (uint16_t)(bp - 3u))));
        }
    } else {
        wr8(m, c->ds, 0x49f8u, 0u);
    }

    c->sp = bp;
    c->bp = pop16(m, c);
    retf(m, c, 0u);
}

DOS16_HANDLER(pr_initialize_ecl_script_state, 0x01B6u, ovl_0025_01b6)
