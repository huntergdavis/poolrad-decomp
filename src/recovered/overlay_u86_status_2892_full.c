/* SUPERSEDED for OVL_0086_2892 by src/game/spells/haste_spell_wrapper.c; kept for its own tests and audits. */ /* GAME.OVR unit 0x86:+2892..+28BB, complete 42-byte body, full state. */
#include "poolrad/recovered/overlay_u86_status_2892_full.h"

#define RAM_MASK (PR_U86_2892_FULL_RAM_SIZE - 1u)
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

static void push16(uint8_t *ram, pr_u86_2892_full_cpu *cpu, uint16_t value)
{
    cpu->sp = (uint16_t)(cpu->sp - 2u);
    write16(ram, cpu->ss, cpu->sp, value);
}

static uint16_t pop16(const uint8_t *ram, pr_u86_2892_full_cpu *cpu)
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
static uint16_t sub16(pr_u86_2892_full_cpu *cpu, uint16_t a, uint16_t b)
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

pr_u86_2892_full_status pr_u86_status_2892_full(
    uint8_t *ram, size_t ram_size, pr_u86_2892_full_cpu *cpu,
    pr_u86_2892_full_external external, void *context)
{
    uint16_t source_cs, target_seg, target_off;
    if (ram == NULL || cpu == NULL || external == NULL ||
        ram_size < PR_U86_2892_FULL_RAM_SIZE)
        return PR_U86_2892_FULL_ARGUMENT;

    push16(ram, cpu, cpu->bp);                                    /* +2892 push bp */
    cpu->bp = cpu->sp;                                            /* +2893 mov bp,sp */
    cpu->sp = sub16(cpu, cpu->sp, 0x000Au);                       /* +2895 sub sp,0xA */
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x2Au);            /* +2898 mov al,0x2A */
    push16(ram, cpu, cpu->ax);                                    /* +289A push ax */
    cpu->di = read16(ram, cpu->ds, 0x5D92u);                      /* +289B les di,[0x5D92] */
    cpu->es = read16(ram, cpu->ds, 0x5D94u);
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) |                    /* +289F mov al,es:[di+0x10E] */
                         ram[physical(cpu->es, (uint16_t)(cpu->di + 0x010Eu))]);
    push16(ram, cpu, cpu->ax);                                    /* +28A4 push ax */
    cpu->di = (uint16_t)(cpu->bp - 0x000Au);                      /* +28A5 lea di,[bp-0xA] */
    push16(ram, cpu, cpu->ss);                                    /* +28A8 push ss */
    push16(ram, cpu, cpu->di);                                    /* +28A9 push di */
    cpu->di = 0x2888u;                                            /* +28AA mov di,0x2888 */
    push16(ram, cpu, cpu->cs);                                    /* +28AD push cs */
    push16(ram, cpu, cpu->di);                                    /* +28AE push di */

    /* +28AF lcall seg:off: the operand words are fetched live from CS:+28B0
     * (offset) and CS:+28B2 (segment) after the pushes above (originally
     * 0x0B0B and 0x0AF8, the latter a loader fixup) */
    source_cs = cpu->cs;
    target_off = read16(ram, source_cs, 0x28B0u);
    target_seg = read16(ram, source_cs, 0x28B2u);
    push16(ram, cpu, source_cs);
    push16(ram, cpu, 0x28B4u);
    cpu->cs = target_seg;
    cpu->ip = target_off;
    if (!external(context, ram, ram_size, cpu, PR_U86_2892_FULL_0B0B)) return PR_U86_2892_FULL_CALL_ABORT;
    if (cpu->cs != source_cs || cpu->ip != 0x28B4u) return PR_U86_2892_FULL_TRANSFER;

    push16(ram, cpu, source_cs);                                  /* +28B4 push cs */
    /* +28B5 call rel16: the displacement is fetched from CS:+28B6 after the push
     * (originally 0xFEAC, giving +2764) and added to the return IP +28B8 */
    target_off = (uint16_t)(0x28B8u + read16(ram, source_cs, 0x28B6u));
    push16(ram, cpu, 0x28B8u);
    cpu->ip = target_off;
    if (!external(context, ram, ram_size, cpu, PR_U86_2892_FULL_2764)) return PR_U86_2892_FULL_CALL_ABORT;
    cpu->ip = pop16(ram, cpu);                                    /* the callee's retf 8 */
    cpu->cs = pop16(ram, cpu);
    cpu->sp = (uint16_t)(cpu->sp + 8u);
    if (cpu->cs != source_cs || cpu->ip != 0x28B8u) return PR_U86_2892_FULL_TRANSFER;

    cpu->sp = cpu->bp;                                            /* +28B8 mov sp,bp */
    cpu->bp = pop16(ram, cpu);                                    /* +28BA pop bp */
    cpu->ip = pop16(ram, cpu);                                    /* +28BB retf */
    cpu->cs = pop16(ram, cpu);
    return PR_U86_2892_FULL_OK;
}
