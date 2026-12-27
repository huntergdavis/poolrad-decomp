/* Open Watcom 386 / DOS/32A compile-only skeleton. NOT COMPILED.
 * No Allegro, DJGPP, original game data, or DOS toolchain is used in this stack. */
#include "target_video.h"

#include <conio.h>
#include <i86.h>
#include <string.h>

static unsigned video_mode(void)
{
    union REGS r;
    memset(&r, 0, sizeof r);
    r.h.ah = 0x0f;
    int386(0x10, &r, &r);
    return r.h.al & 0x7fu;
}

static void set_mode(unsigned mode)
{
    union REGS r;
    memset(&r, 0, sizeof r);
    r.h.al = (unsigned char)mode;
    int386(0x10, &r, &r);
}

static void present(void *user, const pr_frame *f)
{
    const pr_dos_video *v = user;
    volatile uint8_t __far *vram;
    unsigned x, y;
    if (!v->selector || f->format != PR_PIXELS_INDEX8 ||
        f->width != PR_FRAME_ORIGINAL_WIDTH || f->height != PR_FRAME_ORIGINAL_HEIGHT)
        return;

    outp(0x3c8, 0); /* DAC write index */
    for (x = 0; x < f->palette_count; ++x) {
        outp(0x3c9, f->palette[x].r >> 2);
        outp(0x3c9, f->palette[x].g >> 2);
        outp(0x3c9, f->palette[x].b >> 2);
    }
    vram = (volatile uint8_t __far *)MK_FP(v->selector, 0);
    for (y = 0; y < f->height; ++y) {
        const uint8_t *row = (const uint8_t *)f->pixels + (size_t)y * f->pitch;
        for (x = 0; x < f->width; ++x)
            vram[(size_t)y * f->width + x] = row[x];
    }
}

int pr_dos_video_open(pr_dos_video *v)
{
    union REGS r;
    memset(v, 0, sizeof *v);
    memset(&r, 0, sizeof r);
    r.w.ax = 0x0002; /* DPMI real-mode segment to descriptor; managed by host */
    r.w.bx = 0xa000;
    int386(0x31, &r, &r);
    if (r.x.cflag || !r.w.ax)
        return 0;
    v->selector = r.w.ax;
    v->previous_mode = video_mode();
    set_mode(0x13);
    if (video_mode() != 0x13u) {
        pr_dos_video_close(v);
        return 0;
    }
    v->service.user = v;
    v->service.pixel_formats = PR_CAN_INDEX8;
    v->service.max_width = PR_FRAME_ORIGINAL_WIDTH;
    v->service.max_height = PR_FRAME_ORIGINAL_HEIGHT;
    v->service.present = present;
    return 1;
}

void pr_dos_video_close(pr_dos_video *v)
{
    if (v->selector) {
        set_mode(v->previous_mode);
        v->selector = 0;
    }
}
