/* GAME.OVR unit 0x86:+1162..+118E, complete 45-byte body, full state. */
#include "poolrad/recovered/overlay_u86_status_1162_full.h"

#define RAM_MASK (PR_U86_1162_FULL_RAM_SIZE - 1u)
#define CF 0x0001u
#define PF 0x0004u
#define AF 0x0010u
#define ZF 0x0040u
#define SF 0x0080u
#define OF 0x0800u
#define ARITH_FLAGS (CF | PF | AF | ZF | SF | OF)

static size_t physical(uint16_t seg, uint16_t off)
{
    return (((size_t)seg << 4) + off) & RAM_MASK;
}

static uint16_t read16(const uint8_t *ram, uint16_t seg, uint16_t off)
{
    size_t a = physical(seg, off);
    return (uint16_t)(ram[a] | ((uint16_t)ram[(a + 1u) & RAM_MASK] << 8));
}

static void write16(uint8_t *ram, uint16_t seg, uint16_t off, uint16_t value)
{
    size_t a = physical(seg, off);
    ram[a] = (uint8_t)value;
    ram[(a + 1u) & RAM_MASK] = (uint8_t)(value >> 8);
}

static void push16(uint8_t *ram, pr_u86_1162_full_cpu *cpu, uint16_t value)
{
    cpu->sp = (uint16_t)(cpu->sp - 2u);
    write16(ram, cpu->ss, cpu->sp, value);
}

static uint16_t pop16(const uint8_t *ram, pr_u86_1162_full_cpu *cpu)
{
    uint16_t value = read16(ram, cpu->ss, cpu->sp);
    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}

static uint16_t parity(uint8_t value)
{
    value ^= (uint8_t)(value >> 4);
    value ^= (uint8_t)(value >> 2);
    value ^= (uint8_t)(value >> 1);
    return (value & 1u) ? 0u : PF;
}

/* SUB 16-bit: a - b, all six arithmetic flags */
static uint16_t sub16(pr_u86_1162_full_cpu *cpu, uint16_t a, uint16_t b)
{
    uint16_t r = (uint16_t)(a - b);
    uint16_t bits = parity((uint8_t)r);
    if (a < b) bits |= CF;
    if ((a ^ b ^ r) & 0x10u) bits |= AF;
    if (r == 0u) bits |= ZF;
    if (r & 0x8000u) bits |= SF;
    if ((a ^ b) & (a ^ r) & 0x8000u) bits |= OF;
    cpu->flags = (uint16_t)((cpu->flags & (uint16_t)~ARITH_FLAGS) | bits);
    return r;
}

pr_u86_1162_full_status pr_u86_status_1162_full(
    uint8_t *ram, size_t ram_size, pr_u86_1162_full_cpu *cpu,
    pr_u86_1162_full_external external, void *context)
{
    uint16_t source_cs, target_off, target_seg;
    int i;
    if (ram == NULL || cpu == NULL || external == NULL ||
        ram_size < PR_U86_1162_FULL_RAM_SIZE)
        return PR_U86_1162_FULL_ARGUMENT;

    push16(ram, cpu, cpu->bp);                                    /* +1162 push bp */
    cpu->bp = cpu->sp;                                            /* +1163 mov bp,sp */
    cpu->sp = sub16(cpu, cpu->sp, 0x0012u);                       /* +1165 sub sp,0x12 */
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) |                    /* +1168 mov al,[0x681B] */
                         ram[physical(cpu->ds, 0x681Bu)]);
    push16(ram, cpu, cpu->ax);                                    /* +116B push ax */
    for (i = 0; i < 4; i++) {                                     /* +116C..+1177 mov al,0; push ax (x4) */
        cpu->ax = (uint16_t)(cpu->ax & 0xFF00u);
        push16(ram, cpu, cpu->ax);
    }
    cpu->di = (uint16_t)(cpu->bp - 0x12u);                           /* +1178 lea di,[bp-0x12] */
    push16(ram, cpu, cpu->ss);                                    /* +117B push ss */
    push16(ram, cpu, cpu->di);                                    /* +117C push di */
    cpu->di = 0x1150u;                                            /* +117D mov di,0x1150 */
    push16(ram, cpu, cpu->cs);                                    /* +1180 push cs */
    push16(ram, cpu, cpu->di);                                    /* +1181 push di */

    source_cs = cpu->cs;                                          /* +1182 lcall ptr16:16 */
    target_off = read16(ram, source_cs, 0x1183u);
    target_seg = read16(ram, source_cs, 0x1185u);
    push16(ram, cpu, source_cs);
    push16(ram, cpu, 0x1187u);
    cpu->cs = target_seg;
    cpu->ip = target_off;
    if (!external(context, ram, ram_size, cpu, PR_U86_1162_FULL_0B0B)) return PR_U86_1162_FULL_CALL_ABORT;
    if (cpu->cs != source_cs || cpu->ip != 0x1187u) return PR_U86_1162_FULL_TRANSFER;

    push16(ram, cpu, source_cs);                                  /* +1187 push cs */
    /* +1188 fetches rel16 after PUSH CS, which can alias the operand. */
    target_off = (uint16_t)(0x118Bu + read16(ram, source_cs, 0x1189u));
    push16(ram, cpu, 0x118Bu);
    cpu->ip = target_off;
    if (!external(context, ram, ram_size, cpu, PR_U86_1162_FULL_08C3)) return PR_U86_1162_FULL_CALL_ABORT;
    cpu->ip = pop16(ram, cpu);                                    /* the callee's retf 0xE */
    cpu->cs = pop16(ram, cpu);
    cpu->sp = (uint16_t)(cpu->sp + 0x0Eu);
    if (cpu->cs != source_cs || cpu->ip != 0x118Bu) return PR_U86_1162_FULL_TRANSFER;

    cpu->sp = cpu->bp;                                            /* +118B mov sp,bp */
    cpu->bp = pop16(ram, cpu);                                    /* +118D pop bp */
    cpu->ip = pop16(ram, cpu);                                    /* +118E retf */
    cpu->cs = pop16(ram, cpu);
    return PR_U86_1162_FULL_OK;
}
