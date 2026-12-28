/* OVL_03B9_04F9: if both live member bytes +BB and +BC are nonzero,
 * run the resident selector, format two table bytes, then pass fresh
 * lookups to the two-slot portrait cache loader. No arguments or
 * separate result. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03F1, 02E8)
DOS16_CALL_FAR(0AF8, 1366)
DOS16_CALL_NEAR(05D9)
DOS16_CALL_NEAR(0697)

enum {
    LOC_FIRST_STRING = -4,
    LOC_SECOND_STRING = -8,
    LOC_SELECTOR_STRING = -9,
    LOC_MEMBER_OFF = -0xC,
    LOC_MEMBER_SEG = -0xA,
    PR_CHARACTER_PORTRAIT_SELECTOR_ONE = 0xBB, /* Resolved: PR_CHARACTER_PORTRAIT_SELECTOR_ONE - Character's first portrait selector feeding the paired-picture cache. */
    PR_CHARACTER_CLASS_PORTRAIT_SELECTOR = 0xBC, /* Resolved: PR_CHARACTER_CLASS_PORTRAIT_SELECTOR - Character's second, class-picture portrait selector feeding the paired-picture cache. */
    PR_PICTURE_CACHE_ID_MAP = 0x286F, /* Resolved: PR_PICTURE_CACHE_ID_MAP - byte table supplying the first cache argument. */
    PR_CLASS_PICTURE_CACHE_ID_MAP = 0x287D, /* Resolved: PR_CLASS_PICTURE_CACHE_ID_MAP - byte table supplying the second cache argument. */
    CS_SELECTOR_STRING = 0x4F8
};

static bool both_indices_nonzero(machine *m, cpu *c)
{
    load_live_member(m, c);
    uint8_t first = rd8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_PORTRAIT_SELECTOR_ONE));
    cmp8(c, first, 0);
    if (first == 0)
        return false;

    load_live_member(m, c);
    uint8_t second = rd8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_CLASS_PORTRAIT_SELECTOR));
    cmp8(c, second, 0);
    return second != 0;
}

static uint8_t lookup_member_byte(machine *m, cpu *c, uint16_t field, uint16_t table)
{
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, LOC_MEMBER_OFF), field);
    clear_ah(c);
    c->di = c->ax;
    return rd8(m, c->ds, (uint16_t)(c->di + table));
}

/* SYSTEM Str receives the zero-extended byte as DX:AX, width 0,
 * a far string destination and a maximum of three characters. */
static bool format_table_byte(machine *m, cpu *c, uint16_t field, uint16_t table,
                              int destination, uint16_t return_ip)
{
    dos16_zero_extend_byte_ax(c, lookup_member_byte(m, c, field, table));
    c->dx = xor16(c, c->dx, c->dx);
    push16(m, c, c->dx);
    push16(m, c, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    dos16_push_ss_di_offset(m, c, frame_address(c, destination));
    push_word_arg(m, c, 3);
    return call_0AF8_1366(m, c, return_ip);
}

static bool load_member_portrait(machine *m, cpu *c)
{
    /* StrLoad leaves its destination and the six scalar words for the selector. */
    if (!DOS16_CALL_LITERAL_WITH_BYTE_ARGS(m, c, frame_address(c, LOC_SELECTOR_STRING),
            CS_SELECTOR_STRING, 0x053B, call_0AF8_0B0B, 0x0540, call_03F1_02E8,
            0x1C, 1, 0x26, 0xB, 0, 0))
        return false;

    load_live_member(m, c);
    frame_store16(m, c, LOC_MEMBER_OFF, c->di);
    frame_store16(m, c, LOC_MEMBER_SEG, c->es);
    if (!format_table_byte(m, c, PR_CHARACTER_PORTRAIT_SELECTOR_ONE, PR_PICTURE_CACHE_ID_MAP, LOC_FIRST_STRING, 0x0571))
        return false;
    if (!format_table_byte(m, c, PR_CHARACTER_CLASS_PORTRAIT_SELECTOR, PR_CLASS_PICTURE_CACHE_ID_MAP, LOC_SECOND_STRING, 0x0598))
        return false;

    /* The portrait cache receives the two table bytes, not the strings. */
    push_byte_arg(m, c, lookup_member_byte(m, c, PR_CHARACTER_PORTRAIT_SELECTOR_ONE, PR_PICTURE_CACHE_ID_MAP));
    push_byte_arg(m, c, lookup_member_byte(m, c, PR_CHARACTER_CLASS_PORTRAIT_SELECTOR, PR_CLASS_PICTURE_CACHE_ID_MAP));
    if (!call_near_05D9(m, c, 0x05BE))
        return false;

    PUSH_BYTE_ARGS(m, c, 0x1C, 1, 1);
    /* Resolved: draw_one_or_two_bitmaps_from_display_pair - receives three AX words with AL set to 1Ch, 1, 1; no result tested. */
    return call_near_0697(m, c, 0x05CB);
}

static void ovl_03b9_04f9(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0xC);
    if (both_indices_nonzero(m, c) && !load_member_portrait(m, c))
        return;
    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_prepare_indexed_member_bitmaps_and_dispatch_draw, 0x04F9u, ovl_03b9_04f9)
