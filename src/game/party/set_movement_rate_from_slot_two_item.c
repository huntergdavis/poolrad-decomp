/* RES_00BA_01FB: for slot code 2, set character byte +11Ch from the
 * node's unsigned word +37h, then conditionally add three. Far pointers:
 * BP+6 node, BP+Ah character. Result in memory only. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    NODE = 6,
    CHARACTER = 0xA,
    NODE_TABLE_INDEX = 0x2E,
    PR_ITEM_MODIFIER = 0x32,   /* nonzero node byte permits the increase */
    PR_ITEM_UNIT_ENCUMBRANCE = 0x37,   /* node word compared with 150, 151 and 399 */
    PR_CHARACTER_BASE_MOVEMENT_RATE = 0x72,   /* character byte copied for the lowest range */
    PR_CHARACTER_MOVEMENT_RATE = 0x11C, /* Resolved: PR_CHARACTER_MOVEMENT_RATE - Working movement-rate byte written for a slot-two item. */
    SLOT_CODE_TABLE = 0x5582,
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

static void set_base_byte(machine *m, cpu *c)
{
    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, NODE), PR_ITEM_UNIT_ENCUMBRANCE);
    cmp16(c, c->ax, 0); /* The unsigned word cannot be below zero. */
    cmp16(c, c->ax, 150);
    if (c->ax <= 150) {
        dos16_les_di_read_al(m, c, c->ss, frame_address(c, CHARACTER), PR_CHARACTER_BASE_MOVEMENT_RATE);
        dos16_les_di_write_al(m, c, c->ss, frame_address(c, CHARACTER), PR_CHARACTER_MOVEMENT_RATE);
        return;
    }

    cmp16(c, c->ax, 151);
    if (c->ax >= 151) {
        cmp16(c, c->ax, 399);
        if (c->ax <= 399) {
            c->di = les(m, c, c->ss, frame_address(c, CHARACTER));
            wr8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_MOVEMENT_RATE), 9);
            return;
        }
    }
    c->di = les(m, c, c->ss, frame_address(c, CHARACTER));
    wr8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_MOVEMENT_RATE), 6);
}

static void add_three_if_eligible(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, frame_address(c, NODE));
    uint8_t enabled = rd8(m, c->es, (uint16_t)(c->di + PR_ITEM_MODIFIER));
    cmp8(c, enabled, 0);
    if (enabled == 0)
        return;

    c->di = les(m, c, c->ss, frame_address(c, CHARACTER));
    uint8_t current = rd8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_MOVEMENT_RATE));
    cmp8(c, current, 9);
    if (current > 9)
        return;

    dos16_les_di_read_al(m, c, c->ss, frame_address(c, CHARACTER), PR_CHARACTER_MOVEMENT_RATE);
    clear_ah(c);
    c->ax = add16(c, c->ax, 3);
    dos16_les_di_write_al(m, c, c->ss, frame_address(c, CHARACTER), PR_CHARACTER_MOVEMENT_RATE);
}

static void res_00ba_01fb(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    index_node_table(m, c, NODE);
    uint8_t slot_code = rd8(m, c->ds, (uint16_t)(c->di + SLOT_CODE_TABLE));
    cmp8(c, slot_code, 2);
    if (slot_code == 2) {
        set_base_byte(m, c);
        add_three_if_eligible(m, c);
    }

    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_set_movement_rate_from_slot_two_item, 0x01FBu, res_00ba_01fb)
