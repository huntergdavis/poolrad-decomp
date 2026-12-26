#include "dos16.h"
#define DOS16_SEG_05F8 0x2345u
#define DOS16_SEG_061D 0x2345u
#define DOS16_SEG_0627 0x2345u
#define DOS16_SEG_063B 0x369Cu
#define DOS16_SEG_0666 0x2345u
#define DOS16_SEG_0670 0x2345u
#define DOS16_SEG_0684 0x369Cu
#define DOS16_SEG_068F 0x49F3u
DOS16_CALL_FAR(0AF8, 1366)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0464, 0111)
DOS16_CALL_FAR(0899, 0104)

/* Calls 0AF8:0B0B (SS:[BP-102h], CS:cs_off), 0AF8:0B98 (SS:[BP-2]),
 * and 0464:0111, with the earlier SS:[BP-2] pointer pending.
 * Only AL is loaded with arg or zero before these AX pushes; AH is retained.
 * Then stores arg at DS:cache_off. */
static bool load_slot(machine *m, cpu *c, uint16_t cs_off, uint16_t arg_off, uint16_t ds_off,
                      uint16_t cache_off, uint16_t ret_b0b, uint16_t ret_b98, uint16_t ret_111)
{
    uint16_t buf_off = (uint16_t)(c->bp - 0x102u);
    uint16_t ctx_off = (uint16_t)(c->bp - 2u);

    c->di = buf_off;
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = cs_off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, ret_b0b))
        return false;

    c->di = ctx_off;
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_0AF8_0B98(m, c, ret_b98))
        return false;

    set_al(c, rd8(m, c->ss, arg_off));
    push16(m, c, c->ax);
    set_al(c, 0u);
    push16(m, c, c->ax);
    set_al(c, 0u);
    push16(m, c, c->ax);
    c->di = ds_off;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_0464_0111(m, c, ret_111))
        return false;

    set_al(c, rd8(m, c->ss, arg_off));
    wr8(m, c->ds, cache_off, get_al(c));
    return true;
}

static bool needs_update(machine *m, cpu *c, uint16_t arg_off, uint16_t cache_off)
{
    uint8_t arg = rd8(m, c->ss, arg_off);
    cmp8(c, arg, 0xFFu);
    if (arg == 0xFFu)
        return false;

    uint8_t cached = rd8(m, c->ds, cache_off);
    cmp8(c, cached, 0xFFu);
    if (cached == 0xFFu)
        return true;

    set_al(c, rd8(m, c->ds, cache_off));
    arg = rd8(m, c->ss, arg_off);
    cmp8(c, get_al(c), arg);
    return get_al(c) != arg;
}

static void ovl_03b9_05d9(machine *m, cpu *c)
{
    uint16_t arg_hi_off, arg_lo_off;

    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x102u);

    arg_lo_off = (uint16_t)(c->bp + 6u);
    arg_hi_off = (uint16_t)(c->bp + 8u);

    /* Call 0AF8:1366 with the pushed operands; its effect is UNKNOWN here. */
    set_al(c, rd8(m, c->ds, 0x5376u));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = xor16(c, c->dx, c->dx);
    push16(m, c, c->dx);
    push16(m, c, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    c->di = (uint16_t)(c->bp - 2u);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 1u;
    push16(m, c, c->ax);
    if (!call_0AF8_1366(m, c, 0x05FAu))
        return;

    /* Update first slot ([BP+8], DS:6B00h, CS:05CFh, DS:6B01h) when changed and not FFh. */
    if (needs_update(m, c, arg_hi_off, 0x6B00u)) {
        if (!load_slot(m, c, 0x05CFu, arg_hi_off, 0x6B01u, 0x6B00u, 0x061Fu, 0x0629u, 0x063Du))
            return;
    }

    /* Update second slot ([BP+6], DS:6B05h, CS:05D4h, DS:6B06h) when changed and not FFh. */
    if (needs_update(m, c, arg_lo_off, 0x6B05u)) {
        if (!load_slot(m, c, 0x05D4u, arg_lo_off, 0x6B06u, 0x6B05u, 0x0668u, 0x0672u, 0x0686u))
            return;
    }

    if (!call_0899_0104(m, c, 0x0691u))
        return;

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4u);
}

DOS16_HANDLER(pr_ovl_03b9_05d9, 0x05D9u, ovl_03b9_05d9)
