/* GAME.OVR U2F: readable translation of [0000,007A).
 *
 * Far proc (RETF 0). Allocates 6 local bytes. One conditional branch (JZ at
 * 000Dh). Four far calls. No identity or credit is claimed.
 */
#include "poolrad/recovered/overlay_u2f_handler_0000.h"

#define RAM_MASK (PR_U2F_0000_RAM_SIZE - 1u)

static size_t phys(uint16_t seg, uint16_t off)
{
    return (((size_t)seg << 4) + off) & RAM_MASK;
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

static void push16(uint8_t *ram, pr_u2f_0000_cpu *cpu, uint16_t v)
{
    cpu->sp = (uint16_t)(cpu->sp - 2u);
    wr16(ram, cpu->ss, cpu->sp, v);
}

static uint16_t pop16(const uint8_t *ram, pr_u2f_0000_cpu *cpu)
{
    uint16_t v = rd16(ram, cpu->ss, cpu->sp);
    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return v;
}

static uint8_t parity8(uint8_t v)
{
    v ^= (uint8_t)(v >> 4);
    v ^= (uint8_t)(v >> 2);
    v ^= (uint8_t)(v >> 1);
    return (uint8_t)((v & 1u) == 0u);
}

static void szp16(pr_u2f_0000_cpu *cpu, uint16_t r)
{
    if (parity8((uint8_t)r)) cpu->flags |= 4u;
    if (r == 0u) cpu->flags |= 0x40u;
    if (r & 0x8000u) cpu->flags |= 0x80u;
    cpu->flags |= 0x0002u; /* R1, matches pr_vm set_szp16 */
}

static uint16_t sub16f(pr_u2f_0000_cpu *cpu, uint16_t a, uint16_t b)
{
    uint16_t r = (uint16_t)(a - b);
    cpu->flags &= (uint16_t)~0x08D5u; /* clear CF,PF,AF,ZF,SF,OF */
    if (a < b) cpu->flags |= 1u;
    if (((a ^ b ^ r) & 0x10u) != 0u) cpu->flags |= 0x10u;
    if ((((a ^ b) & (a ^ r)) & 0x8000u) != 0u) cpu->flags |= 0x0800u;
    szp16(cpu, r);
    return r;
}

static uint16_t or16f(pr_u2f_0000_cpu *cpu, uint16_t a, uint16_t b)
{
    uint16_t r = (uint16_t)(a | b);
    cpu->flags &= (uint16_t)~0x08D5u; /* clear CF,PF,AF,ZF,SF,OF */
    szp16(cpu, r);
    return r;
}

static uint16_t xor16f(pr_u2f_0000_cpu *cpu, uint16_t a, uint16_t b)
{
    uint16_t r = (uint16_t)(a ^ b);
    cpu->flags &= (uint16_t)~0x08D5u; /* clear CF,PF,AF,ZF,SF,OF */
    szp16(cpu, r);
    return r;
}

static uint16_t les(pr_u2f_0000_cpu *cpu, const uint8_t *ram,
                    uint16_t seg, uint16_t off)
{
    uint16_t ptr_off = rd16(ram, seg, off);
    uint16_t ptr_seg = rd16(ram, seg, (uint16_t)(off + 2u));
    cpu->es = ptr_seg;
    return ptr_off;
}

static pr_u2f_0000_status do_far_call(
    uint8_t *ram, size_t ram_size, pr_u2f_0000_cpu *cpu,
    uint16_t load_base,
    pr_u2f_0000_call call, void *context,
    pr_u2f_0000_target target, uint16_t target_cs, uint16_t target_ip,
    uint16_t ret_ip)
{
    uint16_t caller_cs = cpu->cs;
    uint16_t runtime_target_cs = (uint16_t)(target_cs + load_base);
    push16(ram, cpu, cpu->cs);
    push16(ram, cpu, ret_ip);
    cpu->cs = runtime_target_cs;
    cpu->ip = target_ip;
    if (!call(context, target, ram, ram_size, cpu))
        return PR_U2F_0000_CALL_ABORT;
    if (cpu->cs != caller_cs || cpu->ip != ret_ip)
        return PR_U2F_0000_TRANSFER;
    return PR_U2F_0000_OK;
}

pr_u2f_0000_status pr_u2f_handler_0000(
    uint8_t *ram, size_t ram_size, pr_u2f_0000_cpu *cpu,
    uint16_t load_base, pr_u2f_0000_call call, void *context)
{
    pr_u2f_0000_status st;

    if (!ram || !cpu || !call || ram_size < PR_U2F_0000_RAM_SIZE ||
        cpu->ip != 0x0000u)
        return PR_U2F_0000_ARGUMENT;

    /* +0000: PUSH BP. */
    push16(ram, cpu, cpu->bp);
    /* +0001: MOV BP,SP. */
    cpu->bp = cpu->sp;
    /* +0003: SUB SP,0006h. */
    cpu->sp = sub16f(cpu, cpu->sp, 0x0006u);

    for (;;) {
        /* +0006: MOV AX,[6DBBh]. */
        cpu->ax = rd16(ram, cpu->ds, 0x6DBBu);
        /* +0009: OR AX,[6DBDh]. */
        cpu->ax = or16f(cpu, cpu->ax, rd16(ram, cpu->ds, 0x6DBDu));
        /* +000D: JZ 0041h. */
        if ((cpu->flags & 0x0040u) != 0u) {
            /* taken: ptr is zero -> exit path */
            break;
        }
        /* not taken: ptr is nonzero -> loop body */

        /* +000F: LES DI,[6DBBh]. */
        cpu->di = les(cpu, ram, cpu->ds, 0x6DBBu);
        /* +0013: MOV AX,ES:[DI+0004h]. */
        cpu->ax = rd16(ram, cpu->es, (uint16_t)(cpu->di + 0x0004u));
        /* +0017: MOV DX,ES:[DI+0006h]. */
        cpu->dx = rd16(ram, cpu->es, (uint16_t)(cpu->di + 0x0006u));
        /* +001B: MOV [BP+FFFCh],AX. */
        wr16(ram, cpu->ss, (uint16_t)(cpu->bp + 0xFFFcu), cpu->ax);
        /* +001E: MOV [BP+FFFEh],DX. */
        wr16(ram, cpu->ss, (uint16_t)(cpu->bp + 0xFFFEu), cpu->dx);
        /* +0021: PUSH word ptr [6DBDh]. */
        push16(ram, cpu, rd16(ram, cpu->ds, 0x6DBDu));
        /* +0025: PUSH word ptr [6DBBh]. */
        push16(ram, cpu, rd16(ram, cpu->ds, 0x6DBBu));
        /* +0029: MOV AX,0013h. */
        cpu->ax = 0x0013u;
        /* +002C: PUSH AX. */
        push16(ram, cpu, cpu->ax);
        /* +002D: CALL FAR 0AF8:0254 (RETF 6). */
        st = do_far_call(ram, ram_size, cpu, load_base, call, context,
                         PR_U2F_0000_TARGET_0AF8_0254, 0x0AF8u, 0x0254u, 0x0032u);
        if (st != PR_U2F_0000_OK) return st;
        /* +0032: MOV AX,[BP+FFFCh]. */
        cpu->ax = rd16(ram, cpu->ss, (uint16_t)(cpu->bp + 0xFFFcu));
        /* +0035: MOV DX,[BP+FFFEh]. */
        cpu->dx = rd16(ram, cpu->ss, (uint16_t)(cpu->bp + 0xFFFEu));
        /* +0038: MOV [6DBBh],AX. */
        wr16(ram, cpu->ds, 0x6DBBu, cpu->ax);
        /* +003B: MOV [6DBDh],DX. */
        wr16(ram, cpu->ds, 0x6DBDu, cpu->dx);
        /* +003F: JMP 0006h. */
    }

    /* +0041: PUSH word ptr [6718h]. */
    push16(ram, cpu, rd16(ram, cpu->ds, 0x6718u));
    /* +0045: PUSH word ptr [6716h]. */
    push16(ram, cpu, rd16(ram, cpu->ds, 0x6716u));
    /* +0049: MOV AX,04E9h. */
    cpu->ax = 0x04E9u;
    /* +004C: PUSH AX. */
    push16(ram, cpu, cpu->ax);
    /* +004D: CALL FAR 0AF8:0254 (RETF 6). */
    st = do_far_call(ram, ram_size, cpu, load_base, call, context,
                     PR_U2F_0000_TARGET_0AF8_0254, 0x0AF8u, 0x0254u, 0x0052u);
    if (st != PR_U2F_0000_OK) return st;
    /* +0052: XOR AX,AX. */
    cpu->ax = xor16f(cpu, cpu->ax, cpu->ax);
    /* +0054: MOV [6716h],AX. */
    wr16(ram, cpu->ds, 0x6716u, cpu->ax);
    /* +0057: MOV [6718h],AX. */
    wr16(ram, cpu->ds, 0x6718u, cpu->ax);
    /* +005A: MOV DI,6E36h. */
    cpu->di = 0x6E36u;
    /* +005D: PUSH DS. */
    push16(ram, cpu, cpu->ds);
    /* +005E: PUSH DI. */
    push16(ram, cpu, cpu->di);
    /* +005F: CALL FAR 0464:2595 (RETF 4). */
    st = do_far_call(ram, ram_size, cpu, load_base, call, context,
                     PR_U2F_0000_TARGET_0464_2595, 0x0464u, 0x2595u, 0x0064u);
    if (st != PR_U2F_0000_OK) return st;
    /* +0064: CALL FAR 03E0:002F (RETF 0; stub -> 03C6:0105). */
    st = do_far_call(ram, ram_size, cpu, load_base, call, context,
                     PR_U2F_0000_TARGET_03E0_002F, 0x03E0u, 0x002Fu, 0x0069u);
    if (st != PR_U2F_0000_OK) return st;
    /* +0069: MOV AX,0034h. */
    cpu->ax = 0x0034u;
    /* +006C: MOV DX,0096h (+ load_base). */
    cpu->dx = (uint16_t)(0x0096u + load_base);
    /* +006F: MOV [6B84h],AX. */
    wr16(ram, cpu->ds, 0x6B84u, cpu->ax);
    /* +0072: MOV [6B86h],DX. */
    wr16(ram, cpu->ds, 0x6B86u, cpu->dx);
    /* +0076: MOV SP,BP. */
    cpu->sp = cpu->bp;
    /* +0078: POP BP. */
    cpu->bp = pop16(ram, cpu);
    /* +0079: RETF 0000h. */
    cpu->ip = pop16(ram, cpu);
    cpu->cs = pop16(ram, cpu);
    return PR_U2F_0000_OK;
}
