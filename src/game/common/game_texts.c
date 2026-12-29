#include "texts.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Offsets describe one audited DOS release. These fingerprints identify the
 * edition; they are not an authentication or trust check for external files. */
enum { START_SIZE = 65231, OVERLAY_SIZE = 206105, HEADER_SIZE = 0x200,
       RESIDENT_SIZE = 0x10bf0 };
enum source { RESIDENT, OVERLAY, UNBOUND };
enum encoding { PASCAL, PASCAL_BYTES, RAW7 };
struct location { enum source source; uint32_t offset; uint8_t length; enum encoding encoding; };
static const struct location catalog[TEXT_ID_COUNT] = {
#include "text_locations.inc"
};
static char texts[TEXT_ID_COUNT][256];
static int ready;

static int read_edition(const char *path, uint8_t *buffer, size_t size, uint64_t expected)
{
    if (!path)
        return 0;
    FILE *file = fopen(path, "rb");
    if (!file)
        return 0;
    int valid = fread(buffer, 1, size, file) == size && fgetc(file) == EOF && !ferror(file);
    fclose(file);
    if (!valid)
        return 0;
    uint64_t fingerprint = UINT64_C(14695981039346656037);
    for (size_t i = 0; i < size; ++i)
        fingerprint = (fingerprint ^ buffer[i]) * UINT64_C(1099511628211);
    return fingerprint == expected;
}

/* Follow the pinned START.EXE bootstrap's backward B0/B2 RLE expansion.
 * See the bench's tools/overlay/resident_loader_map.py for provenance. */
static int unpack_start(const uint8_t *file, uint8_t *image)
{
    memcpy(image, file + HEADER_SIZE, START_SIZE - HEADER_SIZE);
    int src = 0xf71e, dest = RESIDENT_SIZE - 1;
    for (;;) {
        if (src < 2)
            return 0;
        unsigned control = image[src];
        int count = image[src - 2] | (image[src - 1] << 8);
        src -= 3;
        if (count == 0 || count > dest + 1)
            return 0;
        if ((control & 0xfe) == 0xb0) {
            if (src < 0)
                return 0;
            memset(image + dest - count + 1, image[src--], (size_t)count);
            dest -= count;
        } else if ((control & 0xfe) == 0xb2) {
            if (count > src + 1)
                return 0;
            while (count--)
                image[dest--] = image[src--];
        } else {
            return 0;
        }
        if (control & 1)
            return src == 0x150 && dest == 0x150;
    }
}

int game_texts_load(const char *start_exe, const char *game_ovr)
{
    uint8_t *exe = malloc(START_SIZE);
    uint8_t *ovr = malloc(OVERLAY_SIZE);
    uint8_t *resident = calloc(RESIDENT_SIZE, 1);
    int ok = exe && ovr && resident &&
        read_edition(start_exe, exe, START_SIZE, UINT64_C(0x16084a9e752934be)) &&
        read_edition(game_ovr, ovr, OVERLAY_SIZE, UINT64_C(0x5b7810f7d379f0d4)) &&
        unpack_start(exe, resident);
    for (size_t i = 0; ok && i < TEXT_ID_COUNT; ++i) {
        const struct location *loc = &catalog[i];
        const uint8_t *data = loc->source == OVERLAY ? ovr : resident;
        size_t size = loc->source == OVERLAY ? OVERLAY_SIZE : RESIDENT_SIZE;
        size_t at = loc->offset, n = loc->length;
        if (loc->source == UNBOUND)
            continue;
        if (loc->encoding != RAW7) {
            ok = at < size && n < size - at && data[at] == n;
            if (ok && loc->encoding == PASCAL)
                ok = !memchr(data + at + 1, 0, n);
        } else {
            ok = at <= size && n <= size - at;
            for (size_t j = 0; ok && j < n; ++j)
                ok = (data[at + j] & 0x7fu) != 0;
        }
    }
    if (ok) {
        for (size_t i = 0; i < TEXT_ID_COUNT; ++i) {
            const struct location *loc = &catalog[i];
            const uint8_t *data = loc->source == OVERLAY ? ovr : resident;
            if (loc->source == UNBOUND)
                continue;
            if (loc->encoding != RAW7) {
                memcpy(texts[i], data + loc->offset + 1, loc->length);
            } else {
                for (size_t j = 0; j < loc->length; ++j)
                    texts[i][j] = (char)(data[loc->offset + j] & 0x7fu);
            }
            texts[i][loc->length] = '\0';
        }
        ready = 1;
    }
    free(resident);
    free(ovr);
    free(exe);
    return ok ? 0 : -1;
}

const char *game_text(enum text_id id)
{
    if (!ready || (unsigned)id >= TEXT_ID_COUNT) {
        fputs("game_text: catalog not initialized or unknown ID\n", stderr);
        abort();
    }
    if (catalog[id].source == UNBOUND) {
        fprintf(stderr, "game_text: unbound text ID %u\n", (unsigned)id);
        abort();
    }
    return texts[id];
}
