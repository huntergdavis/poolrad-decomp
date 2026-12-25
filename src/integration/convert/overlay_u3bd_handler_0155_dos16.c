/* OVL_03BD_0155, GAME.OVR unit 3BDh [0155h,0174h): public entry 1, four argument bytes to DS:[6A60..6A63].
 * DOS16 form of the verified raw-CPU model src/recovered/overlay_u3bd_entry1_0155_cpu.c, converted by hand as the sample of
 * docs/integration/CONVERT.md. Compared with that model on the same inputs by tests/integration/compare_models.c.
 * Not yet compared with the original bytes: that needs check_dos16_handlers.py and the game files (see the recipe, step 6). */
#include "dos16.h"
#include "convert_examples.h"

/* Frame offsets relative to BP after PUSH BP; MOV BP,SP: BP+0 saved BP, +2 return IP, +4 return CS, +6 .. +0C the four argument
 * word slots, each read as its low byte. */
static const uint16_t ARG_4TH = 0x0006; /* pushed last */
static const uint16_t ARG_3RD = 0x0008;
static const uint16_t ARG_2ND = 0x000A;
static const uint16_t ARG_1ST = 0x000C; /* pushed first */

/* The four globals the body fills, in DS. */
static const uint16_t GLOBAL_0 = 0x6A60;
static const uint16_t GLOBAL_1 = 0x6A61;
static const uint16_t GLOBAL_2 = 0x6A62;
static const uint16_t GLOBAL_3 = 0x6A63;

static bool body(machine *m, cpu *c)
{
    push16(m, c, c->bp);                                      /* 0155 PUSH BP */
    c->bp = c->sp;                                            /* 0156 MOV BP,SP */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_1ST)));    /* 0158 MOV AL,[BP+0C] */
    wr8(m, c->ds, GLOBAL_0, get_al(c));                       /* 015B MOV [6A60],AL */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_2ND)));    /* 015E MOV AL,[BP+0A] */
    wr8(m, c->ds, GLOBAL_1, get_al(c));                       /* 0161 MOV [6A61],AL */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_3RD)));    /* 0164 MOV AL,[BP+8] */
    wr8(m, c->ds, GLOBAL_2, get_al(c));                       /* 0167 MOV [6A62],AL */
#ifdef POOLRAD_CONVERT_PLANT_ERROR /* control for the comparison tool: the third and fourth argument swapped */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_3RD)));
#else
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_4TH)));    /* 016A MOV AL,[BP+6] */
#endif
    wr8(m, c->ds, GLOBAL_3, get_al(c));                       /* 016D MOV [6A63],AL */
    c->bp = pop16(m, c);                                      /* 0170 POP BP */
    retf(m, c, 8);                                            /* 0171 RETF 8 */
    return true;
}

DOS16_HANDLER(pr_ovl_03bd_0155, 0x0155, body)
