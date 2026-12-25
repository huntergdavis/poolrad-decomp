/* RES_00BA_290B, START.EXE segment BAh [290Bh,2B5Eh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; comments and names corrected
 * by the coordinator; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(1073)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_NEAR(1037)
DOS16_CALL_FAR(03F1, 0137)
DOS16_CALL_FAR(0709, 0626)

/* Builds and shows the status line. Locals, all in SS: bp-31h is the line, a Pascal
 * string of up to 40 characters; bp-131h and bp-231h are work strings; bp-5 and bp-8
 * are strings of up to two characters; bp-1 and bp-2 are the two numbers shown first.
 * 0AF8:0B0B copies a string, 0AF8:0B98 appends one, 0AF8:0B25 stores with a maximum length. */
static uint16_t fr(cpu *c, int off)
{
    return (uint16_t)(c->bp + off);
}

/* LEA DI, [bp + off]; PUSH SS; PUSH DI: a pointer to the frame local at bp + off. */
static void push_local(machine *m, cpu *c, int off)
{
    c->di = (uint16_t)(c->bp + off);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* MOV DI, text; PUSH CS; PUSH DI: a Pascal string constant in the code segment. */
static void push_text(machine *m, cpu *c, uint16_t text)
{
    c->di = text;
    push16(m, c, c->cs);
    push16(m, c, c->di);
}

/* MOV AL, value; PUSH AX. Only AL changes, so AX is pushed with AH as it stands. */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* MOV AX, value; PUSH AX: a whole word, so both bytes change. */
static void push_word(machine *m, cpu *c, uint16_t value)
{
    c->ax = value;
    push16(m, c, c->ax);
}

/* MOV AL, byte [bp + off]; PUSH AX: push the local's byte. */
static void push_local_byte(machine *m, cpu *c, int off)
{
    set_al(c, rd8(m, c->ss, fr(c, off)));
    push16(m, c, c->ax);
}

/* LES DI, PTR [49d2h]: the record this routine formats. */
static void record(machine *m, cpu *c)
{
    c->di = les(m, c, c->ds, 0x49d2);
}

/* LES DI, PTR [49d6h]: the other record. */
static void other_record(machine *m, cpu *c)
{
    c->di = les(m, c, c->ds, 0x49d6);
}

/* The two numbers come from DS:6AADh and DS:6AAEh; the line starts empty. The FLAGS of
 * SUB SP reach the first call. */
static void open_frame(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x232);
    wr8(m, c->ss, fr(c, -0x31), 0);
    set_al(c, rd8(m, c->ds, 0x6aad));
    wr8(m, c->ss, fr(c, -1), get_al(c));
    set_al(c, rd8(m, c->ds, 0x6aae));
    wr8(m, c->ss, fr(c, -2), get_al(c));
}

/* Above mode 1 the two numbers come from the record instead; modes 3 and 4 add 0Dh or
 * 1Ah to the first. */
static void apply_mode(machine *m, cpu *c)
{
    uint8_t mode = rd8(m, c->ds, 0x49fa);
    cmp8(c, mode, 1);
    if (mode > 1) {
        record(m, c);
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x186)));
        wr8(m, c->ss, fr(c, -1), get_al(c));
        record(m, c);
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x188)));
        wr8(m, c->ss, fr(c, -2), get_al(c));

        mode = rd8(m, c->ds, 0x49fa);      /* each CMP re-reads the mode byte */
        cmp8(c, mode, 3);
        if (mode == 3)
            wr8(m, c->ss, fr(c, -1),
                add8(c, rd8(m, c->ss, fr(c, -1)), 0xd));

        mode = rd8(m, c->ds, 0x49fa);
        cmp8(c, mode, 4);
        if (mode == 4)
            wr8(m, c->ss, fr(c, -1),
                add8(c, rd8(m, c->ss, fr(c, -1)), 0x1a));
    }
}

/* Store the work string as a string of at most two characters. */
static bool store_two(machine *m, cpu *c, int string_off, uint16_t ret_ip)
{
    push_local(m, c, string_off);
    push_word(m, c, 2);
    return call_0AF8_0B25(m, c, ret_ip);
}

/* Store the work string as the line, at most 40 characters. */
static bool store_line(machine *m, cpu *c, uint16_t ret_ip)
{
    push_local(m, c, -0x31);
    push_word(m, c, 0x28);
    return call_0AF8_0B25(m, c, ret_ip);
}

/* Shorter than two characters: "0" (28F2h) goes in front. */
static bool pad_with_zero(machine *m, cpu *c, int string_off, uint16_t ret_copy,
                        uint16_t ret_append, uint16_t ret_store)
{
    push_local(m, c, -0x131);
    push_text(m, c, 0x28f2);
    if (!call_0AF8_0B0B(m, c, ret_copy))
        return false;
    push_local(m, c, string_off);
    if (!call_0AF8_0B98(m, c, ret_append))
        return false;
    return store_two(m, c, string_off, ret_store);
}

/* The word at +192h as two digits in bp-5. Byte 0 of a Pascal string is its length. */
static bool two_digits_of_word(machine *m, cpu *c)
{
    push_local(m, c, -0x131);
    record(m, c);
    push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0x192)));
    if (!call_near_1073(m, c, 0x296A))
        return false;
    if (!store_two(m, c, -5, 0x2978))
        return false;

    uint8_t length = rd8(m, c->ss, fr(c, -5));
    cmp8(c, length, 2);
    if (length < 2)
        return pad_with_zero(m, c, -5, 0x298E, 0x2998, 0x29A6);
    return true;
}

/* Ten times the word at +190h plus the word at +18Eh, as two digits in bp-8. */
static bool two_digits_of_value(machine *m, cpu *c)
{
    push_local(m, c, -0x131);
    record(m, c);
    c->ax = 0xa;
    mul16(c, rd16(m, c->es, (uint16_t)(c->di + 0x190)));
    record(m, c);
    c->ax = add16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0x18e)));
    push16(m, c, c->ax);
    if (!call_near_1073(m, c, 0x29C6))
        return false;
    if (!store_two(m, c, -8, 0x29D4))
        return false;

    uint8_t length = rd8(m, c->ss, fr(c, -8));
    cmp8(c, length, 2);
    if (length < 2)
        return pad_with_zero(m, c, -8, 0x29EA, 0x29F4, 0x2A02);
    return true;
}

/* While the word at +1F6h is 0, the line starts with both numbers: "a,b ". */
static bool start_with_numbers(machine *m, cpu *c)
{
    record(m, c);
    uint16_t hidden = rd16(m, c->es, (uint16_t)(c->di + 0x1f6));
    cmp16(c, hidden, 0);
    if (hidden == 0) {
        push_local(m, c, -0x131);
        push_local_byte(m, c, -1);
        if (!call_near_1037(m, c, 0x2A1C))
            return false;
        push_text(m, c, 0x28f4);
        if (!call_0AF8_0B98(m, c, 0x2A26))
            return false;
        push_local(m, c, -0x231);
        push_local_byte(m, c, -2);
        if (!call_near_1037(m, c, 0x2A34))
            return false;
        if (!call_0AF8_0B98(m, c, 0x2A39))
            return false;
        push_text(m, c, 0x28f6);
        if (!call_0AF8_0B98(m, c, 0x2A43))
            return false;
        return store_line(m, c, 0x2A51);
    }
    return true;
}

/* Copy the line to the work string. */
static bool copy_line(machine *m, cpu *c, uint16_t ret_ip)
{
    push_local(m, c, -0x131);
    push_local(m, c, -0x31);
    return call_0AF8_0B0B(m, c, ret_ip);
}

/* Append string number DS:6AAFh of a table of 3-byte strings at DS:25A8h, and " ". */
static bool append_table_text(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ds, 0x6aaf));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));      /* XOR AH,AH clears AH */
    c->di = c->ax;
    c->si = c->di;
    c->di = shl16(c, c->di, 1);
    c->di = add16(c, c->di, c->si);
    c->di = add16(c, c->di, 0x25a8);
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_0AF8_0B98(m, c, 0x2A79))
        return false;
    push_text(m, c, 0x28f6);
    if (!call_0AF8_0B98(m, c, 0x2A83))
        return false;
    return store_line(m, c, 0x2A91);
}

/* Append bp-5, ":" and bp-8. */
static bool append_digits(machine *m, cpu *c)
{
    if (!copy_line(m, c, 0x2AA1))
        return false;
    push_local(m, c, -5);
    if (!call_0AF8_0B98(m, c, 0x2AAB))
        return false;
    push_text(m, c, 0x28f8);
    if (!call_0AF8_0B98(m, c, 0x2AB5))
        return false;
    push_local(m, c, -8);
    if (!call_0AF8_0B98(m, c, 0x2ABF))
        return false;
    return store_line(m, c, 0x2ACD);
}

/* Mode 2 appends " camping"; otherwise bit 0 of the word at +594h of the other record
 * appends " search". */
static bool append_state(machine *m, cpu *c)
{
    uint8_t mode = rd8(m, c->ds, 0x49f3);
    cmp8(c, mode, 2);
    if (mode == 2) {
        if (!copy_line(m, c, 0x2AE4))
            return false;
        push_text(m, c, 0x28fa);
        if (!call_0AF8_0B98(m, c, 0x2AEE))
            return false;
        return store_line(m, c, 0x2AFC);
    }

    other_record(m, c);
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x594));
    c->ax = and16(c, c->ax, 1);        /* the flag bit, kept in AX */
    c->ax = or16(c, c->ax, c->ax);     /* OR AX,AX leaves CF clear, so the jump is just "AX is zero" */
    bool flag_set = c->ax != 0;
    if (flag_set) {
        if (!copy_line(m, c, 0x2B1E))
            return false;
        push_text(m, c, 0x2903);
        if (!call_0AF8_0B98(m, c, 0x2B28))
            return false;
        return store_line(m, c, 0x2B36);
    }
    return true;
}

/* Clear a rectangle with 03F1:0137 and show the line with 0709:0626. */
static bool show_line(machine *m, cpu *c)
{
    push_al(m, c, 0x11);
    push_al(m, c, 0xf);
    push_al(m, c, 0x26);
    push_al(m, c, 0xf);
    if (!call_03F1_0137(m, c, 0x2B47))
        return false;
    push_al(m, c, 0x11);
    push_al(m, c, 0xf);
    push_al(m, c, 0xa);
    push_local(m, c, -0x31);
    return call_0709_0626(m, c, 0x2B5A);
}

static void res_00ba_290b(machine *m, cpu *c)
{
    open_frame(m, c);
    apply_mode(m, c);
    if (!two_digits_of_word(m, c))
        return;
    if (!two_digits_of_value(m, c))
        return;
    if (!start_with_numbers(m, c))
        return;
    if (!copy_line(m, c, 0x2A61))
        return;
    if (!append_table_text(m, c))
        return;
    if (!append_digits(m, c))
        return;
    if (!append_state(m, c))
        return;
    if (!show_line(m, c))
        return;

    /* MOV SP,BP; POP BP; RETF. */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_res_00ba_290b, 0x290Bu, res_00ba_290b)
