/* OVL_009E_1869, GAME.OVR unit 9Eh [1869h,1932h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(03E0, 005C)
DOS16_CALL_FAR(03E0, 0061)
DOS16_CALL_FAR(03E0, 007A)
DOS16_CALL_FAR(03E0, 007F)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_FAR(00BA, 23DB)
#include <stdint.h>
#include <stdbool.h>

/*
 * OVL_009E_1869 (entry IP 1869h, retf 6 -- three argument words).
 *
 * The far pointer in the frame slot at bp+8h is pushed three times: 03E0:005Ch
 * and 03E0:0061h take one copy each, and their AX results are pushed. The third
 * copy goes to 03E0:007Ah, whose AL selects the path.  On a match the record pointed at by
 * [bp+8] is stamped 10Ch=0, 10Dh=1, 11Bh=[bp+6]; when DS:49F3h is 5 the
 * 03E0:007Fh helper is run over the record too.  Then, depending on the
 * record byte at ES:[di+10Eh], the buffer at bp-2Ah is filled with the
 * constant string CS:1848h or CS:185Ch, the record is processed by
 * 00BA:16EC, 00BA:23DB runs, and the local byte at bp-1h records the
 * outcome (1 on the matched path, 0 otherwise) before AL reports it.
 */

/* Frame slots (bp-relative). */
enum { REC_OFF = 8, REC_SEG = 10, MODE_SRC = 6, RESULT = -1, BUFFER = 0x2A };

/* Push the far pointer stored at [bp+8] / [bp+0A]: segment first, offset second. */
static void push_record_pointer(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + REC_SEG)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + REC_OFF)));
}

/* MOV AL,v; PUSH AX -- the high byte pushed is whatever AH holds right now. */
/* 18DC / 18F1: fill the local buffer with one of the two constant strings. */
static bool load_text(machine *m, cpu *c, uint16_t str_off, uint16_t ret_ip)
{
    c->di = str_off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp - BUFFER);           /* LEA DI,[bp-2Ah] */
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 0x28;                                   /* MOV AX,28h: buffer room */
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, ret_ip);
}

/* Everything between prologue and epilogue. False = a callee never returned. */
static bool body(machine *m, cpu *c)
{
    push_record_pointer(m, c);
    push_record_pointer(m, c);
    if (!call_03E0_005C(m, c, 0x1880))
        return false;

    push16(m, c, c->ax);                            /* 1880: word from the helper */
    push_record_pointer(m, c);
    if (!call_03E0_0061(m, c, 0x188C))
        return false;

    push16(m, c, c->ax);                            /* 188C */
    set_al(c, 1);
    push16(m, c, c->ax);
    if (!call_03E0_007A(m, c, 0x1895))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));         /* 1895: OR AL,AL */
    if (get_al(c) == 0) {                             /* JNE 189Ch failed */
        wr8(m, c->ss, (uint16_t)(c->bp + RESULT), 0);/* 1925 */
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + RESULT)));
        return true;                                /* 1929 then the epilogue */
    }

    /* 189C: stamp the record, re-reading the far pointer each time. */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + REC_OFF));
    wr8(m, c->es, (uint16_t)(c->di + 0x10C), 0);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + REC_OFF));
    wr8(m, c->es, (uint16_t)(c->di + 0x10D), 1);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + MODE_SRC)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + REC_OFF));
    wr8(m, c->es, (uint16_t)(c->di + 0x11B), get_al(c));

    /* 18B9: CMP [49F3h],5 / JNE 18D1 -- only mode 5 runs 03E0:007Fh. */
    uint8_t mode = rd8(m, c->ds, PR_GAME_MODE);
    cmp8(c, mode, 5);
    if (mode == 5) {
        push_record_pointer(m, c);
        push_byte_arg(m, c, 3);
        push_byte_arg(m, c, 0);
        if (!call_03E0_007F(m, c, 0x18D1))
            return false;
    }

    /* 18D1: the record byte at 10Eh picks which constant text is used. */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + REC_OFF));
    uint8_t field = rd8(m, c->es, (uint16_t)(c->di + 0x10E));
    cmp8(c, field, 1);
    if (field == 1) {
        if (!load_text(m, c, 0x1848, 0x18EF))
            return false;
    } else {
        if (!load_text(m, c, 0x185C, 0x1904))
            return false;
    }

    /* 1904: process the record with the buffer, then 00BA:23DB. */
    push_record_pointer(m, c);
    c->di = (uint16_t)(c->bp - BUFFER);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    push_byte_arg(m, c, 0x0A);
    push_byte_arg(m, c, 1);
    if (!call_00BA_16EC(m, c, 0x191A))
        return false;
    if (!call_00BA_23DB(m, c, 0x191F))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp + RESULT), 1);     /* 191F */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + RESULT)));  /* 1929 */
    return true;
}

static void ovl_009e_1869(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, BUFFER);                /* SUB SP,2Ah: flags too */

    if (!body(m, c))
        return;                                   /* a callee did not come back */

    c->sp = c->bp;                                /* MOV SP,BP */
    c->bp = pop16(m, c);
    retf(m, c, 6);                                /* three argument words */
}

DOS16_HANDLER(pr_update_getting_up_record_if_placement_admits, 0x1869u, ovl_009e_1869)
