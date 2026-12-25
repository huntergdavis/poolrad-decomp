/* OVL_006F_0AEC, GAME.OVR unit 6Fh [0AECh,0E98h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0802, 0425)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0AF8, 0C3B)
DOS16_CALL_FAR(0802, 025D)
DOS16_CALL_FAR(0AF8, 14FB)
DOS16_CALL_FAR(0AF8, 1491)
DOS16_CALL_FAR(0802, 02EB)
DOS16_CALL_FAR(0AF8, 023F)
DOS16_CALL_FAR(0AF8, 15C5)
DOS16_CALL_FAR(0899, 0104)

enum {
    ARG_FLAG_6 = 0x06,
    ARG_FLAG_8 = 0x08,
    ARG_REC = 0x0A,
    ARG_NAME = 0x0E,
    LOC_BASE = 0x100,
    LOC_FILE = 0x180,
    LOC_READ = 0x182,
    LOC_EXT = 0x187,
    LOC_NODE_C8 = 0x18B,
    LOC_NODE_7F = 0x18F,
    LOC_FNAME = 0x1B8,
    LOC_IO_OK = 0x1B9,
    LOC_TMP_2B9 = 0x2B9,
    LOC_TMP_3B9 = 0x3B9
};

static void push_ss_loc(machine *m, cpu *c, uint16_t loc)
{
    c->di = (uint16_t)(c->bp - loc);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

static void push_cs_off(machine *m, cpu *c, uint16_t off)
{
    c->di = off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
}

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static bool load_linked_file(machine *m, cpu *c, uint16_t ext_off,
                             uint16_t field_off, uint16_t next_off, uint16_t size,
                             uint16_t node_loc,
                             uint16_t r_copy1, uint16_t r_cat1, uint16_t r_exists,
                             uint16_t r_alloc1, uint16_t r_copy2, uint16_t r_cat2,
                             uint16_t r_open, uint16_t r_read, uint16_t r_eof1,
                             uint16_t r_alloc2, uint16_t r_eof2, uint16_t r_close)
{
    push_ss_loc(m, c, LOC_TMP_2B9);
    push_ss_loc(m, c, LOC_BASE);
    if (!call_0AF8_0B0B(m, c, r_copy1)) return false;
    push_cs_off(m, c, ext_off);
    if (!call_0AF8_0B98(m, c, r_cat1)) return false;
    if (!call_0802_02EB(m, c, r_exists)) return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0)
        return true;

    c->ax = size;
    push16(m, c, c->ax);
    if (!call_0AF8_023F(m, c, r_alloc1)) return false;
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    wr16(m, c->es, (uint16_t)(c->di + field_off), c->ax);
    wr16(m, c->es, (uint16_t)(c->di + field_off + 2), c->dx);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + field_off));
    c->dx = rd16(m, c->es, (uint16_t)(c->di + field_off + 2));
    wr16(m, c->ss, (uint16_t)(c->bp - node_loc), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - (node_loc - 2)), c->dx);

    push_ss_loc(m, c, LOC_TMP_3B9);
    push_ss_loc(m, c, LOC_BASE);
    if (!call_0AF8_0B0B(m, c, r_copy2)) return false;
    push_cs_off(m, c, ext_off);
    if (!call_0AF8_0B98(m, c, r_cat2)) return false;
    push_ss_loc(m, c, LOC_FNAME);
    push_al(m, c, 0);
    push_ss_loc(m, c, LOC_FILE);
    if (!call_0802_025D(m, c, r_open)) return false;
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_IO_OK), get_al(c));

    for (;;) {
        push_ss_loc(m, c, LOC_FILE);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - node_loc));
        push16(m, c, c->es);
        push16(m, c, c->di);
        c->ax = size;
        push16(m, c, c->ax);
        push_ss_loc(m, c, LOC_READ);
        if (!call_0AF8_14FB(m, c, r_read)) return false;

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - node_loc));
        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->es, (uint16_t)(c->di + next_off), c->ax);
        wr16(m, c->es, (uint16_t)(c->di + next_off + 2), c->ax);

        push_ss_loc(m, c, LOC_FILE);
        if (!call_0AF8_15C5(m, c, r_eof1)) return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) == 0) {
            c->ax = size;
            push16(m, c, c->ax);
            if (!call_0AF8_023F(m, c, r_alloc2)) return false;
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - node_loc));
            wr16(m, c->es, (uint16_t)(c->di + next_off), c->ax);
            wr16(m, c->es, (uint16_t)(c->di + next_off + 2), c->dx);
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - node_loc));
            c->ax = rd16(m, c->es, (uint16_t)(c->di + next_off));
            c->dx = rd16(m, c->es, (uint16_t)(c->di + next_off + 2));
            wr16(m, c->ss, (uint16_t)(c->bp - node_loc), c->ax);
            wr16(m, c->ss, (uint16_t)(c->bp - (node_loc - 2)), c->dx);
        }

        push_ss_loc(m, c, LOC_FILE);
        if (!call_0AF8_15C5(m, c, r_eof2)) return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0)
            break;
    }

    push_ss_loc(m, c, LOC_FILE);
    return call_0AF8_1491(m, c, r_close);
}

static bool build_base_name(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_NAME));
    push16(m, c, c->es);
    push16(m, c, c->di);
    push_ss_loc(m, c, LOC_BASE);
    c->ax = 0xFF;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x0B07)) return false;

    uint8_t flag6 = rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG_6));
    cmp8(c, flag6, 0);
    if (flag6 != 0) {
        push_ss_loc(m, c, LOC_TMP_3B9);
        c->di = 0x537A;
        push16(m, c, c->ds);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x0B1D)) return false;
        push_ss_loc(m, c, LOC_TMP_2B9);
        push_ss_loc(m, c, LOC_BASE);
        if (!call_0802_0425(m, c, 0x0B2E)) return false;
        if (!call_0AF8_0B98(m, c, 0x0B33)) return false;
        push_ss_loc(m, c, LOC_BASE);
        c->ax = 0xFF;
        push16(m, c, c->ax);
        if (!call_0AF8_0B25(m, c, 0x0B42)) return false;

        push_ss_loc(m, c, LOC_TMP_3B9);
        push_cs_off(m, c, 0x0AC4);
        if (!call_0AF8_0B0B(m, c, 0x0B52)) return false;
        push_ss_loc(m, c, LOC_TMP_2B9);
        push_al(m, c, rd8(m, c->ds, 0x537B));
        if (!call_0AF8_0C3B(m, c, 0x0B61)) return false;
        if (!call_0AF8_0B98(m, c, 0x0B66)) return false;
        push_cs_off(m, c, 0x0AD6);
        if (!call_0AF8_0B98(m, c, 0x0B70)) return false;
        push_ss_loc(m, c, LOC_FNAME);
        c->ax = 0x28;
        push16(m, c, c->ax);
        return call_0AF8_0B25(m, c, 0x0B7F);
    }

    push_ss_loc(m, c, LOC_TMP_3B9);
    set_al(c, rd8(m, c->ds, 0x5376));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = 0x1E;
    mul16(c, c->dx);
    c->di = add16(c, c->ax, 0x2614);
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x0B9E)) return false;
    push_ss_loc(m, c, LOC_TMP_2B9);
    push_al(m, c, rd8(m, c->ds, 0x547D));
    if (!call_0AF8_0C3B(m, c, 0x0BAD)) return false;
    if (!call_0AF8_0B98(m, c, 0x0BB2)) return false;
    push_cs_off(m, c, 0x0AD6);
    if (!call_0AF8_0B98(m, c, 0x0BBC)) return false;
    push_ss_loc(m, c, LOC_FNAME);
    c->ax = 0x28;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, 0x0BCB);
}

static void ovl_006f_0aec(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x03BA);

    if (!build_base_name(m, c)) return;

    uint8_t flag8 = rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG_8));
    cmp8(c, flag8, 0);
    push_cs_off(m, c, flag8 != 0 ? 0x0AD8 : 0x0ADD);
    push_ss_loc(m, c, LOC_EXT);
    c->ax = 4;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, flag8 != 0 ? 0x0BE5 : 0x0BFB)) return;

    push_ss_loc(m, c, LOC_TMP_2B9);
    push_ss_loc(m, c, LOC_BASE);
    if (!call_0AF8_0B0B(m, c, 0x0C0C)) return;
    push_ss_loc(m, c, LOC_EXT);
    if (!call_0AF8_0B98(m, c, 0x0C17)) return;
    push_ss_loc(m, c, LOC_FNAME);
    push_al(m, c, 0);
    push_ss_loc(m, c, LOC_FILE);
    if (!call_0802_025D(m, c, 0x0C2B)) return;
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_IO_OK), get_al(c));

    push_ss_loc(m, c, LOC_FILE);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->ax = 0x11D;
    push16(m, c, c->ax);
    push_ss_loc(m, c, LOC_READ);
    if (!call_0AF8_14FB(m, c, 0x0C49)) return;
    push_ss_loc(m, c, LOC_FILE);
    if (!call_0AF8_1491(m, c, 0x0C54)) return;

    const uint16_t ptr_fields[4] = { 0x104, 0xC8, 0x7F, 0x108 };
    for (int i = 0; i < 4; i++) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->es, (uint16_t)(c->di + ptr_fields[i]), c->ax);
        wr16(m, c->es, (uint16_t)(c->di + ptr_fields[i] + 2), c->ax);
    }

    if (!load_linked_file(m, c, 0x0AE2, 0xC8, 0x2A, 0x3F, LOC_NODE_C8,
                          0x0CA0, 0x0CAA, 0x0CAF, 0x0CBF, 0x0CF2, 0x0CFC,
                          0x0D10, 0x0D2F, 0x0D48, 0x0D55, 0x0D80, 0x0D8F))
        return;
    if (!load_linked_file(m, c, 0x0AE7, 0x7F, 0x05, 9, LOC_NODE_7F,
                          0x0DA0, 0x0DAA, 0x0DAF, 0x0DBF, 0x0DF0, 0x0DFA,
                          0x0E0E, 0x0E2D, 0x0E46, 0x0E53, 0x0E7E, 0x0E8D))
        return;
    if (!call_0899_0104(m, c, 0x0E92)) return;

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x0C);
}

DOS16_HANDLER(pr_ovl_006f_0aec, 0x0AECu, ovl_006f_0aec)
