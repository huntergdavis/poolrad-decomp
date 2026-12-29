#include "../common/runtime.h"


#include <stdlib.h>
#include <string.h>

enum {
    OP_ON_GOTO = 37,
    OP_COMPARE_ADD_FIRST = 4,
    OP_COMPARE_MULT_LAST = 7,
    OP_DAMAGE = 46,
    OP_TREASURE = 39,
    OP_ENCOUNTER_MENU = 41,
    ENTRY_BOX_OUTER_MIN = 1,
    ENTRY_BOX_OUTER_MAX = 15,
    ENTRY_BOX_INNER_MIN = 3,
    ENTRY_BOX_INNER_MAX = 13,
    EXIT_CURSOR_X = 1,
    EXIT_CURSOR_Y = 17
};

/* Clear all six script comparison result flags. */
void ecl_clear_comparisons(struct encounter *encounter)
{
    memset(&encounter->comparison, 0, sizeof encounter->comparison);
}

/* Compare two unsigned 16-bit words and store all six comparison flags. */
void vm_ecl_compare_words(struct encounter *encounter, uint16_t left, uint16_t right)
{
    ecl_clear_comparisons(encounter);
    encounter->comparison.equal = (left == right) ? 1 : 0;
    encounter->comparison.unequal = (left != right) ? 1 : 0;
    encounter->comparison.less = (left < right) ? 1 : 0;
    encounter->comparison.greater = (left > right) ? 1 : 0;
    encounter->comparison.less_or_equal = (left <= right) ? 1 : 0;
    encounter->comparison.greater_or_equal = (left >= right) ? 1 : 0;
}

/* Compare two C strings lexicographically and store all six comparison flags. */
void vm_ecl_compare_strings(struct encounter *encounter, const char *left, const char *right)
{
    int order = strcmp(left, right);
    ecl_clear_comparisons(encounter);
    encounter->comparison.equal = (order == 0) ? 1 : 0;
    encounter->comparison.unequal = (order != 0) ? 1 : 0;
    encounter->comparison.less = (order < 0) ? 1 : 0;
    encounter->comparison.greater = (order > 0) ? 1 : 0;
    encounter->comparison.less_or_equal = (order <= 0) ? 1 : 0;
    encounter->comparison.greater_or_equal = (order >= 0) ? 1 : 0;
}

/* End the current script run, restore redraw state, free the call stack, and reset the text box cursor. */
void ecl_exit(struct ecl_vm *vm)
{
    struct game_state *game = vm->game;
    struct encounter *encounter = &game->encounter;

    if (vm->exit_box_redraw_pending) {
        draw_frame_with_caption(
            ENTRY_BOX_OUTER_MIN, ENTRY_BOX_OUTER_MIN,
            ENTRY_BOX_OUTER_MAX, ENTRY_BOX_OUTER_MAX,
            0, 15, "");
        if (encounter->area.picture_mode != 0) {
            draw_frame_with_caption(
                ENTRY_BOX_INNER_MIN, ENTRY_BOX_INNER_MIN,
                ENTRY_BOX_INNER_MAX, ENTRY_BOX_INNER_MAX,
                0, 15, "");
        }
    }

    if (vm->refresh_pending) {
        game->party.active = vm->saved_refresh_char;
        vm->refresh_pending = 0;
    }

    vm->pic_state[0] = 0;
    vm->pic_state[1] = 0;
    vm->picture_request_active = 0;
    vm->exit_box_redraw_pending = 0;
    encounter->exit_requested = 1;
    encounter->next_instruction++;

    while (encounter->calls) {
        struct script_call *next = encounter->calls->next;
        free(encounter->calls);
        encounter->calls = next;
    }

    vm->text_cursor_y = EXIT_CURSOR_Y;
    vm->text_cursor_x = EXIT_CURSOR_X;
    vm->script_box_cleared = 0;
}

/* Load one operand and jump directly to its packed word target. */
void ecl_goto(struct ecl_vm *vm)
{
    load_tagged_ecl_operands(vm, 1);
    vm->game->encounter.next_instruction =
        ecl_pack_word(vm->operand_low[1], vm->operand_high[1]);
}

/* Push the current script PC onto the call stack and jump to the target stored in operand slot. */
void ecl_push_call_frame(struct ecl_vm *vm, uint8_t slot)
{
    struct encounter *encounter = &vm->game->encounter;
    struct script_call *frame = malloc(sizeof *frame);
    if (!frame)
        return;

    frame->resume_at = encounter->next_instruction;
    frame->next = encounter->calls;
    encounter->calls = frame;

    uint8_t index = (slot < ECL_MAX_OPERANDS) ? slot : 0;
    encounter->next_instruction = ecl_pack_word(vm->operand_low[index], vm->operand_high[index]);
}

/* Load one operand, push the return PC onto the call stack, and jump to the target. */
void ecl_gosub(struct ecl_vm *vm)
{
    load_tagged_ecl_operands(vm, 1);
    ecl_push_call_frame(vm, 1);
}

/* Compare two operands as strings (if either tag is a string tag) or as unsigned words. */
void ecl_compare(struct ecl_vm *vm)
{
    load_tagged_ecl_operands(vm, 2);
    if (vm->operand_tags[1] >= ECL_TAG_INLINE_STRING ||
        vm->operand_tags[2] >= ECL_TAG_INLINE_STRING) {
        vm_ecl_compare_strings(&vm->game->encounter, vm->strings[1], vm->strings[2]);
        return;
    }

    uint16_t left = read_tagged_ecl_operand_value(vm, 1);
    uint16_t right = read_tagged_ecl_operand_value(vm, 2);
    vm_ecl_compare_words(&vm->game->encounter, left, right);
}

/* Advance the script PC and pop the return address from the call stack if one is pending. */
void ecl_return(struct ecl_vm *vm)
{
    struct encounter *encounter = &vm->game->encounter;
    encounter->next_instruction++;

    if (!encounter->calls)
        return;

    struct script_call *head = encounter->calls;
    encounter->next_instruction = head->resume_at;
    encounter->calls = head->next;
    free(head);
}

/* Compare two pairs of operand words and set equal only when both pairs match. */
void ecl_compare_and(struct ecl_vm *vm)
{
    struct encounter *encounter = &vm->game->encounter;
    ecl_clear_comparisons(encounter);
    load_tagged_ecl_operands(vm, 4);

    uint16_t first = read_tagged_ecl_operand_value(vm, 1);
    uint16_t second = read_tagged_ecl_operand_value(vm, 2);
    uint16_t third = read_tagged_ecl_operand_value(vm, 3);
    uint16_t fourth = read_tagged_ecl_operand_value(vm, 4);

    if (first == second && third == fourth)
        encounter->comparison.equal = 1;
    else
        encounter->comparison.unequal = 1;
}

/* Return whether the given IF opcode's comparison flag is currently set. */
static bool comparison_holds(const struct script_comparison *cmp, uint8_t opcode)
{
    switch (opcode) {
    case SCRIPT_IF_EQUAL:
        return cmp->equal != 0;
    case SCRIPT_IF_UNEQUAL:
        return cmp->unequal != 0;
    case SCRIPT_IF_LESS:
        return cmp->less != 0;
    case SCRIPT_IF_GREATER:
        return cmp->greater != 0;
    case SCRIPT_IF_LESS_OR_EQUAL:
        return cmp->less_or_equal != 0;
    case SCRIPT_IF_GREATER_OR_EQUAL:
        return cmp->greater_or_equal != 0;
    default:
        return true;
    }
}

/* Test the comparison flag matching the current IF command and skip the next statement if false. */
void ecl_conditional_skip(struct ecl_vm *vm)
{
    struct encounter *encounter = &vm->game->encounter;
    encounter->next_instruction++;

    if (!comparison_holds(&encounter->comparison, encounter->command))
        skip_ecl_statement_by_opcode_operand_count(vm);
}

/* Jump or call into a list of target operands indexed by a zero-based selector. */
void ecl_indexed_goto_or_gosub(struct ecl_vm *vm)
{
    struct encounter *encounter = &vm->game->encounter;
    load_tagged_ecl_operands(vm, 2);
    uint8_t selector = (uint8_t)read_tagged_ecl_operand_value(vm, 1);
    uint8_t count = (uint8_t)read_tagged_ecl_operand_value(vm, 2);

    /* Undo the loader's final advance before reading the trailing target list. */
    encounter->next_instruction--;
    load_tagged_ecl_operands(vm, count);

    for (uint8_t i = 0; i < count; ++i) {
        if (i != selector)
            continue;
        uint8_t slot = (uint8_t)(i + 1);
        if (encounter->command == OP_ON_GOTO) {
            encounter->next_instruction =
                ecl_pack_word(vm->operand_low[slot], vm->operand_high[slot]);
        } else {
            ecl_push_call_frame(vm, slot);
        }
        return;
    }
}

/* Return whether byte value appears in the provided table. */
static bool opcode_in_table(uint8_t opcode, const uint8_t *table, size_t count)
{
    for (size_t i = 0; i < count; ++i) {
        if (opcode == table[i])
            return true;
    }
    return false;
}

/* Fetch the next command byte and advance the script PC past it and its operands. */
void skip_ecl_statement_by_opcode_operand_count(struct ecl_vm *vm)
{
    static const uint8_t one_operand[] = {
        0x01, 0x02, 0x0A, 0x0E, 0x11, 0x12, 0x1D, 0x20,
        0x2D, 0x32, 0x34, 0x36, 0x38, 0x39, 0x3C
    };
    static const uint8_t two_operands[] = {
        0x03, 0x08, 0x09, 0x0C, 0x0F, 0x10, 0x1F, 0x22
    };
    static const uint8_t three_operands[] = {
        0x0B, 0x21, 0x28, 0x2A, 0x2F, 0x30, 0x35, 0x37, 0x3B
    };
    static const uint8_t four_operands[] = { 0x14, 0x23 };
    static const uint8_t six_operands[] = { 0x1E, 0x2C };

    struct encounter *encounter = &vm->game->encounter;
    uint8_t opcode = ecl_script_byte_at(encounter, encounter->next_instruction);
    encounter->command = opcode;

    /* Preserve the original skip table's operand counts (0x0C->2, 0x34->1, 0x36->1). */
    if (opcode_in_table(opcode, one_operand, sizeof one_operand))
        load_tagged_ecl_operands(vm, 1);
    else if (opcode_in_table(opcode, two_operands, sizeof two_operands))
        load_tagged_ecl_operands(vm, 2);
    else if ((opcode >= OP_COMPARE_ADD_FIRST && opcode <= OP_COMPARE_MULT_LAST) ||
             opcode_in_table(opcode, three_operands, sizeof three_operands))
        load_tagged_ecl_operands(vm, 3);
    else if (opcode_in_table(opcode, four_operands, sizeof four_operands))
        load_tagged_ecl_operands(vm, 4);
    else if (opcode == OP_DAMAGE)
        load_tagged_ecl_operands(vm, 5);
    else if (opcode_in_table(opcode, six_operands, sizeof six_operands))
        load_tagged_ecl_operands(vm, 6);
    else if (opcode == OP_TREASURE)
        load_tagged_ecl_operands(vm, 8);
    else if (opcode == OP_ENCOUNTER_MENU)
        load_tagged_ecl_operands(vm, 14);
    else
        encounter->next_instruction++;
}
