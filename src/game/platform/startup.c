#include "platform.h"
#include "../common/texts.h"

#include <stdio.h>
#include <string.h>

enum {
    VIDEO_MODE_CGA = 4,
    VIDEO_MODE_TANDY = 9,
    VIDEO_MODE_EGA = 13,

    CLEAR_MODE_CGA = 0,
    CLEAR_MODE_EGA = 1,
    CLEAR_MODE_TANDY = 2,

    SOUND_MODE_PSG = 0,
    SOUND_MODE_PC_SPEAKER = 1,
    SOUND_MODE_DISABLED = 2,

    REQUIRED_HEAP_BYTES = 100352u,
    HEAP_RESERVE_ADJUST = 1024u,

    WINDOW_BUFFER_0_SIZE = 2048,
    WINDOW_BUFFER_1_SIZE = 2048,
    WINDOW_BUFFER_2_SIZE = 1024,
    SCRIPT_BUFFER_SIZE = 7680,
    SCRATCH_0_SIZE = 1416,
    SCRATCH_1_SIZE = 2340,
    SCRATCH_2_SIZE = 1024,

    SCREEN_HEIGHT = 200,
    CGA_ROW_STRIDE = 5u,
    EGA_ROW_BYTES = 40,
    TANDY_BANK_COUNT = 4u,
    TANDY_ROW_STRIDE = 10u,
    DISPLAY_PLANE_BASE_A = 47104u,
    DISPLAY_PLANE_BASE_B = 47616u,
    DISPLAY_PLANE_STEP = 512u,

    CHECK_FILE_RECORD_SIZE = 128,
    AREA_SLOT_FIRST = 1,
    AREA_SLOT_LAST = 2,
    WALL_PAIR_FIRST = 2,
    WALL_PAIR_LAST = 3,
    LOADING_BANNER_ROW = 24,
    LOADING_BANNER_ATTR = 10,

    STARTUP_DATA_OFFSET = 2,
    STARTUP_DATA_BYTES = 2064,
    STARTUP_SOUND_STATE = 100,
    STARTUP_CLOCK_SEED = 39168u,
    DEFAULT_PARTY_X = 15,
    DEFAULT_PARTY_Y = 1,
    DEFAULT_PARTY_FACING = 6,
    STARTUP_PICTURE_FIRST_SLOT = 13,
    STARTUP_PICTURE_COUNT = 12,
    STARTUP_PICTURE_LAST_PAIR = 25,

    TITLE_ANIMATION_STEP = 5,
    TITLE_WAIT_SECONDS = 5,
    TITLE_CHIME_THRESHOLD = 50000u,
    TITLE_CHIME_RANDOM_SPAN = 4,
    TITLE_CHIME_REPEAT_SPAN = 3,
    CHIME_COLOR_LOW = 9,
    CHIME_COLOR_MID = 11,
    CHIME_COLOR_HIGH = 15,
    CHIME_COLOR_REST = 1,
    CHIME_LONG_MS = 150,
    CHIME_MID_MS = 100,
    CHIME_SHORT_MS = 50,
    HUNDREDTHS_PER_SECOND = 100,

    CODEWORD_ENTRY_COUNT = 13,
    CODEWORD_FRAME_LEFT = 1,
    CODEWORD_FRAME_TOP = 1,
    CODEWORD_FRAME_RIGHT = 38,
    CODEWORD_FRAME_BOTTOM = 22,
    CODEWORD_ANSWER_MAX_LEN = 6,
    CODEWORD_INPUT_ATTR = 13,
    CODEWORD_LABEL_ATTR = 10,
    CODEWORD_VALUE_ATTR = 12,
    DIGIT_CHAR_BASE = '@',
    SINGLE_DIGIT_SENTINEL = 255,

    PALETTE_INDEX_A = 0xCA,
    PALETTE_INDEX_B = 0xCB,
    PALETTE_COLOR_A = 4,
    PALETTE_COLOR_B = 0,
    BIOS_FN_GET_VIDEO_MODE = 15
};

/* Adjust the heap limit downward by 1024 units and mirror it to the backup pair. */
static void shrink_heap_limit(void)
{
    uint16_t adjusted = (uint16_t)(startup_heap_limit_b - HEAP_RESERVE_ADJUST);
    startup_backup_heap_a = startup_heap_limit_a;
    startup_backup_heap_b = adjusted;
    startup_heap_limit_a = startup_backup_heap_a;
    startup_heap_limit_b = startup_backup_heap_b;
}

/* Read one line from the startup configuration file and cap it to 255 bytes. */
static void read_config_line(char *dst, size_t dst_size)
{
    text_read_line(&startup_config_file, dst, dst_size);
    text_skip_line(&startup_config_file);
    dst[dst_size - 1] = '\0';
}

/* Configure video mode and screen-clear mode based on the config letter ('E', 'T', or default). */
static void apply_startup_video_mode(uint8_t choice)
{
    if (choice == 'E') {
        screen_clear_mode = CLEAR_MODE_EGA;
        set_video_mode(VIDEO_MODE_EGA);
        active_video_page = 0;
        secondary_video_page = 0;
        select_video_page(active_video_page);
        set_ega_draw_page_base(secondary_video_page);
    } else if (choice == 'T') {
        screen_clear_mode = CLEAR_MODE_TANDY;
        shrink_heap_limit();
        set_video_mode(VIDEO_MODE_TANDY);
    } else {
        screen_clear_mode = CLEAR_MODE_CGA;
        set_video_mode(VIDEO_MODE_CGA);
    }
}

/* Populate the 200-entry CGA, EGA, and Tandy display row base tables. */
static void build_video_row_tables(void)
{
    for (uint16_t y = 0; y < SCREEN_HEIGHT; y++) {
        uint16_t cga_bank = (y & 1u) ? DISPLAY_PLANE_BASE_B : DISPLAY_PLANE_BASE_A;
        cga_row_bases[y] = (uint16_t)((y >> 1) * CGA_ROW_STRIDE + cga_bank);
        ega_row_offsets[y] = (uint16_t)(y * EGA_ROW_BYTES);

        uint16_t rem = (uint16_t)(y % TANDY_BANK_COUNT);
        uint16_t tandy_bank = (uint16_t)(DISPLAY_PLANE_BASE_A + rem * DISPLAY_PLANE_STEP);
        tandy_row_bases[y] = (uint16_t)((y >> 2) * TANDY_ROW_STRIDE + tandy_bank);
    }
}

/* Reset startup flags, default party coordinates, and driver parameters. */
static void reset_startup_defaults(void)
{
    memset(startup_zero_a, 0, sizeof(startup_zero_a));
    memset(startup_zero_b, 0, sizeof(startup_zero_b));
    memset(window_buffer_0, 0, WINDOW_BUFFER_0_SIZE);
    memset(window_buffer_1, 0, WINDOW_BUFFER_1_SIZE);
    memset(window_buffer_2, 0, WINDOW_BUFFER_2_SIZE);
    memset(script_buffer, 0, SCRIPT_BUFFER_SIZE);
    memset(startup_zero_c, 0, sizeof(startup_zero_c));

    for (int i = AREA_SLOT_FIRST; i <= AREA_SLOT_LAST; i++) {
        loaded_area_slots[i][0] = 0;
        loaded_area_slots[i][1] = 0;
    }

    memset(startup_zero_d, 0, sizeof(startup_zero_d));
    startup_word_a = 0;
    startup_word_b = 0;
    memset(startup_zero_e, 0, sizeof(startup_zero_e));

    default_party_x = DEFAULT_PARTY_X;
    default_party_y = DEFAULT_PARTY_Y;
    default_party_facing = DEFAULT_PARTY_FACING;
    memset(bash_menu_flags, 1, sizeof(bash_menu_flags));

    startup_word_c = 0;
    startup_word_d = 1;
    for (int i = WALL_PAIR_FIRST; i <= WALL_PAIR_LAST; i++) {
        loaded_wall_pairs[i][0] = UINT16_MAX;
        loaded_wall_pairs[i][1] = UINT16_MAX;
    }

    music_enabled = 1;
    picture_enabled = 1;
    debug_hotkey_flag = 0;
    glyph_delay_enabled = 1;
    game_mode_flag = 0;
    startup_word_e = 0;
    party_head_member = NULL;
    party_active_member = NULL;
    game_clock_seed = STARTUP_CLOCK_SEED;
    delay_calibration = 1;
    startup_byte_a = 0;
    resource_file_number = 1;
    saved_resource_file_number = 1;
    startup_word_f = 1;
    startup_word_g = 1;
    startup_byte_b = 0;
    startup_byte_c = 1;
    startup_byte_d = 1;
    startup_byte_e = 0;
    startup_word_h = 1;
    startup_byte_f = 0;
    startup_byte_g = 0;
    startup_byte_h = 0;
    script_box_cleared = 0;
    startup_byte_i = 0;
    has_script_picture_request = 0;
    startup_byte_j = 0;
    startup_byte_k = 1;
    message_area_cleared = 0;
    disk_prompt_mode = 0;
    startup_byte_l = 0;
    startup_byte_m = 0xFF;
    save_succeeded_flag = 0;
    startup_byte_n = 0xE8;
    startup_byte_o = 0xDB;
    startup_byte_p = 0;
    sound_active_state = 0;
}

/* Read the initial header block from the startup data file. */
static void load_startup_data_header(void)
{
    char prompt[256];

    snprintf(prompt, sizeof(prompt), "%s%c%s",
             disk_prompt_table[resource_file_number],
             active_drive_letter,
             game_text(TEXT_STARTUP_DATA_EXTENSION));

    startup_data_loaded = open_data_file(game_text(TEXT_STARTUP_ASSET_LABEL),
                                         prompt, false, &startup_data_file) ? 1 : 0;
    file_reset(&startup_data_file, 1);
    file_seek(&startup_data_file, STARTUP_DATA_OFFSET);
    file_block_read(&startup_data_file, startup_data_header, STARTUP_DATA_BYTES,
                    &startup_data_bytes_read);
    file_close(&startup_data_file);
}

/* Play one short palette-register chime step and pause. */
static void title_chime_step(uint8_t color, uint16_t duration_ms)
{
    stage_and_dispatch_palette_register(1, color);
    crt_delay_ms(duration_ms);
}

/* Wait on the title screen until a key is pressed or the deadline passes. */
static void wait_on_title_screen(uint32_t deadline)
{
    uint32_t accumulator = 0;

    for (;;) {
        if (screen_clear_mode == CLEAR_MODE_EGA) {
            accumulator += random_below_word(TITLE_CHIME_RANDOM_SPAN);
            if ((int16_t)(accumulator >> 16) > 0 ||
                ((int16_t)(accumulator >> 16) == 0 && (uint16_t)accumulator > TITLE_CHIME_THRESHOLD)) {
                accumulator = 0;
                uint8_t repeats = (uint8_t)(random_below_word(TITLE_CHIME_REPEAT_SPAN) + 1u);
                /* Original loop test is inclusive, so the chime plays repeats + 1 times. */
                for (uint8_t i = 0; i <= repeats; i++) {
                    title_chime_step(CHIME_COLOR_LOW, CHIME_LONG_MS);
                    title_chime_step(CHIME_COLOR_MID, CHIME_MID_MS);
                    title_chime_step(CHIME_COLOR_HIGH, CHIME_SHORT_MS);
                    title_chime_step(CHIME_COLOR_MID, CHIME_MID_MS);
                    title_chime_step(CHIME_COLOR_LOW, CHIME_LONG_MS);
                    stage_and_dispatch_palette_register(1, CHIME_COLOR_REST);
                }
            }
        }

        if (crt_key_pressed()) {
            return;
        }
        uint32_t now = read_dos_clock_hundredths();
        int16_t now_hi = (int16_t)(now >> 16);
        int16_t dl_hi = (int16_t)(deadline >> 16);
        if (now_hi > dl_hi ||
            (now_hi == dl_hi && (uint16_t)now >= (uint16_t)deadline)) {
            return;
        }
    }
}

/* Draw one code-word challenge digit encoded relative to '@'. */
static void draw_codeword_digit(uint8_t col, uint8_t row, uint8_t value)
{
    render_repeated_glyph(col, row, CODEWORD_VALUE_ATTR, 1,
                          (uint8_t)(value + DIGIT_CHAR_BASE), 0);
}

/* Retry opening the startup check file, then open the startup configuration file. */
static void open_startup_check_and_config(void)
{
    /* Retry opening the startup check file until it succeeds. */
    do {
        file_assign(&startup_check_file, game_text(TEXT_STARTUP_CHECK_FILENAME));
        file_reset(&startup_check_file, CHECK_FILE_RECORD_SIZE);
        startup_check_status = (uint8_t)file_io_result();
        if (startup_check_status != 0) {
            text_write_line(game_text(TEXT_STARTUP_MISSING_FILE_PROMPT));
            startup_config_choice = read_key_with_hotkeys();
        }
    } while (startup_check_status != 0);
    file_close(&startup_check_file);

    startup_flag_byte = 0;
    text_assign(&startup_config_file, game_text(TEXT_STARTUP_CONFIG_FILENAME));
    text_reset(&startup_config_file);
    if (file_io_result() != 0) {
        text_write_line(game_text(TEXT_STARTUP_CONFIG_OPEN_ERROR));
        platform_exit_program(0);
    }
}

/* Verify that enough heap memory is available and that startup hardware checks succeeded. */
static void verify_startup_memory_and_hardware(void)
{
    uint32_t available = runtime_available_memory();
    uint32_t needed = REQUIRED_HEAP_BYTES - runtime_heap_size();
    /* Original compares needed and available memory as signed 32-bit values. */
    if ((int32_t)needed <= (int32_t)available) {
        runtime_set_heap_size(REQUIRED_HEAP_BYTES);
    } else {
        char message[256];
        restore_video_mode();
        snprintf(message, sizeof(message), "%s%lu%s",
                 game_text(TEXT_STARTUP_LOW_MEMORY_PREFIX),
                 (unsigned long)needed,
                 game_text(TEXT_STARTUP_LOW_MEMORY_SUFFIX));
        text_write_line(message);
        platform_exit_program(0);
    }

    if (startup_hardware_error != 0) {
        restore_video_mode();
        text_write_line(game_text(TEXT_STARTUP_HARDWARE_ERROR));
        platform_exit_program(0);
    }
}

/* Read the sound mode selector, adjust the heap limit, and silence the driver. */
static void apply_startup_sound_config(void)
{
    startup_config_choice = (uint8_t)text_read_char(&startup_config_file);
    text_skip_line(&startup_config_file);
    if (startup_config_choice == 'T') {
        sound_mode = SOUND_MODE_PSG;
    } else if (startup_config_choice == 'P') {
        sound_mode = SOUND_MODE_PC_SPEAKER;
    } else {
        sound_mode = SOUND_MODE_DISABLED;
    }

    /* Original shrinks the heap limit a second time here (even after Tandy mode). */
    shrink_heap_limit();
    save_sound_mode_and_silence();
}

/* Check startup files, load configuration, select video/sound modes, and verify available memory. */
void initialize_startup_config(void)
{
    check_required_overlay_file();
    runtime_enable_file_sharing();
    open_startup_check_and_config();

    startup_config_choice = (uint8_t)text_read_char(&startup_config_file);
    text_skip_line(&startup_config_file);

    bios_video_regs.ah = BIOS_FN_GET_VIDEO_MODE;
    bios_video_call(&bios_video_regs);
    previous_video_mode = bios_video_regs.al;
    current_video_mode = previous_video_mode;

    apply_startup_video_mode(startup_config_choice);
    verify_startup_memory_and_hardware();
    apply_startup_sound_config();

    read_config_line(archive_base_path, sizeof(archive_base_path));
    read_config_line(save_directory_path, sizeof(save_directory_path));

    startup_config_choice = (uint8_t)text_read_char(&startup_config_file);
    text_skip_line(&startup_config_file);
    fast_mode_flag = (startup_config_choice == 'F') ? 1 : 0;

    text_close(&startup_config_file);
}

/* Repeatedly check for the required overlay file, prompting for a keypress between retries. */
void check_required_overlay_file(void)
{
    bool found;
    do {
        found = probe_file_exists(game_text(TEXT_REQUIRED_OVERLAY_FILENAME));
        if (!found) {
            text_write_line(game_text(TEXT_REQUIRED_OVERLAY_MISSING_PROMPT));
            (void)read_key_with_hotkeys();
        }
    } while (!found);
}

/* Allocate the startup window, script, and scratch buffers and initialize startup bitmaps. */
static void allocate_startup_buffers_and_bitmaps(void)
{
    window_buffer_0 = runtime_alloc_raw(WINDOW_BUFFER_0_SIZE);
    window_buffer_1 = runtime_alloc_raw(WINDOW_BUFFER_1_SIZE);
    window_buffer_2 = runtime_alloc_raw(WINDOW_BUFFER_2_SIZE);
    script_buffer = runtime_alloc_raw(SCRIPT_BUFFER_SIZE);
    startup_scratch_0 = runtime_alloc_raw(SCRATCH_0_SIZE);
    startup_scratch_1 = runtime_alloc_raw(SCRATCH_1_SIZE);
    startup_scratch_2 = runtime_alloc_raw(SCRATCH_2_SIZE);

    construct_bitmap_object(8, 1, 1, 0, &startup_bitmap_0);
    construct_bitmap_object(168, 21, 1, 0, &startup_bitmap_1);
    construct_bitmap_object(24, 3, 1, 0, &startup_bitmap_2);
}

/* Load the startup bitmap objects and picture-pair slots from the root archive directory. */
static void load_startup_artwork(void)
{
    load_bitmap_object_from_archive(game_text(TEXT_STARTUP_BITMAP_ASSET_NAME),
                                    1, 0, 0, &startup_picture_pair_a);
    load_bitmap_object_from_archive(game_text(TEXT_STARTUP_BITMAP_ASSET_NAME),
                                    2, 0, 0, &startup_picture_pair_b);

    for (uint8_t i = 0; i < STARTUP_PICTURE_COUNT; i++) {
        load_picture_pair_into_slot(game_text(TEXT_STARTUP_PICTURE_ASSET_NAME),
                                    i, (uint8_t)(i + STARTUP_PICTURE_FIRST_SLOT));
    }
    load_picture_pair_into_slot(game_text(TEXT_STARTUP_PICTURE_ASSET_NAME),
                                STARTUP_PICTURE_LAST_PAIR, STARTUP_PICTURE_LAST_PAIR);
}

/* Allocate startup buffers, build display row tables, initialize bitmaps, and load initial data. */
void initialize_startup_windows_and_assets(void)
{
    allocate_startup_buffers_and_bitmaps();

    memset(startup_table_a, 0, sizeof(startup_table_a));
    memset(startup_table_b, 0, sizeof(startup_table_b));
    memset(startup_table_c, 0xFF, sizeof(startup_table_c));
    memset(startup_table_d, 0, sizeof(startup_table_d));

    build_video_row_tables();
    reset_startup_defaults();
    set_sound_active_state(STARTUP_SOUND_STATE);

    strncpy(saved_archive_base_path, archive_base_path, sizeof(saved_archive_base_path) - 1);
    saved_archive_base_path[sizeof(saved_archive_base_path) - 1] = '\0';
    archive_base_path[0] = '\0';

    load_ega_font_block();
    clear_status_row_with_spaces();
    print_pascal_string_at(0, LOADING_BANNER_ROW, LOADING_BANNER_ATTR,
                           game_text(TEXT_STARTUP_LOADING_BANNER));

    stage_and_dispatch_palette_register(PALETTE_INDEX_A, PALETTE_COLOR_A);
    stage_and_dispatch_palette_register(PALETTE_INDEX_B, PALETTE_COLOR_B);

    load_startup_artwork();
    load_startup_data_header();

    strncpy(archive_base_path, saved_archive_base_path, sizeof(archive_base_path) - 1);
    archive_base_path[sizeof(archive_base_path) - 1] = '\0';

    clear_status_row_with_spaces();
    runtime_randomize();
    install_spell_procedure_pointers();
    install_effect_dispatch_pointers();
}

/* Display the title screen bitmap and optionally animate its palette while waiting for a key. */
void gate_title_screen_palette(void)
{
    struct bitmap_object title_bitmap = {0};
    char saved_path[41];

    strncpy(saved_path, archive_base_path, sizeof(saved_path) - 1);
    saved_path[sizeof(saved_path) - 1] = '\0';
    archive_base_path[0] = '\0';

    load_bitmap_object_from_archive(game_text(TEXT_TITLE_ASSET_NAME), 1, 0, 0, &title_bitmap);
    blit_bitmap_to_video(0, 0, &title_bitmap);
    draw_title_animation_step(TITLE_ANIMATION_STEP);

    if (title_gate_enabled == 0) {
        strncpy(archive_base_path, saved_path, sizeof(archive_base_path) - 1);
        archive_base_path[sizeof(archive_base_path) - 1] = '\0';
        return;
    }

    load_bitmap_object_from_archive(game_text(TEXT_TITLE_ASSET_NAME), 2, 0, 0, &title_bitmap);
    strncpy(archive_base_path, saved_path, sizeof(archive_base_path) - 1);
    archive_base_path[sizeof(archive_base_path) - 1] = '\0';

    blit_bitmap_to_video(0, 0, &title_bitmap);
    release_bitmap_object(&title_bitmap);

    uint32_t deadline = read_dos_clock_hundredths() + (uint32_t)TITLE_WAIT_SECONDS * HUNDREDTHS_PER_SECOND;
    wait_on_title_screen(deadline);
    return_without_key_poll();
    draw_title_credits();
}

/* Draw the startup code-word challenge box and read the player's answer. */
void prompt_startup_code_word(void)
{
    uint16_t row = random_below_word(CODEWORD_ENTRY_COUNT);
    const struct codeword_entry *entry = &codeword_table[row];
    char line_text[256];
    char answer[41];

    draw_frame_with_optional_centered_caption(CODEWORD_FRAME_LEFT, CODEWORD_FRAME_TOP,
                                              CODEWORD_FRAME_RIGHT, CODEWORD_FRAME_BOTTOM, 0, 0,
                                              game_text(TEXT_CODEWORD_BOX_TITLE));
    print_pascal_string_at(1, 1, CODEWORD_LABEL_ATTR, game_text(TEXT_CODEWORD_HEADER_LINE_1));
    print_pascal_string_at(1, 2, CODEWORD_LABEL_ATTR, game_text(TEXT_CODEWORD_HEADER_LINE_2));
    print_pascal_string_at(1, 5, CODEWORD_LABEL_ATTR, game_text(TEXT_CODEWORD_PAGE_LABEL));
    draw_codeword_digit(8, 6, entry->page_digit_1);
    draw_codeword_digit(9, 6, entry->page_digit_2);

    print_pascal_string_at(1, 8, CODEWORD_LABEL_ATTR, game_text(TEXT_CODEWORD_LINE_LABEL));
    draw_codeword_digit(8, 9, entry->line_digit_1);
    if (entry->line_digit_2 != SINGLE_DIGIT_SENTINEL) {
        draw_codeword_digit(9, 9, entry->line_digit_2);
    }

    print_pascal_string_at(1, 11, CODEWORD_LABEL_ATTR, game_text(TEXT_CODEWORD_WORD_LABEL));
    snprintf(line_text, sizeof(line_text), "%s%s",
             game_text(TEXT_CODEWORD_SEPARATOR), entry->word_label);
    print_pascal_string_at(1, 13, CODEWORD_VALUE_ATTR, line_text);
    print_pascal_string_at(1, 14, CODEWORD_LABEL_ATTR, game_text(TEXT_CODEWORD_READING_DIRECTION));
    return_without_key_poll();
    edit_bottom_row_text(answer, sizeof answer, game_text(TEXT_CODEWORD_INPUT_PROMPT),
                         CODEWORD_INPUT_ATTR, CODEWORD_ANSWER_MAX_LEN);

    /* Original compares the entered answer with the table entry and discards the result. */
    (void)strcmp(answer, entry->answer);
}
