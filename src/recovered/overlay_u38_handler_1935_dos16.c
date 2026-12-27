/* OVL_0038_1935 (slot 77): follow the character argument to a second record.
 * If its unsigned byte +10h is below 13h, append one effect to each record,
 * dispatch 3Ah and display a message. Return drops the far pointer and
 * three unused words. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(03E0, 006B)
DOS16_CALL_FAR(00B0, 0052)
DOS16_CALL_FAR(00B0, 0025)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)

#define effect_list_append call_00B0_0052
#define effect_dispatch call_00B0_0025
#define str_load call_0AF8_0B0B

enum {
    ARG_RECORD = 0x0C,
    FIELD_108 = 0x108, /* UNKNOWN: FIELD_108 - far pointer to the object holding the second pointer. */
    FIELD_0A = 0x0A,   /* UNKNOWN: FIELD_0A - offset word copied to the scratch pointer. */
    FIELD_0C = 0x0C,   /* UNKNOWN: FIELD_0C - segment word copied to the scratch pointer. */
    SCRATCH_OFF = 0x6826,
    SCRATCH_SEG = 0x6828,
    FIELD_10 = 0x10, /* UNKNOWN: FIELD_10 - unsigned byte at the scratch pointer; 13h or more skips both appends. */
    RECORD_EFFECT = 0x4A,
    SCRATCH_EFFECT = 0x3A,
    LOC_MESSAGE = -0x0D,
    CS_MESSAGE = 0x1928
};

static void push_fixed_payload(machine *m, cpu *c, uint8_t key)
{
    push_byte_arg(m, c, key);
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    PUSH_BYTE_ARGS(m, c, 0xFF, 0);
}

static bool append_record_effect(machine *m, cpu *c)
{
    push_frame_far_pointer(m, c, ARG_RECORD);
    push_byte_arg(m, c, RECORD_EFFECT);
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);

    /* Leave the first four words in place while obtaining the next argument. */
    push_ds_pointer_6826(m, c);
    /* UNKNOWN: call_03E0_006B - takes the scratch pointer; AX is pushed whole for the append. */
    if (!call_03E0_006B(m, c, 0x1976))
        return false;
    push16(m, c, c->ax);
    push_byte_arg(m, c, 1);
    return effect_list_append(m, c, 0x197F);
}

static bool append_and_dispatch_scratch_effect(machine *m, cpu *c)
{
    push_ds_pointer_6826(m, c);
    push_fixed_payload(m, c, SCRATCH_EFFECT);
    if (!effect_list_append(m, c, 0x1998))
        return false;

    push_byte_arg(m, c, SCRATCH_EFFECT);
    push_ds_pointer_6826(m, c);
    PUSH_NIL_POINTER(m, c);
    push_byte_arg(m, c, 0);
    return effect_dispatch(m, c, 0x19B1);
}

/* The caller has already pushed the record pointer. */
static bool display_message(machine *m, cpu *c, uint16_t copy_ip, uint16_t display_ip)
{
    if (!dos16_call_copy_cs_literal_to_frame(m, c, frame_address(c, LOC_MESSAGE),
                                              CS_MESSAGE, copy_ip, str_load))
        return false;
    PUSH_BYTE_ARGS(m, c, 0x0A, 1);
    /* 00BA:16EC displays the string (U38_HANDLER_1935.md).
     * This caller passes the record pointer, string address, 0Ah and 1; no result tested. */
    return call_00BA_16EC(m, c, display_ip);
}

static void ovl_0038_1935(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x0E);
    /* Follow record+108h and publish the far pointer at the second object's +0Ah. */
    c->di = les(m, c, c->ss, frame_address(c, ARG_RECORD));
    dos16_les_di_read_ax_dx(m, c, c->es, (uint16_t)(c->di + FIELD_108), FIELD_0A, FIELD_0C);
    wr16(m, c->ds, SCRATCH_OFF, c->ax);
    wr16(m, c->ds, SCRATCH_SEG, c->dx);

    c->di = les(m, c, c->ds, SCRATCH_OFF);
    uint8_t byte_10 = rd8(m, c->es, (uint16_t)(c->di + FIELD_10));
    cmp8(c, byte_10, 0x13);
    if (byte_10 < 0x13) {
        if (!append_record_effect(m, c))
            return;
        if (!append_and_dispatch_scratch_effect(m, c))
            return;

        push_ds_pointer_6826(m, c);
        if (!display_message(m, c, 0x19C8, 0x19D3))
            return;
    }
    LEAVE_FRAME(m, c, 0x0A);
}

DOS16_HANDLER(pr_ovl_0038_1935, 0x1935u, ovl_0038_1935)
