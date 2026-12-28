/* OVL_001C_0BD1, GAME.OVR unit 1Ch [0BD1h,0C6Dh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 0025)
DOS16_CALL_FAR(0AF8, 1366)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(007C, 0057)
DOS16_CALL_FAR(002B, 0034)
DOS16_CALL_FAR(002B, 002F)

/* Stack frame: 0x104 bytes of locals below BP. Three parts are used:
     BP-1            one byte, the new map ID that CALL 002B:0025 returns;
     BP-3..BP-2      a string of at most one character (length byte, then
                     the character), filled by CALL 0AF8:1366;
     BP-0x103..BP-4  a 256-byte string buffer (length byte first), whose
                     address goes to CALL 0AF8:0B0B.
   The byte at BP-0x104 is not used. */

/* XOR a register with itself: clears the register and sets FLAGS (ZF). The
   helper only computes, so store the zero ourselves. */
static void clear_ah(cpu *c)
{
    xor8(c, get_ah(c), get_ah(c));
    set_ah(c, 0);
}

static void clear_dx(cpu *c)
{
    xor16(c, c->dx, c->dx);
    c->dx = 0;
}

static void clear_ax(cpu *c)
{
    xor16(c, c->ax, c->ax);
    c->ax = 0;
}

/* Push a far pointer: segment word first, then offset word. */
static void push_far(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    push16(m, c, seg);
    push16(m, c, off);
}

/* The body from prologue to epilogue. Returns false if a callee never returned. */
static bool body(machine *m, cpu *c)
{
    /* MOV AL,1; PUSH AX; CALL 002B:002A */
    set_al(c, 1);
    push16(m, c, c->ax);
    if (!call_002B_002A(m, c, 0x0BE0))
        return false;

    /* MOV AL,BYTE DS:84DC ; XOR AH,AH ; LES DI, PTR DS:49D2 ; MOV WORD ES:[DI+1E4],AX */
    set_al(c, rd8(m, c->ds, 0x84DC));
    clear_ah(c);
    c->di = les(m, c, c->ds, 0x49D2);
    wr16(m, c->es, (uint16_t)(c->di + 0x1E4), c->ax);

    /* MOV AL,1; PUSH AX; CALL 002B:0025 */
    set_al(c, 1);
    push16(m, c, c->ax);
    if (!call_002B_0025(m, c, 0x0BF6))
        return false;

    /* MOV BYTE [BP-1],AL ; MOV AL,BYTE [BP-1] ; MOV BYTE DS:84DC,AL */
    wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    wr8(m, c->ds, 0x84DC, get_al(c));

    /* MOV AL,DS:5376; clear AH and DX; push DX, AX, then zeroed AX. */
    set_al(c, rd8(m, c->ds, PR_RESOURCE_FILE_NUMBER));
    clear_ah(c);
    clear_dx(c);
    push16(m, c, c->dx);
    push16(m, c, c->ax);
    clear_ax(c);
    push16(m, c, c->ax);

    /* Push far pointer to the local string (BP-3), then word 1; CALL 0AF8:1366 */
    c->di = (uint16_t)(c->bp - 3);
    push_far(m, c, c->ss, c->di);
    c->ax = 1;
    push16(m, c, c->ax);
    if (!call_0AF8_1366(m, c, 0x0C19))
        return false;

    /* Push far pointer to BP-0x103, then DS:547C; CALL 0AF8:0B0B */
    c->di = (uint16_t)(c->bp - 0x103);
    push_far(m, c, c->ss, c->di);
    c->di = 0x547C;
    push_far(m, c, c->ds, c->di);
    if (!call_0AF8_0B0B(m, c, 0x0C29))
        return false;

    /* Push CS:0BC8; CALL 0AF8:0B98 */
    c->di = 0xBC8;
    push_far(m, c, c->cs, c->di);
    if (!call_0AF8_0B98(m, c, 0x0C33))
        return false;

    /* Push far pointer to BP-3 again; CALL 0AF8:0B98 */
    c->di = (uint16_t)(c->bp - 3);
    push_far(m, c, c->ss, c->di);
    if (!call_0AF8_0B98(m, c, 0x0C3D))
        return false;

    /* Push CS:0BCC; CALL 0AF8:0B98 */
    c->di = 0xBCC;
    push_far(m, c, c->cs, c->di);
    if (!call_0AF8_0B98(m, c, 0x0C47))
        return false;

    /* CALL 007C:0057 */
    if (!call_007C_0057(m, c, 0x0C4C))
        return false;

    /* MOV AL,BYTE [BP-1]; PUSH AX; CALL 002B:0034 */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    push16(m, c, c->ax);
    if (!call_002B_0034(m, c, 0x0C55))
        return false;

    /* CALL 002B:002F */
    if (!call_002B_002F(m, c, 0x0C5A))
        return false;

    /* MOV BYTE DS:442E,1 ; DS:442F,1 ; DS:4431,0 */
    wr8(m, c->ds, 0x442E, 1);
    wr8(m, c->ds, 0x442F, 1);
    wr8(m, c->ds, 0x4431, 0);
    return true;
}

static void ovl_001c_0bd1(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    sub16(c, c->sp, 0x104);
    c->sp = (uint16_t)(c->sp - 0x104);

    if (!body(m, c))
        return; /* a callee did not come back: change nothing more */

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ecl_load_new_script_block, 0x0BD1u, ovl_001c_0bd1)
