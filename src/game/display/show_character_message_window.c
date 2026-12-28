/* RES_00BA_16EC, START.EXE segment 0BAh [16ECh,17E3h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(03F1, 0137)
DOS16_CALL_NEAR(1816)
DOS16_CALL_FAR(0709, 0768)
DOS16_CALL_FAR(03F1, 0000)
DOS16_CALL_FAR(0709, 0DBE)
DOS16_CALL_NEAR(17E3)

/* Copy a message to a stack buffer and display it in the active window. */
static void res_00ba_16ec(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x102u);

    uint16_t buf = (uint16_t)(c->bp - 0x100u);
    uint16_t src_off = les(m, c, c->ss, (uint16_t)(c->bp + 0x0Au));
    push16(m, c, c->es);
    push16(m, c, src_off);
    push16(m, c, c->ss);
    push16(m, c, buf);
    c->ax = 0x00FFu;
    push16(m, c, c->ax);
    c->di = buf;
    if (!call_0AF8_0B25(m, c, 0x1707u)) {
        return;
    }

    if (sub8(c, rd8(m, c->ds, PR_GAME_MODE), 5u) == 0u) {
        push_byte_arg(m, c, 0x17u);
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + 8u)));
        push_byte_arg(m, c, 0x26u);
        push_byte_arg(m, c, 0x15u);
        if (!call_03F1_0137(m, c, 0x1720u)) {
            return;
        }

        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x10u)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0Eu)));
        push_byte_arg(m, c, 0x17u);
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + 8u)));
        push_byte_arg(m, c, 0u);
        if (!call_near_1816(m, c, 0x1734u)) {
            return;
        }

        push_byte_arg(m, c, 0x17u);
        c->ax = inc16(c, xor16(c, rd8(m, c->ss, (uint16_t)(c->bp + 8u)), 0u));
        push16(m, c, c->ax);
        push_byte_arg(m, c, 0x26u);
        push_byte_arg(m, c, 0x15u);
        push_byte_arg(m, c, 0x0Au);
        push_byte_arg(m, c, 1u);
        push16(m, c, c->ss);
        push16(m, c, buf);
        c->di = buf;
        if (!call_0709_0768(m, c, 0x1755u)) {
            return;
        }
    } else {
        uint8_t row;
        if (sub8(c, rd8(m, c->ds, 0x6DDAu), 0u) != 0u) {
            row = 0x12u;
            wr8(m, c->ss, (uint16_t)(c->bp - 0x101u), row);
        } else {
            row = 0x11u;
            wr8(m, c->ss, (uint16_t)(c->bp - 0x101u), row);
            push_byte_arg(m, c, 1u);
            push_byte_arg(m, c, row);
            push_byte_arg(m, c, 0x26u);
            push_byte_arg(m, c, 0x16u);
            push_byte_arg(m, c, 0u);
            if (!call_03F1_0000(m, c, 0x1780u)) {
                return;
            }
        }

        push_byte_arg(m, c, 1u);
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 0x101u)));
        push_byte_arg(m, c, 0x26u);
        push_byte_arg(m, c, 0x16u);
        if (!call_03F1_0137(m, c, 0x1793u)) {
            return;
        }

        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x10u)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0Eu)));
        push_byte_arg(m, c, 1u);
        c->ax = inc16(c, xor16(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x101u)), 0u));
        push16(m, c, c->ax);
        push_byte_arg(m, c, 0u);
        if (!call_near_1816(m, c, 0x17ABu)) {
            return;
        }

        push_byte_arg(m, c, 1u);
        c->ax = inc16(c, inc16(c, xor16(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x101u)), 0u)));
        push16(m, c, c->ax);
        push_byte_arg(m, c, 0x26u);
        push_byte_arg(m, c, 0x16u);
        push_byte_arg(m, c, 0x0Au);
        push_byte_arg(m, c, 1u);
        push16(m, c, c->ss);
        push16(m, c, buf);
        c->di = buf;
        if (!call_0709_0768(m, c, 0x17CEu)) {
            return;
        }
    }

    if (sub8(c, rd8(m, c->ss, (uint16_t)(c->bp + 6u)), 0u) != 0u) {
        if (!call_0709_0DBE(m, c, 0x17D9u)) {
            return;
        }
        if (!call_near_17E3(m, c, 0x17DDu)) {
            return;
        }
    }

    c->sp = c->bp;
    c->bp = pop16(m, c);
    c->ip = pop16(m, c);
    c->cs = pop16(m, c);
    c->sp = (uint16_t)(c->sp + 0x0Cu);
}

DOS16_HANDLER(pr_show_character_message_window, 0x16ECu, res_00ba_16ec)
