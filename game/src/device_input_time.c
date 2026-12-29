#include "device.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum {
    TIMER_IRQ_VECTOR = 8,
    MAX_POLL_STEP_MS = 20
};

/* Append one DOS key byte (ASCII or 0 + scancode) to the keyboard ring buffer. */
void dev_enqueue_key(uint8_t byte)
{
    if (g_dev.key_count >= DEV_KEY_QUEUE_SIZE)
        return;
    g_dev.key_queue[g_dev.key_tail] = byte;
    g_dev.key_tail = (g_dev.key_tail + 1u) % DEV_KEY_QUEUE_SIZE;
    g_dev.key_count++;
}

/* Convert a neutral pr_event into DOS keyboard queue bytes or pointer state. */
void dev_enqueue_pr_event(const pr_event *ev)
{
    if (!ev)
        return;

    switch (ev->type) {
    case PR_EVENT_QUIT:
        g_dev.quit_requested = true;
        break;
    case PR_EVENT_POINTER:
        g_dev.pointer.x = ev->x;
        g_dev.pointer.y = ev->y;
        g_dev.pointer.buttons = ev->buttons;
        g_dev.pointer.active = true;
        break;
    case PR_EVENT_KEY:
        if (!ev->down)
            break;
        if (ev->key >= 0x20u && ev->key <= 0x7Eu) {
            uint8_t ch = (uint8_t)ev->key;
            if ((ev->mods & PR_MOD_CTRL) != 0)
                ch = (uint8_t)(toupper(ch) - 'A' + 1);
            dev_enqueue_key(ch);
            break;
        }
        switch (ev->key) {
        case PR_KEY_ENTER:     dev_enqueue_key(0x0D); break;
        case PR_KEY_ESCAPE:    dev_enqueue_key(0x1B); break;
        case PR_KEY_BACKSPACE: dev_enqueue_key(0x08); break;
        case PR_KEY_TAB:       dev_enqueue_key(0x09); break;
        case PR_KEY_UP:        dev_enqueue_key(0x00); dev_enqueue_key(72); break;
        case PR_KEY_DOWN:      dev_enqueue_key(0x00); dev_enqueue_key(80); break;
        case PR_KEY_LEFT:      dev_enqueue_key(0x00); dev_enqueue_key(75); break;
        case PR_KEY_RIGHT:     dev_enqueue_key(0x00); dev_enqueue_key(77); break;
        case PR_KEY_HOME:      dev_enqueue_key(0x00); dev_enqueue_key(71); break;
        case PR_KEY_END:       dev_enqueue_key(0x00); dev_enqueue_key(79); break;
        case PR_KEY_PAGE_UP:   dev_enqueue_key(0x00); dev_enqueue_key(73); break;
        case PR_KEY_PAGE_DOWN: dev_enqueue_key(0x00); dev_enqueue_key(81); break;
        case PR_KEY_DELETE:    dev_enqueue_key(0x00); dev_enqueue_key(83); break;
        default:
            if (ev->key >= PR_KEY_F1 && ev->key <= PR_KEY_F10) {
                dev_enqueue_key(0x00);
                dev_enqueue_key((uint8_t)(59 + (ev->key - PR_KEY_F1)));
            }
            break;
        }
        break;
    case PR_EVENT_TEXT:
        if (ev->codepoint >= 0x20u && ev->codepoint <= 0x7Eu)
            dev_enqueue_key((uint8_t)ev->codepoint);
        break;
    default:
        break;
    }
}

/* Read elapsed milliseconds since dev_init from pr_plat. */
static uint32_t current_ms(void)
{
    if (!g_dev.plat || !g_dev.plat->time || !g_dev.plat->time->ticks_ms)
        return 0;
    return g_dev.plat->time->ticks_ms(g_dev.plat->time->user);
}

/* Advance the emulated PIT timer and audio streams for elapsed milliseconds. */
void dev_advance_ms(uint32_t delta_ms)
{
    if (delta_ms == 0)
        return;

    uint16_t div = g_dev.audio.pit_channel0_divisor;
    if (div == 0)
        div = DEV_DEFAULT_PIT_DIVISOR;

    uint32_t period_us = (uint32_t)(((uint64_t)div * 1000000ull) / DEV_PIT_CLOCK_HZ);
    if (period_us == 0)
        period_us = 4225;

    g_dev.audio.timer_accum_us += delta_ms * 1000u;
    interrupt_handler handler = g_dev.irq_vectors[TIMER_IRQ_VECTOR];
    while (g_dev.audio.timer_accum_us >= period_us) {
        g_dev.audio.timer_accum_us -= period_us;
        g_dev.virtual_ticks++;
        if (handler && !g_dev.in_timer_irq) {
            g_dev.in_timer_irq = true;
            handler();
            g_dev.in_timer_irq = false;
        }
    }

    dev_audio_render_for_ms(delta_ms);
    dev_tick_check_limit();
}

/* Drain pending host events, present dirty video frames, and advance timer/audio. */
void dev_pump_events(void)
{
    if (g_dev.plat && g_dev.plat->input && g_dev.plat->input->poll_event) {
        pr_event ev;
        while (g_dev.plat->input->poll_event(g_dev.plat->input->user, &ev))
            dev_enqueue_pr_event(&ev);
    }

    uint32_t now = current_ms();
    uint32_t delta = now - g_dev.last_pump_ms;
    g_dev.last_pump_ms = now;
    if (delta > 0 && delta < 60000u)
        dev_advance_ms(delta);

    if (g_dev.frame_dirty)
        dev_video_present();

    if (g_dev.quit_requested && !g_dev.reached_stop) {
        g_dev.reached_stop = true;
        g_dev.exit_code = 0;
        fprintf(stderr, "%s: quit requested (frames=%u ticks=%u)\n",
                g_dev.opts.headless ? "headless" : "poolrad",
                (unsigned)g_dev.presented_frames, (unsigned)g_dev.virtual_ticks);
        if (g_dev.opts.dump_path[0]) {
            const char *ext = strrchr(g_dev.opts.dump_path, '.');
            if (ext && (strcmp(ext, ".png") == 0 || strcmp(ext, ".PNG") == 0))
                dev_write_png(g_dev.opts.dump_path);
            else
                dev_write_ppm(g_dev.opts.dump_path);
        }
        exit(0);
    }
}

/* Stop and dump the final picture when headless max_ticks is reached. */
void dev_tick_check_limit(void)
{
    if (!g_dev.opts.stop_at_max_ticks || g_dev.virtual_ticks < g_dev.opts.max_ticks)
        return;

    dev_video_present();
    if (g_dev.opts.dump_path[0]) {
        const char *ext = strrchr(g_dev.opts.dump_path, '.');
        if (ext && (strcmp(ext, ".png") == 0 || strcmp(ext, ".PNG") == 0))
            dev_write_png(g_dev.opts.dump_path);
        else
            dev_write_ppm(g_dev.opts.dump_path);
    }
    fprintf(stderr, "Reached max ticks (%u), presented %u frames.\n",
            (unsigned)g_dev.virtual_ticks, (unsigned)g_dev.presented_frames);
    exit(0);
}

/* Read local wall clock / virtual clock time as DOS hour, minute, second, hundredths. */
void dos_get_time(uint16_t *hour, uint16_t *minute, uint16_t *second, uint16_t *hundredths)
{
    dev_pump_events();
    if (g_dev.plat && g_dev.plat->time && g_dev.plat->time->wait && g_dev.opts.headless) {
        uint32_t now = current_ms();
        g_dev.plat->time->wait(g_dev.plat->time->user, now + 10u, PR_WAIT_INPUT | PR_WAIT_UNTIL);
        dev_pump_events();
    }

    pr_clock clk = { 12, 0, 0, 0 };
    if (g_dev.plat && g_dev.plat->time && g_dev.plat->time->local_time)
        g_dev.plat->time->local_time(g_dev.plat->time->user, &clk);

    if (hour) *hour = clk.hour;
    if (minute) *minute = clk.minute;
    if (second) *second = clk.second;
    if (hundredths) *hundredths = clk.hundredths;
}

/* Return the previously saved interrupt handler for an IRQ vector. */
interrupt_handler dos_get_interrupt_vector(uint8_t irq)
{
    return g_dev.irq_vectors[irq];
}

/* Install an interrupt handler for an IRQ vector. */
void dos_set_interrupt_vector(uint8_t irq, interrupt_handler handler)
{
    g_dev.irq_vectors[irq] = handler;
}

/* Chain to the saved interrupt handler if present. */
void dos_chain_interrupt(interrupt_handler previous)
{
    if (previous)
        previous();
}

/* Sleep/advance for the requested number of milliseconds through pr_plat. */
void crt_delay_ms(uint16_t milliseconds)
{
    dev_pump_events();
    if (!g_dev.plat || !g_dev.plat->time || !g_dev.plat->time->wait)
        return;

    uint32_t target = current_ms() + milliseconds;
    while ((int32_t)(target - current_ms()) > 0) {
        uint32_t now = current_ms();
        uint32_t step = target - now;
        if (step > MAX_POLL_STEP_MS)
            step = MAX_POLL_STEP_MS;
        g_dev.plat->time->wait(g_dev.plat->time->user, now + step, PR_WAIT_INPUT | PR_WAIT_UNTIL);
        dev_pump_events();
    }
}

/* Return true if a key byte is waiting in the keyboard queue. */
bool crt_key_pressed(void)
{
    dev_pump_events();
    if (g_dev.key_count == 0 && g_dev.opts.headless && g_dev.plat && g_dev.plat->time && g_dev.plat->time->wait) {
        uint32_t now = current_ms();
        g_dev.plat->time->wait(g_dev.plat->time->user, now + MAX_POLL_STEP_MS,
                               PR_WAIT_INPUT | PR_WAIT_UNTIL);
        dev_pump_events();
    }
    return g_dev.key_count > 0;
}

/* Wait for and remove the next key byte from the keyboard queue. */
uint8_t crt_read_key(void)
{
    dev_video_present();
    for (;;) {
        dev_pump_events();
        if (g_dev.key_count > 0) {
            uint8_t byte = g_dev.key_queue[g_dev.key_head];
            g_dev.key_head = (g_dev.key_head + 1u) % DEV_KEY_QUEUE_SIZE;
            g_dev.key_count--;
            return byte;
        }
        if (g_dev.plat && g_dev.plat->time && g_dev.plat->time->wait) {
            uint32_t now = current_ms();
            g_dev.plat->time->wait(g_dev.plat->time->user, now + MAX_POLL_STEP_MS,
                                   PR_WAIT_INPUT | PR_WAIT_UNTIL);
            /* If a headless host hit max waits or finished waiting without advancing time, stop cleanly. */
            if (current_ms() == now && g_dev.opts.headless && !g_dev.quit_requested) {
                dev_pump_events();
                if (g_dev.key_count == 0) {
                    fprintf(stderr, "headless: wait stalled with no queued keys (ticks=%u frames=%u)\n",
                            (unsigned)g_dev.virtual_ticks, (unsigned)g_dev.presented_frames);
                    platform_exit_program(0);
                }
            }
        }
    }
}

/* Display-layer alias for polling system events. */
void poll_system_events(void)
{
    dev_pump_events();
}

/* Display-layer alias returning elapsed milliseconds since startup. */
uint32_t get_tick_count(void)
{
    dev_pump_events();
    return current_ms() - g_dev.start_ms;
}

/* Display-layer alias for millisecond delay. */
void delay_milliseconds(uint32_t ms)
{
    while (ms > 0) {
        uint16_t step = ms > 60000u ? 60000u : (uint16_t)ms;
        crt_delay_ms(step);
        ms -= step;
    }
}

/* Display-layer pause helper matching the short game pacing delay. */
void display_pause(void)
{
    delay_by_calibration();
}

/* Display-layer alias for crt_key_pressed. */
bool key_pressed(void)
{
    return crt_key_pressed();
}

/* Display-layer alias for crt_read_key. */
uint8_t read_key(void)
{
    return crt_read_key();
}
