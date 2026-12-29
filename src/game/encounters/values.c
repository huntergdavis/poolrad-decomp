#include "../common/runtime.h"


#include <stddef.h>

enum {
    OP_ADD = 4,
    OP_SUBTRACT = 5,
    OP_DIVIDE = 6,
    OP_MULTIPLY = 7,
    OP_BITWISE_AND = 47,
    RANDOM_LIMIT_MAX = 255,
    BYTE_MASK = 0xFF
};

/* Assemble a 16-bit word from separate low and high operand bytes. */
uint16_t ecl_pack_word(uint8_t low, uint8_t high)
{
    return (uint16_t)(((uint16_t)high << 8) | low);
}

/* Read a single byte from the loaded script buffer at the virtual script PC. */
uint8_t ecl_script_byte_at(const struct encounter *encounter, uint16_t pc)
{
    if (!encounter || pc < ECL_SCRIPT_BASE)
        return 0;
    uint16_t offset = (uint16_t)(pc - ECL_SCRIPT_BASE);
    if (offset >= ECL_SCRIPT_SIZE)
        return 0;
    return encounter->script[offset];
}

/* Decode count tagged operands from the script stream into the VM operand and string slots. */
void load_tagged_ecl_operands(struct ecl_vm *vm, uint8_t count)
{
    struct encounter *encounter = &vm->game->encounter;
    uint8_t string_slot = 0;

    for (uint8_t i = 1; i <= count; ++i) {
        uint8_t tag = ecl_script_byte_at(encounter, (uint16_t)(encounter->next_instruction + 1));
        uint8_t low = ecl_script_byte_at(encounter, (uint16_t)(encounter->next_instruction + 2));
        encounter->next_instruction = (uint16_t)(encounter->next_instruction + 2);

        if (i < ECL_MAX_OPERANDS) {
            vm->operand_tags[i] = tag;
            vm->operand_low[i] = low;
        }

        if (tag == ECL_TAG_ADDRESS || tag == ECL_TAG_WORD || tag == ECL_TAG_INDIRECT) {
            encounter->next_instruction++;
            uint8_t high = ecl_script_byte_at(encounter, encounter->next_instruction);
            if (i < ECL_MAX_OPERANDS)
                vm->operand_high[i] = high;
        } else if (tag == ECL_TAG_INLINE_STRING) {
            string_slot++;
            if (string_slot < ECL_MAX_STRING_SLOTS) {
                if (low > 0)
                    ecl_unpack_text(vm, low, string_slot);
                else
                    vm->strings[string_slot][0] = '\0';
            }
        } else if (tag == ECL_TAG_STRING_ADDRESS) {
            string_slot++;
            encounter->next_instruction++;
            uint8_t high = ecl_script_byte_at(encounter, encounter->next_instruction);
            if (i < ECL_MAX_OPERANDS)
                vm->operand_high[i] = high;
            if (string_slot < ECL_MAX_STRING_SLOTS)
                ecl_load_string_by_address(vm, ecl_pack_word(low, high), string_slot);
        }
    }

    encounter->next_instruction++;
}

/* Resolve operand slot into a word value by immediate byte, loaded word, or packed word. */
uint16_t read_tagged_ecl_operand_value(struct ecl_vm *vm, uint8_t slot)
{
    int index = (int8_t)slot;
    if (index < 0 || index >= ECL_MAX_OPERANDS)
        return 0;

    uint8_t tag = vm->operand_tags[index];
    uint8_t low = vm->operand_low[index];
    uint8_t high = vm->operand_high[index];

    if (tag == ECL_TAG_BYTE)
        return low;
    if (tag == ECL_TAG_ADDRESS || tag == ECL_TAG_INDIRECT || tag == ECL_TAG_INLINE_STRING)
        return load_ecl_word_by_address_class(vm, ecl_pack_word(low, high));
    if (tag == ECL_TAG_WORD || tag == ECL_TAG_STRING_ADDRESS)
        return ecl_pack_word(low, high);

    /* Unrecognized tags leave the original result stack slot unchanged; return 0 safely. */
    return 0;
}

/* Execute ADD, SUBTRACT (second minus first), DIVIDE, or MULTIPLY on operands 1 and 2 into operand 3. */
void ecl_arithmetic_ops(struct ecl_vm *vm)
{
    load_tagged_ecl_operands(vm, 3);
    uint16_t first = read_tagged_ecl_operand_value(vm, 1);
    uint16_t second = read_tagged_ecl_operand_value(vm, 2);
    uint16_t destination = ecl_pack_word(vm->operand_low[3], vm->operand_high[3]);
    uint16_t result = 0;

    switch (vm->game->encounter.command) {
    case OP_ADD:
        result = (uint16_t)(first + second);
        break;
    case OP_SUBTRACT:
        /* The original subtracts operand 1 from operand 2. */
        result = (uint16_t)(second - first);
        break;
    case OP_DIVIDE:
        /* A zero divisor traps in the original; return 0 safely here. */
        result = (second != 0) ? (uint16_t)(first / second) : 0;
        break;
    case OP_MULTIPLY:
        result = (uint16_t)(first * second);
        break;
    default:
        break;
    }

    store_classified_ecl_value(vm, destination, result);
}

/* Roll a random byte in 0..limit (limit incremented by 1 up to 255) and store it at operand 2. */
void ecl_random(struct ecl_vm *vm)
{
    load_tagged_ecl_operands(vm, 2);
    uint8_t limit = (uint8_t)read_tagged_ecl_operand_value(vm, 1);
    if (limit < RANDOM_LIMIT_MAX)
        limit++;

    uint16_t destination = ecl_pack_word(vm->operand_low[2], vm->operand_high[2]);
    uint8_t rolled = (limit > 0) ? (uint8_t)random_below(limit) : 0;
    store_classified_ecl_value(vm, destination, rolled);
}

/* Store operand 1 as a word (for numeric tags) or string (for string tags) at operand 2. */
void ecl_save_value(struct ecl_vm *vm)
{
    load_tagged_ecl_operands(vm, 2);
    uint16_t destination = ecl_pack_word(vm->operand_low[2], vm->operand_high[2]);

    if (vm->operand_tags[1] < ECL_TAG_INLINE_STRING) {
        uint16_t value = read_tagged_ecl_operand_value(vm, 1);
        store_classified_ecl_value(vm, destination, value);
    } else {
        store_ecl_string_by_address_class(vm, destination, vm->strings[1]);
    }
}

/* Combine operands 1 and 2 with bitwise AND or OR, compare 0 against the low byte, and store it. */
void ecl_bitwise_and_or(struct ecl_vm *vm)
{
    load_tagged_ecl_operands(vm, 3);
    uint16_t left = read_tagged_ecl_operand_value(vm, 1);
    uint16_t right = read_tagged_ecl_operand_value(vm, 2);
    uint16_t destination = ecl_pack_word(vm->operand_low[3], vm->operand_high[3]);

    uint16_t combined = (vm->game->encounter.command == OP_BITWISE_AND)
        ? (uint16_t)(left & right)
        : (uint16_t)(left | right);
    uint8_t result = (uint8_t)(combined & BYTE_MASK);

    vm_ecl_compare_words(&vm->game->encounter, 0, result);
    store_classified_ecl_value(vm, destination, result);
}

/* Read the word at table base (operand 1) plus byte index (operand 2) and store it at operand 3. */
void ecl_get_table_value(struct ecl_vm *vm)
{
    load_tagged_ecl_operands(vm, 3);
    uint16_t table_base = ecl_pack_word(vm->operand_low[1], vm->operand_high[1]);
    uint8_t index = (uint8_t)read_tagged_ecl_operand_value(vm, 2);
    uint16_t destination = ecl_pack_word(vm->operand_low[3], vm->operand_high[3]);

    uint16_t value = load_ecl_word_by_address_class(vm, (uint16_t)(table_base + index));
    store_classified_ecl_value(vm, destination, value);
}

/* Store operand 1 at the 16-bit sum of base address (operand 2) and offset (operand 3). */
void ecl_store_value_at_base_plus_offset(struct ecl_vm *vm)
{
    load_tagged_ecl_operands(vm, 3);
    uint16_t value = read_tagged_ecl_operand_value(vm, 1);
    uint16_t base = ecl_pack_word(vm->operand_low[2], vm->operand_high[2]);
    uint16_t delta = read_tagged_ecl_operand_value(vm, 3);

    store_classified_ecl_value(vm, (uint16_t)(base + delta), value);
}
