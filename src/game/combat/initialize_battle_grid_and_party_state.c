/* OVL_0033_1E31, GAME.OVR unit 33h [1E31h,1F8Dh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(03D0, 002F)
DOS16_CALL_FAR(0464, 2595)
DOS16_CALL_FAR(03C5, 002F)
DOS16_CALL_FAR(0709, 0DBE)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_NEAR(1244)
DOS16_CALL_FAR(0899, 0122)
DOS16_CALL_NEAR(12E1)
DOS16_CALL_NEAR(19F5)
DOS16_CALL_FAR(0464, 248E)
DOS16_CALL_FAR(03E0, 005C)
DOS16_CALL_FAR(03E0, 0061)
DOS16_CALL_FAR(00BA, 2B88)
DOS16_CALL_FAR(00B0, 002F)
DOS16_CALL_FAR(0068, 007F)

/* Stack frame offsets relative to BP. */
enum {
    LOCAL_NODE_SEG = 0x0C,
    LOCAL_NODE_OFF = 0x0E,
    LOCAL_BUF_21 = 0x21
};

static void push_ds_off(machine *m, cpu *c, uint16_t off)
{
    c->di = off;
    push16(m, c, c->ds);
    push16(m, c, c->di);
}

static bool body(machine *m, cpu *c)
{
    /* 1E37..1E55 */
    push_ds_off(m, c, 0x6ABE);
    if (!call_03D0_002F(m, c, 0x1E41)) /* 1E3C LCALL 03D0:002F */
        return false;
    push_ds_off(m, c, 0x6B01);
    if (!call_0464_2595(m, c, 0x1E4B)) /* 1E46 LCALL 0464:2595 */
        return false;
    push_ds_off(m, c, 0x6B06);
    if (!call_0464_2595(m, c, 0x1E55)) /* 1E50 LCALL 0464:2595 */
        return false;

    /* 1E55..1E86 */
    wr8(m, c->ds, 0x6B00, 0xFF);
    wr8(m, c->ds, 0x6B05, 0xFF);
    if (!call_03C5_002F(m, c, 0x1E64)) /* 1E5F LCALL 03C5:002F */
        return false;
    if (!call_0709_0DBE(m, c, 0x1E69)) /* 1E64 LCALL 0709:0DBE */
        return false;
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0x18);
    push_byte_arg(m, c, 0x0A);
    c->di = (uint16_t)(c->bp - LOCAL_BUF_21);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x1E1E;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x1E81)) /* 1E7C LCALL 0AF8:0B0B */
        return false;
    if (!call_0709_0626(m, c, 0x1E86)) /* 1E81 LCALL 0709:0626 */
        return false;

    /* 1E86..1EBB */
    wr8(m, c->ds, 0x6E30, 0);
    wr8(m, c->ds, 0x6DE3, 0);
    wr8(m, c->ds, PR_MODIFIED_CHECK_ROLL, 0);
    wr8(m, c->ds, 0x6715, 0);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ds, 0x6DBB, c->ax);
    wr16(m, c->ds, 0x6DBD, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ds, 0x5D9A, c->ax);
    wr16(m, c->ds, 0x5D9C, c->ax);
    push_ds_off(m, c, 0x66DD);
    c->ax = 0x0038;
    push16(m, c, c->ax);
    push_byte_arg(m, c, 0);
    if (!call_0AF8_16A8(m, c, 0x1EBB)) /* 1EB6 LCALL 0AF8:16A8 */
        return false;

    /* 1EBB..1EDD */
    c->di = les(m, c, c->ds, 0x49D6);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 0x666), c->ax);
    c->di = les(m, c, c->ds, 0x49D6);
    uint16_t value = rd16(m, c->es, (uint16_t)(c->di + 0x58C));
    cmp16(c, value, 0x64);
    if (value > 0x64) { /* 1ED0 JBE 1EDD */
        c->di = les(m, c, c->ds, 0x49D6);
        wr16(m, c->es, (uint16_t)(c->di + 0x58C), 0x64);
    }

    /* 1EDD..1EF8 */
    if (!call_near_1244(m, c, 0x1EE1)) /* 1EDD PUSH CS; 1EDE CALL 1244 */
        return false;
    if (!call_0899_0122(m, c, 0x1EE6)) /* 1EE1 LCALL 0899:0122 */
        return false;
    if (!call_near_12E1(m, c, 0x1EEA)) /* 1EE6 PUSH CS; 1EE7 CALL 12E1 */
        return false;
    if (!call_0899_0122(m, c, 0x1EEF)) /* 1EEA LCALL 0899:0122 */
        return false;
    if (!call_near_19F5(m, c, 0x1EF3)) /* 1EEF PUSH CS; 1EF0 CALL 19F5 */
        return false;
    if (!call_0899_0122(m, c, 0x1EF8)) /* 1EF3 LCALL 0899:0122 */
        return false;

    /* 1EF8..1F10 */
    c->ax = 0x18;
    push16(m, c, c->ax);
    c->ax = 3;
    push16(m, c, c->ax);
    push_byte_arg(m, c, 4);
    push_byte_arg(m, c, 1);
    push_ds_off(m, c, 0x6E36);
    if (!call_0464_248E(m, c, 0x1F10)) /* 1F0B LCALL 0464:248E */
        return false;

    /* 1F10..1F47 */
    push16(m, c, rd16(m, c->ds, 0x5D98));
    push16(m, c, rd16(m, c->ds, 0x5D96));
    if (!call_03E0_005C(m, c, 0x1F1D)) /* 1F18 LCALL 03E0:005C */
        return false;
    cbw(c);
    c->ax = sub16(c, c->ax, 3);
    c->di = les(m, c, c->ds, 0x6716);
    wr8(m, c->es, (uint16_t)(c->di + 2), get_al(c));

    push16(m, c, rd16(m, c->ds, 0x5D98));
    push16(m, c, rd16(m, c->ds, 0x5D96));
    if (!call_03E0_0061(m, c, 0x1F36)) /* 1F31 LCALL 03E0:0061 */
        return false;
    cbw(c);
    c->ax = sub16(c, c->ax, 3);
    c->di = les(m, c, c->ds, 0x6716);
    wr8(m, c->es, (uint16_t)(c->di + 3), get_al(c));

    if (!call_00BA_2B88(m, c, 0x1F47)) /* 1F42 LCALL 00BA:2B88 */
        return false;

    /* 1F47..1F7F */
    c->ax = rd16(m, c->ds, 0x5D96);
    c->dx = rd16(m, c->ds, 0x5D98);
    wr16(m, c->ss, (uint16_t)(c->bp - LOCAL_NODE_OFF), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOCAL_NODE_SEG), c->dx);
    for (;;) { /* 1F54..1F7D */
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOCAL_NODE_OFF));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - LOCAL_NODE_SEG)));
        if (c->ax == 0) /* 1F5A JE 1F7F */
            break;
        push_byte_arg(m, c, 8);
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - LOCAL_NODE_SEG)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - LOCAL_NODE_OFF)));
        if (!call_00B0_002F(m, c, 0x1F6A)) /* 1F65 LCALL 00B0:002F */
            return false;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOCAL_NODE_OFF));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
        wr16(m, c->ss, (uint16_t)(c->bp - LOCAL_NODE_OFF), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - LOCAL_NODE_SEG), c->dx);
    }

    /* 1F7F..1F89 */
    if (!call_0068_007F(m, c, 0x1F84)) /* 1F7F LCALL 0068:007F */
        return false;
    wr8(m, c->ds, PR_GAME_MODE, 5);
    return true;
}

static void ovl_0033_1e31(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x22);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_initialize_battle_grid_and_party_state, 0x1E31u, ovl_0033_1e31)
