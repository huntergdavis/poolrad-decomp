/* OVL_0031_0675: test a step for a far object using two byte inputs.
 * Clear the far output byte, setting it to 1 if the returned table index
 * is zero. AL returns the step decision after the index and threshold tests. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(03E0, 0070)
DOS16_CALL_FAR(00BA, 2199)

enum {
    ARG_ZERO_INDEX_OUT = 6,
    PR_BASE_DIRECTION = 0xA,  /* Resolved: PR_BASE_DIRECTION - byte added to the table value before division by 8. */
    PR_TRY_INDEX = 0xC,  /* Resolved: PR_TRY_INDEX - byte offset added to five times the linked byte at +15. */
    ARG_OBJECT = 0xE,
    STEP_ALLOWED = -1,
    EFFECT_CURSOR = -5,
    TABLE_ADDEND = -6,
    REMAINDER = -7,
    LOCAL_8 = -8,  /* UNKNOWN: LOCAL_8 - output byte of +0CB9; nonzero blocks the step. */
    TABLE_INDEX = -9,
    THRESHOLD = -0xA,

    PR_COMBATANT_RUNTIME_LINK = 0x108,  /* Resolved: PR_COMBATANT_RUNTIME_LINK - Combatant runtime far pointer supplying the step-gate inputs. */
    PR_MOVEMENT_DIRECTION_ROW = 0x15,    /* Resolved: PR_MOVEMENT_DIRECTION_ROW - Combat-step direction-offset table row selector in the linked movement object. */
    FIELD_6 = 6,        /* UNKNOWN: FIELD_6 - unsigned byte tested against the base and scaled thresholds. */
    DS_02AE = 0x02AE,   /* UNKNOWN: DS_02AE - table of byte addends with row stride 5. */
    PR_CLASS_WEIGHTS = 0x2744,   /* Resolved: PR_CLASS_WEIGHTS - base threshold byte at four times the returned index. */
};

static uint8_t linked_byte(machine *m, cpu *c, uint16_t field)
{
    c->di = les(m, c, c->ss, frame_address(c, ARG_OBJECT));
    c->di = les(m, c, c->es, (uint16_t)(c->di + PR_COMBATANT_RUNTIME_LINK));
    return rd8(m, c->es, (uint16_t)(c->di + field));
}

static void compute_remainder(machine *m, cpu *c)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, PR_TRY_INDEX));
    c->dx = c->ax;
    dos16_zero_extend_byte_ax(c, linked_byte(m, c, PR_MOVEMENT_DIRECTION_ROW));
    c->di = c->ax;
    c->si = c->di;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    c->di = add16(c, c->di, c->si);
    c->di = add16(c, c->di, c->dx);
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_02AE)));
    frame_store8(m, c, TABLE_ADDEND, get_al(c));

    /* Both bytes are zero-extended; the signed division of their sum by 8 fits. */
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, TABLE_ADDEND));
    c->dx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, PR_BASE_DIRECTION));
    c->ax = add16(c, c->ax, c->dx);
    cwd(c);
    c->cx = 8;
    idiv16(c, c->cx);
    uint16_t quotient = c->ax;
    c->ax = c->dx;
    c->dx = quotient;
    frame_store8(m, c, REMAINDER, get_al(c));
}

static uint8_t base_threshold(machine *m, cpu *c)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, TABLE_INDEX));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    return rd8(m, c->ds, (uint16_t)(c->di + PR_CLASS_WEIGHTS));
}

static void scale_threshold(machine *m, cpu *c)
{
    frame_store8(m, c, THRESHOLD, 2);
    uint8_t remainder = frame_byte(m, c, REMAINDER);
    set_al(c, remainder);
    set_al(c, shr8(c, get_al(c), 1));
    if (remainder & 1)
        frame_store8(m, c, THRESHOLD, 3);

    /* Fetch the base again and replace the multiplier with the product's low byte. */
    dos16_zero_extend_byte_ax(c, base_threshold(m, c));
    c->dx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, THRESHOLD));
    mul16(c, c->dx);
    frame_store8(m, c, THRESHOLD, get_al(c));
}

static bool effect_list_find(machine *m, cpu *c, uint8_t key, uint16_t return_ip)
{
    push_frame_far_pointer(m, c, ARG_OBJECT);
    push_byte_arg(m, c, key);
    dos16_push_ss_di_offset(m, c, frame_address(c, EFFECT_CURSOR));
    return call_00BA_2199(m, c, return_ip);
}

static bool keep_scaled_threshold(machine *m, cpu *c)
{
    uint8_t index = frame_byte(m, c, TABLE_INDEX);
    cmp8(c, index, 0x1E);
    if (index != 0x1E)
        return true;

    /* Only index 1E needs an effect. Stop on the first hit or refusal. */
    if (!effect_list_find(m, c, 0x20, 0x075D))
        return false;
    if (test_al(m, c))
        return true;
    if (!effect_list_find(m, c, 0x1E, 0x0774))
        return false;
    if (test_al(m, c))
        return true;
    if (!effect_list_find(m, c, 0x6F, 0x078B))
        return false;
    if (test_al(m, c))
        return true;
    if (!effect_list_find(m, c, 0x7D, 0x07A2))
        return false;
    return test_al(m, c) != 0;
}

static bool check_threshold(machine *m, cpu *c)
{
    uint8_t index = frame_byte(m, c, TABLE_INDEX);
    cmp8(c, index, 0);
    if (index == 0) {
        c->di = les(m, c, c->ss, frame_address(c, ARG_ZERO_INDEX_OUT));
        wr8(m, c->es, c->di, 1);
        return true;
    }
    uint8_t other_output = frame_byte(m, c, LOCAL_8);
    cmp8(c, other_output, 0);
    if (other_output != 0)
        return true;

    set_al(c, base_threshold(m, c));
    uint8_t limit = linked_byte(m, c, FIELD_6);
    cmp8(c, get_al(c), limit);
    if (get_al(c) >= limit)
        return true;

    scale_threshold(m, c);
    bool keep = keep_scaled_threshold(m, c);
    if (m->status != PR_DOS16_OK)
        return false;
    if (!keep) {
        /* With no effect, the replacement threshold wraps to zero for FF. */
        dos16_zero_extend_byte_ax(c, linked_byte(m, c, FIELD_6));
        c->ax = inc16(c, c->ax);
        frame_store8(m, c, THRESHOLD, get_al(c));
    }

    set_al(c, linked_byte(m, c, FIELD_6));
    uint8_t threshold = frame_byte(m, c, THRESHOLD);
    cmp8(c, get_al(c), threshold);
    if (get_al(c) >= threshold)
        frame_store8(m, c, STEP_ALLOWED, 1);
    return true;
}

static void ovl_0031_0675(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0xA);
    c->di = les(m, c, c->ss, frame_address(c, ARG_ZERO_INDEX_OUT));
    wr8(m, c->es, c->di, 0);
    frame_store8(m, c, STEP_ALLOWED, 0);
    compute_remainder(m, c);

    push_frame_far_pointer(m, c, ARG_OBJECT);
    push_byte_arg(m, c, frame_byte(m, c, REMAINDER));
    dos16_push_ss_di_offset(m, c, frame_address(c, LOCAL_8));
    dos16_push_ss_di_offset(m, c, frame_address(c, TABLE_INDEX));
    /* Resolved: scan_slot_shape_for_cell_class_and_other_occupant - takes object, remainder and two byte addresses; tests use both outputs. */
    if (!call_03E0_0070(m, c, 0x06DF) || !check_threshold(m, c))
        return;
    set_al(c, frame_byte(m, c, STEP_ALLOWED));
    LEAVE_FRAME(m, c, 0xC);
}

DOS16_HANDLER(pr_test_combat_step_against_scan_and_scaled_threshold, 0x0675u, ovl_0031_0675)
