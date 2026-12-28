/* OVL_001C_0856, GAME.OVR unit 1Ch [0856h,0951h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 0025)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03F1, 02E8)
DOS16_CALL_FAR(03D0, 002A)
DOS16_CALL_FAR(03D0, 0025)
DOS16_CALL_FAR(002B, 0043)
DOS16_CALL_FAR(03CA, 0025)

static bool body(machine *m, cpu *c)
{
    push_byte_arg(m, c, 1);
    if (!call_002B_002A(m, c, 0x0864))
        return false;

    push_byte_arg(m, c, 1);
    if (!call_002B_0025(m, c, 0x086C))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));

    c->di = les(m, c, c->ds, 0x49D2);
    uint16_t state = rd16(m, c->es, (uint16_t)(c->di + 0x1CC));
    cmp16(c, state, 0);
    if (state == 0) {
        uint8_t sel = rd8(m, c->ss, (uint16_t)(c->bp - 1));
        cmp8(c, sel, 0xFF);
        if (sel != 0xFF) {
            push_byte_arg(m, c, 3);
            push_byte_arg(m, c, 3);
            push_byte_arg(m, c, 0x0D);
            push_byte_arg(m, c, 0x0D);
            push_byte_arg(m, c, 0);
            push_byte_arg(m, c, 0x0F);

            c->di = (uint16_t)(c->bp - 2);
            push16(m, c, c->ss);
            push16(m, c, c->di);

            c->di = 0x0851;
            push16(m, c, c->cs);
            push16(m, c, c->di);

            if (!call_0AF8_0B0B(m, c, 0x08A2))
                return false;
            if (!call_03F1_02E8(m, c, 0x08A7))
                return false;
        }
    }

    uint8_t sel = rd8(m, c->ss, (uint16_t)(c->bp - 1));
    cmp8(c, sel, 0xFF);
    if (sel != 0xFF) {
        wr8(m, c->ds, 0x84C9, 1);
        wr8(m, c->ds, PR_HAS_SCRIPT_PICTURE_REQUEST, 1);

        c->di = les(m, c, c->ds, 0x49D6);
        uint16_t slot = rd16(m, c->es, (uint16_t)(c->di + 0x5C2));
        cmp16(c, slot, 0xFF);
        if (slot == 0xFF) {
            c->di = (uint16_t)(c->bp - 5);
            push16(m, c, c->ss);
            push16(m, c, c->di);

            c->di = 0x0852;
            push16(m, c, c->cs);
            push16(m, c, c->di);

            if (!call_0AF8_0B0B(m, c, 0x08D3))
                return false;

            push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
            push_byte_arg(m, c, 0);

            c->di = 0x6ABE;
            push16(m, c, c->ds);
            push16(m, c, c->di);

            if (!call_03D0_002A(m, c, 0x08E4))
                return false;

            c->ax = 3;
            push16(m, c, c->ax);
            c->ax = 3;
            push16(m, c, c->ax);
            push_byte_arg(m, c, 1);
            push16(m, c, rd16(m, c->ds, 0x6AC6));
            push16(m, c, rd16(m, c->ds, 0x6AC4));

            if (!call_03D0_0025(m, c, 0x08FC))
                return false;
        } else {
            c->di = les(m, c, c->ds, 0x49D6);
            push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(c->di + 0x5C2)));
            push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
            if (!call_002B_0043(m, c, 0x0911))
                return false;
        }
    } else {
        uint8_t f9 = rd8(m, c->ds, 0x49F9);
        cmp8(c, f9, 1);
        bool check_e0 = (f9 > 1);
        if (!check_e0) {
            uint8_t fa = rd8(m, c->ds, 0x49FA);
            cmp8(c, fa, 1);
            check_e0 = (fa == 1);
        }
        if (check_e0) {
            uint8_t e0 = rd8(m, c->ds, PR_HAS_SCRIPT_PICTURE_REQUEST);
            cmp8(c, e0, 0);
            bool do_call = (e0 != 0);
            if (!do_call) {
                uint8_t e3 = rd8(m, c->ds, 0x84E3);
                cmp8(c, e3, 0);
                do_call = (e3 != 0);
            }
            if (do_call) {
                if (!call_03CA_0025(m, c, 0x0934))
                    return false;
                wr8(m, c->ds, PR_HAS_SCRIPT_PICTURE_REQUEST, 0);
                wr8(m, c->ds, 0x84E3, 0);
                wr8(m, c->ds, 0x84E1, 1);
            }
        }
        wr8(m, c->ds, 0x84C8, 0);
        wr8(m, c->ds, 0x84C9, 0);
    }

    return true;
}

static void ovl_001c_0856(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 6);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ecl_handle_picture_request_or_clear, 0x0856u, ovl_001c_0856)
