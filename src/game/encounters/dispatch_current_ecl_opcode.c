/* OVL_001C_2F2D, GAME.OVR unit 1Ch [2F2Dh,3171h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(0001)
DOS16_CALL_NEAR(00F4)
DOS16_CALL_NEAR(0111)
DOS16_CALL_NEAR(0126)
DOS16_CALL_NEAR(01A3)
DOS16_CALL_NEAR(0234)
DOS16_CALL_NEAR(0292)
DOS16_CALL_NEAR(02E0)
DOS16_CALL_NEAR(0450)
DOS16_CALL_NEAR(03B4)
DOS16_CALL_NEAR(0817)
DOS16_CALL_NEAR(0856)
DOS16_CALL_NEAR(0951)
DOS16_CALL_NEAR(0994)
DOS16_CALL_NEAR(0A09)
DOS16_CALL_NEAR(0A9F)
DOS16_CALL_NEAR(0AED)
DOS16_CALL_NEAR(0F08)
DOS16_CALL_NEAR(0B52)
DOS16_CALL_NEAR(125D)
DOS16_CALL_NEAR(12C6)
DOS16_CALL_NEAR(1435)
DOS16_CALL_NEAR(0BD1)
DOS16_CALL_NEAR(0C74)
DOS16_CALL_NEAR(1629)
DOS16_CALL_NEAR(16C9)
DOS16_CALL_NEAR(179B)
DOS16_CALL_NEAR(18F8)
DOS16_CALL_NEAR(19B0)
DOS16_CALL_NEAR(1DB1)
DOS16_CALL_NEAR(1EF8)
DOS16_CALL_NEAR(0E5E)
DOS16_CALL_NEAR(10D1)
DOS16_CALL_NEAR(25CB)
DOS16_CALL_NEAR(2CCF)
DOS16_CALL_NEAR(2775)
DOS16_CALL_NEAR(0DEF)
DOS16_CALL_NEAR(2AA2)
DOS16_CALL_NEAR(266A)
DOS16_CALL_NEAR(2AEB)
DOS16_CALL_NEAR(2AC1)
DOS16_CALL_NEAR(0EBC)
DOS16_CALL_NEAR(2B7E)
DOS16_CALL_NEAR(2E10)
DOS16_CALL_NEAR(2B33)
DOS16_CALL_NEAR(271F)
DOS16_CALL_NEAR(2C03)
DOS16_CALL_NEAR(2E7D)
DOS16_CALL_NEAR(2B14)

static bool match_op(cpu *c, uint8_t op)
{
    cmp8(c, get_al(c), op);
    return get_al(c) == op;
}

static bool body(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ds, 0x6F7F));

    if (match_op(c, 0x00)) return call_near_0001(m, c, 0x2F3B);
    if (match_op(c, 0x01)) return call_near_00F4(m, c, 0x2F46);
    if (match_op(c, 0x02)) return call_near_0111(m, c, 0x2F51);
    if (match_op(c, 0x03)) return call_near_0126(m, c, 0x2F5C);
    if (match_op(c, 0x04) || match_op(c, 0x05) || match_op(c, 0x06) || match_op(c, 0x07))
        return call_near_01A3(m, c, 0x2F73);
    if (match_op(c, 0x08)) return call_near_0234(m, c, 0x2F7E);
    if (match_op(c, 0x09)) return call_near_0292(m, c, 0x2F89);
    if (match_op(c, 0x0A)) return call_near_02E0(m, c, 0x2F94);
    if (match_op(c, 0x0B)) return call_near_0450(m, c, 0x2F9F);
    if (match_op(c, 0x0C)) return call_near_03B4(m, c, 0x2FAA);
    if (match_op(c, 0x0D)) return call_near_0817(m, c, 0x2FB5);
    if (match_op(c, 0x0E)) return call_near_0856(m, c, 0x2FC0);
    if (match_op(c, 0x0F)) return call_near_0951(m, c, 0x2FCB);
    if (match_op(c, 0x10)) return call_near_0994(m, c, 0x2FD6);
    if (match_op(c, 0x11) || match_op(c, 0x12)) return call_near_0A09(m, c, 0x2FE5);
    if (match_op(c, 0x13)) return call_near_0A9F(m, c, 0x2FF0);
    if (match_op(c, 0x14)) return call_near_0AED(m, c, 0x2FFB);
    if (match_op(c, 0x15)) return call_near_0F08(m, c, 0x3006);
    if (match_op(c, 0x16) || match_op(c, 0x17) || match_op(c, 0x18) ||
        match_op(c, 0x19) || match_op(c, 0x1A) || match_op(c, 0x1B))
        return call_near_0B52(m, c, 0x3025);
    if (match_op(c, 0x1C)) return call_near_125D(m, c, 0x3030);
    if (match_op(c, 0x1D)) return call_near_12C6(m, c, 0x303B);
    if (match_op(c, 0x1E)) return call_near_1435(m, c, 0x3046);
    if (match_op(c, 0x20)) return call_near_0BD1(m, c, 0x3051);
    if (match_op(c, 0x21) || match_op(c, 0x37)) return call_near_0C74(m, c, 0x3060);
    if (match_op(c, 0x22)) return call_near_1629(m, c, 0x306B);
    if (match_op(c, 0x23)) return call_near_16C9(m, c, 0x3076);
    if (match_op(c, 0x24)) return call_near_179B(m, c, 0x3081);
    if (match_op(c, 0x25) || match_op(c, 0x26)) return call_near_18F8(m, c, 0x3090);
    if (match_op(c, 0x27)) return call_near_19B0(m, c, 0x309B);
    if (match_op(c, 0x28)) return call_near_1DB1(m, c, 0x30A6);
    if (match_op(c, 0x29)) return call_near_1EF8(m, c, 0x30B1);
    if (match_op(c, 0x2A)) return call_near_0E5E(m, c, 0x30BC);
    if (match_op(c, 0x2B)) return call_near_10D1(m, c, 0x30C7);
    if (match_op(c, 0x2C)) return call_near_25CB(m, c, 0x30D2);
    if (match_op(c, 0x2D)) return call_near_2CCF(m, c, 0x30DD);
    if (match_op(c, 0x2E)) return call_near_2775(m, c, 0x30E8);
    if (match_op(c, 0x2F) || match_op(c, 0x30)) return call_near_0DEF(m, c, 0x30F7);
    if (match_op(c, 0x31)) return call_near_2AA2(m, c, 0x3101);
    if (match_op(c, 0x32)) return call_near_266A(m, c, 0x310B);
    if (match_op(c, 0x33)) return call_near_2AEB(m, c, 0x3115);
    if (match_op(c, 0x34)) return call_near_2AC1(m, c, 0x311F);
    if (match_op(c, 0x35)) return call_near_0EBC(m, c, 0x3129);
    if (match_op(c, 0x36)) return call_near_2B7E(m, c, 0x3133);
    if (match_op(c, 0x38)) return call_near_2E10(m, c, 0x313D);
    if (match_op(c, 0x39)) return call_near_2B33(m, c, 0x3147);
    if (match_op(c, 0x3A)) return call_near_271F(m, c, 0x3151);
    if (match_op(c, 0x3B)) return call_near_2C03(m, c, 0x315B);
    if (match_op(c, 0x3C)) return call_near_2E7D(m, c, 0x3165);
    if (match_op(c, 0x3D)) return call_near_2B14(m, c, 0x316F);
    return true;
}

static void ovl_001c_2f2d(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_dispatch_current_ecl_opcode, 0x2F2Du, ovl_001c_2f2d)
