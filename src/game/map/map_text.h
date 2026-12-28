#ifndef POOLRAD_MAP_TEXT_H
#define POOLRAD_MAP_TEXT_H

#include <string.h>
#include "map.h"
#include "common/texts.h"

enum { MAP_LINE_LENGTH = 40 };

struct map_line {
    char bytes[MAP_LINE_LENGTH];
    size_t length;
};

/* Require a validated entry from the shared loader, even for a zero-length
 * payload. Only the loader can authenticate its source and role. */
static inline bool map_text(enum text_id id, struct map_bytes *text)
{
    if ((unsigned)id >= TEXT_ID_COUNT)
        return false;
    const char *bytes = game_text(id);
    if (!bytes)
        return false;
    /* The common loader rejects embedded NULs before adding the terminator. */
    size_t length = strlen(bytes);
    if (length > UINT8_MAX)
        return false;
    *text = (struct map_bytes){bytes, length};
    return true;
}

/* A short-string assignment keeps the leading bytes, including controls. */
static inline void append_to_line(struct map_line *line, struct map_bytes part)
{
    size_t space = sizeof line->bytes - line->length;
    size_t count = part.length < space ? part.length : space;
    if (count)
        memcpy(line->bytes + line->length, part.bytes, count);
    line->length += count;
}

/* Expose payload only, never a terminator or unused storage. */
static inline struct map_bytes line_bytes(const struct map_line *line)
{
    return (struct map_bytes){line->bytes, line->length};
}

/* Both resource-number conversions keep just the first decimal digit. */
static inline void append_file_number(struct map_line *line, uint8_t number)
{
    while (number >= 10)
        number /= 10;
    char digit = (char)('0' + number);
    append_to_line(line, (struct map_bytes){&digit, 1});
}

#endif
