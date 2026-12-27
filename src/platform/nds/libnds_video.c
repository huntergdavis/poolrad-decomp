/* BlocksDS/libnds ARM9 compile-only skeleton. NOT COMPILED.
 * A fixed 1:1 crop is a bring-up fixture, not the DS product display policy. */
#include "target_video.h"

#include <nds.h>

#define BITMAP_WIDTH 512u

static void present(void *user, const pr_frame *f)
{
    const pr_nds_video *v = user;
    volatile uint16_t *vram;
    unsigned x, y;
    if (f->format != PR_PIXELS_INDEX8 || f->width != PR_FRAME_ORIGINAL_WIDTH ||
        f->height != PR_FRAME_ORIGINAL_HEIGHT)
        return;
    vram = (volatile uint16_t *)bgGetGfxPtr(v->background);
    /* VRAM needs halfword stores; the source can have any byte alignment. */
    for (x = 0; x < f->palette_count; ++x) {
        const pr_rgb *color = &f->palette[x];
        BG_PALETTE[x] = (uint16_t)RGB15(color->r >> 3, color->g >> 3, color->b >> 3);
    }
    for (y = 0; y < f->height; ++y) {
        const uint8_t *row = (const uint8_t *)f->pixels + (size_t)y * f->pitch;
        for (x = 0; x < f->width; x += 2u)
            vram[((size_t)y * BITMAP_WIDTH + x) / 2u] =
                (uint16_t)((unsigned)row[x] | (unsigned)row[x + 1u] << 8);
    }
}

int pr_nds_video_open(pr_nds_video *v)
{
    videoSetMode(MODE_5_2D);
    vramSetBankA(VRAM_A_MAIN_BG);
    v->background = bgInit(3, BgType_Bmp8, BgSize_B8_512x256, 0, 0);
    if (v->background < 0)
        return 0;
    bgScroll(v->background, 32, 4);
    bgUpdate();
    v->service = (pr_video){.user = v, .pixel_formats = PR_CAN_INDEX8,
        .max_width = PR_FRAME_ORIGINAL_WIDTH, .max_height = PR_FRAME_ORIGINAL_HEIGHT,
        .present = present};
    return 1;
}
