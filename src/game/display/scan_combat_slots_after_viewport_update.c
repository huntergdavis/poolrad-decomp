/* OVL_03C6_0996, GAME.OVR unit 3C6h [0996h,0AF8h).
 * Written by Gemini Helium from the disassembly, then made more readable;
 * checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(07D4)
DOS16_CALL_NEAR(071A)
DOS16_CALL_FAR(03E9, 0039)
DOS16_CALL_NEAR(02D5)
DOS16_CALL_NEAR(06E9)
DOS16_CALL_NEAR(0127)
DOS16_CALL_FAR(0464, 1B52)

enum {
    DS_DIR_DX      = 0x2736,
    DS_DIR_DY      = 0x273F,
    DS_SLOT_COUNT  = 0x5F2A,
    DS_SLOT_ARG_X  = 0x604A,
    DS_SLOT_ARG_Y  = 0x6092,
    DS_REC_TABLE   = 0x65B9,
    DS_ORIGIN_PTR  = 0x6716,

    REC_BYTE_BF    = 0x00BF,
    REC_PTR_108    = 0x0108,
    REC_BYTE_10D   = 0x010D,
};

/* Frame offsets relative to BP. */
static const uint16_t ARG_DIR     = 0x0006;
static const uint16_t ARG_FLAG    = 0x0008;
static const uint16_t ARG_Y       = 0x000A;
static const uint16_t ARG_X       = 0x000C;
static const uint16_t LOCAL_PTR   = (uint16_t)(-0x0004);
static const uint16_t LOCAL_I     = (uint16_t)(-0x0005);
static const uint16_t LOCAL_NX    = (uint16_t)(-0x0006);
static const uint16_t LOCAL_NY    = (uint16_t)(-0x0007);
static const uint16_t LOCAL_COUNT = (uint16_t)(-0x0008);

static void compute_next_pos(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_DIR)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_DIR_DX)));
    cbw(c);
    c->dx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_X)));
    cbw(c);
    c->ax = add16(c, c->ax, c->dx);
    wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_NX), get_al(c));

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_DIR)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_DIR_DY)));
    cbw(c);
    c->dx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_Y)));
    cbw(c);
    c->ax = add16(c, c->ax, c->dx);
    wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_NY), get_al(c));
}

static bool scan_entries(machine *m, cpu *c)
{
    uint8_t count = rd8(m, c->ds, DS_SLOT_COUNT);
    set_al(c, count);
    wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_COUNT), count);
    set_al(c, 1);
    cmp8(c, get_al(c), count);
    if (get_al(c) > count)
        return true;

    wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_I), 1);
    for (;;) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_I)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        c->di = shl16(c, c->di, 1);
        c->di = shl16(c, c->di, 1);
        c->ax = rd16(m, c->ds, (uint16_t)(c->di + DS_REC_TABLE));
        c->dx = rd16(m, c->ds, (uint16_t)(c->di + DS_REC_TABLE + 2));
        wr16(m, c->ss, (uint16_t)(c->bp + LOCAL_PTR), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp + LOCAL_PTR + 2), c->dx);

        c->di = les(m, c, c->ss, (uint16_t)(c->bp + LOCAL_PTR));
        uint8_t active = rd8(m, c->es, (uint16_t)(c->di + REC_BYTE_10D));
        cmp8(c, active, 0);
        if (active != 0) {
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_I)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            c->di = shl16(c, c->di, 1);
            c->di = shl16(c, c->di, 1);
            uint8_t flag_b = rd8(m, c->ds, (uint16_t)(c->di + DS_SLOT_COUNT));
            cmp8(c, flag_b, 0);
            if (flag_b > 0) {
                push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + LOCAL_PTR + 2)));
                push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + LOCAL_PTR)));
                push_byte_arg(m, c, 0);
                if (!call_near_071A(m, c, 0x0A3C))
                    return false;

                set_al(c, or8(c, get_al(c), get_al(c)));
                if (get_al(c) != 0) {
                    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_I)));
                    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                    c->di = c->ax;
                    push_byte_arg(m, c, rd8(m, c->ds, (uint16_t)(c->di + DS_SLOT_ARG_X)));

                    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_I)));
                    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                    c->di = c->ax;
                    push_byte_arg(m, c, rd8(m, c->ds, (uint16_t)(c->di + DS_SLOT_ARG_Y)));

                    c->di = les(m, c, c->ss, (uint16_t)(c->bp + LOCAL_PTR));
                    c->di = les(m, c, c->es, (uint16_t)(c->di + REC_PTR_108));
                    push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(c->di + 9)));
                    push_byte_arg(m, c, 0);

                    c->di = les(m, c, c->ss, (uint16_t)(c->bp + LOCAL_PTR));
                    push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(c->di + REC_BYTE_BF)));
                    if (!call_03E9_0039(m, c, 0x0A76))
                        return false;
                }
            }
        }

        uint8_t cur = rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_I));
        set_al(c, cur);
        cmp8(c, get_al(c), rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_COUNT)));
        if (cur == rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_COUNT)))
            break;
        wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_I), inc8(c, cur));
    }
    return true;
}

static void clamp_next_pos(machine *m, cpu *c)
{
    int8_t nx = (int8_t)rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_NX));
    cmp8(c, (uint8_t)nx, 0x31);
    if (nx > 0x31)
        wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_NX), 0x31);

    nx = (int8_t)rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_NX));
    cmp8(c, (uint8_t)nx, 0);
    if (nx < 0)
        wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_NX), 0);

    int8_t ny = (int8_t)rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_NY));
    cmp8(c, (uint8_t)ny, 0x18);
    if (ny > 0x18)
        wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_NY), 0x18);

    ny = (int8_t)rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_NY));
    cmp8(c, (uint8_t)ny, 0);
    if (ny < 0)
        wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_NY), 0);
}

static bool body(machine *m, cpu *c)
{
    compute_next_pos(m, c);

    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_NX)));
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_NY)));
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG)));
    if (!call_near_07D4(m, c, 0x09DA))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        if (!scan_entries(m, c))
            return false;
    }

    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_X)));
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_Y)));
    if (!call_near_02D5(m, c, 0x0A8D))
        return false;

    c->di = les(m, c, c->ds, DS_ORIGIN_PTR);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 2)));
    cbw(c);
    c->dx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_NX)));
    cbw(c);
    c->ax = sub16(c, c->ax, c->dx);
    push16(m, c, c->ax);

    c->di = les(m, c, c->ds, DS_ORIGIN_PTR);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 3)));
    cbw(c);
    c->dx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_NY)));
    cbw(c);
    c->ax = sub16(c, c->ax, c->dx);
    push16(m, c, c->ax);

    if (!call_near_06E9(m, c, 0x0AB5))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0)
        clamp_next_pos(m, c);

    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_NX)));
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_NY)));
    if (!call_near_0127(m, c, 0x0AED))
        return false;

    return call_0464_1B52(m, c, 0x0AF2);
}

static void ovl_03c6_0996(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 8);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_scan_combat_slots_after_viewport_update, 0x0996u, ovl_03c6_0996)
