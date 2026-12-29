#include "../common/runtime.h"
#include <assert.h>
#include <ctype.h>



enum {
    MODE_NO_REDRAW = 3,
    MODE_DEFAULT = 4,
    MAP_SPECIAL_FIRST = 25,
    MAP_SPECIAL_LAST = 27,
    ITEM_RANGE_LOW = 10,
    ITEM_RANGE_HIGH = 14,
    MENU_NODE_RECORD_SIZE = 46
};

/* Return true if the item's indexed table byte is between 11 and 13 inclusive. */
bool is_item_table_byte_in_range(const struct item *item)
{
    if (!item)
        return false;

    /* Meaning of the table byte and range 11..13 not known yet. */
    uint8_t value = item_type_table[item->type].slot_code;
    return value > ITEM_RANGE_LOW && value < ITEM_RANGE_HIGH;
}

/* Roll dice using the supplied seed and return the total modulo 256. */
uint8_t roll_dice(uint8_t count, uint8_t sides, uint32_t *random_seed)
{
    const uint32_t lcg_multiplier = 134775813u;
    uint8_t sum = 0;

    if (count != 0)
        assert(random_seed != NULL);

    for (uint8_t i = 0; i < count; i++) {
        *random_seed = *random_seed * lcg_multiplier + 1u;
        /* A zero side count still advances the seed and contributes 1 to the sum. */
        uint16_t zero_based_roll = sides ? (uint16_t)((*random_seed >> 16) % sides) : 0;
        sum = (uint8_t)(sum + (uint8_t)(zero_based_roll + 1u));
    }
    return sum;
}

/* Return the zero-based indexed node in a menu list, or NULL if the list ends first. */
struct menu_node *get_menu_node_by_index(struct menu_node *head, uint16_t index)
{
    uint16_t visited = 0;
    struct menu_node *node = head;

    while (node && visited != index) {
        node = node->next;
        visited++;
    }

    return visited == index ? node : NULL;
}

/* Free every node in a menu list without clearing the caller's head pointer. */
void release_menu_list_nodes(struct menu_node **head)
{
    assert(head != NULL);

    struct menu_node *node = *head;
    while (node) {
        struct menu_node *finished_node = node;
        node = node->next;
        void *to_free = finished_node;
        free_aligned_block(&to_free, MENU_NODE_RECORD_SIZE);
    }
}
