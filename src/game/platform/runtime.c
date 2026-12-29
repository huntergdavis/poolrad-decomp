#include "../common/runtime.h"


#include <stdio.h>
#include <string.h>

enum {
    HEAP_ERROR_ATTR = 14,
    BLOCK_ALIGN_MASK = 7,
    BIOS_FN_SET_VIDEO_MODE = 0,

    INITIAL_VIEW_A = 11,
    INITIAL_VIEW_B = 0,
    INITIAL_VIEW_C = 7,
    INITIAL_VIEW_D = 6
};

/* Round a 16-bit allocation size up to the next multiple of eight bytes. */
static uint16_t round_up_to_8(uint16_t size)
{
    return (uint16_t)((uint16_t)(size + BLOCK_ALIGN_MASK) & (uint16_t)~BLOCK_ALIGN_MASK);
}

/* Print a heap-error status prompt on row 24. */
static void show_heap_error_prompt(enum text_id text_id)
{
    char message[41];
    snprintf(message, sizeof(message), "%s", game_text(text_id));
    prompt_on_status_line(HEAP_ERROR_ATTR, message);
}

/* Program entry point: initialize display/assets, check startup prompt, run menus/game, and exit. */
void enter_main_program(void)
{
    char arg1[256];

    if (game_texts_load("START.EXE", "GAME.OVR") != 0) {
        fputs("Unable to initialize game text from START.EXE and GAME.OVR.\n", stderr);
        platform_exit_program(1);
        return;
    }
    initialize_startup_windows_and_assets();
    runtime_command_arg(1, arg1, sizeof(arg1));
    if (strcmp(arg1, game_text(TEXT_STARTUP_SKIP_TITLE_ARG)) != 0) {
        gate_title_screen_palette();
        prompt_startup_code_word();
    }

    dispatch_main_party_menu(&current_game);
    store_view_parameters(INITIAL_VIEW_A, INITIAL_VIEW_B, INITIAL_VIEW_C, INITIAL_VIEW_D);
    run_gameplay_loop(&current_game);
    restore_sound_and_video_then_quit();
    platform_exit_program(0);
}

/* Handle a heap allocation failure, optionally prompting to save the game before quitting. */
int heap_error_hook(uint16_t requested_size)
{
    /* Original returns an uninitialized stack word when requested_size is zero. */
    if (requested_size == 0) {
        return 0;
    }

    uint8_t finished = 0;
    do {
        show_heap_error_prompt(TEXT_HEAP_ERROR_PROMPT);
        if (allow_heap_save_flag != 0) {
            save_game_to_selected_slot();
            finished = save_succeeded_flag;
        } else {
            finished = 1;
            show_heap_error_prompt(TEXT_HEAP_ERROR_NO_SAVE_MESSAGE);
        }
    } while (finished == 0);

    restore_sound_and_video_then_quit();
    return 0;
}

/* Install the heap error hook callback. */
void install_heap_error_hook(void)
{
    installed_heap_error_hook = heap_error_hook;
}

/* Free a runtime heap block whose size is rounded up to a multiple of eight bytes. */
void free_aligned_block(void **ptr, uint16_t size)
{
    runtime_free_raw(*ptr, round_up_to_8(size));
}

/* Allocate a runtime heap block whose size is rounded up to a multiple of eight bytes. */
void allocate_aligned_block(void **ptr, uint16_t size)
{
    *ptr = runtime_alloc_raw(round_up_to_8(size));
}

/* Restore sound and video modes and terminate the program with exit code zero. */
void restore_sound_and_video_then_quit(void)
{
    sound_mode = saved_sound_mode;
    dispatch_sound_command(startup_sound_command);

    bios_video_regs.ah = BIOS_FN_SET_VIDEO_MODE;
    bios_video_regs.al = previous_video_mode;
    bios_video_call(&bios_video_regs);

    platform_exit_program(0);
}
