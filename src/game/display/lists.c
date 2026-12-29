#include "../common/runtime.h"



#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

enum {
    MENU_TEXT_MAX = 40,
    KEY_HOME = 0x47,
    KEY_END = 0x4F,
    KEY_PAGE_UP = 0x49,
    KEY_PAGE_DOWN = 0x51,
    KEY_PREV_PAGE = 'P',
    KEY_NEXT_PAGE = 'N',
    KEY_EXIT = 'E',
    KEY_ESCAPE = 0x1B
};

struct list_view {
    struct menu_node *head;
    uint8_t left;
    uint8_t top;
    uint8_t right;
    uint8_t bottom;
    uint8_t width;
    int16_t page_size;
    int16_t total_items;
    uint8_t text_color;
    uint8_t heading_color;
    uint8_t selected_color;
    uint16_t *selected_index;
};

/* Return the 1-based node at index in a linked menu list, or NULL if out of range. */
static struct menu_node *node_at_index(struct menu_node *head, uint16_t index)
{
    return get_menu_node_by_index(head, index);
}

/* Append a new menu node containing up to 40 characters and heading_flag to *tail. */
void append_menu_node(struct menu_node **tail, const char *text, uint8_t heading_flag)
{
    char snapshot[MENU_TEXT_MAX + 1];
    copy_bounded_string(snapshot, sizeof(snapshot), text ? text : "");

    struct menu_node *node = (struct menu_node *)malloc(sizeof(*node));
    if (!node)
        return;

    copy_bounded_string(node->text, sizeof(node->text), snapshot);
    node->flags = heading_flag;
    node->next = NULL;

    if (tail && *tail) {
        (*tail)->next = node;
        *tail = node;
    } else if (tail) {
        *tail = node;
    }
}

/* Count the number of nodes in a linked menu list. */
uint16_t count_menu_nodes(const struct menu_node *head)
{
    uint16_t count = 0;

    for (const struct menu_node *node = head; node != NULL; node = node->next)
        count++;

    return count;
}

/* Return the last flagged node visited before bound steps, falling back to head if flagged. */
struct menu_node *last_flagged_node_before(struct menu_node *head, int16_t bound)
{
    struct menu_node *node = head;
    struct menu_node *candidate = NULL;
    int16_t visited = 0;

    while (node && visited < bound) {
        if (node->flags != 0)
            candidate = node;
        node = node->next;
        visited++;
    }

    if (!candidate && head && head->flags != 0)
        return head;

    return candidate;
}

/* Find the 1-based position of the first non-space character (or length for all spaces, 1 if empty). */
uint8_t find_leading_space_bound(const char *text)
{
    char copy[MENU_TEXT_MAX + 1];
    copy_bounded_string(copy, sizeof(copy), text ? text : "");

    uint8_t len = (uint8_t)strlen(copy);
    uint8_t pos = 1;
    while (pos < len && copy[pos - 1] == ' ')
        pos++;
    return pos;
}

/* Find the 1-based position of the last non-space character (1 for all spaces, 0 if empty). */
uint8_t find_trailing_space_bound(const char *text)
{
    char copy[MENU_TEXT_MAX + 1];
    copy_bounded_string(copy, sizeof(copy), text ? text : "");

    uint8_t pos = (uint8_t)strlen(copy);
    while (pos > 1 && copy[pos - 1] == ' ')
        pos--;
    return pos;
}

/* Clear the list viewport and print visible nodes starting at start_index, padding short lines. */
static void redraw_list_viewport(const struct list_view *view, uint16_t start_index)
{
    clear_display_rectangle(view->left, view->top, view->right, view->bottom, CLEAR_LAYER_FRAME);

    struct menu_node *node = node_at_index(view->head, start_index);
    (void)last_flagged_node_before(view->head, (int16_t)start_index);

    for (uint8_t row = view->top; node && (int8_t)row <= (int8_t)view->bottom; row++) {
        uint8_t color = node->flags ? view->heading_color : view->text_color;
        print_text_at(view->left, row, color, node->text);

        uint8_t len = (uint8_t)strlen(node->text);
        if (len < view->width) {
            uint8_t pad = (uint8_t)(view->width - len);
            render_repeated_glyph((uint8_t)((int8_t)view->left + len), row, 0, pad, ' ', 1);
        }
        node = node->next;
    }
}

/* Print the trimmed text of node index using either the highlight color or the node's own flag color. */
static void draw_trimmed_list_row(const struct list_view *view, uint16_t index,
                                  bool use_node_heading_color)
{
    struct menu_node *node = node_at_index(view->head, index);
    if (!node)
        return;

    uint8_t first = find_leading_space_bound(node->text);
    uint8_t last = find_trailing_space_bound(node->text);
    uint8_t count = (uint8_t)(last - first + 1u);
    uint8_t color = use_node_heading_color
                  ? (node->flags ? view->heading_color : view->text_color)
                  : view->selected_color;
    uint8_t x = (uint8_t)((int8_t)view->left + first - 1);
    uint8_t y = (uint8_t)((int8_t)view->top + (int16_t)(index - list_view_top_index));
    char slice[MAX_TEXT_LEN + 1];

    copy_substring(node->text, first, count, slice, sizeof(slice));
    print_text_at(x, y, color, slice);
}

/* Step the cursor index forward or backward past heading nodes within the current page. */
static void scan_to_selectable_node(const struct list_view *view, bool forward)
{
    int16_t steps = 0;

    while (steps < view->page_size) {
        struct menu_node *node = node_at_index(view->head, *view->selected_index);
        if (!node || node->flags == 0)
            break;

        steps++;
        int16_t page_end = (int16_t)list_view_top_index + view->page_size - 1;
        int16_t last_idx = view->total_items - 1;

        if (forward) {
            (*view->selected_index)++;
            if ((int16_t)*view->selected_index > page_end)
                *view->selected_index = list_view_top_index;
            if ((int16_t)*view->selected_index > last_idx)
                *view->selected_index = list_view_top_index;
        } else {
            (*view->selected_index)--;
            if ((int16_t)*view->selected_index < (int16_t)list_view_top_index)
                *view->selected_index = (uint16_t)page_end;
            if ((int16_t)*view->selected_index > last_idx)
                *view->selected_index = (uint16_t)last_idx;
        }
    }
}

/* Step the cursor one slot with wrap-around, then skip any heading nodes. */
static void step_list_cursor(const struct list_view *view, bool forward)
{
    int16_t page_end = (int16_t)list_view_top_index + view->page_size - 1;
    int16_t last_idx = view->total_items - 1;

    if (forward) {
        (*view->selected_index)++;
        if ((int16_t)*view->selected_index > page_end)
            *view->selected_index = list_view_top_index;
        if ((int16_t)*view->selected_index > last_idx)
            *view->selected_index = list_view_top_index;
    } else {
        (*view->selected_index)--;
        if ((int16_t)*view->selected_index < (int16_t)list_view_top_index)
            *view->selected_index = (uint16_t)page_end;
        if ((int16_t)*view->selected_index > last_idx)
            *view->selected_index = (uint16_t)last_idx;
    }

    scan_to_selectable_node(view, forward);
}

/* Move the viewport by one page while keeping the cursor's relative row offset, then redraw. */
static void move_list_page(const struct list_view *view, bool forward)
{
    int16_t offset = (int16_t)*view->selected_index - (int16_t)list_view_top_index;

    if (forward) {
        int16_t next_top = (int16_t)list_view_top_index + view->page_size;
        int16_t last_top = view->total_items - view->page_size;
        list_view_top_index = (next_top > last_top) ? (uint16_t)last_top : (uint16_t)next_top;
    } else {
        int16_t next_top = (int16_t)list_view_top_index - view->page_size;
        list_view_top_index = (next_top < 0) ? 0u : (uint16_t)next_top;
    }

    *view->selected_index = (uint16_t)((int16_t)list_view_top_index + offset);
    scan_to_selectable_node(view, forward);
    redraw_list_viewport(view, list_view_top_index);
}

/* Append a navigation hint tag to prompt_out without exceeding MENU_TEXT_MAX characters. */
static void append_tag(char *prompt_out, size_t prompt_size, const char *tag)
{
    size_t used = strlen(prompt_out);
    if (used < MENU_TEXT_MAX && used < prompt_size - 1)
        copy_bounded_string(prompt_out + used, prompt_size - used, tag);
}

/* Display a scrollable linked-list picker and return the chosen command key (0 on cancel). */
uint8_t pick_linked_list_entry(const char *prompt, const char *options,
                               uint8_t other_color, uint8_t selected_color, uint8_t prompt_color,
                               uint8_t left, uint8_t top, uint8_t right, uint8_t bottom,
                               struct menu_node *head, uint8_t show_extra_tag,
                               bool *dirty, uint16_t *selected_index,
                               struct menu_node **selected_node)
{
    char prompt_buf[MENU_TEXT_MAX + 1];
    char options_buf[MENU_TEXT_MAX + 1];
    char display_opts[MENU_TEXT_MAX + 1];

    copy_bounded_string(prompt_buf, sizeof(prompt_buf), prompt ? prompt : "");
    copy_bounded_string(options_buf, sizeof(options_buf), options ? options : "");

    if (!head) {
        *selected_index = 0;
        *selected_node = NULL;
        return 0;
    }

    menu_selected_index = 1;
    struct list_view view = {
        .head = head,
        .left = left,
        .top = top,
        .right = right,
        .bottom = bottom,
        .width = (uint8_t)((int8_t)right - (int8_t)left + 1),
        .page_size = (int16_t)((int8_t)bottom - (int8_t)top + 1),
        .total_items = (int16_t)count_menu_nodes(head),
        .text_color = selected_color,
        .heading_color = other_color,
        .selected_color = prompt_color,
        .selected_index = selected_index
    };

    int16_t leading_headings = 0;
    for (struct menu_node *node = head; node && node->flags != 0; node = node->next)
        leading_headings++;

    if ((int16_t)list_view_top_index > (int16_t)*selected_index) {
        list_view_top_index = *selected_index;
        *dirty = true;
    }
    if ((int16_t)list_view_top_index > view.total_items) {
        list_view_top_index = 0;
        *dirty = true;
    }

    (*selected_index)++;
    step_list_cursor(&view, false);

    if (*dirty)
        redraw_list_viewport(&view, list_view_top_index);
    *dirty = false;

    for (;;) {
        draw_trimmed_list_row(&view, *selected_index, false);

        copy_bounded_string(display_opts, sizeof(display_opts), options_buf);
        bool can_page_down = (view.total_items - view.page_size) > (int16_t)list_view_top_index;
        bool can_page_up = (int16_t)list_view_top_index > leading_headings;

        if (can_page_down)
            append_tag(display_opts, sizeof(display_opts), game_text(TEXT_LIST_TAG_DOWN));
        if (can_page_up)
            append_tag(display_opts, sizeof(display_opts), game_text(TEXT_LIST_TAG_UP));
        if (show_extra_tag)
            append_tag(display_opts, sizeof(display_opts), game_text(TEXT_LIST_TAG_EXTRA));

        bool extended = false;
        uint8_t key = run_key_menu(prompt_buf, display_opts, other_color, selected_color,
                                   prompt_color, 1, 1, 0, &extended);

        draw_trimmed_list_row(&view, *selected_index, true);

        if (extended) {
            if (key == KEY_HOME)
                step_list_cursor(&view, false);
            else if (key == KEY_END)
                step_list_cursor(&view, true);
            else if (key == KEY_PAGE_UP && can_page_up)
                move_list_page(&view, false);
            else if (key == KEY_PAGE_DOWN && can_page_down)
                move_list_page(&view, true);
            continue;
        }

        if (key == KEY_PREV_PAGE) {
            move_list_page(&view, false);
            continue;
        }
        if (key == KEY_NEXT_PAGE) {
            move_list_page(&view, true);
            continue;
        }
        if (key == KEY_ESCAPE || key == KEY_EXIT || key == 0) {
            *selected_node = NULL;
            return 0;
        }

        *selected_node = node_at_index(head, *selected_index);
        return key;
    }
}

/* Allocate a linked list of count blank menu nodes and store the head in *head. */
void allocate_menu_nodes(struct menu_node **head, uint16_t count)
{
    if (!head)
        return;

    struct menu_node *first = (struct menu_node *)malloc(sizeof(*first));
    if (!first) {
        *head = NULL;
        return;
    }

    first->text[0] = '\0';
    first->flags = 0;
    first->next = NULL;
    *head = first;

    struct menu_node *cursor = first;
    for (int16_t i = 2; i <= (int16_t)count; i++) {
        struct menu_node *node = (struct menu_node *)malloc(sizeof(*node));
        if (!node)
            return;
        node->text[0] = '\0';
        node->flags = 0;
        node->next = NULL;
        cursor->next = node;
        cursor = node;
    }
}
