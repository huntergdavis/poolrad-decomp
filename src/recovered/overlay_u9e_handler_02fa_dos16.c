/* OVL_009E_02FA, GAME.OVR unit 9Eh [02FAh,0ABBh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(0160)

typedef struct {
    uint8_t value;
    uint16_t ret_ip;
} call_item;

/* Push far pointer at bp+0x06 (seg at bp+0x08, off at bp+0x06),
 * set AL to value and push AX, then call near 0x0160. */
static bool call_with_byte(machine *m, cpu *c, uint8_t value, uint16_t ret_ip)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 8)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 6)));
    set_al(c, value);
    push16(m, c, c->ax);
    return call_near_0160(m, c, ret_ip);
}

static bool run_items(machine *m, cpu *c, const call_item *items, size_t count)
{
    for (size_t i = 0; i < count; i++) {
        if (!call_with_byte(m, c, items[i].value, items[i].ret_ip))
            return false;
    }
    return true;
}

static bool case_00_to_06(machine *m, cpu *c, uint8_t sel)
{
    static const call_item c0[] = {
        { 0x7E, 0x0314 },
    };
    static const call_item c1[] = {
        { 0x3F, 0x0328 }, { 0x25, 0x0335 }, { 0x19, 0x0342 }, { 0x47, 0x034F },
    };
    static const call_item c2[] = {
        { 0x55, 0x0363 }, { 0x56, 0x0370 }, { 0x57, 0x037D }, { 0x44, 0x038A },
        { 0x4F, 0x0397 }, { 0x50, 0x03A4 }, { 0x4C, 0x03B1 }, { 0x49, 0x03BE },
        { 0x4D, 0x03CB },
    };
    static const call_item c3[] = {
        { 0x40, 0x03E2 }, { 0x41, 0x03EF }, { 0x42, 0x03FC }, { 0x43, 0x0409 },
        { 0x44, 0x0416 }, { 0x45, 0x0423 }, { 0x46, 0x0430 }, { 0x4F, 0x043D },
        { 0x55, 0x044A }, { 0x56, 0x0457 }, { 0x57, 0x0464 },
    };
    static const call_item c4[] = {
        { 0x1D, 0x0478 }, { 0x03, 0x0485 }, { 0x06, 0x0492 },
    };
    static const call_item c5[] = {
        { 0x1C, 0x04A9 }, { 0x29, 0x04B6 }, { 0x68, 0x04C3 }, { 0x78, 0x04D0 },
        { 0x65, 0x04DD }, { 0x73, 0x04EA }, { 0x74, 0x04F7 }, { 0x77, 0x0504 },
        { 0x7B, 0x0511 }, { 0x60, 0x051E }, { 0x5E, 0x052B }, { 0x3C, 0x0538 },
        { 0x7A, 0x0545 }, { 0x75, 0x0552 },
    };
    static const call_item c6[] = {
        { 0x71, 0x0569 }, { 0x3D, 0x0576 }, { 0x7A, 0x0583 }, { 0x3C, 0x0590 },
        { 0x5B, 0x059D }, { 0x0A, 0x05AA }, { 0x14, 0x05B7 }, { 0x69, 0x05C4 },
        { 0x6A, 0x05D1 }, { 0x70, 0x05DE }, { 0x72, 0x05EB }, { 0x76, 0x05F8 },
        { 0x11, 0x0605 }, { 0x5D, 0x0612 }, { 0x65, 0x061F }, { 0x1C, 0x062C },
    };

    cmp8(c, sel, 0);
    if (flag_z(c)) return run_items(m, c, c0, sizeof(c0) / sizeof(c0[0]));
    cmp8(c, sel, 1);
    if (flag_z(c)) return run_items(m, c, c1, sizeof(c1) / sizeof(c1[0]));
    cmp8(c, sel, 2);
    if (flag_z(c)) return run_items(m, c, c2, sizeof(c2) / sizeof(c2[0]));
    cmp8(c, sel, 3);
    if (flag_z(c)) return run_items(m, c, c3, sizeof(c3) / sizeof(c3[0]));
    cmp8(c, sel, 4);
    if (flag_z(c)) return run_items(m, c, c4, sizeof(c4) / sizeof(c4[0]));
    cmp8(c, sel, 5);
    if (flag_z(c)) return run_items(m, c, c5, sizeof(c5) / sizeof(c5[0]));
    cmp8(c, sel, 6);
    if (flag_z(c)) return run_items(m, c, c6, sizeof(c6) / sizeof(c6[0]));
    return true;
}

static bool case_07_to_0d(machine *m, cpu *c, uint8_t sel)
{
    static const call_item c7[] = {
        { 0x33, 0x0640 }, { 0x34, 0x064D }, { 0x35, 0x065A }, { 0x1F, 0x0667 },
    };
    static const call_item c8[] = {
        { 0x63, 0x067B }, { 0x51, 0x0688 }, { 0x52, 0x0695 }, { 0x59, 0x06A2 },
        { 0x48, 0x06AF }, { 0x38, 0x06BC },
    };
    static const call_item c9[] = {
        { 0x69, 0x06D3 }, { 0x6A, 0x06E0 }, { 0x6B, 0x06ED }, { 0x6C, 0x06FA },
        { 0x6D, 0x0707 }, { 0x6E, 0x0714 }, { 0x6F, 0x0721 }, { 0x70, 0x072E },
        { 0x7C, 0x073B }, { 0x7D, 0x0748 },
    };
    static const call_item cA[] = {
        { 0x01, 0x075C }, { 0x02, 0x0769 }, { 0x21, 0x0776 }, { 0x24, 0x0783 },
        { 0x31, 0x0790 }, { 0x03, 0x079D }, { 0x06, 0x07AA }, { 0x12, 0x07B7 },
        { 0x1A, 0x07C4 },
    };
    static const call_item cB[] = {
        { 0x21, 0x07D8 }, { 0x11, 0x07E5 }, { 0x08, 0x07F2 }, { 0x09, 0x07FF },
        { 0x2D, 0x080C }, { 0x2E, 0x0819 }, { 0x1E, 0x0826 },
    };
    static const call_item cC[] = {
        { 0x08, 0x083D }, { 0x09, 0x084A }, { 0x0A, 0x0857 }, { 0x11, 0x0864 },
        { 0x14, 0x0871 }, { 0x21, 0x087E }, { 0x24, 0x088B }, { 0x2D, 0x0898 },
        { 0x2E, 0x08A5 }, { 0x31, 0x08B2 }, { 0x3D, 0x08BF }, { 0x6F, 0x08CC },
        { 0x7D, 0x08D9 }, { 0x5A, 0x08E6 }, { 0x61, 0x08F3 },
    };
    static const call_item cD[] = {
        { 0x63, 0x0907 }, { 0x64, 0x0914 }, { 0x67, 0x0921 }, { 0x4B, 0x092E },
        { 0x4A, 0x093B },
    };

    cmp8(c, sel, 0x07);
    if (flag_z(c)) return run_items(m, c, c7, sizeof(c7) / sizeof(c7[0]));
    cmp8(c, sel, 0x08);
    if (flag_z(c)) return run_items(m, c, c8, sizeof(c8) / sizeof(c8[0]));
    cmp8(c, sel, 0x09);
    if (flag_z(c)) return run_items(m, c, c9, sizeof(c9) / sizeof(c9[0]));
    cmp8(c, sel, 0x0A);
    if (flag_z(c)) return run_items(m, c, cA, sizeof(cA) / sizeof(cA[0]));
    cmp8(c, sel, 0x0B);
    if (flag_z(c)) return run_items(m, c, cB, sizeof(cB) / sizeof(cB[0]));
    cmp8(c, sel, 0x0C);
    if (flag_z(c)) return run_items(m, c, cC, sizeof(cC) / sizeof(cC[0]));
    cmp8(c, sel, 0x0D);
    if (flag_z(c)) return run_items(m, c, cD, sizeof(cD) / sizeof(cD[0]));
    return true;
}

static bool case_0e_to_13(machine *m, cpu *c, uint8_t sel)
{
    static const call_item cE[] = {
        { 0x53, 0x094F }, { 0x54, 0x095C }, { 0x58, 0x0969 }, { 0x79, 0x0976 },
    };
    static const call_item cF[] = {
        { 0x15, 0x098A }, { 0x1E, 0x0997 }, { 0x4A, 0x09A4 }, { 0x4B, 0x09B1 },
        { 0x0B, 0x09BE },
    };
    static const call_item c10[] = {
        { 0x19, 0x09D2 }, { 0x47, 0x09DF }, { 0x25, 0x09EC }, { 0x2F, 0x09F9 },
        { 0x30, 0x0A06 }, { 0x59, 0x0A13 },
    };
    static const call_item c11[] = {
        { 0x01, 0x0A27 }, { 0x02, 0x0A34 }, { 0x0B, 0x0A41 },
    };
    static const call_item c12[] = {
        { 0x27, 0x0A54 }, { 0x2A, 0x0A61 }, { 0x3A, 0x0A6E },
    };
    static const call_item c13[] = {
        { 0x62, 0x0A81 }, { 0x17, 0x0A8E }, { 0x48, 0x0A9B }, { 0x38, 0x0AA8 },
        { 0x0B, 0x0AB5 },
    };

    cmp8(c, sel, 0x0E);
    if (flag_z(c)) return run_items(m, c, cE, sizeof(cE) / sizeof(cE[0]));
    cmp8(c, sel, 0x0F);
    if (flag_z(c)) return run_items(m, c, cF, sizeof(cF) / sizeof(cF[0]));
    cmp8(c, sel, 0x10);
    if (flag_z(c)) return run_items(m, c, c10, sizeof(c10) / sizeof(c10[0]));
    cmp8(c, sel, 0x11);
    if (flag_z(c)) return run_items(m, c, c11, sizeof(c11) / sizeof(c11[0]));
    cmp8(c, sel, 0x12);
    if (flag_z(c)) return run_items(m, c, c12, sizeof(c12) / sizeof(c12[0]));
    cmp8(c, sel, 0x13);
    if (flag_z(c)) return run_items(m, c, c13, sizeof(c13) / sizeof(c13[0]));
    return true;
}

static void ovl_009e_02fa(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 4);

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0A)));
    uint8_t sel = get_al(c);

    bool ok;
    if (sel <= 0x06) {
        ok = case_00_to_06(m, c, sel);
    } else if (sel <= 0x0D) {
        ok = case_07_to_0d(m, c, sel);
    } else {
        ok = case_0e_to_13(m, c, sel);
    }
    if (!ok)
        return;

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 6);
}

DOS16_HANDLER(pr_ovl_009e_02fa, 0x02FAu, ovl_009e_02fa)
