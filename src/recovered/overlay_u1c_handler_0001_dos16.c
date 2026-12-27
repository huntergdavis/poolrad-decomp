/* OVL_001C_0001, GAME.OVR unit 1Ch [0001h,00F4h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03F1, 02E8)
DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_FAR(0AF8, 0254)

static bool call_draw_box(machine *m, cpu *c, uint16_t loc_str, uint8_t a, uint8_t b, uint16_t ret1, uint16_t ret2)
{
    push_byte_arg(m, c, a);
    push_byte_arg(m, c, a);
    push_byte_arg(m, c, b);
    push_byte_arg(m, c, b);
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0x0F);
    c->di = loc_str;
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, ret1))
        return false;
    return call_03F1_02E8(m, c, ret2);
}

static bool body(machine *m, cpu *c)
{
    uint16_t loc_str = (uint16_t)(c->bp - 1);

    uint8_t byte_84e2 = rd8(m, c->ds, PR_IS_EXIT_BOX_REDRAW_PENDING);
    cmp8(c, byte_84e2, 0);
    if (byte_84e2 != 0) { /* 000C: je 0066 */
        if (!call_draw_box(m, c, loc_str, 1, 0x0F, 0x002F, 0x0034)) /* 002A, 002F */
            return false;

        c->di = les(m, c, c->ds, 0x49D2);
        uint16_t field_1cc = rd16(m, c->es, (uint16_t)(c->di + 0x1CC));
        cmp16(c, field_1cc, 0);
        if (field_1cc != 0) { /* 003E: je 0066 */
            if (!call_draw_box(m, c, loc_str, 3, 0x0D, 0x0061, 0x0066)) /* 005C, 0061 */
                return false;
        }
    }

    uint8_t byte_4430 = rd8(m, c->ds, 0x4430);
    cmp8(c, byte_4430, 0);
    if (byte_4430 != 0) { /* 006B: je 0080 */
        c->ax = rd16(m, c->ds, 0x4436);
        c->dx = rd16(m, c->ds, 0x4438);
        wr16(m, c->ds, 0x5D92, c->ax);
        wr16(m, c->ds, 0x5D94, c->dx);
        wr8(m, c->ds, 0x4430, 0);
    }

    c->di = 0x84C8;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    c->ax = 2;
    push16(m, c, c->ax);
    push_byte_arg(m, c, 0);
    if (!call_0AF8_16A8(m, c, 0x0091)) /* 008C */
        return false;

    wr8(m, c->ds, PR_HAS_SCRIPT_PICTURE_REQUEST, 0);
    wr8(m, c->ds, PR_IS_EXIT_BOX_REDRAW_PENDING, 0);
    wr8(m, c->ds, 0x442E, 1);
    wr16(m, c->ds, 0x49ED, inc16(c, rd16(m, c->ds, 0x49ED)));

    for (;;) {
        c->ax = rd16(m, c->ds, 0x6F70);
        c->ax = or16(c, c->ax, rd16(m, c->ds, 0x6F72));
        if (c->ax == 0) /* 00AB: je 00E1 */
            break;

        c->di = les(m, c, c->ds, 0x6F70);
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 2));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 4));
        wr16(m, c->ds, 0x6F74, c->ax);
        wr16(m, c->ds, 0x6F76, c->dx);

        push16(m, c, rd16(m, c->ds, 0x6F72));
        push16(m, c, rd16(m, c->ds, 0x6F70));
        c->ax = 6;
        push16(m, c, c->ax);
        if (!call_0AF8_0254(m, c, 0x00D1)) /* 00CC */
            return false;

        c->ax = rd16(m, c->ds, 0x6F74);
        c->dx = rd16(m, c->ds, 0x6F76);
        wr16(m, c->ds, 0x6F70, c->ax);
        wr16(m, c->ds, 0x6F72, c->dx);
    }

    wr8(m, c->ds, 0x5E25, 0x11);
    wr8(m, c->ds, 0x5E24, 1);
    wr8(m, c->ds, PR_IS_SCRIPT_BOX_CLEARED, 0);
    return true;
}

static void ovl_001c_0001(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_001c_0001, 0x0001u, ovl_001c_0001)
