#include "dos16.h" /* RES_00BA_2228: Step 4 stable address. */
#include "ds_names.h"
DOS16_CALL_FAR(0AF8, 0DC0)

static void update_byte_10c(machine *m, cpu *c, uint16_t bp)
{
    uint8_t shortfall = rd8(m, c->ss, (uint16_t)(bp - 1u));
    cmp8(c, shortfall, 9u);
    if (shortfall > 9u) {
        c->di = les(m, c, c->ss, (uint16_t)(bp + 8u));
        wr8(m, c->es, (uint16_t)(c->di + 0x10Cu), 6u);
        return;
    }

    uint8_t remaining = rd8(m, c->ss, (uint16_t)(bp - 2u));
    cmp8(c, remaining, 0u);
    if (remaining == 0u) {
        c->di = les(m, c, c->ss, (uint16_t)(bp + 8u));
        uint8_t byte_10c = rd8(m, c->es, (uint16_t)(c->di + 0x10Cu));
        cmp8(c, byte_10c, 1u);
        if (byte_10c == 1u) {
            c->di = les(m, c, c->ss, (uint16_t)(bp + 8u));
            wr8(m, c->es, (uint16_t)(c->di + 0x10Cu), 6u);
            return;
        }
    }

    shortfall = rd8(m, c->ss, (uint16_t)(bp - 1u));
    cmp8(c, shortfall, 0u);
    if (shortfall > 0u) {
        c->di = les(m, c, c->ss, (uint16_t)(bp + 8u));
        wr8(m, c->es, (uint16_t)(c->di + 0x10Cu), 5u);
        uint8_t byte_49f3 = rd8(m, c->ds, PR_GAME_MODE);
        cmp8(c, byte_49f3, 5u);
        if (byte_49f3 == 5u) {
            set_al(c, rd8(m, c->ss, (uint16_t)(bp - 1u)));
            c->di = les(m, c, c->ss, (uint16_t)(bp + 8u));
            c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108u));
            wr8(m, c->es, (uint16_t)(c->di + 0x0Eu), get_al(c));
        }
        return;
    }

    remaining = rd8(m, c->ss, (uint16_t)(bp - 2u));
    cmp8(c, remaining, 0u);
    if (remaining == 0u) {
        c->di = les(m, c, c->ss, (uint16_t)(bp + 8u));
        wr8(m, c->es, (uint16_t)(c->di + 0x10Cu), 4u);
    }
}

static void res_00ba_2228(machine *m, cpu *c)
{
    uint16_t bp;
    uint8_t cur, target;

    push16(m, c, c->bp);
    bp = c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2u);

    wr8(m, c->ss, (uint16_t)(bp - 1u), 0u);
    wr8(m, c->ss, (uint16_t)(bp - 2u), 0u);

    c->di = les(m, c, c->ss, (uint16_t)(bp + 8u));
    cur = rd8(m, c->es, (uint16_t)(c->di + 0x11Bu));
    target = rd8(m, c->ss, (uint16_t)(bp + 6u));
    set_al(c, cur);
    cmp8(c, cur, target);
    if (cur >= target) {
        c->dx = rd8(m, c->ss, (uint16_t)(bp + 6u));
        c->di = les(m, c, c->ss, (uint16_t)(bp + 8u));
        c->ax = rd8(m, c->es, (uint16_t)(c->di + 0x11Bu));
        c->ax = sub16(c, c->ax, c->dx);
        wr8(m, c->ss, (uint16_t)(bp - 2u), get_al(c));
    } else {
        c->di = les(m, c, c->ss, (uint16_t)(bp + 8u));
        c->dx = rd8(m, c->es, (uint16_t)(c->di + 0x11Bu));
        c->ax = rd8(m, c->ss, (uint16_t)(bp + 6u));
        c->ax = sub16(c, c->ax, c->dx);
        wr8(m, c->ss, (uint16_t)(bp - 1u), get_al(c));
    }

    update_byte_10c(m, c, bp);

    c->di = les(m, c, c->ss, (uint16_t)(bp + 8u));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x10Cu)));
    push16(m, c, c->ax);
    c->di = 0x2208u;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0DC0(m, c, 0x22DCu))
        return;

    if (/* FLAGS: ZF returned by 0AF8:0DC0 (membership) */ flag_z(c)) {
        c->di = les(m, c, c->ss, (uint16_t)(bp + 8u));
        wr8(m, c->es, (uint16_t)(c->di + 0x10Du), 0u);
        c->di = les(m, c, c->ss, (uint16_t)(bp + 8u));
        wr8(m, c->es, (uint16_t)(c->di + 0x11Bu), 0u);
        uint8_t byte_49f3 = rd8(m, c->ds, PR_GAME_MODE);
        cmp8(c, byte_49f3, 5u);
        if (byte_49f3 == 5u) {
            c->di = les(m, c, c->ss, (uint16_t)(bp + 8u));
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x10Eu)));
            cbw(c);
            c->di = c->ax;
            wr8(m, c->ds, (uint16_t)(c->di + (unsigned)PR_SIDE_ACTIVE_CHARACTER_COUNT),
                dec8(c, rd8(m, c->ds, (uint16_t)(c->di + (unsigned)PR_SIDE_ACTIVE_CHARACTER_COUNT))));
            c->di = les(m, c, c->ss, (uint16_t)(bp + 8u));
            c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108u));
            wr8(m, c->es, (uint16_t)(c->di + 3u), 0u);
        }
    } else {
        set_al(c, rd8(m, c->ss, (uint16_t)(bp - 2u)));
        c->di = les(m, c, c->ss, (uint16_t)(bp + 8u));
        wr8(m, c->es, (uint16_t)(c->di + 0x11Bu), get_al(c));
    }

    c->sp = bp;
    c->bp = pop16(m, c);
    c->ip = pop16(m, c);
    c->cs = pop16(m, c);
    c->sp = (uint16_t)(c->sp + 6u);
}

DOS16_HANDLER(pr_apply_record_damage, 0x2228u, res_00ba_2228)
