/* OVL_0077_050D: Display the live member's nonzero unsigned wealth words.
 * No arguments or return value. Start at denomination 6 and row 7;
 * stop after processing index zero. Only printed amounts advance the row. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(03F1, 0137)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_FAR(00BA, 1073)

#define clear_region     call_03F1_0137
#define str_store        call_0AF8_0B25
#define print_string     call_0709_0626
#define format_unsigned_word call_00BA_1073

enum {
    DISPLAY_ROW = -1,
    DENOMINATION = -2,
    LABEL_TEXT = -0x2B,
    AMOUNT_TEXT = -0x12B,
    MEMBER_WEALTH = 0x88,
    DS_DENOMINATION_LABELS = 0x0FFA,
    LABEL_STRIDE = 11,
    LABEL_LIMIT = 40,
    WEALTH_COLOR = 10,
};

static uint16_t read_wealth_amount(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, DENOMINATION));
    cbw(c);
    c->ax = shl16(c, c->ax, 1);
    load_live_member(m, c);
    c->di = add16(c, c->di, c->ax);
    return rd16(m, c->es, (uint16_t)(c->di + MEMBER_WEALTH));
}

/* The caller has already pushed the column. */
static void push_wealth_text(machine *m, cpu *c, int text_slot)
{
    push_byte_arg(m, c, frame_byte(m, c, DISPLAY_ROW));
    push_byte_arg(m, c, WEALTH_COLOR);
    dos16_push_ss_di_offset(m, c, frame_address(c, text_slot));
}

static bool print_wealth_label(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, DENOMINATION));
    cbw(c);
    c->dx = LABEL_STRIDE;
    mul16(c, c->dx);
    c->di = c->ax;
    c->di = add16(c, c->di, DS_DENOMINATION_LABELS);
    push_far_pointer(m, c, c->ds, c->di);
    dos16_push_ss_di_offset(m, c, frame_address(c, LABEL_TEXT));
    push_word_arg(m, c, LABEL_LIMIT);
    if (!str_store(m, c, 0x0565))
        return false;

    /* Right-align the copied Pascal string using its length byte. */
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, LABEL_TEXT));
    c->dx = c->ax;
    c->ax = 20;
    c->ax = sub16(c, c->ax, c->dx);
    push16(m, c, c->ax);
    push_wealth_text(m, c, LABEL_TEXT);
    return print_string(m, c, 0x0583);
}

static bool print_wealth_amount(machine *m, cpu *c)
{
    push_byte_arg(m, c, 21);
    push_wealth_text(m, c, AMOUNT_TEXT);

    /* Reread the member and amount with the print arguments on the stack. */
    push16(m, c, read_wealth_amount(m, c));
    if (!format_unsigned_word(m, c, 0x05A9))
        return false;
    return print_string(m, c, 0x05AE);
}

static void ovl_0077_050d(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x12C);
    PUSH_BYTE_ARGS(m, c, 12, 7, 26, 14);
    if (!clear_region(m, c, 0x0525))
        return;

    frame_store8(m, c, DISPLAY_ROW, 7);
    frame_store8(m, c, DENOMINATION, 6);
    for (;;) {
        uint16_t amount = read_wealth_amount(m, c);
        cmp16(c, amount, 0);
        if (amount != 0) {
            if (!print_wealth_label(m, c) || !print_wealth_amount(m, c))
                return;
            frame_store8(m, c, DISPLAY_ROW, inc8(c, frame_byte(m, c, DISPLAY_ROW)));
        }

        uint8_t index = frame_byte(m, c, DENOMINATION);
        cmp8(c, index, 0);
        if (index == 0)
            break;
        frame_store8(m, c, DENOMINATION, dec8(c, frame_byte(m, c, DENOMINATION)));
    }
    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_display_nonzero_active_character_wealth, 0x050Du, ovl_0077_050d)
