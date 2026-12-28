/* OVL_001C_2C03: ECL party search, three script operands, no stack arguments.
 * Look for the low byte of decoded slot 1 in at most one party record.
 * Store index (FFh on a miss) then record count, using the zero-extended
 * low bytes of packed slots 2 and 3 as addresses. A nil head or an incoming
 * nonzero stop byte skips the scan and yields index 1, count 0. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 0025)
DOS16_CALL_FAR(002B, 004D)
DOS16_CALL_FAR(002B, 0052)

enum {
    SEARCH_KEY = -1,
    BYTE_INDEX = -2,
    RECORD_COUNT = -3,
    MEMBER_SEG = -5,
    MEMBER_OFF = -7,
    SCAN_STOP = -8,
    INDEX_ADDRESS_LOW = -9,
    COUNT_ADDRESS_LOW = -0xA,
    /* Resolved: PR_CHARACTER_RAW_SCAN_BASE - Raw character-byte scan base for ECL 3Bh, using C+17h+index. */
    PR_CHARACTER_RAW_SCAN_BASE = 0x17,
    NEXT_MEMBER_OFF = 0x104,
    NEXT_MEMBER_SEG = 0x106,
    PARTY_HEAD_OFF = 0x5D96,
    PARTY_HEAD_SEG = 0x5D98,
    SLOT_2_LOW = 0x7047,
    SLOT_2_HIGH = 0x7087,
    SLOT_3_LOW = 0x7048,
    SLOT_3_HIGH = 0x7088,
    LAST_INCREMENTABLE_INDEX = 0x51,
    NOT_FOUND = 0xFF
};

static bool load_ecl_operands(machine *m, cpu *c, uint8_t count, uint16_t return_ip)
{
    push_byte_arg(m, c, count);
    return call_002B_002A(m, c, return_ip);
}

static bool read_ecl_slot(machine *m, cpu *c, uint8_t slot, uint16_t return_ip)
{
    push_byte_arg(m, c, slot);
    return call_002B_0025(m, c, return_ip);
}

/* U25:06AF assembles AX. Push the high byte before reading the low byte. */
static bool pack_ecl_word(machine *m, cpu *c, uint16_t high_offset,
                          uint16_t low_offset, uint16_t return_ip)
{
    push_byte_arg(m, c, rd8(m, c->ds, high_offset));
    push_byte_arg(m, c, rd8(m, c->ds, low_offset));
    return call_002B_004D(m, c, return_ip);
}

static void start_party_walk(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ds, PARTY_HEAD_OFF);
    c->dx = rd16(m, c->ds, PARTY_HEAD_SEG);
    frame_store16(m, c, MEMBER_OFF, c->ax);
    frame_store16(m, c, MEMBER_SEG, c->dx);
}

static bool have_party_member(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, MEMBER_OFF);
    c->ax = or16(c, c->ax, frame_word(m, c, MEMBER_SEG));
    return c->ax != 0;
}

static void advance_party_member(machine *m, cpu *c)
{
    dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, MEMBER_OFF),
                            NEXT_MEMBER_OFF, NEXT_MEMBER_SEG);
    frame_store16(m, c, MEMBER_OFF, c->ax);
    frame_store16(m, c, MEMBER_SEG, c->dx);
}

static bool read_search_operands(machine *m, cpu *c)
{
    if (!load_ecl_operands(m, c, 3, 0x2C11))
        return false;
    if (!read_ecl_slot(m, c, 1, 0x2C19))
        return false;
    frame_store8(m, c, SEARCH_KEY, get_al(c));

    if (!pack_ecl_word(m, c, SLOT_2_HIGH, SLOT_2_LOW, 0x2C29))
        return false;
    frame_store8(m, c, INDEX_ADDRESS_LOW, get_al(c));
    if (!pack_ecl_word(m, c, SLOT_3_HIGH, SLOT_3_LOW, 0x2C39))
        return false;
    frame_store8(m, c, COUNT_ADDRESS_LOW, get_al(c));
    return true;
}

static bool scan_stopped(machine *m, cpu *c)
{
    uint8_t stop = frame_byte(m, c, SCAN_STOP);
    cmp8(c, stop, 0);
    return stop != 0;
}

static void scan_member(machine *m, cpu *c)
{
    do {
        dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, BYTE_INDEX));
        c->di = les(m, c, c->ss, frame_address(c, MEMBER_OFF));
        c->di = add16(c, c->di, c->ax);
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_RAW_SCAN_BASE)));
        uint8_t key = frame_byte(m, c, SEARCH_KEY);
        cmp8(c, get_al(c), key);
        if (get_al(c) == key) {
            frame_store8(m, c, SCAN_STOP, 1);
            continue;
        }

        /* A miss at 51h still advances to probe 52h. */
        uint8_t index = frame_byte(m, c, BYTE_INDEX);
        cmp8(c, index, LAST_INCREMENTABLE_INDEX);
        if (index <= LAST_INCREMENTABLE_INDEX) {
            frame_store8(m, c, BYTE_INDEX, inc8(c, frame_byte(m, c, BYTE_INDEX)));
        } else {
            frame_store8(m, c, BYTE_INDEX, NOT_FOUND);
            frame_store8(m, c, SCAN_STOP, 1);
        }
    } while (!scan_stopped(m, c));
}

static bool store_search_result(machine *m, cpu *c, int address_slot,
                                int value_slot, uint16_t return_ip)
{
    push_zero_extended_byte(m, c, frame_byte(m, c, address_slot));
    push_zero_extended_byte(m, c, frame_byte(m, c, value_slot));
    return call_002B_0052(m, c, return_ip);
}

static void ovl_001c_2c03(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0xA);
    if (!read_search_operands(m, c))
        return;
    frame_store8(m, c, BYTE_INDEX, 1);
    frame_store8(m, c, RECORD_COUNT, 0);
    start_party_walk(m, c);

    /* BP-8 is deliberately read from live stack memory without initializing it. */
    while (have_party_member(m, c) && !scan_stopped(m, c)) {
        scan_member(m, c);
        advance_party_member(m, c);
        frame_store8(m, c, RECORD_COUNT, inc8(c, frame_byte(m, c, RECORD_COUNT)));
    }

    if (!store_search_result(m, c, INDEX_ADDRESS_LOW, BYTE_INDEX, 0x2CBA))
        return;
    if (!store_search_result(m, c, COUNT_ADDRESS_LOW, RECORD_COUNT, 0x2CCB))
        return;
    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_ecl_store_party_record_byte_search_result, 0x2C03u, ovl_001c_2c03)
