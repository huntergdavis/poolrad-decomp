/* SUPERSEDED for OVL_0038_1AAA by src/game/spells/dispatch_effect_variants_to_matching_party_records.c; kept for its own tests and audits. */ /* GAME.OVR U38: readable translation of [1AAA,1B91).
 *
 * Walks the global record list at DS:5D96 through the live +104h link.  For
 * every marked record (+10Dh nonzero) it asks resident 00BA:23B7 about the
 * caller's record and, when the answer equals the record's +10Eh byte, rolls
 * through U9E entry 7 and, for kinds 0..3 (key 34h, literal +1A7F) or 4..5
 * (key 2, literal +1A96), loads the literal into a stack temporary and hands
 * it to U9E entry 20.  StrLoad pops only the literal pointer, so the record
 * pointer, six byte words and the temporary's pointer are entry 20's
 * 20 argument bytes.  MOV SP,BP at the end discards nothing the callees left. */
#include "poolrad/recovered/overlay_u38_handler_1aaa.h"
#include "overlay_u38_batch1_internal.h"

#define LIST_HEAD 0x5D96u
#define REC_LINK 0x104u
#define REC_MARK 0x10Du
#define REC_MATCH 0x10Eu
#define REC_KIND 0x73u

static pr_u38_1aaa_status call_host(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_1aaa_call call, void *context, pr_u38_1aaa_target target,
    uint16_t segment_fixup, uint16_t return_ip)
{
    uint16_t caller_cs = cpu->cs;
    u38b1_enter_far(ram, cpu, segment_fixup, (uint16_t)target, return_ip);
    if (!call(context, target, ram, ram_size, cpu))
        return PR_U38_1AAA_CALL_ABORT;
    if (cpu->cs != caller_cs || cpu->ip != return_ip)
        return PR_U38_1AAA_TRANSFER;
    return PR_U38_1AAA_OK;
}

static void push_al(uint8_t *ram, pr_u38_101d_cpu *cpu, uint8_t al)
{
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | al);
    u38b1_push16(ram, cpu, cpu->ax);
}

static uint16_t local16(const uint8_t *ram, const pr_u38_101d_cpu *cpu, uint16_t neg)
{
    return u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp - neg));
}

/* LES DI,[bp-4]: the current record. */
static void load_record(const uint8_t *ram, pr_u38_101d_cpu *cpu)
{
    cpu->di = local16(ram, cpu, 4u);
    cpu->es = local16(ram, cpu, 2u);
}

/* Shared tail of both notification arms (+1B11 / +1B48). */
static pr_u38_1aaa_status notify(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_1aaa_call call, void *context, uint8_t key, uint8_t temp_neg,
    uint16_t literal, uint16_t strload_fixup, uint16_t notify_fixup)
{
    pr_u38_1aaa_status status;

    u38b1_push16(ram, cpu, local16(ram, cpu, 2u));
    u38b1_push16(ram, cpu, local16(ram, cpu, 4u));
    push_al(ram, cpu, key);
    cpu->ax = u38b1_logic(cpu, 0u, 16u);           /* XOR AX,AX */
    u38b1_push16(ram, cpu, cpu->ax);
    push_al(ram, cpu, 0x0Cu);
    push_al(ram, cpu, 0x00u);
    push_al(ram, cpu, 0x01u);
    push_al(ram, cpu, u38b1_read8(ram, cpu->ss, (uint16_t)(cpu->bp - 5u)));

    cpu->di = (uint16_t)(cpu->bp - temp_neg);      /* LEA DI,[bp-temp] */
    u38b1_push16(ram, cpu, cpu->ss);
    u38b1_push16(ram, cpu, cpu->di);
    cpu->di = literal;
    u38b1_push16(ram, cpu, cpu->cs);
    u38b1_push16(ram, cpu, cpu->di);
    status = call_host(ram, ram_size, cpu, call, context,
                       PR_U38_1AAA_STRLOAD_0B0B, strload_fixup,
                       (uint16_t)(strload_fixup + 2u));
    if (status != PR_U38_1AAA_OK) return status;
    return call_host(ram, ram_size, cpu, call, context,
                     PR_U38_1AAA_NOTIFY_0084, notify_fixup,
                     (uint16_t)(notify_fixup + 2u));
}

pr_u38_1aaa_status pr_u38_handler_1aaa(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_1aaa_call call, void *context)
{
    pr_u38_1aaa_status status;
    uint16_t off;
    uint16_t seg;
    uint8_t kind;

    if (!ram || !cpu || !call || ram_size < PR_U38_101D_RAM_SIZE ||
        cpu->ip != 0x1AAAu)
        return PR_U38_1AAA_ARGUMENT;

    /* +1AAA: PUSH BP; MOV BP,SP; SUB SP,1Ch. */
    u38b1_push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = u38b1_sub(cpu, cpu->sp, 0x001Cu, 16u);

    /* +1AB0: [bp-4]:[bp-2] = list head DS:5D96. */
    cpu->ax = u38b1_read16(ram, cpu->ds, LIST_HEAD);
    cpu->dx = u38b1_read16(ram, cpu->ds, (uint16_t)(LIST_HEAD + 2u));
    u38b1_write16(ram, cpu->ss, (uint16_t)(cpu->bp - 4u), cpu->ax);
    u38b1_write16(ram, cpu->ss, (uint16_t)(cpu->bp - 2u), cpu->dx);

    for (;;) {
        /* +1ABD: stop at a nil record pointer. */
        off = local16(ram, cpu, 4u);
        seg = local16(ram, cpu, 2u);
        cpu->ax = u38b1_logic(cpu, (uint16_t)(off | seg), 16u);
        if (cpu->ax == 0u)
            break;

        /* +1AC8: only marked records are examined. */
        load_record(ram, cpu);
        (void)u38b1_sub(cpu, u38b1_read8(ram, cpu->es, (uint16_t)(cpu->di + REC_MARK)),
                        0u, 8u);
        if (u38b1_read8(ram, cpu->es, (uint16_t)(cpu->di + REC_MARK)) == 0u)
            goto next;

        /* +1AD6: AL = 00BA:23B7(caller's record at [bp+0Ch]). */
        u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Eu)));
        u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Cu)));
        status = call_host(ram, ram_size, cpu, call, context,
                           PR_U38_1AAA_ZERO_TEST_23B7, 0x1ADFu, 0x1AE1u);
        if (status != PR_U38_1AAA_OK) return status;

        /* +1AE1: the answer must equal the record's +10Eh byte. */
        load_record(ram, cpu);
        (void)u38b1_sub(cpu, (uint8_t)cpu->ax,
                        u38b1_read8(ram, cpu->es, (uint16_t)(cpu->di + REC_MATCH)), 8u);
        if ((uint8_t)cpu->ax != u38b1_read8(ram, cpu->es, (uint16_t)(cpu->di + REC_MATCH)))
            goto next;

        /* +1AEE: [bp-5] = U9E entry 7(record, 4, 0). */
        u38b1_push16(ram, cpu, local16(ram, cpu, 2u));
        u38b1_push16(ram, cpu, local16(ram, cpu, 4u));
        push_al(ram, cpu, 0x04u);
        push_al(ram, cpu, 0x00u);
        status = call_host(ram, ram_size, cpu, call, context,
                           PR_U38_1AAA_ROLL_0043, 0x1AFDu, 0x1AFFu);
        if (status != PR_U38_1AAA_OK) return status;
        u38b1_write8(ram, cpu->ss, (uint16_t)(cpu->bp - 5u), (uint8_t)cpu->ax);

        /* +1B02: dispatch on the signed kind byte +73h. */
        load_record(ram, cpu);
        kind = u38b1_read8(ram, cpu->es, (uint16_t)(cpu->di + REC_KIND));
        cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | kind);
        (void)u38b1_sub(cpu, kind, 0x00u, 8u);
        if ((int8_t)kind >= 0) {
            (void)u38b1_sub(cpu, kind, 0x03u, 8u);
            if ((int8_t)kind <= 3) {
                status = notify(ram, ram_size, cpu, call, context, 0x34u, 0x1Cu,
                                0x1A7Fu, 0x1B37u, 0x1B3Cu);
                if (status != PR_U38_1AAA_OK) return status;
                goto next;
            }
        }
        /* +1B40: kinds 4 and 5. */
        (void)u38b1_sub(cpu, kind, 0x04u, 8u);
        if (kind != 4u) {
            (void)u38b1_sub(cpu, kind, 0x05u, 8u);
            if (kind != 5u)
                goto next;
        }
        status = notify(ram, ram_size, cpu, call, context, 0x02u, 0x19u,
                        0x1A96u, 0x1B6Eu, 0x1B73u);
        if (status != PR_U38_1AAA_OK) return status;

next:
        /* +1B75: follow the live +104h link. */
        load_record(ram, cpu);
        cpu->ax = u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + REC_LINK));
        cpu->dx = u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + REC_LINK + 2u));
        u38b1_write16(ram, cpu->ss, (uint16_t)(cpu->bp - 4u), cpu->ax);
        u38b1_write16(ram, cpu->ss, (uint16_t)(cpu->bp - 2u), cpu->dx);
    }

    /* +1B8B: MOV SP,BP; POP BP; RETF 0Ah. */
    cpu->sp = cpu->bp;
    cpu->bp = u38b1_pop16(ram, cpu);
    cpu->ip = u38b1_pop16(ram, cpu);
    cpu->cs = u38b1_pop16(ram, cpu);
    cpu->sp = (uint16_t)(cpu->sp + 10u);
    return PR_U38_1AAA_OK;
}
