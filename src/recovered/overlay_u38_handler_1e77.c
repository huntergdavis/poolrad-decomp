/* SUPERSEDED for OVL_0038_1E77 by src/game/spells/gaze_driven_charm_effect_application.c; kept for its own tests and audits. */ /* GAME.OVR U38: readable translation of [1E77,2002).
 *
 * Publishes the target (the far pointer at +0Ah of the caller record's +108h
 * node) in DS:6826 and keeps the low bytes of its two U3C6 getters in
 * [bp-7]/[bp-8].  U5E entry 8 must accept (caller, target), and U3C2 entry 5
 * must accept the line from the caller's getter values with the cells
 * [bp-7], [bp-8], [bp-2] and the map pointer DS:6716 (arguments are listed
 * in push order).  On success it shows the
 * literal at +1E63 for the caller, runs the caller-first comparison through
 * resident 1A29, sets DS:681B to 0Ah, rolls through U9E entry 7 and passes
 * the roll, the literal at +1E6C and the amount (signed caller byte +10Eh
 * times 128 plus 12) to U9E entry 20.  When resident 2199 finds key 0Bh for
 * the target, the far value it stored at [bp-6] goes to U9E entry 1 (0Bh).
 *
 * StrLoad pops only the literal pointer, so each temporary's pointer stays on
 * the stack as an argument of the next call (16EC, or U9E entry 20). */
#include "poolrad/recovered/overlay_u38_handler_1e77.h"
#include "overlay_u38_batch1_internal.h"

#define TARGET_PTR 0x6826u
#define MAP_PTR 0x6716u
#define EFFECT_KIND 0x681Bu

typedef struct {
    uint8_t *ram;
    size_t ram_size;
    pr_u38_101d_cpu *cpu;
    pr_u38_1e77_call call;
    void *context;
} host;

static pr_u38_1e77_status call_far(const host *h, pr_u38_1e77_target target,
                                   uint16_t segment_fixup)
{
    pr_u38_101d_cpu *cpu = h->cpu;
    uint16_t caller_cs = cpu->cs;
    uint16_t return_ip = (uint16_t)(segment_fixup + 2u);
    u38b1_enter_far(h->ram, cpu, segment_fixup, (uint16_t)target, return_ip);
    if (!h->call(h->context, target, h->ram, h->ram_size, cpu))
        return PR_U38_1E77_CALL_ABORT;
    if (cpu->cs != caller_cs || cpu->ip != return_ip)
        return PR_U38_1E77_TRANSFER;
    return PR_U38_1E77_OK;
}

static void push_al(const host *h, uint8_t al)
{
    h->cpu->ax = (uint16_t)((h->cpu->ax & 0xFF00u) | al);
    u38b1_push16(h->ram, h->cpu, h->cpu->ax);
}

static uint16_t frame16(const host *h, uint16_t offset)
{
    return u38b1_read16(h->ram, h->cpu->ss, (uint16_t)(h->cpu->bp + offset));
}

/* PUSH [bp+0Eh]; PUSH [bp+0Ch]: the caller's record. */
static void push_record(const host *h)
{
    u38b1_push16(h->ram, h->cpu, frame16(h, 0x0Eu));
    u38b1_push16(h->ram, h->cpu, frame16(h, 0x0Cu));
}

/* PUSH [6828h]; PUSH [6826h]: the published target, re-read from memory. */
static void push_target(const host *h)
{
    pr_u38_101d_cpu *cpu = h->cpu;
    u38b1_push16(h->ram, cpu, u38b1_read16(h->ram, cpu->ds, (uint16_t)(TARGET_PTR + 2u)));
    u38b1_push16(h->ram, cpu, u38b1_read16(h->ram, cpu->ds, TARGET_PTR));
}

/* LEA DI,[bp-neg]; PUSH SS; PUSH DI. */
static void push_local_ptr(const host *h, uint16_t neg)
{
    pr_u38_101d_cpu *cpu = h->cpu;
    cpu->di = (uint16_t)(cpu->bp - neg);
    u38b1_push16(h->ram, cpu, cpu->ss);
    u38b1_push16(h->ram, cpu, cpu->di);
}

/* Temporary pointer, then MOV DI,literal; PUSH CS; PUSH DI; CALL StrLoad. */
static pr_u38_1e77_status load_literal(const host *h, uint16_t temp_neg,
                                       uint16_t literal, uint16_t fixup)
{
    pr_u38_101d_cpu *cpu = h->cpu;
    push_local_ptr(h, temp_neg);
    cpu->di = literal;
    u38b1_push16(h->ram, cpu, cpu->cs);
    u38b1_push16(h->ram, cpu, cpu->di);
    return call_far(h, PR_U38_1E77_STRLOAD_0B0B, fixup);
}

/* Push one getter value (AX of U3C6 :005C or :0061 on an actor). */
static pr_u38_1e77_status push_getter(const host *h, int of_target,
                                      pr_u38_1e77_target getter, uint16_t fixup)
{
    pr_u38_1e77_status status;
    if (of_target) push_target(h); else push_record(h);
    status = call_far(h, getter, fixup);
    if (status != PR_U38_1E77_OK) return status;
    u38b1_push16(h->ram, h->cpu, h->cpu->ax);
    return PR_U38_1E77_OK;
}

/* LES DI,[bp+0Ch]: the caller's record. */
static void load_record(const host *h)
{
    h->cpu->di = frame16(h, 0x0Cu);
    h->cpu->es = frame16(h, 0x0Eu);
}

pr_u38_1e77_status pr_u38_handler_1e77(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_1e77_call call, void *context)
{
    host h;
    pr_u38_1e77_status status;
    uint16_t off;
    uint16_t seg;

    if (!ram || !cpu || !call || ram_size < PR_U38_101D_RAM_SIZE ||
        cpu->ip != 0x1E77u)
        return PR_U38_1E77_ARGUMENT;
    h.ram = ram;
    h.ram_size = ram_size;
    h.cpu = cpu;
    h.call = call;
    h.context = context;

    /* +1E77: PUSH BP; MOV BP,SP; SUB SP,14h. */
    u38b1_push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = u38b1_sub(cpu, cpu->sp, 0x0014u, 16u);

    /* +1E7D: DS:6826 = (record->+108h node)->+0Ah far pointer. */
    load_record(&h);
    off = u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + 0x108u));
    seg = u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + 0x10Au));
    cpu->di = off;
    cpu->es = seg;
    cpu->ax = u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + 0x0Au));
    cpu->dx = u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + 0x0Cu));
    u38b1_write16(ram, cpu->ds, TARGET_PTR, cpu->ax);
    u38b1_write16(ram, cpu->ds, (uint16_t)(TARGET_PTR + 2u), cpu->dx);

    /* +1E94: [bp-7] = target.005C, [bp-8] = target.0061 (low bytes). */
    push_target(&h);
    status = call_far(&h, PR_U38_1E77_GETTER_005C, 0x1E9Fu);
    if (status != PR_U38_1E77_OK) return status;
    u38b1_write8(ram, cpu->ss, (uint16_t)(cpu->bp - 7u), (uint8_t)cpu->ax);
    push_target(&h);
    status = call_far(&h, PR_U38_1E77_GETTER_0061, 0x1EAFu);
    if (status != PR_U38_1E77_OK) return status;
    u38b1_write8(ram, cpu->ss, (uint16_t)(cpu->bp - 8u), (uint8_t)cpu->ax);

    /* +1EB4: gate 1, U5E entry 8(record, target). */
    push_record(&h);
    push_target(&h);
    status = call_far(&h, PR_U38_1E77_GATE_0048, 0x1EC5u);
    if (status != PR_U38_1E77_OK) return status;
    (void)u38b1_logic(cpu, (uint8_t)cpu->ax, 8u);           /* OR AL,AL */
    if ((uint8_t)cpu->ax == 0u)
        goto done;

    /* +1ECE: gate 2, U3C2 entry 5(rec.005C, rec.0061, &[bp-7], &[bp-8],
     * &[bp-2], map pointer DS:6716). */
    status = push_getter(&h, 0, PR_U38_1E77_GETTER_005C, 0x1ED7u);
    if (status != PR_U38_1E77_OK) return status;
    status = push_getter(&h, 0, PR_U38_1E77_GETTER_0061, 0x1EE3u);
    if (status != PR_U38_1E77_OK) return status;
    push_local_ptr(&h, 7u);
    push_local_ptr(&h, 8u);
    push_local_ptr(&h, 2u);
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ds, (uint16_t)(MAP_PTR + 2u)));
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ds, MAP_PTR));
    status = call_far(&h, PR_U38_1E77_LINE_0039, 0x1F00u);
    if (status != PR_U38_1E77_OK) return status;
    (void)u38b1_logic(cpu, (uint8_t)cpu->ax, 8u);           /* OR AL,AL */
    if ((uint8_t)cpu->ax == 0u)
        goto done;

    /* +1F09: 16EC(record, literal +1E63, 0Ah, 0); 19DE(12h). */
    push_record(&h);
    status = load_literal(&h, 0x11u, 0x1E63u, 0x1F1Cu);
    if (status != PR_U38_1E77_OK) return status;
    push_al(&h, 0x0Au);
    push_al(&h, 0x00u);
    status = call_far(&h, PR_U38_1E77_DISPLAY_16EC, 0x1F27u);
    if (status != PR_U38_1E77_OK) return status;
    push_al(&h, 0x12u);
    status = call_far(&h, PR_U38_1E77_RES_19DE, 0x1F2Fu);
    if (status != PR_U38_1E77_OK) return status;

    /* +1F31: 1A29(rec.005C, rec.0061, target.005C, target.0061, 4, 2Dh). */
    status = push_getter(&h, 0, PR_U38_1E77_GETTER_005C, 0x1F3Au);
    if (status != PR_U38_1E77_OK) return status;
    status = push_getter(&h, 0, PR_U38_1E77_GETTER_0061, 0x1F46u);
    if (status != PR_U38_1E77_OK) return status;
    status = push_getter(&h, 1, PR_U38_1E77_GETTER_005C, 0x1F54u);
    if (status != PR_U38_1E77_OK) return status;
    status = push_getter(&h, 1, PR_U38_1E77_GETTER_0061, 0x1F62u);
    if (status != PR_U38_1E77_OK) return status;
    push_al(&h, 0x04u);
    push_al(&h, 0x2Du);
    status = call_far(&h, PR_U38_1E77_COMPARE_1A29, 0x1F6Eu);
    if (status != PR_U38_1E77_OK) return status;

    /* +1F70: effect kind 0Ah, then the entry 20 frame: target, 0Bh, 0,
     * amount = (signed record byte +10Eh) * 128 + 12, 1, 1. */
    u38b1_write8(ram, cpu->ds, EFFECT_KIND, 0x0Au);
    push_target(&h);
    push_al(&h, 0x0Bu);
    cpu->ax = u38b1_logic(cpu, 0u, 16u);                     /* XOR AX,AX */
    u38b1_push16(ram, cpu, cpu->ax);
    load_record(&h);
    cpu->ax = (uint16_t)(int16_t)(int8_t)u38b1_read8(ram, cpu->es,
                                                      (uint16_t)(cpu->di + 0x10Eu)); /* CBW */
    cpu->cx = (uint16_t)((cpu->cx & 0xFF00u) | 0x07u);
    cpu->ax = (uint16_t)(cpu->ax << 7);   /* SHL AX,CL: flags overwritten by ADD */
    cpu->ax = u38b1_add(cpu, cpu->ax, 0x000Cu, 16u);
    u38b1_push16(ram, cpu, cpu->ax);
    push_al(&h, 0x01u);
    push_al(&h, 0x01u);

    /* +1F9A: AX = U9E entry 7(target via record->+108h node, 4, FEh). */
    load_record(&h);
    off = u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + 0x108u));
    seg = u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + 0x10Au));
    cpu->di = off;
    cpu->es = seg;
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + 0x0Cu)));
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + 0x0Au)));
    push_al(&h, 0x04u);
    push_al(&h, 0xFEu);
    status = call_far(&h, PR_U38_1E77_ROLL_0043, 0x1FB3u);
    if (status != PR_U38_1E77_OK) return status;

    /* +1FB5: entry 20(..., roll, literal +1E6C in [bp-13h]). */
    u38b1_push16(ram, cpu, cpu->ax);
    status = load_literal(&h, 0x13u, 0x1E6Cu, 0x1FC3u);
    if (status != PR_U38_1E77_OK) return status;
    status = call_far(&h, PR_U38_1E77_NOTIFY_0084, 0x1FC8u);
    if (status != PR_U38_1E77_OK) return status;

    /* +1FCA: AL = 2199(target, 0Bh, &[bp-6]). */
    push_target(&h);
    push_al(&h, 0x0Bu);
    push_local_ptr(&h, 6u);
    status = call_far(&h, PR_U38_1E77_LOOKUP_2199, 0x1FDDu);
    if (status != PR_U38_1E77_OK) return status;
    (void)u38b1_logic(cpu, (uint8_t)cpu->ax, 8u);           /* OR AL,AL */
    if ((uint8_t)cpu->ax == 0u)
        goto done;

    /* +1FE3: U9E entry 1(0Bh, target, [bp-4]:[bp-6], 0). */
    push_al(&h, 0x0Bu);
    push_target(&h);
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp - 4u)));
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp - 6u)));
    push_al(&h, 0x00u);
    status = call_far(&h, PR_U38_1E77_DISPATCH_0025, 0x1FFAu);
    if (status != PR_U38_1E77_OK) return status;

done:
    /* +1FFC: MOV SP,BP; POP BP; RETF 0Ah. */
    cpu->sp = cpu->bp;
    cpu->bp = u38b1_pop16(ram, cpu);
    cpu->ip = u38b1_pop16(ram, cpu);
    cpu->cs = u38b1_pop16(ram, cpu);
    cpu->sp = (uint16_t)(cpu->sp + 10u);
    return PR_U38_1E77_OK;
}
