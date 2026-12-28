/* RES_0000_00F6, START.EXE segment 000h [00F6h,0151h).
 * Written by a model that is not recorded from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(003E, 0025)
DOS16_CALL_FAR(0AF8, 16BC)
DOS16_CALL_FAR(0AF8, 0C10)
DOS16_CALL_FAR(0019, 0025)
DOS16_CALL_FAR(001C, 0025)
DOS16_CALL_FAR(0078, 0025)
DOS16_CALL_FAR(03D5, 0025)
DOS16_CALL_FAR(001F, 0025)
DOS16_CALL_FAR(0899, 0000)

static void res_0000_00f6(machine *m, cpu *c) {
    /* 00F6 push bp; mov bp, sp; sub sp, 0x100 */
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0100u);

    /* 00FD lcall 003E:0025 */
    if (!call_003E_0025(m, c, 0x0102u)) return;

    /* 0102 lea di, [bp - 0x100]; push ss; push di; mov ax, 1; push ax; lcall 0AF8:16BC */
    c->di = (uint16_t)(c->bp - 0x0100u);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 1u;
    push16(m, c, c->ax);
    if (!call_0AF8_16BC(m, c, 0x0111u)) return;

    /* 0111 mov di, 0; push cs; push di; lcall 0AF8:0C10 */
    c->di = 0u;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0C10(m, c, 0x011Bu)) return;

    /* 011B je 0x127 */
    if (/* FLAGS: ZF returned by 0AF8:0C10 (equality) */ !flag_z(c)) {
        /* 011D lcall 0019:0025 */
        if (!call_0019_0025(m, c, 0x0122u)) return;
        /* 0122 lcall 001C:0025 */
        if (!call_001C_0025(m, c, 0x0127u)) return;
    }

    /* 0127 lcall 0078:0025 */
    if (!call_0078_0025(m, c, 0x012Cu)) return;

    /* 012C mov al, 0xb; push ax; mov al, 0; push ax; mov al, 7; push ax; mov al, 6; push ax; lcall 03D5:0025 */
    set_al(c, 0x0Bu);
    push16(m, c, c->ax);
    set_al(c, 0x00u);
    push16(m, c, c->ax);
    set_al(c, 0x07u);
    push16(m, c, c->ax);
    set_al(c, 0x06u);
    push16(m, c, c->ax);
    if (!call_03D5_0025(m, c, 0x013Du)) return;

    /* 013D lcall 001F:0025 */
    if (!call_001F_0025(m, c, 0x0142u)) return;

    /* 0142 lcall 0899:0000 */
    if (!call_0899_0000(m, c, 0x0147u)) return;

    /* 0147 mov sp, bp; pop bp; xor ax, ax; lcall 0AF8:00E9 (Halt, noreturn) */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    c->ax = xor16(c, c->ax, c->ax);
    dos16_call_noreturn(m, c, 0x0AF8, 0x00E9, 0x0151u);
}

DOS16_HANDLER(pr_enter_main_program, 0x00F6u, res_0000_00f6)
