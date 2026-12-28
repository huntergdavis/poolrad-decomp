#include "economy.h"
#include "outside.h"

#include <stddef.h>

enum {
    COPPER_PER_GOLD = 200,
    GOLD_PER_PLATINUM = 5,
    BASE_VALUE_OFFSET = 100
};

/* Return a pointer to the requested count inside a character's purse, or NULL if out of range. */
uint16_t *purse_slot(struct money *purse, enum coin_kind kind)
{
    if (!purse)
        return NULL;

    switch (kind) {
    case COIN_COPPER:
        return &purse->copper;
    case COIN_SILVER:
        return &purse->silver;
    case COIN_ELECTRUM:
        return &purse->electrum;
    case COIN_GOLD:
        return &purse->gold;
    case COIN_PLATINUM:
        return &purse->platinum;
    case COIN_GEMS:
        return &purse->gems;
    case COIN_JEWELRY:
        return &purse->jewelry;
    default:
        return NULL;
    }
}

/* Return the requested count from a character's purse, or 0 if out of range. */
uint16_t purse_get(const struct money *purse, enum coin_kind kind)
{
    if (!purse)
        return 0;

    switch (kind) {
    case COIN_COPPER:
        return purse->copper;
    case COIN_SILVER:
        return purse->silver;
    case COIN_ELECTRUM:
        return purse->electrum;
    case COIN_GOLD:
        return purse->gold;
    case COIN_PLATINUM:
        return purse->platinum;
    case COIN_GEMS:
        return purse->gems;
    case COIN_JEWELRY:
        return purse->jewelry;
    default:
        return 0;
    }
}

/* Scale all seven money and valuable counts in place, truncating each product to 16 bits. */
void scale_character_money(struct money *purse, double factor)
{
    for (int kind = COIN_COPPER; kind < COIN_KIND_COUNT; ++kind) {
        uint16_t *slot = purse_slot(purse, (enum coin_kind)kind);
        /* Truncate toward zero and keep the low 16 bits, matching the original integer store. */
        int32_t scaled = (int32_t)((double)(*slot) * factor);
        *slot = (uint16_t)scaled;
    }
}

/* Subtract a gold-piece cost from a purse across denominations, making change from platinum down. */
void debit_money_and_make_change(struct money *purse, int32_t gold_cost)
{
    int32_t remaining = (int32_t)((uint32_t)gold_cost * (uint32_t)COPPER_PER_GOLD);

    /* First spend upward from copper through platinum until the debt is covered or overpaid. */
    int kind = COIN_COPPER;
    while (remaining > 0 && kind < COIN_DENOMINATION_COUNT) {
        uint16_t *slot = purse_slot(purse, (enum coin_kind)kind);
        int32_t weight = coin_weights[kind];
        /* Overpay by one coin so any remainder can be returned as change below. */
        uint16_t take = (uint16_t)((uint32_t)(remaining / weight) + 1u);
        if (*slot < take)
            take = *slot;

        remaining = (int32_t)((uint32_t)remaining - (uint32_t)take * (uint32_t)weight);
        *slot = (uint16_t)(*slot - take);
        kind++;
    }

    if (remaining >= 0)
        return;

    /* Return change from platinum down to copper. */
    remaining = (int32_t)(-(uint32_t)remaining);
    kind = COIN_PLATINUM;
    while (remaining > 0 && kind >= COIN_COPPER) {
        uint16_t *slot = purse_slot(purse, (enum coin_kind)kind);
        int32_t weight = coin_weights[kind];
        uint16_t refund = (uint16_t)(remaining / weight);

        remaining = (int32_t)((uint32_t)remaining - (uint32_t)refund * (uint32_t)weight);
        *slot = (uint16_t)(*slot + refund);
        kind--;
    }
}

/* Return the weighted gold value (plus 100 base units, divided by the gold weight) of a purse or pool. */
int32_t coins_gold_value(const struct money *purse, const int32_t pool[COIN_KIND_COUNT],
                         bool use_pool)
{
    /* Match 32-bit wrapping products and sum before signed division by the gold weight. */
    uint32_t sum = 0;
    for (int kind = COIN_COPPER; kind < COIN_DENOMINATION_COUNT; ++kind) {
        uint32_t count = use_pool ? (uint32_t)pool[kind]
                                  : (uint32_t)purse_get(purse, (enum coin_kind)kind);
        sum += count * (uint32_t)coin_weights[kind];
    }

    sum += BASE_VALUE_OFFSET;
    return (int32_t)sum / coin_weights[COIN_GOLD];
}

/* Clear copper through platinum and store gold_amount split into platinum and gold. */
void split_coins_to_platinum_and_gold(struct money *purse, int32_t pool[COIN_KIND_COUNT],
                                      uint16_t gold_amount, bool use_pool)
{
    uint16_t platinum = (uint16_t)(gold_amount / GOLD_PER_PLATINUM);
    uint16_t gold = (uint16_t)(gold_amount % GOLD_PER_PLATINUM);

    if (use_pool) {
        for (int kind = COIN_COPPER; kind < COIN_DENOMINATION_COUNT; ++kind)
            pool[kind] = 0;
        pool[COIN_PLATINUM] = platinum;
        pool[COIN_GOLD] = gold;
        return;
    }

    for (int kind = COIN_COPPER; kind < COIN_DENOMINATION_COUNT; ++kind)
        *purse_slot(purse, (enum coin_kind)kind) = 0;
    purse->platinum = platinum;
    purse->gold = gold;
}
