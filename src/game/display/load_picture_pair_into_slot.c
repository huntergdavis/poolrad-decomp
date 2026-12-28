/* OVL_03CE_01C8, GAME.OVR unit 3CEh [01C8h,04FCh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 0B57)
DOS16_CALL_FAR(0AF8, 0C10)
DOS16_CALL_FAR(0AF8, 182A)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0464, 0111)
DOS16_CALL_FAR(0464, 1E5C)
DOS16_CALL_FAR(0AF8, 1366)
DOS16_CALL_FAR(0899, 0104)

/* Where the jumps at 030Bh, 031Dh and 031Fh leave the block that starts at 02FBh. */
enum block { STOP = 0, TO_0322 = 1, TO_0409 = 2 };

/* LEA DI,[bp+off]; PUSH SS; PUSH DI. LEA only adds, it reads no memory. */
static void push_local_pair(machine *m, cpu *c, int off)
{
    c->di = (uint16_t)(c->bp + off);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* MOV AL,value; PUSH AX. The high byte pushed is whatever AH holds. */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* MOV AX,value; PUSH AX. */
static void push_ax(machine *m, cpu *c, uint16_t value)
{
    c->ax = value;
    push16(m, c, c->ax);
}

/* MOV AL,BYTE PTR [bp+off]; XOR AH,AH; MOV DI,AX; MOV CL,3; SHL DI,CL; ADD DI,base;
 * PUSH DS; PUSH DI */
static void push_table_slot(machine *m, cpu *c, int off, uint16_t base)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + off)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_cl(c, 3);
    c->di = shl16(c, c->di, get_cl(c));
    c->di = add16(c, c->di, base);
    push16(m, c, c->ds);
    push16(m, c, c->di);
}

/* MOV DI,w1; PUSH DS; PUSH DI; MOV DI,w2; PUSH DS; PUSH DI; XOR AX,AX; PUSH AX;
 * MOV AL,0; PUSH AX; MOV AL,BYTE PTR [bp+6]; XOR AH,AH; MOV DI,AX; MOV CL,3; SHL DI,CL;
 * PUSH WORD PTR [DI+o1]; PUSH WORD PTR [DI+o2]; CALL 0464h:1E5Ch */
static bool table_call(machine *m, cpu *c, uint16_t w1, uint16_t w2,
                       uint16_t o1, uint16_t o2, uint16_t ret_ip)
{
    c->di = w1;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    c->di = w2;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    push_al(m, c, 0);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 6)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_cl(c, 3);
    c->di = shl16(c, c->di, get_cl(c));
    push16(m, c, rd16(m, c->ds, (uint16_t)(c->di + o1)));
    push16(m, c, rd16(m, c->ds, (uint16_t)(c->di + o2)));
    return call_0464_1E5C(m, c, ret_ip);
}

/* 0230h..02F8h. The JMP 04F1h at 02F8h ends it. */
static bool part_0230(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x100)));       /* 0230h */
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));                 /* 0234h */
    c->di = c->ax;                                            /* 0236h */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + c->di - 0x100)));  /* 0238h */
    push16(m, c, c->ax);
    if (!call_0AF8_182A(m, c, 0x0242))
        return false;

    cmp8(c, get_al(c), 0x54);                                 /* 0242h */
    if (get_al(c) == 0x54) {                                  /* JNE 024Ah not taken */
        wr8(m, c->ss, (uint16_t)(c->bp + 8),
            add8(c, rd8(m, c->ss, (uint16_t)(c->bp + 8)), 0x40));   /* 0246h */
    }

    push_local_pair(m, c, -0x403);                     /* 024Ah */
    push_local_pair(m, c, -0x100);                     /* 0250h */
    push_ax(m, c, 1);                                 /* 0256h */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x100)));       /* 025Ah */
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));         /* 025Eh */
    c->ax = dec16(c, c->ax);                        /* 0260h: DEC AX */
    push16(m, c, c->ax);
    if (!call_0AF8_0B57(m, c, 0x0267))
        return false;

    push_local_pair(m, c, -0x100);                     /* 0267h */
    push_ax(m, c, 0xFF);                            /* 026Dh */
    if (!call_0AF8_0B25(m, c, 0x0276))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp - 0x102), 0);          /* 0276h */
    push_local_pair(m, c, -0x403);
    push_local_pair(m, c, -0x100);
    if (!call_0AF8_0B0B(m, c, 0x028C))
        return false;
    push_local_pair(m, c, -0x102);
    if (!call_0AF8_0B98(m, c, 0x0297))
        return false;

    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + 8)));      /* 0297h */
    push_al(m, c, 1);
    push_al(m, c, 0);
    push_table_slot(m, c, 6, 0x5E5A);
    if (!call_0464_0111(m, c, 0x02B7))
        return false;

    push_local_pair(m, c, -0x403);                     /* 02B7h */
    push_local_pair(m, c, -0x100);
    if (!call_0AF8_0B0B(m, c, 0x02C8))
        return false;
    push_local_pair(m, c, -0x102);
    if (!call_0AF8_0B98(m, c, 0x02D3))
        return false;

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 8)));          /* 02D3h */
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = add16(c, c->ax, 0x80);                        /* 02D8h */
    push16(m, c, c->ax);
    push_al(m, c, 1);
    push_al(m, c, 0);
    push_table_slot(m, c, 6, 0x5E5E);
    if (!call_0464_0111(m, c, 0x02F8))
        return false;

    return true;                    /* 02F8h: JMP 04F1h */
}

/* 0208h..022Bh */
static bool part_0208(machine *m, cpu *c)
{
    push_local_pair(m, c, -0x303);                /* 0208h */
    push_local_pair(m, c, -0x100);                /* 020Eh */
    push_ax(m, c, 1);                     /* 0214h */
    push_ax(m, c, 5);                     /* 0218h */
    if (!call_0AF8_0B57(m, c, 0x0221))
        return false;

    c->di = 0x1B6;                                /* 0221h */
    push16(m, c, c->cs);                    /* 0224h: PUSH CS */
    push16(m, c, c->di);
    return call_0AF8_0C10(m, c, 0x022B);
}

/* 02FBh..031Fh */
static enum block part_02fb(machine *m, cpu *c)
{
    push_local_pair(m, c, -0x100);                /* 02FBh */
    c->di = 0x1BC;                            /* 0301h */
    push16(m, c, c->cs);                    /* 0304h */
    push16(m, c, c->di);
    if (!call_0AF8_0C10(m, c, 0x030B))
        return STOP;
    if (/* FLAGS: ZF returned by 0AF8:0C10 (equality) */ flag_z(c)) /* JE 0322h taken */
        return TO_0322;

    push_local_pair(m, c, -0x100);                /* 030Dh */
    c->di = 0x1C3;                            /* 0313h */
    push16(m, c, c->cs);                    /* 0316h */
    push16(m, c, c->di);
    if (!call_0AF8_0C10(m, c, 0x031D))
        return STOP;
    if (/* FLAGS: ZF returned by 0AF8:0C10 (equality) */ flag_z(c)) /* JE 0322h taken */
        return TO_0322;
    return TO_0409;                 /* 031Fh: JMP 0409h */
}

/* 0322h..0406h */
static bool part_0322(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - 0x102), 0);          /* 0322h */
    push_local_pair(m, c, -0x403);
    push_local_pair(m, c, -0x100);
    if (!call_0AF8_0B0B(m, c, 0x0338))
        return false;
    push_local_pair(m, c, -0x102);
    if (!call_0AF8_0B98(m, c, 0x0343))
        return false;

    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + 8)));      /* 0343h */
    push_al(m, c, 1);
    push_al(m, c, 0);
    push_table_slot(m, c, 6, 0x5E5A);
    if (!call_0464_0111(m, c, 0x0363))
        return false;

    push_local_pair(m, c, -0x403);                    /* 0363h */
    push_local_pair(m, c, -0x100);
    if (!call_0AF8_0B0B(m, c, 0x0374))
        return false;
    push_local_pair(m, c, -0x102);
    if (!call_0AF8_0B98(m, c, 0x037F))
        return false;

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 8)));          /* 037Fh */
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = add16(c, c->ax, 0x80);                        /* 0384h */
    push16(m, c, c->ax);
    push_al(m, c, 1);
    push_al(m, c, 0);
    push_table_slot(m, c, 6, 0x5E5E);
    if (!call_0464_0111(m, c, 0x03A4))
        return false;

    push_local_pair(m, c, -0x100);                    /* 03A4h */
    c->di = 0x1C3;                            /* 03AAh */
    push16(m, c, c->cs);                    /* 03ADh */
    push16(m, c, c->di);
    if (!call_0AF8_0C10(m, c, 0x03B4))
        return false;

    if (/* FLAGS: ZF returned by 0AF8:0C10 (equality) */ !flag_z(c)) { /* JNE 0406h taken */
        c->ip = 0x0406;
    } else {
        if (!table_call(m, c, 0x0CD2, 0x0CF2, 0x5E5C, 0x5E5A, 0x03DE))
            return false;
        if (!table_call(m, c, 0x0CD2, 0x0CF2, 0x5E60, 0x5E5E, 0x0406))
            return false;
    }
    return true;                                /* 0406h: JMP 04F1h */
}

/* 0409h..04ECh */
static bool part_0409(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ds, PR_RESOURCE_FILE_NUMBER));                 /* 0409h */
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));         /* 040Ch */
    c->dx = xor16(c, c->dx, c->dx);                    /* 040Eh: XOR DX,DX */
    push16(m, c, c->dx);                    /* 0410h */
    push16(m, c, c->ax);                    /* 0411h */
    c->ax = xor16(c, c->ax, c->ax);                /* 0412h: XOR AX,AX */
    push16(m, c, c->ax);                    /* 0414h */
    push_local_pair(m, c, -0x102);                /* 0415h */
    push_ax(m, c, 1);                        /* 041Bh */
    if (!call_0AF8_1366(m, c, 0x0424))
        return false;

    push_local_pair(m, c, -0x403);                /* 0424h */
    push_local_pair(m, c, -0x100);
    if (!call_0AF8_0B0B(m, c, 0x0435))
        return false;
    push_local_pair(m, c, -0x102);
    if (!call_0AF8_0B98(m, c, 0x0440))
        return false;

    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + 8)));      /* 0440h */
    push_al(m, c, 1);
    push_al(m, c, 0);
    push_table_slot(m, c, 6, 0x5E5A);
    if (!call_0464_0111(m, c, 0x0460))
        return false;

    if (!table_call(m, c, 0x0CD2, 0x0CE2, 0x5E5C, 0x5E5A, 0x0488))   /* 0460h */
        return false;

    push_local_pair(m, c, -0x403);                /* 0488h */
    push_local_pair(m, c, -0x100);
    if (!call_0AF8_0B0B(m, c, 0x0499))
        return false;
    push_local_pair(m, c, -0x102);
    if (!call_0AF8_0B98(m, c, 0x04A4))
        return false;

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 8)));          /* 04A4h */
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = add16(c, c->ax, 0x80);                    /* 04A9h */
    push16(m, c, c->ax);
    push_al(m, c, 1);
    push_al(m, c, 0);
    push_table_slot(m, c, 6, 0x5E5E);
    if (!call_0464_0111(m, c, 0x04C9))
        return false;

    return table_call(m, c, 0x0CD2, 0x0CE2, 0x5E60, 0x5E5E, 0x04F1);  /* 04C9h */
}

/* Everything between the prologue at 01C8h and the epilogue at 04F6h. */
static bool body(machine *m, cpu *c)
{
    bool to_0409 = false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0A));      /* 01CFh */
    push16(m, c, c->es);
    push16(m, c, c->di);
    push_local_pair(m, c, -0x100);                /* 01D4h */
    push_ax(m, c, 0xFF);                        /* 01DAh */
    if (!call_0AF8_0B25(m, c, 0x01E3))
        return false;

    push_local_pair(m, c, -0x203);                /* 01E3h */
    push_local_pair(m, c, -0x100);                /* 01E9h */
    push_ax(m, c, 1);                         /* 01EFh */
    push_ax(m, c, 5);                         /* 01F3h */
    if (!call_0AF8_0B57(m, c, 0x01FC))
        return false;

    c->di = 0x1B0;                            /* 01FCh */
    push16(m, c, c->cs);                    /* 01FFh: PUSH CS */
    push16(m, c, c->di);
    if (!call_0AF8_0C10(m, c, 0x0206))
        return false;

    if (/* FLAGS: ZF returned by 0AF8:0C10 (equality) */ flag_z(c)) { /* JE 0230h at 0206h */
        if (!part_0230(m, c))
            return false;
    } else {
        if (!part_0208(m, c))                       /* 0208h */
            return false;
        if (/* FLAGS: ZF returned by 0AF8:0C10 (equality) */ flag_z(c)) { /* JE 0230h at 022Bh */
            if (!part_0230(m, c))
                return false;
        } else {
            enum block where = part_02fb(m, c);        /* 02FBh */
            if (where == STOP)
                return false;
            if (where == TO_0322) {
                if (!part_0322(m, c))
                    return false;
            } else {
                to_0409 = true;
            }
        }
    }

    if (to_0409) {
        if (!part_0409(m, c))                   /* 0409h */
            return false;
    }
    return call_0899_0104(m, c, 0x04F6);        /* 04F1h */
}

static void ovl_03ce_01c8(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x404);              /* 01CBh: SUB SP,404h sets FLAGS */

    if (!body(m, c))
        return; /* a callee did not come back: change nothing more */

    c->sp = c->bp;                            /* 04F6h: MOV SP,BP */
    c->bp = pop16(m, c);
    retf(m, c, 8);                                /* 04F9h: RETF 8 */
}

DOS16_HANDLER(pr_load_picture_pair_into_slot, 0x01C8u, ovl_03ce_01c8)
