/* RES_00BA_0282: apply a node with bit 7 set in its DS:5588 table byte.
 * Far pointers: BP+6 suppress-slot-9 flag, +Ah five terms, +Eh node,
 * +12h character. Updates terms, the flag or character byte +101h in place;
 * 0BB8 uses the flag to clear the slot-9 maximum after the list walk. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    SUPPRESS_SLOT_9_PTR = 6,
    TERMS_PTR = 0xA,
    NODE = 0xE,
    CHARACTER = 0x12,
    TABLE_BASE_BYTE = -1,
    SLOT_CODE = -2,

    SLOT_1_TERM = 1,
    SUM_TERM = 2,
    SLOT_9_MAX = 3,
    BEST_TERM = 4,

    NODE_TABLE_INDEX = 0x2E,
    PR_ITEM_MODIFIER = 0x32,   /* Resolved: PR_ITEM_MODIFIER - Signed readied-item modifier for selected armor-term calculations. */
    PR_ITEM_SAVING_THROW_MODIFIER = 0x33,   /* signed node byte added to character +101h */
    PR_CHARACTER_SAVING_THROW_MODIFIER = 0x101, /* Resolved: PR_CHARACTER_SAVING_THROW_MODIFIER - Character saving-throw modifier accumulated from signed item contributions. */
    SLOT_CODE_TABLE = 0x5582,
    DS_5588 = 0x5588,  /* UNKNOWN: DS_5588 - bit 7 enables processing; low seven bits give the base */
};

/* The node's unsigned index selects a 16-byte row in DS. */
static void index_node_table(machine *m, cpu *c, int node_slot)
{
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, node_slot), NODE_TABLE_INDEX);
    clear_ah(c);
    c->di = c->ax;
    set_cl(c, 4);
    c->di = shl16(c, c->di, get_cl(c));
}

/* Form a word from the zero-extended base and the sign-extended node byte. */
static void load_candidate(machine *m, cpu *c)
{
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, NODE), PR_ITEM_MODIFIER);
    cbw(c);
    c->dx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, TABLE_BASE_BYTE));
    c->ax = add16(c, c->ax, c->dx);
}

static void update_best_term(machine *m, cpu *c)
{
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, TERMS_PTR), BEST_TERM);
    cbw(c);
    c->cx = c->ax;
    load_candidate(m, c);
    cmp16(c, c->ax, c->cx);
    if ((int16_t)c->ax <= (int16_t)c->cx)
        return;

    /* Recompute the winning word, but store only its low byte. */
    load_candidate(m, c);
    dos16_les_di_write_al(m, c, c->ss, frame_address(c, TERMS_PTR), BEST_TERM);

    c->di = les(m, c, c->ss, frame_address(c, NODE));
    uint8_t contribution = rd8(m, c->es, (uint16_t)(c->di + PR_ITEM_MODIFIER));
    cmp8(c, contribution, 0);
    if ((int8_t)contribution <= 0)
        return;

    uint8_t slot_code = frame_byte(m, c, SLOT_CODE);
    cmp8(c, slot_code, 2);
    if (slot_code == 2) {
        c->di = les(m, c, c->ss, frame_address(c, SUPPRESS_SLOT_9_PTR));
        wr8(m, c->es, c->di, 1);
    }
}

static void update_slot_9_max(machine *m, cpu *c)
{
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, NODE), PR_ITEM_MODIFIER);
    c->di = les(m, c, c->ss, frame_address(c, TERMS_PTR));
    uint8_t previous = rd8(m, c->es, (uint16_t)(c->di + SLOT_9_MAX));
    cmp8(c, get_al(c), previous);
    if ((int8_t)get_al(c) > (int8_t)previous) {
        dos16_les_di_read_al(m, c, c->ss, frame_address(c, NODE), PR_ITEM_MODIFIER);
        dos16_les_di_write_al(m, c, c->ss, frame_address(c, TERMS_PTR), SLOT_9_MAX);
    }
}

static void add_signed_node_byte(machine *m, cpu *c, uint16_t source,
                                 int destination_ptr, uint16_t field)
{
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, NODE), source);
    cbw(c);
    c->dx = c->ax;
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, destination_ptr), field);
    cbw(c);
    c->ax = add16(c, c->ax, c->dx);
    dos16_les_di_write_al(m, c, c->ss, frame_address(c, destination_ptr), field);
}

static void apply_node(machine *m, cpu *c)
{
    index_node_table(m, c, NODE);
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_5588)));
    frame_store8(m, c, TABLE_BASE_BYTE, get_al(c));
    uint8_t encoded = frame_byte(m, c, TABLE_BASE_BYTE);
    cmp8(c, encoded, 0x7F);
    if (encoded <= 0x7F)
        return;

    set_al(c, frame_byte(m, c, TABLE_BASE_BYTE));
    set_al(c, and8(c, get_al(c), 0x7F));
    frame_store8(m, c, TABLE_BASE_BYTE, get_al(c));

    index_node_table(m, c, NODE);
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + SLOT_CODE_TABLE)));
    frame_store8(m, c, SLOT_CODE, get_al(c));
    uint8_t slot_code = frame_byte(m, c, SLOT_CODE);
    cmp8(c, slot_code, 1);
    if (slot_code == 1) {
        load_candidate(m, c);
        dos16_les_di_write_al(m, c, c->ss, frame_address(c, TERMS_PTR), SLOT_1_TERM);
        return;
    }

    uint8_t base = frame_byte(m, c, TABLE_BASE_BYTE);
    cmp8(c, base, 0);
    if (base != 0) {
        update_best_term(m, c);
        return;
    }

    /* Zero-base nodes contribute to the maximum or the sum, and to +101h. */
    slot_code = frame_byte(m, c, SLOT_CODE);
    cmp8(c, slot_code, 9);
    if (slot_code == 9)
        update_slot_9_max(m, c);
    else
        add_signed_node_byte(m, c, PR_ITEM_MODIFIER, TERMS_PTR, SUM_TERM);
    add_signed_node_byte(m, c, PR_ITEM_SAVING_THROW_MODIFIER, CHARACTER, PR_CHARACTER_SAVING_THROW_MODIFIER);
}

static void res_00ba_0282(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    apply_node(m, c);
    LEAVE_FRAME(m, c, 0x10);
}

DOS16_HANDLER(pr_apply_item_armor_and_save_modifiers, 0x0282u, res_00ba_0282)
