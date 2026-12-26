/* RES_08AE_160B, START.EXE segment 8AEh [160Bh,1742h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

/* DS offsets used in more than one place. */
enum {
    DS_0201 = 0x0201u,
    DS_0203 = 0x0203u,
    DS_0207 = 0x0207u
};

/* Unsigned 8-bit MUL: AX = AL * v; CF and OF report AH != 0. */
static void mul8_op(cpu *c, uint8_t v)
{
    uint16_t r = (uint16_t)get_al(c) * v;
    c->ax = r;
    bool ov = (r >> 8) != 0u;
    dos16_flags(c, c->ax & 0xFFu, 0x80u, ov, false, ov);
}

/* Read byte at ds:di into BL, advance DI, and clear BH. */
static void read_bl_index(machine *m, cpu *c)
{
    set_bl(c, rd8(m, c->ds, c->di));
    c->di = inc16(c, c->di);
    c->bx = (uint16_t)(c->bx & 0x00FFu);
}

/* Reload SI from DS:0201; when [si] is 0, clear ds:[4-[01D9]+0209] and DI. Store DI to [si+2] and return. */
static void finish_stream(machine *m, cpu *c)
{
    uint16_t head;
    c->si = rd16(m, c->ds, DS_0201);
    head = rd16(m, c->ds, c->si);
    cmp16(c, head, 0u);
    if (head == 0u) {
        uint8_t bh = (uint8_t)(c->bx >> 8);
        set_bl(c, sub8(c, 4u, rd8(m, c->ds, 0x01D9u)));
        c->bx = (uint16_t)(((uint16_t)sub8(c, bh, bh) << 8) | get_bl(c));
        wr8(m, c->ds, (uint16_t)(c->bx + 0x0209u), 0u);
        c->di = 0u;
    }
    wr16(m, c->ds, (uint16_t)(c->si + 2u), c->di);
    retn(m, c, 0u);
}

/* Zero 15 word fields relative to ds:si via BX = 0. */
static void clear_channel(machine *m, cpu *c)
{
    static const uint16_t fields[] = {
        4u, 6u, 8u, 0x0Au, 0x0Cu, 0x10u, 0x12u, 0x16u,
        0x18u, 0x1Au, 0x1Cu, 0x1Eu, 0x20u, 0x22u, 0x24u
    };
    size_t k;
    c->bx = sub16(c, c->bx, c->bx);
    for (k = 0; k < sizeof(fields) / sizeof(fields[0]); k++)
        wr16(m, c->ds, (uint16_t)(c->si + fields[k]), c->bx);
}

/* Walk 2-byte entries starting at DS:DI (first byte already in BL) until bit 7 of [di] is set. */
static void read_notes(machine *m, cpu *c)
{
    for (;;) {
        push16(m, c, c->di);
        set_al(c, get_bl(c));
        set_cl(c, 5u);
        set_al(c, shr8(c, get_al(c), get_cl(c)));
        set_cl(c, get_al(c));
        mul8_op(c, rd8(m, c->ds, 0x01DAu));
        c->ax = add16(c, c->ax, rd16(m, c->ds, DS_0203));
        c->di = c->ax;
        c->bx = pop16(m, c);
        push16(m, c, c->bx);

        /* Scale [bx+1] by [si+0E]'s low byte when AL > 1, otherwise zero-extend [bx+1] into AX. */
        c->ax = rd16(m, c->ds, (uint16_t)(c->si + 0x0Eu));
        cmp8(c, get_al(c), 1u);
        if (get_al(c) <= 1u) {
            c->ax = (uint16_t)rd8(m, c->ds, (uint16_t)(c->bx + 1u));
        } else {
            mul8_op(c, rd8(m, c->ds, (uint16_t)(c->bx + 1u)));
        }
        wr16(m, c->ds, c->si, c->ax);

        /* Skip updating ds:di when ([bx] & 7Fh) == 7Fh or when CL > 0. */
        set_al(c, rd8(m, c->ds, c->bx));
        c->ax = and16(c, c->ax, 0x7Fu);
        cmp16(c, c->ax, 0x7Fu);
        if (c->ax != 0x7Fu) {
            cmp8(c, get_cl(c), 0u);
            if (get_cl(c) == 0u) {
                uint16_t prev_ax;
                c->cx = rd16(m, c->ds, c->si);
                wr16(m, c->ds, c->di, c->cx);
                wr16(m, c->ds, (uint16_t)(c->di + 0x14u), c->cx);
                c->ax = add16(c, c->ax, rd16(m, c->ds, (uint16_t)(c->di + 0x12u)));
                wr16(m, c->ds, (uint16_t)(c->di + 0x18u), 0u);
                wr16(m, c->ds, (uint16_t)(c->di + 0x1Au), 1u);

                /* Divide AX by 0Ch by repeated subtraction: CL = quotient, AX = remainder. */
                c->cx = 0xFFu;
                do {
                    set_cl(c, inc8(c, get_cl(c)));
                    prev_ax = c->ax;
                    c->ax = sub16(c, prev_ax, 0x0Cu);
                } while (prev_ax >= 0x0Cu);
                c->ax = add16(c, c->ax, 0x0Cu);

                c->bx = c->ax;
                c->bx = add16(c, c->bx, c->bx);
                cmp16(c, c->di, 0x0457u);
                c->bx = add16(c, c->bx, rd16(m, c->ds, 0x0205u));
                c->ax = rd16(m, c->ds, c->bx);
                c->ax = shr16(c, c->ax, get_cl(c));
                wr16(m, c->ds, (uint16_t)(c->di + 4u), c->ax);
                wr16(m, c->ds, (uint16_t)(c->di + 8u), c->ax);
            }
        }

        /* Finish if bit 7 of [di] is set; otherwise advance past the 2-byte entry and read next BL. */
        c->di = pop16(m, c);
        set_al(c, rd8(m, c->ds, c->di));
        c->di = inc16(c, c->di);
        c->di = inc16(c, c->di);
        set_al(c, and8(c, get_al(c), 0x80u));
        if (get_al(c) != 0u) {
            finish_stream(m, c);
            return;
        }
        set_bl(c, rd8(m, c->ds, c->di));
        c->di = inc16(c, c->di);
    }
}

/* Dispatch bytes from ds:[si+2] using the jump table at DS:0221 for FAh..FFh, or read_notes for < FAh. */
static void res_08ae_160b(machine *m, cpu *c)
{
    c->di = rd16(m, c->ds, (uint16_t)(c->si + 2u));
    cmp16(c, c->di, 0u);
    if (c->di == 0u) {
        retn(m, c, 0u);
        return;
    }

    wr16(m, c->ds, DS_0201, c->si);
    for (;;) {
        set_bl(c, rd8(m, c->ds, c->di));
        c->di = inc16(c, c->di);
        cmp8(c, get_bl(c), 0xFAu);
        if (get_bl(c) < 0xFAu) {
            read_notes(m, c);
            return;
        }
        c->bx = (uint16_t)(c->bx & 0x00FFu); /* sub bh, bh */
        set_bl(c, sub8(c, get_bl(c), 0xFAu));
        set_bl(c, add8(c, get_bl(c), get_bl(c)));

        switch (rd16(m, c->ds, (uint16_t)(c->bx + 0x0221u))) {
        case 0x162Eu: {
            /* If ds:[bl+si] is 0, set DI = word [di]; else decrement it and branch only if still non-zero. */
            uint16_t slot;
            uint16_t val;
            read_bl_index(m, c);
            c->ax = rd16(m, c->ds, c->di);
            c->di = add16(c, c->di, 2u);
            slot = (uint16_t)(c->bx + c->si);
            val = rd16(m, c->ds, slot);
            cmp16(c, val, 0u);
            if (val != 0u) {
                uint16_t left = dec16(c, rd16(m, c->ds, slot));
                wr16(m, c->ds, slot, left);
                if (left == 0u)
                    break;
            }
            c->di = c->ax;
            break;
        }
        case 0x1645u:
            /* Set SI to word [di] + DS:0203, then clear the 15 word fields at ds:si. */
            c->si = rd16(m, c->ds, c->di);
            c->di = add16(c, c->di, 2u);
            c->si = add16(c, c->si, rd16(m, c->ds, DS_0203));
            clear_channel(m, c);
            break;
        case 0x164Eu:
            clear_channel(m, c);
            break;
        case 0x167Fu:
            /* Store word [di] into ds:[bl+si]; finish when BL == 0. */
            read_bl_index(m, c);
            c->ax = rd16(m, c->ds, c->di);
            c->di = inc16(c, c->di);
            c->di = inc16(c, c->di);
            wr16(m, c->ds, (uint16_t)(c->bx + c->si), c->ax);
            cmp8(c, get_bl(c), 0u);
            if (get_bl(c) == 0u) {
                finish_stream(m, c);
                return;
            }
            break;
        case 0x16ACu:
            c->di = rd16(m, c->ds, DS_0207);
            break;
        case 0x16B3u:
            /* Save DI+2 to DS:0207 and set DI to word [di]. */
            c->ax = rd16(m, c->ds, c->di);
            c->di = add16(c, c->di, 2u);
            wr16(m, c->ds, DS_0207, c->di);
            c->di = c->ax;
            break;
        default:
            /* Table word is none of the six addresses of START.EXE; the original
             * would go on at that address, this C does not model it, so stop with an error. */
            m->status = PR_DOS16_TRANSFER;
            return;
        }
    }
}

DOS16_HANDLER(pr_res_08ae_160b, 0x160Bu, res_08ae_160b)
