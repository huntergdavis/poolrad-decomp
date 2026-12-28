#include "dos16.h"
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 13E2)
DOS16_CALL_FAR(0AF8, 1410)
DOS16_CALL_FAR(0AF8, 1491)
DOS16_CALL_FAR(0AF8, 04A2)

/*
 * RES_0802_02EB(far ptr src) -> AL
 * Passes far ptr [bp+6], SS:[bp-0x2a], and 28h to 0AF8:0B25,
 * then uses local buffers in calls 0AF8:13E2, 0AF8:1410, 0AF8:1491 (effects UNKNOWN here),
 * calls 0AF8:04A2 and stores AX into DS:0x49CE.
 * Returns 1 if DS:0x49CE == 0 and [bp-0x2a] != 0, else 0.
 */
static void res_0802_02eb(machine *m, cpu *c)
{
    uint16_t frame;
    uint8_t ret_val;

    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0xaa);
    frame = c->bp;

    c->di = les(m, c, c->ss, (uint16_t)(frame + 6));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->di = (uint16_t)(frame - 0x2a);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 0x28;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x0305))
        return;

    c->di = (uint16_t)(frame - 0xaa);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = (uint16_t)(frame - 0x2a);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_0AF8_13E2(m, c, 0x0315))
        return;

    c->di = (uint16_t)(frame - 0xaa);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 0x80;
    push16(m, c, c->ax);
    if (!call_0AF8_1410(m, c, 0x0324))
        return;

    c->di = (uint16_t)(frame - 0xaa);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_0AF8_1491(m, c, 0x032F))
        return;

    if (!call_0AF8_04A2(m, c, 0x0334))
        return;

    wr16(m, c->ds, 0x49ce, c->ax);
    const uint16_t compared_63 = rd16(m, c->ds, 0x49ce);
    cmp16(c, compared_63, 0);
    if (compared_63 == 0) {
        const uint8_t compared_65 = rd8(m, c->ss, (uint16_t)(frame - 0x2a));
        cmp8(c, compared_65, 0);
        if (compared_65 != 0)
            ret_val = 1;
        else
            ret_val = 0;
    } else {
        ret_val = 0;
    }

    set_al(c, ret_val);
    wr8(m, c->ss, (uint16_t)(frame - 1), ret_val);
    set_al(c, rd8(m, c->ss, (uint16_t)(frame - 1)));
    c->sp = frame;
    c->bp = pop16(m, c);
    c->ip = pop16(m, c);
    c->cs = pop16(m, c);
    c->sp = (uint16_t)(c->sp + 4);
}

DOS16_HANDLER(pr_probe_file_by_open_and_close, 0x02EBu, res_0802_02eb)
