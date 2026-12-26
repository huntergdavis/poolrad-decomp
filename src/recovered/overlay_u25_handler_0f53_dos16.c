#include "dos16.h"
#define DOS16_SEG_0F6C 0x2345u
#define DOS16_SEG_1013 0x2345u
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_NEAR(06FB)

/*
 * Write the Pascal string buffered at [bp-0x100] (length in [bp-0x102]) as
 * zero-terminated words into the far table rooted at ds:ptr_slot + bias,
 * indexed from [bp+0xa].
 */
static void write_word_table(machine *m, cpu *c, uint16_t bp, uint16_t ptr_slot, uint16_t bias)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(bp - 0x102u)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = dec16(c, c->ax);
    wr8(m, c->ss, (uint16_t)(bp - 0x104u), get_al(c));
    set_al(c, 0u);
    cmp8(c, get_al(c), rd8(m, c->ss, (uint16_t)(bp - 0x104u)));
    if (!flag_c(c) && !flag_z(c)) {
        /* Unsigned comparison with the low byte of length-1; zero length yields FFh and 256 passes. */
    } else {
        wr8(m, c->ss, (uint16_t)(bp - 0x103u), get_al(c));
        for (;;) {
            set_al(c, rd8(m, c->ss, (uint16_t)(bp - 0x103u)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->ax = inc16(c, c->ax);
            c->di = c->ax;
            set_al(c, rd8(m, c->ss, (uint16_t)(bp + c->di - 0x100u)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->dx = c->ax;
            set_al(c, rd8(m, c->ss, (uint16_t)(bp - 0x103u)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->ax = add16(c, c->ax, rd16(m, c->ss, (uint16_t)(bp + 0xau)));
            c->ax = shl16(c, c->ax, 1u);
            c->di = les(m, c, c->ds, ptr_slot);
            c->di = add16(c, c->di, c->ax);
            wr16(m, c->es, (uint16_t)(c->di + bias), c->dx);
            set_al(c, rd8(m, c->ss, (uint16_t)(bp - 0x103u)));
            cmp8(c, get_al(c), rd8(m, c->ss, (uint16_t)(bp - 0x104u)));
            if (flag_z(c)) {
                break;
            }
            wr8(m, c->ss, (uint16_t)(bp - 0x103u), inc8(c, rd8(m, c->ss, (uint16_t)(bp - 0x103u))));
        }
    }
    set_al(c, rd8(m, c->ss, (uint16_t)(bp - 0x102u)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = add16(c, c->ax, rd16(m, c->ss, (uint16_t)(bp + 0xau)));
    c->ax = shl16(c, c->ax, 1u);
    c->di = les(m, c, c->ds, ptr_slot);
    c->di = add16(c, c->di, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + bias), c->ax);
}

/*
 * OVL_0025_0F53
 *
 * Copies a Pascal string from far ptr [bp+6] into a local buffer [bp-0x100],
 * classifies the word index [bp+0xa] via near call 0x06FB, and writes the
 * string into the corresponding global table (0: word table at ds:0x49d2+0x6e00,
 * 1: ds:0x5d92 if index==0x6b00 else word table at ds:0x49d6+0x2a00,
 * 2: word table at ds:0x49da-0x2e00, 3: byte table at ds:0x49de+0x6700).
 * Returns popping 6 argument bytes.
 */
static void ovl_0025_0f53(machine *m, cpu *c)
{
    uint16_t bp = (uint16_t)(c->sp - 2u);

    push16(m, c, c->bp);
    c->bp = bp;
    c->sp = sub16(c, c->sp, 0x104u);

    c->di = les(m, c, c->ss, (uint16_t)(bp + 6u));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->di = (uint16_t)(bp - 0x100u);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 0x00ffu;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x0f6eu)) {
        return;
    }

    push16(m, c, rd16(m, c->ss, (uint16_t)(bp + 0xau)));
    if (!call_near_06FB(m, c, 0x0f75u)) {
        return;
    }

    wr8(m, c->ss, (uint16_t)(bp - 0x101u), get_al(c));
    set_al(c, rd8(m, c->ss, (uint16_t)(bp - 0x100u)));
    wr8(m, c->ss, (uint16_t)(bp - 0x102u), get_al(c));
    set_al(c, rd8(m, c->ss, (uint16_t)(bp - 0x101u)));
    cmp8(c, get_al(c), 0u);
    if (flag_z(c)) {
        write_word_table(m, c, bp, 0x49d2u, 0x6e00u);
    } else {
        cmp8(c, get_al(c), 1u);
        if (flag_z(c)) {
            cmp16(c, rd16(m, c->ss, (uint16_t)(bp + 0xau)), 0x6b00u);
            if (flag_z(c)) {
                c->di = (uint16_t)(bp - 0x100u);
                push16(m, c, c->ss);
                push16(m, c, c->di);
                c->di = les(m, c, c->ds, 0x5d92u);
                push16(m, c, c->es);
                push16(m, c, c->di);
                c->ax = 0x000fu;
                push16(m, c, c->ax);
                if (!call_0AF8_0B25(m, c, 0x1015u)) {
                    return;
                }
            } else {
                write_word_table(m, c, bp, 0x49d6u, 0x2a00u);
            }
        } else {
            cmp8(c, get_al(c), 2u);
            if (flag_z(c)) {
                write_word_table(m, c, bp, 0x49dau, (uint16_t)-0x2e00);
            } else {
                cmp8(c, get_al(c), 3u);
                if (flag_z(c)) {
                    set_al(c, rd8(m, c->ss, (uint16_t)(bp - 0x102u)));
                    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                    c->ax = dec16(c, c->ax);
                    wr8(m, c->ss, (uint16_t)(bp - 0x104u), get_al(c));
                    set_al(c, 0u);
                    cmp8(c, get_al(c), rd8(m, c->ss, (uint16_t)(bp - 0x104u)));
                    if (flag_c(c) || flag_z(c)) {
                        wr8(m, c->ss, (uint16_t)(bp - 0x103u), get_al(c));
                        for (;;) {
                            set_al(c, rd8(m, c->ss, (uint16_t)(bp - 0x103u)));
                            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                            c->ax = inc16(c, c->ax);
                            c->di = c->ax;
                            set_dl(c, rd8(m, c->ss, (uint16_t)(bp + c->di - 0x100u)));
                            set_al(c, rd8(m, c->ss, (uint16_t)(bp - 0x103u)));
                            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                            c->ax = add16(c, c->ax, rd16(m, c->ss, (uint16_t)(bp + 0xau)));
                            c->di = les(m, c, c->ds, 0x49deu);
                            c->di = add16(c, c->di, c->ax);
                            wr8(m, c->es, (uint16_t)(c->di + 0x6700u), get_dl(c));
                            set_al(c, rd8(m, c->ss, (uint16_t)(bp - 0x103u)));
                            cmp8(c, get_al(c), rd8(m, c->ss, (uint16_t)(bp - 0x104u)));
                            if (flag_z(c)) {
                                break;
                            }
                            wr8(m, c->ss, (uint16_t)(bp - 0x103u), inc8(c, rd8(m, c->ss, (uint16_t)(bp - 0x103u))));
                        }
                    }
                    set_al(c, rd8(m, c->ss, (uint16_t)(bp - 0x102u)));
                    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                    c->ax = add16(c, c->ax, rd16(m, c->ss, (uint16_t)(bp + 0xau)));
                    c->di = les(m, c, c->ds, 0x49deu);
                    c->di = add16(c, c->di, c->ax);
                    wr8(m, c->es, (uint16_t)(c->di + 0x6700u), 0u);
                }
            }
        }
    }

    c->sp = bp;
    c->bp = pop16(m, c);
    retf(m, c, 6u);
}

DOS16_HANDLER(pr_ovl_0025_0f53, 0x0F53u, ovl_0025_0f53)
