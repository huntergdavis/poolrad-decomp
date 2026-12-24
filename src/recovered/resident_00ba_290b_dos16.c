/* RES_00BA_290B, START.EXE segment BAh [290Bh,2B5Eh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(1073)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_NEAR(1037)
DOS16_CALL_FAR(03F1, 0137)
DOS16_CALL_FAR(0709, 0626)

/* Offsets inside this routine's own frame, which lives in SS. */
static uint16_t fr(cpu *c, int off)
{
    return (uint16_t)(c->bp + off);
}

/* MOV AL, value; PUSH AX. */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* MOV AX, value; PUSH AX. A 16-bit MOV keeps both bytes. */
static void push_word(machine *m, cpu *c, uint16_t value)
{
    c->ax = value;
    push16(m, c, c->ax);
}

/* LEA DI, [bp + off]; PUSH SS; PUSH DI. */
static void push_frame(machine *m, cpu *c, int off)
{
    c->di = (uint16_t)(c->bp + off);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* MOV DI, ip; PUSH CS; PUSH DI: a code pointer inside this unit. */
static void push_code(machine *m, cpu *c, uint16_t ip)
{
    c->di = ip;
    push16(m, c, c->cs);
    push16(m, c, c->di);
}

/* LES DI, PTR [49d2h]: the record the routine works on. */
static void record_here(machine *m, cpu *c)
{
    c->di = les(m, c, c->ds, 0x49d2);
}

static void record_at_49d6(machine *m, cpu *c)
{
    c->di = les(m, c, c->ds, 0x49d6);
}

static void res_00ba_290b(machine *m, cpu *c)
{
    push16(m, c, c->bp);                                          /* 290bh */
    c->bp = c->sp;                                                  /* 290ch */
    c->sp = sub16(c, c->sp, 0x232);                           /* 290eh, and it sets FLAGS */
    wr8(m, c->ss, fr(c, -0x31), 0);                             /* 2912h */
    set_al(c, rd8(m, c->ds, 0x6aad));                           /* 2916h */
    wr8(m, c->ss, fr(c, -1), get_al(c));                       /* 2919h */
    set_al(c, rd8(m, c->ds, 0x6aae));                           /* 291ch */
    wr8(m, c->ss, fr(c, -2), get_al(c));                       /* 291fh */
    cmp8(c, rd8(m, c->ds, 0x49fa), 1);                         /* 2922h */
    if (!(flag_c(c) || flag_z(c))) {                      /* the jbe at 2927h skips it */
        record_here(m, c);                                /* 2929h */
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x186)));    /* 292dh */
        wr8(m, c->ss, fr(c, -1), get_al(c));               /* 2932h */
        record_here(m, c);                                /* 2935h, the LES again */
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x188)));    /* 2939h */
        wr8(m, c->ss, fr(c, -2), get_al(c));               /* 293eh */
        cmp8(c, rd8(m, c->ds, 0x49fa), 3);                   /* 2941h */
        if (flag_z(c))                                    /* the jne at 2946h skips it */
            wr8(m, c->ss, fr(c, -1),
                add8(c, rd8(m, c->ss, fr(c, -1)), 0xd));      /* 2948h */
        cmp8(c, rd8(m, c->ds, 0x49fa), 4);                   /* 294ch */
        if (flag_z(c))
            wr8(m, c->ss, fr(c, -1),
                add8(c, rd8(m, c->ss, fr(c, -1)), 0x1a));      /* 2953h */
    }

    push_frame(m, c, -0x131);                                  /* 2957h */
    record_here(m, c);                                        /* 295dh */
    push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0x192)));   /* 2961h */
    if (!call_near_1073(m, c, 0x296A))
        return;
    push_frame(m, c, -5);                                   /* 296ah */
    push_word(m, c, 2);
    if (!call_0AF8_0B25(m, c, 0x2978))
        return;
    cmp8(c, rd8(m, c->ss, fr(c, -5)), 2);                 /* 2978h */
    if (flag_c(c)) {                            /* the jae at 297ch skips it */
        push_frame(m, c, -0x131);                     /* 297eh */
        push_code(m, c, 0x28f2);
        if (!call_0AF8_0B0B(m, c, 0x298E))
            return;
        push_frame(m, c, -5);                     /* 298eh */
        if (!call_0AF8_0B98(m, c, 0x2998))
            return;
        push_frame(m, c, -5);                 /* 2998h */
        push_word(m, c, 2);
        if (!call_0AF8_0B25(m, c, 0x29A6))
            return;
    }

    push_frame(m, c, -0x131);                                  /* 29a6h */
    record_here(m, c);                                        /* 29ach */
    c->ax = 0xa;
    mul16(c, rd16(m, c->es, (uint16_t)(c->di + 0x190)));       /* 29b0h, 29b3h */
    record_here(m, c);                                        /* 29b8h, the LES again */
    c->ax = add16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0x18e)));   /* 29bch */
    push16(m, c, c->ax);
    if (!call_near_1073(m, c, 0x29C6))
        return;
    push_frame(m, c, -8);                                 /* 29c6h */
    push_word(m, c, 2);
    if (!call_0AF8_0B25(m, c, 0x29D4))
        return;
    cmp8(c, rd8(m, c->ss, fr(c, -8)), 2);                 /* 29d4h */
    if (flag_c(c)) {                            /* the jae at 29d8h skips it */
        push_frame(m, c, -0x131);                     /* 29dah */
        push_code(m, c, 0x28f2);
        if (!call_0AF8_0B0B(m, c, 0x29EA))
            return;
        push_frame(m, c, -8);                     /* 29eah */
        if (!call_0AF8_0B98(m, c, 0x29F4))
            return;
        push_frame(m, c, -8);                 /* 29f4h */
        push_word(m, c, 2);
        if (!call_0AF8_0B25(m, c, 0x2A02))
            return;
    }

    record_here(m, c);                                        /* 2a02h */
    cmp16(c, rd16(m, c->es, (uint16_t)(c->di + 0x1f6)), 0);   /* 2a06h */
    if (!flag_z(c)) {                                       /* the jne at 2a0ch skips it */
    } else {
        push_frame(m, c, -0x131);                       /* 2a0eh */
        set_al(c, rd8(m, c->ss, fr(c, -1)));
        push16(m, c, c->ax);
        if (!call_near_1037(m, c, 0x2A1C))
            return;
        push_code(m, c, 0x28f4);                    /* 2a1ch */
        if (!call_0AF8_0B98(m, c, 0x2A26))
            return;
        push_frame(m, c, -0x231);                 /* 2a26h */
        set_al(c, rd8(m, c->ss, fr(c, -2)));
        push16(m, c, c->ax);
        if (!call_near_1037(m, c, 0x2A34))
            return;
        if (!call_0AF8_0B98(m, c, 0x2A39))        /* 2a34h */
            return;
        push_code(m, c, 0x28f6);                    /* 2a39h */
        if (!call_0AF8_0B98(m, c, 0x2A43))
            return;
        push_frame(m, c, -0x31);                /* 2a43h */
        push_word(m, c, 0x28);
        if (!call_0AF8_0B25(m, c, 0x2A51))
            return;
    }

    push_frame(m, c, -0x131);                                  /* 2a51h */
    push_frame(m, c, -0x31);                                   /* 2a57h */
    if (!call_0AF8_0B0B(m, c, 0x2A61))
        return;
    set_al(c, rd8(m, c->ds, 0x6aaf));                         /* 2a61h */
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    c->si = c->di;
    c->di = shl16(c, c->di, 1);                                 /* 2a6ah */
    c->di = add16(c, c->di, c->si);                             /* 2a6ch */
    c->di = add16(c, c->di, 0x25a8);                            /* 2a6eh */
    push16(m, c, c->ds);                                        /* 2a72h */
    push16(m, c, c->di);
    if (!call_0AF8_0B98(m, c, 0x2A79))
        return;
    push_code(m, c, 0x28f6);                                /* 2a79h */
    if (!call_0AF8_0B98(m, c, 0x2A83))
        return;
    push_frame(m, c, -0x31);                            /* 2a83h */
    push_word(m, c, 0x28);
    if (!call_0AF8_0B25(m, c, 0x2A91))
        return;
    push_frame(m, c, -0x131);                         /* 2a91h */
    push_frame(m, c, -0x31);
    if (!call_0AF8_0B0B(m, c, 0x2AA1))
        return;
    push_frame(m, c, -5);                         /* 2aa1h */
    if (!call_0AF8_0B98(m, c, 0x2AAB))
        return;
    push_code(m, c, 0x28f8);                    /* 2aab */
    if (!call_0AF8_0B98(m, c, 0x2AB5))
        return;
    push_frame(m, c, -8);                    /* 2ab5h */
    if (!call_0AF8_0B98(m, c, 0x2ABF))
        return;
    push_frame(m, c, -0x31);                /* 2abfh */
    push_word(m, c, 0x28);
    if (!call_0AF8_0B25(m, c, 0x2ACD))
        return;

    cmp8(c, rd8(m, c->ds, 0x49f3), 2);                         /* 2acdh */
    if (flag_z(c)) {                                        /* the jne at 2ad2h takes 2afeh */
        push_frame(m, c, -0x131);                     /* 2ad4h */
        push_frame(m, c, -0x31);
        if (!call_0AF8_0B0B(m, c, 0x2AE4))
            return;
        push_code(m, c, 0x28fa);                /* 2ae4h */
        if (!call_0AF8_0B98(m, c, 0x2AEE))
            return;
        push_frame(m, c, -0x31);            /* 2aeeh */
        push_word(m, c, 0x28);
        if (!call_0AF8_0B25(m, c, 0x2AFC))
            return;
                                                /* 2afch jmps to 2b36h */
    } else {
        record_at_49d6(m, c);                                /* 2afeh */
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x594));      /* 2b02h */
        c->ax = and16(c, c->ax, 1);                             /* 2b07h */
        c->ax = or16(c, c->ax, c->ax);                            /* 2b0ah */
        if (!(flag_c(c) || flag_z(c))) {                /* the jbe at 2b0ch skips it */
            push_frame(m, c, -0x131);            /* 2b0eh */
            push_frame(m, c, -0x31);
            if (!call_0AF8_0B0B(m, c, 0x2B1E))
                return;
            push_code(m, c, 0x2903);        /* 2b1eh */
            if (!call_0AF8_0B98(m, c, 0x2B28))
                return;
            push_frame(m, c, -0x31);    /* 2b28h */
            push_word(m, c, 0x28);
            if (!call_0AF8_0B25(m, c, 0x2B36))
                return;
        }
    }

    push_al(m, c, 0x11);                              /* 2b36h */
    push_al(m, c, 0xf);
    push_al(m, c, 0x26);
    push_al(m, c, 0xf);
    if (!call_03F1_0137(m, c, 0x2B47))
        return;
    push_al(m, c, 0x11);                          /* 2b47h */
    push_al(m, c, 0xf);
    push_al(m, c, 0xa);
    push_frame(m, c, -0x31);                     /* 2b50h */
    if (!call_0709_0626(m, c, 0x2B5A))
        return;
    c->sp = c->bp;                                          /* 2b5ah */
    c->bp = pop16(m, c);
    retf(m, c, 0);                                        /* 2b5dh */
}

DOS16_HANDLER(pr_res_00ba_290b, 0x290Bu, res_00ba_290b)
