#include "../common/runtime.h"


#include <stddef.h>
#include <stdint.h>

enum {
    STRIP_CHAR_COUNT = 10,
    UPPERCASE_PREFIX_LEN = 8,
    MAX_CLEAN_LEN = 40
};

/* Format a signed 32-bit, unsigned 16-bit, or unsigned 8-bit integer as a decimal string. */
void format_decimal(uint32_t value, bool is_signed, char *out, size_t out_size)
{
    char temp[MAX_TEXT_LEN + 1];

    if (!out || out_size == 0)
        return;

    if (is_signed)
        format_signed_decimal((int32_t)value, temp, sizeof(temp));
    else
        format_unsigned_decimal(value, temp, sizeof(temp));

    copy_bounded_string(out, out_size, temp);
}

/* Remove every slice matching pattern found while scanning forward from the start. */
void remove_matching_slices(const char *source, const char *pattern, char *out, size_t out_size)
{
    char working[MAX_TEXT_LEN + 1];
    char pat[MAX_TEXT_LEN + 1];
    char slice[MAX_TEXT_LEN + 1];

    if (!out || out_size == 0)
        return;

    copy_bounded_string(working, sizeof(working), source ? source : "");
    copy_bounded_string(pat, sizeof(pat), pattern ? pattern : "");

    size_t pat_len = string_length(pat);
    size_t src_len = string_length(working);
    /* Matches original unsigned byte subtraction: if pat_len > src_len the bound wraps. */
    uint8_t scan_end = (uint8_t)((src_len - pat_len) + 1u);

    if (scan_end >= 1) {
        for (uint8_t pos = 1; ; pos++) {
            copy_substring(working, pos, pat_len, slice, sizeof(slice));
            if (strings_equal(slice, pat))
                delete_substring(working, pos, pat_len);
            if (pos == scan_end)
                break;
        }
    }

    copy_bounded_string(out, out_size, working);
}

/* Remove each listed filter character from source, keep the first eight characters, and uppercase them. */
void clean_and_uppercase_name(const char *source, char *out, size_t out_size)
{
    char working[MAX_TEXT_LEN + 1];
    char single[2];
    char filtered[MAX_TEXT_LEN + 1];

    if (!out || out_size == 0)
        return;

    copy_bounded_string(working, sizeof(working), source ? source : "");
    single[1] = '\0';

    for (int i = 0; i < STRIP_CHAR_COUNT; i++) {
        single[0] = area_display_data.strip_filter_chars[i];
        remove_matching_slices(working, single, filtered, sizeof(filtered));
        copy_bounded_string(working, sizeof(working), filtered);
    }

    copy_substring(working, 1, UPPERCASE_PREFIX_LEN, filtered, sizeof(filtered));
    copy_bounded_string(working, sizeof(working), filtered);

    size_t len = string_length(working);
    for (size_t i = 0; i < len; i++)
        working[i] = uppercase_char(working[i]);

    if (out_size > MAX_CLEAN_LEN + 1)
        out_size = MAX_CLEAN_LEN + 1;
    copy_bounded_string(out, out_size, working);
}
