/* OVL_006C_306D, GAME.OVR unit 6Ch [306Dh,3291h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(03F1, 0137)
DOS16_CALL_FAR(007C, 0025)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03C5, 0034)
DOS16_CALL_FAR(0AF8, 023F)
DOS16_CALL_FAR(007C, 0039)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(007C, 0052)
DOS16_CALL_FAR(007C, 002F)
DOS16_CALL_FAR(0AF8, 0C10)
DOS16_CALL_FAR(0AF8, 0254)
DOS16_CALL_FAR(007C, 002A)
DOS16_CALL_FAR(03C5, 0043)

/* Data-segment and code-segment addresses. */
enum {
    DS_PTR_49D6 = 0x49D6,
    DS_PTR_5D96 = 0x5D96,
    CS_STR_304F = 0x304F,
    CS_STR_3061 = 0x3061,
    CS_STR_306A = 0x306A,
    FRAME_SZ    = 0x116,
    ALLOC_SIZE  = 0x11D
};

/* Push a far pointer stored at ss:off (segment word first, then offset word). */
static void push_ss_ptr(machine *m, cpu *c, uint16_t off)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(off + 2)));
    push16(m, c, rd16(m, c->ss, off));
}

/* Push the address of local variable ss:(bp - disp). */
static void push_local_addr(machine *m, cpu *c, uint16_t disp)
{
    c->di = (uint16_t)(c->bp - disp);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* Push the address of cs:off. */
static void push_cs_addr(machine *m, cpu *c, uint16_t off)
{
    c->di = off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
}

/* Set AL to value and push AX (keeping whatever AH holds). */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* Copy CS:304F and CS:3061 into local buffers and call 03C5:0034; stores AL in [bp - 0x13]. */
static bool prompt_selection(machine *m, cpu *c)
{
    push_local_addr(m, c, 0x28);
    push_cs_addr(m, c, CS_STR_304F);
    if (!call_0AF8_0B0B(m, c, 0x30BE))
        return false;

    push_local_addr(m, c, 0x31);
    push_cs_addr(m, c, CS_STR_3061);
    if (!call_0AF8_0B0B(m, c, 0x30CD))
        return false;

    push_al(m, c, 0x0D);
    push_al(m, c, 0x0A);
    push_al(m, c, 0x0F);
    push_al(m, c, 0x01);
    push_al(m, c, 0x02);
    push_al(m, c, 0x26);
    push_al(m, c, 0x16);
    push_ss_ptr(m, c, (uint16_t)(c->bp - 4));
    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 0x14)));
    push_local_addr(m, c, 0x15);
    push_local_addr(m, c, 0x12);
    push_local_addr(m, c, 8);
    if (!call_03C5_0034(m, c, 0x3100))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - 0x13), get_al(c));
    return true;
}

/* Allocate 0x11D bytes at [bp - 0xC], populate via 007C:0039, and prepend CS:306A to [bp - 8]. */
static bool load_candidate(machine *m, cpu *c)
{
    c->ax = ALLOC_SIZE;
    push16(m, c, c->ax);
    if (!call_0AF8_023F(m, c, 0x3128))
        return false;
    wr16(m, c->ss, (uint16_t)(c->bp - 0x0C), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 0x0A), c->dx);

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 8));
    push16(m, c, c->es);
    push16(m, c, c->di);
    push_ss_ptr(m, c, (uint16_t)(c->bp - 0x0C));
    push_al(m, c, 0);
    push_al(m, c, 1);
    if (!call_007C_0039(m, c, 0x3144))
        return false;

    push_local_addr(m, c, 0x116);
    push_cs_addr(m, c, CS_STR_306A);
    if (!call_0AF8_0B0B(m, c, 0x3154))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 8));
    push16(m, c, c->es);
    push16(m, c, c->di);
    if (!call_0AF8_0B98(m, c, 0x315E))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 8));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->ax = 0x0028;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, 0x316C);
}

/* Walk DS:5D96 list via offset 0x104, counting entries with byte 0x84 < 0x80 into [bp - 0x16]. */
static bool scan_list(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ds, DS_PTR_5D96);
    c->dx = rd16(m, c->ds, (uint16_t)(DS_PTR_5D96 + 2));
    wr16(m, c->ss, (uint16_t)(c->bp - 0x10), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 0x0E), c->dx);

    for (;;) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 0x10));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - 0x0E)));
        if (c->ax == 0)
            return true;

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x10));
        push16(m, c, c->es);
        push16(m, c, c->di);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x0C));
        push16(m, c, c->es);
        push16(m, c, c->di);
        if (!call_0AF8_0C10(m, c, 0x31BE))
            return false;

        if (/* FLAGS: ZF returned by 0AF8:0C10 (equality) */ flag_z(c)) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x10));
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0xAB)));
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x0C));
            uint8_t other_ab = rd8(m, c->es, (uint16_t)(c->di + 0xAB));
            cmp8(c, get_al(c), other_ab);
            if (get_al(c) == other_ab)
                return true;
        }

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x10));
        uint8_t b84 = rd8(m, c->es, (uint16_t)(c->di + 0x84));
        cmp8(c, b84, 0x80);
        if (b84 < 0x80)
            wr8(m, c->ss, (uint16_t)(c->bp - 0x16),
                inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x16))));

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x10));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
        wr16(m, c->ss, (uint16_t)(c->bp - 0x10), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - 0x0E), c->dx);
    }
}

/* Decide whether to insert [bp - 0xC] after scanning the list. */
static bool can_insert(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 0x10));
    c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - 0x0E)));
    if (c->ax != 0)
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x0C));
    uint8_t b84 = rd8(m, c->es, (uint16_t)(c->di + 0x84));
    cmp8(c, b84, 0x80);
    if (b84 < 0x80) {
        uint8_t cnt = rd8(m, c->ss, (uint16_t)(c->bp - 0x16));
        cmp8(c, cnt, 6);
        if (cnt < 6)
            return true;
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x0C));
    b84 = rd8(m, c->es, (uint16_t)(c->di + 0x84));
    cmp8(c, b84, 0x7F);
    if (b84 <= 0x7F)
        return false;

    c->di = les(m, c, c->ds, DS_PTR_49D6);
    uint16_t w67c = rd16(m, c->es, (uint16_t)(c->di + 0x67C));
    cmp16(c, w67c, 8);
    return w67c < 8;
}

/* Load the selected entry and either insert it via 007C:0052/002F or free it via 0AF8:0254. */
static bool try_add_candidate(machine *m, cpu *c)
{
    if (!load_candidate(m, c))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - 0x16), 0);

    c->ax = rd16(m, c->ds, DS_PTR_5D96);
    c->ax = or16(c, c->ax, rd16(m, c->ds, (uint16_t)(DS_PTR_5D96 + 2)));
    if (c->ax == 0) {
        c->di = les(m, c, c->ds, DS_PTR_49D6);
        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 0x67C), c->ax);
        push_ss_ptr(m, c, (uint16_t)(c->bp - 0x0C));
        if (!call_007C_0052(m, c, 0x318F))
            return false;
        push_al(m, c, 1);
        return call_007C_002F(m, c, 0x3197);
    }

    if (!scan_list(m, c))
        return false;
    if (can_insert(m, c)) {
        push_ss_ptr(m, c, (uint16_t)(c->bp - 0x0C));
        if (!call_007C_0052(m, c, 0x3230))
            return false;
        push_al(m, c, 1);
        if (!call_007C_002F(m, c, 0x3238))
            return false;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x0C));
        uint8_t b84 = rd8(m, c->es, (uint16_t)(c->di + 0x84));
        cmp8(c, b84, 0x80);
        if (b84 < 0x80)
            wr8(m, c->ss, (uint16_t)(c->bp - 0x16),
                inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x16))));
        return true;
    }

    push_ss_ptr(m, c, (uint16_t)(c->bp - 0x0C));
    c->ax = ALLOC_SIZE;
    push16(m, c, c->ax);
    return call_0AF8_0254(m, c, 0x3257);
}

/* Check loop continuation conditions after each prompt iteration. */
static bool should_continue(machine *m, cpu *c)
{
    uint8_t ch = rd8(m, c->ss, (uint16_t)(c->bp - 0x13));
    cmp8(c, ch, 0x45);
    if (ch == 0x45)
        return false;
    cmp8(c, ch, 0);
    if (ch == 0)
        return false;

    uint8_t cnt = rd8(m, c->ss, (uint16_t)(c->bp - 0x16));
    cmp8(c, cnt, 5);
    if (cnt > 5)
        return false;

    c->di = les(m, c, c->ds, DS_PTR_49D6);
    uint16_t w67c = rd16(m, c->es, (uint16_t)(c->di + 0x67C));
    cmp16(c, w67c, 7);
    return w67c <= 7;
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, FRAME_SZ);
    push_al(m, c, 0x01);
    push_al(m, c, 0x01);
    push_al(m, c, 0x26);
    push_al(m, c, 0x16);
    if (!call_03F1_0137(m, c, 0x3085))
        return false;

    push_local_addr(m, c, 4);
    if (!call_007C_0025(m, c, 0x308F))
        return false;

    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 4));
    c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - 2)));
    if (c->ax == 0)
        return true;

    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 0x12), c->ax);
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 4));
    c->dx = rd16(m, c->ss, (uint16_t)(c->bp - 2));
    wr16(m, c->ss, (uint16_t)(c->bp - 8), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 6), c->dx);
    wr8(m, c->ss, (uint16_t)(c->bp - 0x15), 1);

    do {
        if (!prompt_selection(m, c))
            return false;

        uint8_t ch = rd8(m, c->ss, (uint16_t)(c->bp - 0x13));
        cmp8(c, ch, 0x0D);
        bool enter_or_a = (ch == 0x0D);
        if (!enter_or_a) {
            cmp8(c, ch, 0x41);
            enter_or_a = (ch == 0x41);
        }
        if (enter_or_a) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - 8));
            uint8_t first = rd8(m, c->es, (uint16_t)(c->di + 1));
            cmp8(c, first, 0x2A);
            if (first != 0x2A) {
                if (!try_add_candidate(m, c))
                    return false;
            }
        }
    } while (should_continue(m, c));

    push_ss_ptr(m, c, (uint16_t)(c->bp - 4));
    if (!call_007C_002A(m, c, 0x3283))
        return false;
    push_local_addr(m, c, 4);
    return call_03C5_0043(m, c, 0x328D);
}

static void ovl_006c_306d(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_006c_306d, 0x306Du, ovl_006c_306d)
