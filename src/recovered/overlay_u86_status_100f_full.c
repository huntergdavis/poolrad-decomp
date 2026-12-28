/* SUPERSEDED for OVL_0086_100F by src/game/spells/cast_bless_spell.c; kept for its own tests and audits. */ /* GAME.OVR unit 0x86:+100F..+1035, complete 39-byte body, full state. */
#include "poolrad/recovered/overlay_u86_status_100f_full.h"

#define RAM_MASK (PR_U86_100F_FULL_RAM_SIZE - 1u)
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

static void push16(uint8_t *ram, pr_u86_100f_full_cpu *cpu, uint16_t value)
{
    cpu->sp = (uint16_t)(cpu->sp - 2u);
    write16(ram, cpu->ss, cpu->sp, value);
}

static uint16_t pop16(const uint8_t *ram, pr_u86_100f_full_cpu *cpu)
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
static uint16_t sub16(pr_u86_100f_full_cpu *cpu, uint16_t a, uint16_t b)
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

pr_u86_100f_full_status pr_u86_status_100f_full(
    uint8_t *ram, size_t ram_size, pr_u86_100f_full_cpu *cpu,
    pr_u86_100f_full_external external, void *context)
{
    uint16_t source_cs, target_seg, target_off;
    if (ram == NULL || cpu == NULL || external == NULL ||
        ram_size < PR_U86_100F_FULL_RAM_SIZE)
        return PR_U86_100F_FULL_ARGUMENT;

    push16(ram, cpu, cpu->bp);                                    /* +100F push bp */
    cpu->bp = cpu->sp;                                            /* +1010 mov bp,sp */
    cpu->sp = sub16(cpu, cpu->sp, 0x000Cu);                       /* +1012 sub sp,0xC */
    cpu->di = read16(ram, cpu->ds, 0x5D92u);                      /* +1015 les di,[0x5D92] */
    cpu->es = read16(ram, cpu->ds, 0x5D94u);
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) |                    /* +1019 mov al,es:[di+0x10E] */
                         ram[physical(cpu->es, (uint16_t)(cpu->di + 0x010Eu))]);
    push16(ram, cpu, cpu->ax);                                    /* +101E push ax */
    cpu->di = (uint16_t)(cpu->bp - 0x000Bu);                      /* +101F lea di,[bp-0xB] */
    push16(ram, cpu, cpu->ss);                                    /* +1022 push ss */
    push16(ram, cpu, cpu->di);                                    /* +1023 push di */
    cpu->di = 0x1004u;                                            /* +1024 mov di,0x1004 */
    push16(ram, cpu, cpu->cs);                                    /* +1027 push cs */
    push16(ram, cpu, cpu->di);                                    /* +1028 push di */

    /* +1029 lcall seg:off: the operand words are fetched live from CS:+102A
     * (offset) and CS:+102C (segment) after the pushes above (originally
     * 0x0B0B and 0x0AF8, the latter a loader fixup) */
    source_cs = cpu->cs;
    target_off = read16(ram, source_cs, 0x102Au);
    target_seg = read16(ram, source_cs, 0x102Cu);
    push16(ram, cpu, source_cs);
    push16(ram, cpu, 0x102Eu);
    cpu->cs = target_seg;
    cpu->ip = target_off;
    if (!external(context, ram, ram_size, cpu, PR_U86_100F_FULL_0B0B)) return PR_U86_100F_FULL_CALL_ABORT;
    if (cpu->cs != source_cs || cpu->ip != 0x102Eu) return PR_U86_100F_FULL_TRANSFER;

    push16(ram, cpu, source_cs);                                  /* +102E push cs */
    /* +102F call rel16: the displacement is fetched from CS:+1030 after the push
     * (originally 0xFF1D, giving +0F4F) and added to the return IP +1032 */
    target_off = (uint16_t)(0x1032u + read16(ram, source_cs, 0x1030u));
    push16(ram, cpu, 0x1032u);
    cpu->ip = target_off;
    if (!external(context, ram, ram_size, cpu, PR_U86_100F_FULL_0F4F)) return PR_U86_100F_FULL_CALL_ABORT;
    cpu->ip = pop16(ram, cpu);                                    /* the callee's retf 6 */
    cpu->cs = pop16(ram, cpu);
    cpu->sp = (uint16_t)(cpu->sp + 6u);
    if (cpu->cs != source_cs || cpu->ip != 0x1032u) return PR_U86_100F_FULL_TRANSFER;

    cpu->sp = cpu->bp;                                            /* +1032 mov sp,bp */
    cpu->bp = pop16(ram, cpu);                                    /* +1034 pop bp */
    cpu->ip = pop16(ram, cpu);                                    /* +1035 retf */
    cpu->cs = pop16(ram, cpu);
    return PR_U86_100F_FULL_OK;
}
