/* OVL_03D2_0004, GAME.OVR unit 3D2h [0004h,00F7h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 1366)
DOS16_CALL_FAR(0709, 0DD3)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_FAR(0709, 0BF5)

/* Offsets inside this routine's own frame; the frame lives in SS. */
static uint16_t fr(cpu *c, int off)
{
    return (uint16_t)(c->bp + off);
}

/* lea di, [bp + off]; push ss; push di. LEA gives the address and keeps ES. */
static void push_frame(machine *m, cpu *c, int off)
{
    c->di = (uint16_t)(c->bp + off);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* mov al, v; push ax */
/* mov al, byte ptr [bp + off]; xor ah, ah; xor dx, dx; push dx; push ax;
   xor ax, ax; push ax; then the frame word at bp + word_off. */
static bool one_record(machine *m, cpu *c, int off, int word_off, uint16_t ret1)
{
    set_al(c, rd8(m, c->ss, fr(c, off)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = xor16(c, c->dx, c->dx);
    push16(m, c, c->dx);
    push16(m, c, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    push_frame(m, c, word_off);
    c->ax = 0xff;
    push16(m, c, c->ax);
    return call_0AF8_1366(m, c, ret1);
}

/* The body from 0028h to 00f1h. False means a call did not come back. */
static bool body(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, fr(c, 0xa)));           /* 0028h */
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));       /* 002bh */
    c->dx = xor16(c, c->dx, c->dx);                 /* 002dh */
    push16(m, c, c->dx);                              /* 002fh */
    push16(m, c, c->ax);                              /* 0030h */
    c->ax = xor16(c, c->ax, c->ax);                    /* 0031h */
    push16(m, c, c->ax);                              /* 0033h */
    push_frame(m, c, -0x129);                         /* 0034h */
    c->ax = 0xff;                                   /* 003ah: MOV AX keeps both bytes */
    push16(m, c, c->ax);                            /* 003dh */
    if (!call_0AF8_1366(m, c, 0x0043))
        return false;                                 /* 003eh */
    if (!one_record(m, c, 8, -0x229, 0x005E))
        return false;                                 /* 0043h: the same shape twice */
    if (!one_record(m, c, 6, -0x329, 0x0079))
        return false;                                 /* 005eh */
    push_byte_arg(m, c, 0);                               /* 0079h */
    push_byte_arg(m, c, 0);                               /* 007ch */
    push_byte_arg(m, c, 0x27);                            /* 007fh */
    push_byte_arg(m, c, 0);                               /* 0082h */
    if (!call_0709_0DD3(m, c, 0x008A))
        return false;                                 /* 0085h */
    push_byte_arg(m, c, 0);                               /* 008ah */
    push_byte_arg(m, c, 0);                               /* 008dh */
    push_byte_arg(m, c, 0xe);                             /* 0090h */
    push_frame(m, c, -0x429);                         /* 0093h */
    push_frame(m, c, -0x129);                         /* 0099h */
    if (!call_0AF8_0B0B(m, c, 0x00A4))
        return false;                                 /* 009fh */
    c->di = 0;                                      /* 00a4h */
    push16(m, c, c->cs);                            /* 00a7h */
    push16(m, c, c->di);                            /* 00a8h */
    if (!call_0AF8_0B98(m, c, 0x00AE))
        return false;                                 /* 00a9h */
    push_frame(m, c, -0x229);                         /* 00aeh */
    if (!call_0AF8_0B98(m, c, 0x00B9))
        return false;                                 /* 00b4h */
    c->di = 0;                                      /* 00b9h */
    push16(m, c, c->cs);                            /* 00bch */
    push16(m, c, c->di);                            /* 00bdh */
    if (!call_0AF8_0B98(m, c, 0x00C3))
        return false;                                 /* 00beh */
    push_frame(m, c, -0x329);                         /* 00c3h */
    if (!call_0AF8_0B98(m, c, 0x00CE))
        return false;                                 /* 00c9h */
    if (!call_0709_0626(m, c, 0x00D3))
        return false;                                 /* 00ceh */
    push_byte_arg(m, c, 0xe);                             /* 00d3h */
    push_frame(m, c, -0x29);                          /* 00d6h */
    if (!call_0709_0BF5(m, c, 0x00E0))
        return false;                                 /* 00dbh */
    push_byte_arg(m, c, 0);                               /* 00e0h */
    push_byte_arg(m, c, 0);                               /* 00e3h */
    push_byte_arg(m, c, 0x27);                            /* 00e6h */
    push_byte_arg(m, c, 0);                               /* 00e9h */
    return call_0709_0DD3(m, c, 0x00F1);      /* 00ech */
}

/* mov sp, bp; pop bp; retf 0ah */
static void epilogue(machine *m, cpu *c)
{
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0xa);
}

static void ovl_03d2_0004(machine *m, cpu *c)
{
    push16(m, c, c->bp);                          /* 0004h */
    c->bp = c->sp;                                /* 0005h */
    c->sp = sub16(c, c->sp, 0x42a);               /* 0007h */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0xc));  /* 000bh */
    push16(m, c, c->es);                          /* 000eh */
    push16(m, c, c->di);                          /* 000fh */
    push_frame(m, c, -0x29);                      /* 0010h */
    c->ax = 0x28;                                 /* 0015h */
    push16(m, c, c->ax);                          /* 0018h */
    if (!call_0AF8_0B25(m, c, 0x001E))
        return;                                   /* 0019h */
    uint8_t value = rd8(m, c->ds, 0x49f7);
    cmp8(c, value, 0);                            /* 001eh */
    if (value != 0) {                             /* 0023h, the jne at 0023h */
        if (!body(m, c))
            return;
    }
    epilogue(m, c);                               /* 00f1h */
}

DOS16_HANDLER(pr_show_three_formatted_bytes_and_prompt_if_49f7_set, 0x0004u, ovl_03d2_0004)
