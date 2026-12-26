#include "dos16.h"
#define DOS16_SEG_16AA 0x2345u
#define DOS16_SEG_16BB 0x369Cu
#define DOS16_SEG_16CE 0x49F3u
#define DOS16_SEG_16D3 0x49F3u
#define DOS16_SEG_16E4 0x369Cu
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(03F1, 0137)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_FAR(0709, 0DBE)

static void res_00ba_1693(machine *m, cpu *c) {
    push16(m, c, c->bp);
    uint16_t bp = c->sp;
    c->bp = bp;
    c->sp = sub16(c, c->sp, 0x2a);
    uint16_t buf = (uint16_t)(bp - 0x29);

    c->di = les(m, c, c->ss, (uint16_t)(bp + 6));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->di = buf;
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 0x28;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x16ac)) {
        return;
    }

    set_al(c, 0);
    push16(m, c, c->ax);
    set_al(c, 0x18);
    push16(m, c, c->ax);
    set_al(c, 0x27);
    push16(m, c, c->ax);
    set_al(c, 0x18);
    push16(m, c, c->ax);
    if (!call_03F1_0137(m, c, 0x16bd)) {
        return;
    }

    set_al(c, 0);
    push16(m, c, c->ax);
    set_al(c, 0x18);
    push16(m, c, c->ax);
    set_al(c, 0x0a);
    push16(m, c, c->ax);
    c->di = buf;
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_0709_0626(m, c, 0x16d0)) {
        return;
    }

    if (!call_0709_0DBE(m, c, 0x16d5)) {
        return;
    }

    set_al(c, 0);
    push16(m, c, c->ax);
    set_al(c, 0x18);
    push16(m, c, c->ax);
    set_al(c, 0x27);
    push16(m, c, c->ax);
    set_al(c, 0x18);
    push16(m, c, c->ax);
    if (!call_03F1_0137(m, c, 0x16e6)) {
        return;
    }

    c->sp = bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_res_00ba_1693, 0x1693u, res_00ba_1693)
