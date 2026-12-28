/* OVL_0086_1040, GAME.OVR unit 86h [1040h,106Bh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00BA, 23B7)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(0F4F)

/*
 * Routine at 1040h.
 *
 * Disassembly:
 *   1040  push bp
 *   1041  mov bp, sp
 *   1043  sub sp, 0xa
 *   1046  push word ptr [0x5d94]
 *   104A  push word ptr [0x5d92]
 *   104E  lcall 0xba, 0x23b7   ; call_00BA_23B7(m, c, 0x1053)
 *   1053  push ax
 *   1054  lea di, [bp - 0xa]
 *   1057  push ss
 *   1058  push di
 *   1059  mov di, 0x1036
 *   105C  push cs
 *   105D  push di
 *   105E  lcall 0xaf8, 0xb0b   ; call_0AF8_0B0B(m, c, 0x1063)
 *   1063  push cs
 *   1064  call 0xf4f           ; call_near_0F4F(m, c, 0x1067) (push cs above is part of it)
 *   1067  mov sp, bp
 *   1069  pop bp
 *   106A  retf
 *
 * The routine reserves 0xA bytes of locals, calls the global helper
 * 00BA:23B7 with the far pointer stored at 0x5D92 (segment word at 0x5D94),
 * pushes the AX it leaves behind, then uses the Turbo Pascal string
 * helper 0AF8:0B0B with the far pointer of the local slot (SS:BP-0xA) and
 * CS:1036h - a string in this unit - and finally calls 0F4Fh.
 */

#define LOCALS_BYTES 0x0A      /* SUB SP, 0xA */
#define LOCAL_SLOT   0xFFF6u   /* BP - 0xA, wrapped to 16 bits */
#define STRING_IP    0x1036    /* the string passed to 0AF8:0B0B */

/* Push the far pointer kept at 0x5D92: segment word first, then the offset word. */
static void push_global_pointer(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ds, 0x5D94));   /* segment (higher address) */
    push16(m, c, rd16(m, c->ds, 0x5D92));   /* offset */
}

/* Push a far pointer given as (segment, offset), in the original's order. */
static void push_far_pointer(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    push16(m, c, seg);
    push16(m, c, off);
}

static void ovl_0086_1040(machine *m, cpu *c)
{
    push16(m, c, c->bp);                     /* PUSH BP */
    c->bp = c->sp;                             /* MOV BP, SP */
    c->sp = sub16(c, c->sp, LOCALS_BYTES);     /* SUB SP, 0xA (FLAGS reach the first call) */

    /* The far pointer at 0x5D92 is the argument of 00BA:23B7. */
    push_global_pointer(m, c);
    if (!call_00BA_23B7(m, c, 0x1053))
        return;

    /* PUSH AX: whatever the callee left in AX. */
    push16(m, c, c->ax);

    /* LEA DI, [BP-0xA] - the address of the local slot. */
    c->di = (uint16_t)(c->bp + LOCAL_SLOT);

    /* SS:BP-0xA, then CS:1036h - the two far pointers for 0AF8:0B0B. */
    push_far_pointer(m, c, c->ss, c->di);
    c->di = STRING_IP;
    push_far_pointer(m, c, c->cs, c->di);

    if (!call_0AF8_0B0B(m, c, 0x1063))
        return;

    /* PUSH CS ; CALL 0F4Fh - a near call with CS pushed. */
    if (!call_near_0F4F(m, c, 0x1067))
        return;

    /* MOV SP, BP ; POP BP ; RETF */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_dispatch_curse_notice_with_active_record_predicate, 0x1040u, ovl_0086_1040)
