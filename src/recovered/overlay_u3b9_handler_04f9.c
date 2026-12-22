/* GAME.OVR U3B9: readable translation of [04F9,05CF).
 *
 * Far proc (RETF 0, 0 arg words). Two conditional jumps gate a main body:
 *
 *   les di,[DS:5D92h]          ; load far pointer to a per-frame object
 *   cmp byte [ES:DI+0BBh],00h
 *   je  exit                   ; if object.+0BB == 0 -> no-op return
 *   les di,[DS:5D92h]
 *   cmp byte [ES:DI+0BCh],00h
 *   jne body                   ; if object.+0BC != 0 -> run the body
 * exit: ... return
 *
 * The body builds a Pascal string at a stack local (dest SS:BP-9) by calling
 * 0AF8:0B0B (SYSTEM string load, RETF 4) to copy a CS literal (CS:04F8),
 * then 03F1:02E8 (RETF 10h). It then reads two byte indexes from the object
 * (+0BB, +0BC), looks them up in DS tables (+286Fh, +287Dh), builds two
 * 6-word arg frames and calls 0AF8:1366 (SYSTEM string build, RETF 0Ch)
 * twice, then near-calls 03B9:05D9 (RETF 4) and 03B9:0697 (RETF 6) with a
 * far frame (PUSH CS) each.
 *
 * All six callee bodies stay a host boundary: the host supplies the complete
 * return. The model checks returned CS:IP and reports abort or unexpected
 * transfer. No identity or credit is claimed; "object" above is a structural
 * description of the far pointer at DS:5D92h, not an identity claim.
 */
#include "poolrad/recovered/overlay_u3b9_handler_04f9.h"

#define RAM_MASK (PR_U3B9_04F9_RAM_SIZE - 1u)
#define ARITH_FLAGS 0x08D5u

#define FLAG_ZF 0x0040u

static size_t phys(uint16_t seg, uint16_t off)
{
    return (((size_t)seg << 4) + off) & RAM_MASK;
}

static uint8_t rd8(const uint8_t *ram, uint16_t seg, uint16_t off)
{
    return ram[phys(seg, off)];
}

static uint16_t rd16(const uint8_t *ram, uint16_t seg, uint16_t off)
{
    size_t a = phys(seg, off);
    return (uint16_t)(ram[a] | ((uint16_t)ram[(a + 1u) & RAM_MASK] << 8));
}

static void wr16(uint8_t *ram, uint16_t seg, uint16_t off, uint16_t v)
{
    size_t a = phys(seg, off);
    ram[a] = (uint8_t)v;
    ram[(a + 1u) & RAM_MASK] = (uint8_t)(v >> 8);
}

static void push16(uint8_t *ram, pr_u3b9_04f9_cpu *cpu, uint16_t v)
{
    cpu->sp = (uint16_t)(cpu->sp - 2u);
    wr16(ram, cpu->ss, cpu->sp, v);
}

static uint16_t pop16(const uint8_t *ram, pr_u3b9_04f9_cpu *cpu)
{
    uint16_t v = rd16(ram, cpu->ss, cpu->sp);
    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return v;
}

/* LES DI, seg:off -- load the far pointer word at seg:off into ES:DI; returns
 * the offset and stores the segment in ES (matches pr_vm_les). No flags. */
static uint16_t les_di(const uint8_t *ram, pr_u3b9_04f9_cpu *cpu,
                       uint16_t seg, uint16_t off)
{
    uint16_t ptr_off = rd16(ram, seg, off);
    cpu->es = rd16(ram, seg, (uint16_t)(off + 2u));
    return ptr_off;
}

static uint8_t parity8(uint8_t v)
{
    v ^= (uint8_t)(v >> 4);
    v ^= (uint8_t)(v >> 2);
    v ^= (uint8_t)(v >> 1);
    return (uint8_t)((v & 1u) == 0u);
}

/* Set SF/ZF/PF/R1 for an 8-bit result. Called only after ~ARITH_FLAGS. */
static void szp8(pr_u3b9_04f9_cpu *cpu, uint8_t r)
{
    if (parity8(r)) cpu->flags |= 0x0004u;
    if (r == 0u) cpu->flags |= 0x0040u;
    if (r & 0x80u) cpu->flags |= 0x0080u;
    cpu->flags |= 0x0002u; /* R1 */
}

/* Set SF/ZF/PF/R1 for a 16-bit result. Called only after ~ARITH_FLAGS. */
static void szp16(pr_u3b9_04f9_cpu *cpu, uint16_t r)
{
    if (parity8((uint8_t)r)) cpu->flags |= 0x0004u;
    if (r == 0u) cpu->flags |= 0x0040u;
    if (r & 0x8000u) cpu->flags |= 0x0080u;
    cpu->flags |= 0x0002u; /* R1 */
}

/* SUB (16-bit), matching pr_vm sub16_core. */
static uint16_t sub16f(pr_u3b9_04f9_cpu *cpu, uint16_t a, uint16_t b)
{
    uint32_t rhs = (uint32_t)b;
    uint16_t r = (uint16_t)((uint32_t)a - rhs);
    cpu->flags &= (uint16_t)~ARITH_FLAGS;
    if ((uint32_t)a < rhs) cpu->flags |= 0x0001u;              /* CF */
    if (((a ^ b ^ r) & 0x10u) != 0u) cpu->flags |= 0x0010u;    /* AF */
    if ((((a ^ b) & (a ^ r)) & 0x8000u) != 0u) cpu->flags |= 0x0800u; /* OF */
    szp16(cpu, r);
    return r;
}

/* CMP byte a,b (8-bit), matching pr_vm cmp8 (sub8_core, result discarded). */
static void cmp8f(pr_u3b9_04f9_cpu *cpu, uint8_t a, uint8_t b)
{
    uint16_t rhs = (uint16_t)b;
    uint8_t r = (uint8_t)((uint16_t)a - rhs);
    cpu->flags &= (uint16_t)~ARITH_FLAGS;
    if ((uint16_t)a < rhs) cpu->flags |= 0x0001u;              /* CF */
    if (((a ^ b ^ r) & 0x10u) != 0u) cpu->flags |= 0x0010u;    /* AF */
    if ((((a ^ b) & (a ^ r)) & 0x80u) != 0u) cpu->flags |= 0x0800u; /* OF */
    szp8(cpu, r);
}

/* XOR byte, matching pr_vm xor8 (logic8_flags). */
static uint8_t xor8f(pr_u3b9_04f9_cpu *cpu, uint8_t a, uint8_t b)
{
    uint8_t r = (uint8_t)(a ^ b);
    cpu->flags &= (uint16_t)~ARITH_FLAGS;
    szp8(cpu, r);
    return r;
}

/* XOR word, matching pr_vm xor16 (logic16_flags). */
static uint16_t xor16f(pr_u3b9_04f9_cpu *cpu, uint16_t a, uint16_t b)
{
    uint16_t r = (uint16_t)(a ^ b);
    cpu->flags &= (uint16_t)~ARITH_FLAGS;
    szp16(cpu, r);
    return r;
}

static void set_al(pr_u3b9_04f9_cpu *cpu, uint8_t v)
{
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | v);
}

static void set_ah(pr_u3b9_04f9_cpu *cpu, uint8_t v)
{
    cpu->ax = (uint16_t)((cpu->ax & 0x00FFu) | ((uint16_t)v << 8));
}

static uint8_t get_ah(const pr_u3b9_04f9_cpu *cpu) { return (uint8_t)(cpu->ax >> 8); }

/* Far call: push CS, push return IP, set CS:IP, hand to host, then verify the
 * host returned CS:IP to the call's return address. */
static pr_u3b9_04f9_status call_far(uint8_t *ram, pr_u3b9_04f9_cpu *cpu,
                                    pr_u3b9_04f9_target target,
                                    uint16_t target_cs, uint16_t target_ip,
                                    uint16_t return_ip,
                                    pr_u3b9_04f9_call call, void *context)
{
    uint16_t caller_cs = cpu->cs;
    push16(ram, cpu, cpu->cs);
    push16(ram, cpu, return_ip);
    cpu->cs = target_cs;
    cpu->ip = target_ip;
    if (!call(context, target, ram, PR_U3B9_04F9_RAM_SIZE, cpu))
        return PR_U3B9_04F9_CALL_ABORT;
    if (cpu->cs != caller_cs || cpu->ip != return_ip)
        return PR_U3B9_04F9_TRANSFER;
    return PR_U3B9_04F9_OK;
}

/* Near call with a far frame: the caller already pushed CS; push return IP,
 * set IP, hand to host, then verify the return CS:IP. */
static pr_u3b9_04f9_status call_near_farframe(uint8_t *ram, pr_u3b9_04f9_cpu *cpu,
                                              pr_u3b9_04f9_target target,
                                              uint16_t target_ip,
                                              uint16_t return_ip,
                                              pr_u3b9_04f9_call call, void *context)
{
    uint16_t caller_cs = cpu->cs;
    push16(ram, cpu, return_ip);
    cpu->ip = target_ip;
    if (!call(context, target, ram, PR_U3B9_04F9_RAM_SIZE, cpu))
        return PR_U3B9_04F9_CALL_ABORT;
    if (cpu->cs != caller_cs || cpu->ip != return_ip)
        return PR_U3B9_04F9_TRANSFER;
    return PR_U3B9_04F9_OK;
}

pr_u3b9_04f9_status pr_overlay_u3b9_handler_04f9(
    uint8_t *ram, size_t ram_size, pr_u3b9_04f9_cpu *cpu,
    pr_u3b9_04f9_call call, void *context)
{
    pr_u3b9_04f9_status st;

    if (!ram || !cpu || !call || ram_size < PR_U3B9_04F9_RAM_SIZE ||
        cpu->ip != 0x04F9u)
        return PR_U3B9_04F9_ARGUMENT;

    /* +04F9: PUSH BP. */
    push16(ram, cpu, cpu->bp);
    /* +04FA: MOV BP,SP. */
    cpu->bp = cpu->sp;
    /* +04FC: SUB SP,000Ch. (12 local bytes; sets flags, later overwritten) */
    cpu->sp = sub16f(cpu, cpu->sp, 0x000Cu);

    /* +04FF: LES DI,[DS:5D92h]. (load object far pointer) */
    cpu->di = les_di(ram, cpu, cpu->ds, 0x5D92u);

    /* +0503: CMP BYTE [ES:DI+0BBh],00h. */
    cmp8f(cpu, rd8(ram, cpu->es, (uint16_t)(cpu->di + 0x00BBu)), 0x00u);

    /* +0509: JE 0517h -> exit when object.+0BB == 0. */
    if (cpu->flags & FLAG_ZF)
        goto exit;

    /* +050B: LES DI,[DS:5D92h]. */
    cpu->di = les_di(ram, cpu, cpu->ds, 0x5D92u);

    /* +050F: CMP BYTE [ES:DI+0BCh],00h. */
    cmp8f(cpu, rd8(ram, cpu->es, (uint16_t)(cpu->di + 0x00BCu)), 0x00u);

    /* +0515: JNE 051Ah -> body when object.+0BC != 0; else fall to exit. */
    if (cpu->flags & FLAG_ZF)
        goto exit;

    /* ---- body ---- */

    /* +051A..+052B: push 6 scalar words (1Ch,01h,26h,0Bh,00h,00h). */
    set_al(cpu, 0x1Cu);
    push16(ram, cpu, cpu->ax);   /* +051C */
    set_al(cpu, 0x01u);
    push16(ram, cpu, cpu->ax);   /* +051F */
    set_al(cpu, 0x26u);
    push16(ram, cpu, cpu->ax);   /* +0522 */
    set_al(cpu, 0x0Bu);
    push16(ram, cpu, cpu->ax);   /* +0525 */
    set_al(cpu, 0x00u);
    push16(ram, cpu, cpu->ax);   /* +0528 */
    set_al(cpu, 0x00u);
    push16(ram, cpu, cpu->ax);   /* +052B */

    /* +052C: LEA DI,[BP-9]. +052F: PUSH SS. +0530: PUSH DI. (dest far ptr) */
    cpu->di = (uint16_t)(cpu->bp + 0xFFF7u);
    push16(ram, cpu, cpu->ss);   /* +052F */
    push16(ram, cpu, cpu->di);   /* +0530 */
    /* +0531: MOV DI,04F8h. +0534: PUSH CS. +0535: PUSH DI. (src far ptr) */
    cpu->di = 0x04F8u;
    push16(ram, cpu, cpu->cs);   /* +0534 */
    push16(ram, cpu, cpu->di);   /* +0535 */

    /* +0536: CALL FAR 0AF8h:0B0Bh. */
    st = call_far(ram, cpu, PR_U3B9_04F9_TARGET_0AF8_0B0B,
                  0x0AF8u, 0x0B0Bu, 0x053Bu, call, context);
    if (st != PR_U3B9_04F9_OK) return st;

    /* +053B: CALL FAR 03F1h:02E8h. */
    st = call_far(ram, cpu, PR_U3B9_04F9_TARGET_03F1_02E8,
                  0x03F1u, 0x02E8u, 0x0540u, call, context);
    if (st != PR_U3B9_04F9_OK) return st;

    /* +0540: LES DI,[DS:5D92h]. +0544: MOV [BP-0Ch],DI. +0547: MOV [BP-0Ah],ES.
     * (save the object far pointer in locals) */
    cpu->di = les_di(ram, cpu, cpu->ds, 0x5D92u);
    wr16(ram, cpu->ss, (uint16_t)(cpu->bp + 0xFFF4u), cpu->di);
    wr16(ram, cpu->ss, (uint16_t)(cpu->bp + 0xFFF6u), cpu->es);

    /* +054A: LES DI,[SS:BP-0Ch]. (reload saved far pointer) */
    cpu->di = les_di(ram, cpu, cpu->ss, (uint16_t)(cpu->bp + 0xFFF4u));

    /* +054D: MOV AL,[ES:DI+0BBh]. +0552: XOR AH,AH. +0554: MOV DI,AX.
     * +0556: MOV AL,[DS:DI+286Fh]. +055A: XOR AH,AH. */
    set_al(cpu, rd8(ram, cpu->es, (uint16_t)(cpu->di + 0x00BBu)));
    set_ah(cpu, xor8f(cpu, get_ah(cpu), get_ah(cpu)));
    cpu->di = cpu->ax;
    set_al(cpu, rd8(ram, cpu->ds, (uint16_t)(cpu->di + 0x286Fu)));
    set_ah(cpu, xor8f(cpu, get_ah(cpu), get_ah(cpu)));

    /* +055C: XOR DX,DX. +055E: PUSH DX. +055F: PUSH AX. +0560: XOR AX,AX.
     * +0562: PUSH AX. */
    cpu->dx = xor16f(cpu, cpu->dx, cpu->dx);
    push16(ram, cpu, cpu->dx);   /* +055E */
    push16(ram, cpu, cpu->ax);   /* +055F */
    cpu->ax = xor16f(cpu, cpu->ax, cpu->ax);
    push16(ram, cpu, cpu->ax);   /* +0562 */

    /* +0563: LEA DI,[BP-4]. +0566: PUSH SS. +0567: PUSH DI. +0568: MOV AX,3.
     * +056B: PUSH AX. */
    cpu->di = (uint16_t)(cpu->bp + 0xFFFCu);
    push16(ram, cpu, cpu->ss);   /* +0566 */
    push16(ram, cpu, cpu->di);   /* +0567 */
    cpu->ax = 0x0003u;
    push16(ram, cpu, cpu->ax);   /* +056B */

    /* +056C: CALL FAR 0AF8h:1366h. */
    st = call_far(ram, cpu, PR_U3B9_04F9_TARGET_0AF8_1366,
                  0x0AF8u, 0x1366u, 0x0571u, call, context);
    if (st != PR_U3B9_04F9_OK) return st;

    /* +0571: LES DI,[SS:BP-0Ch]. +0574: MOV AL,[ES:DI+0BCh]. +0579: XOR AH,AH.
     * +057B: MOV DI,AX. +057D: MOV AL,[DS:DI+287Dh]. +0581: XOR AH,AH. */
    cpu->di = les_di(ram, cpu, cpu->ss, (uint16_t)(cpu->bp + 0xFFF4u));
    set_al(cpu, rd8(ram, cpu->es, (uint16_t)(cpu->di + 0x00BCu)));
    set_ah(cpu, xor8f(cpu, get_ah(cpu), get_ah(cpu)));
    cpu->di = cpu->ax;
    set_al(cpu, rd8(ram, cpu->ds, (uint16_t)(cpu->di + 0x287Du)));
    set_ah(cpu, xor8f(cpu, get_ah(cpu), get_ah(cpu)));

    /* +0583: XOR DX,DX. +0585: PUSH DX. +0586: PUSH AX. +0587: XOR AX,AX.
     * +0589: PUSH AX. */
    cpu->dx = xor16f(cpu, cpu->dx, cpu->dx);
    push16(ram, cpu, cpu->dx);   /* +0585 */
    push16(ram, cpu, cpu->ax);   /* +0586 */
    cpu->ax = xor16f(cpu, cpu->ax, cpu->ax);
    push16(ram, cpu, cpu->ax);   /* +0589 */

    /* +058A: LEA DI,[BP-8]. +058D: PUSH SS. +058E: PUSH DI. +058F: MOV AX,3.
     * +0592: PUSH AX. */
    cpu->di = (uint16_t)(cpu->bp + 0xFFF8u);
    push16(ram, cpu, cpu->ss);   /* +058D */
    push16(ram, cpu, cpu->di);   /* +058E */
    cpu->ax = 0x0003u;
    push16(ram, cpu, cpu->ax);   /* +0592 */

    /* +0593: CALL FAR 0AF8h:1366h. */
    st = call_far(ram, cpu, PR_U3B9_04F9_TARGET_0AF8_1366,
                  0x0AF8u, 0x1366u, 0x0598u, call, context);
    if (st != PR_U3B9_04F9_OK) return st;

    /* +0598: LES DI,[SS:BP-0Ch]. +059B: MOV AL,[ES:DI+0BBh]. +05A0: XOR AH,AH.
     * +05A2: MOV DI,AX. +05A4: MOV AL,[DS:DI+286Fh]. +05A8: PUSH AX. */
    cpu->di = les_di(ram, cpu, cpu->ss, (uint16_t)(cpu->bp + 0xFFF4u));
    set_al(cpu, rd8(ram, cpu->es, (uint16_t)(cpu->di + 0x00BBu)));
    set_ah(cpu, xor8f(cpu, get_ah(cpu), get_ah(cpu)));
    cpu->di = cpu->ax;
    set_al(cpu, rd8(ram, cpu->ds, (uint16_t)(cpu->di + 0x286Fu)));
    push16(ram, cpu, cpu->ax);   /* +05A8 */

    /* +05A9: LES DI,[SS:BP-0Ch]. +05AC: MOV AL,[ES:DI+0BCh]. +05B1: XOR AH,AH.
     * +05B3: MOV DI,AX. +05B5: MOV AL,[DS:DI+287Dh]. +05B9: PUSH AX. */
    cpu->di = les_di(ram, cpu, cpu->ss, (uint16_t)(cpu->bp + 0xFFF4u));
    set_al(cpu, rd8(ram, cpu->es, (uint16_t)(cpu->di + 0x00BCu)));
    set_ah(cpu, xor8f(cpu, get_ah(cpu), get_ah(cpu)));
    cpu->di = cpu->ax;
    set_al(cpu, rd8(ram, cpu->ds, (uint16_t)(cpu->di + 0x287Du)));
    push16(ram, cpu, cpu->ax);   /* +05B9 */

    /* +05BA: PUSH CS. +05BB: CALL NEAR 05D9h (far frame; RETF 4). */
    push16(ram, cpu, cpu->cs);
    st = call_near_farframe(ram, cpu, PR_U3B9_04F9_TARGET_03B9_05D9,
                            0x05D9u, 0x05BEu, call, context);
    if (st != PR_U3B9_04F9_OK) return st;

    /* +05BE..+05C6: push 3 scalar words (1Ch,01h,01h). */
    set_al(cpu, 0x1Cu);
    push16(ram, cpu, cpu->ax);   /* +05C0 */
    set_al(cpu, 0x01u);
    push16(ram, cpu, cpu->ax);   /* +05C3 */
    set_al(cpu, 0x01u);
    push16(ram, cpu, cpu->ax);   /* +05C6 */

    /* +05C7: PUSH CS. +05C8: CALL NEAR 0697h (far frame; RETF 6). */
    push16(ram, cpu, cpu->cs);
    st = call_near_farframe(ram, cpu, PR_U3B9_04F9_TARGET_03B9_0697,
                            0x0697u, 0x05CBu, call, context);
    if (st != PR_U3B9_04F9_OK) return st;

    /* ---- exit (fall-through from +05C8) ---- */
exit:
    /* +05CB: MOV SP,BP. */
    cpu->sp = cpu->bp;
    /* +05CD: POP BP. */
    cpu->bp = pop16(ram, cpu);
    /* +05CE: RETF 0000h. */
    cpu->ip = pop16(ram, cpu);
    cpu->cs = pop16(ram, cpu);
    return PR_U3B9_04F9_OK;
}
