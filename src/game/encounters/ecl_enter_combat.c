/* OVL_001C_179B, GAME.OVR unit 1Ch [179Bh,18F8h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0028, 0025)
DOS16_CALL_FAR(0022, 0025)
DOS16_CALL_FAR(0025, 0025)
DOS16_CALL_FAR(002B, 003E)
DOS16_CALL_FAR(0035, 0025)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03E9, 0025)
DOS16_CALL_FAR(03E9, 0034)
DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_FAR(00BA, 27D9)

/* Stack frame offsets relative to BP. */
enum {
    LOCAL_VAL = 0x02,
    LOCAL_STR_7 = 0x07,
    LOCAL_STR_9 = 0x09
};

static bool push_str_call_03e9_0034(machine *m, cpu *c, uint8_t a, uint8_t b,
                                    uint16_t ret_b0b, uint16_t ret_0034)
{
    c->di = (uint16_t)(c->bp - LOCAL_STR_7);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x1796;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, ret_b0b))
        return false;
    push_byte_arg(m, c, a);
    push_byte_arg(m, c, b);
    return call_03E9_0034(m, c, ret_0034);
}

static bool body(machine *m, cpu *c)
{
    /* 17A1..17B1 */
    wr16(m, c->ds, 0x49ED, inc16(c, rd16(m, c->ds, 0x49ED)));
    uint8_t gate = rd8(m, c->ds, PR_HAS_MONSTER_LOAD_SINCE_RESET);
    cmp8(c, gate, 0);
    bool take_else = gate != 0;
    if (!take_else) { /* 17AA JNE 17F7 */
        gate = rd8(m, c->ds, 0x84D4);
        cmp8(c, gate, 0);
        take_else = gate != 0;
    }

    if (!take_else) { /* 17B1 JNE 17F7 */
        /* 17B3..17F4 */
        c->di = les(m, c, c->ds, 0x49D6);
        uint16_t field = rd16(m, c->es, (uint16_t)(c->di + 0x6D8));
        cmp16(c, field, 1);
        if (field == 1) { /* 17BD JNE 17D1 */
            c->di = les(m, c, c->ds, 0x49D6);
            c->ax = xor16(c, c->ax, c->ax);
            wr16(m, c->es, (uint16_t)(c->di + 0x6D8), c->ax);
            if (!call_0028_0025(m, c, 0x17CF)) /* 17CA LCALL 0028:0025 */
                return false;
        } else {
            c->di = les(m, c, c->ds, 0x49D6);
            field = rd16(m, c->es, (uint16_t)(c->di + 0x5C4));
            cmp16(c, field, 1);
            if (field == 1) { /* 17DB JNE 17EF */
                c->di = les(m, c, c->ds, 0x49D6);
                c->ax = xor16(c, c->ax, c->ax);
                wr16(m, c->es, (uint16_t)(c->di + 0x5C4), c->ax);
                if (!call_0022_0025(m, c, 0x17ED)) /* 17E8 LCALL 0022:0025 */
                    return false;
            } else {
                if (!call_0025_0025(m, c, 0x17F4)) /* 17EF LCALL 0025:0025 */
                    return false;
            }
        }
    } else {
        /* 17F7..1831 */
        push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_X));
        push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_Y));
        push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_FACING));
        if (!call_002B_003E(m, c, 0x1808)) /* 1803 LCALL 002B:003E */
            return false;
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        wr16(m, c->ss, (uint16_t)(c->bp - LOCAL_VAL), c->ax);

        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOCAL_VAL));
        c->di = les(m, c, c->ds, 0x49D6);
        uint16_t limit = rd16(m, c->es, (uint16_t)(c->di + 0x582));
        cmp16(c, c->ax, limit);
        if (c->ax < limit) { /* 1819 JAE 1827 */
            c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOCAL_VAL));
            c->di = les(m, c, c->ds, 0x49D6);
            wr16(m, c->es, (uint16_t)(c->di + 0x582), c->ax);
        }

        if (!call_0035_0025(m, c, 0x182C)) /* 1827 LCALL 0035:0025 */
            return false;
        if (!call_0025_0025(m, c, 0x1831)) /* 182C LCALL 0025:0025 */
            return false;

        /* 1831..18A5 */
        c->di = les(m, c, c->ds, 0x49D2);
        uint16_t word = rd16(m, c->es, (uint16_t)(c->di + 0x1CC));
        cmp16(c, word, 0);
        if (word == 0) { /* 183B JNE 18A5 */
            c->di = (uint16_t)(c->bp - LOCAL_STR_9);
            push16(m, c, c->ss);
            push16(m, c, c->di);
            c->di = 0x178F;
            push16(m, c, c->cs);
            push16(m, c, c->di);
            if (!call_0AF8_0B0B(m, c, 0x184C)) /* 1847 LCALL 0AF8:0B0B */
                return false;
            push_byte_arg(m, c, 0);
            push_byte_arg(m, c, 0x28);
            if (!call_03E9_0025(m, c, 0x1857)) /* 1852 LCALL 03E9:0025 */
                return false;

            if (!push_str_call_03e9_0034(m, c, 0, 9, 0x1866, 0x1871)) /* 1861/186C */
                return false;
            if (!push_str_call_03e9_0034(m, c, 1, 0x0A, 0x1880, 0x188B)) /* 187B/1886 */
                return false;
            if (!push_str_call_03e9_0034(m, c, 2, 0x0B, 0x189A, 0x18A5)) /* 1895/18A0 */
                return false;
        }

        /* 18A5..18B1 */
        gate = rd8(m, c->ds, 0x84D4);
        cmp8(c, gate, 0);
        if (gate != 0) /* 18AA JE 18B1 */
            wr8(m, c->ds, 0x84D4, 0);
    }

    /* 18B1..18F4 */
    uint8_t mode = rd8(m, c->ds, 0x49FA);
    cmp8(c, mode, 1);
    if (mode == 1) /* 18B6 JNE 18BF */
        wr8(m, c->ds, PR_GAME_MODE, 4);
    else
        wr8(m, c->ds, PR_GAME_MODE, 3);

    c->di = les(m, c, c->ds, 0x49D6);
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x594));
    c->ax = and16(c, c->ax, 1);
    c->di = les(m, c, c->ds, 0x49D6);
    wr16(m, c->es, (uint16_t)(c->di + 0x594), c->ax);

    c->di = 0x84C8;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    c->ax = 2;
    push16(m, c, c->ax);
    push_byte_arg(m, c, 0);
    if (!call_0AF8_16A8(m, c, 0x18EA)) /* 18E5 LCALL 0AF8:16A8 */
        return false;
    wr8(m, c->ds, PR_HAS_SCRIPT_PICTURE_REQUEST, 0);
    return call_00BA_27D9(m, c, 0x18F4); /* 18EF LCALL 00BA:27D9 */
}

static void ovl_001c_179b(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0A);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ecl_enter_combat, 0x179Bu, ovl_001c_179b)
