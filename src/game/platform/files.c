#include "platform.h"
#include "../common/texts.h"

#include <stdio.h>
#include <string.h>

enum {
    DISK_PROMPT_ATTR = 14,
    ARCHIVE_NAME_LIMIT = 20,
    PATH_LIMIT = 40,
    ARCHIVE_MAX_PACKED_SIZE = 36000,
    ARCHIVE_RECORD_SIZE = 1,
    ARCHIVE_HEADER_WORD_BYTES = 2,
    ARCHIVE_OFFSET_BYTES = 4,
    PROBE_RECORD_SIZE = 128,

    RLE_MAX_LITERAL_CONTROL = 126,
    RLE_MIN_REPEAT_CONTROL = -127,

    MESSAGE_BUFFER_SIZE = 256,
    PATH_BUFFER_SIZE = 256,
    ARCHIVE_BASE_BUFFER_SIZE = 280
};

/* Copy at most limit characters into dst and null-terminate. */
static void copy_capped(char *dst, size_t dst_size, const char *src, size_t limit)
{
    size_t max_len = limit < dst_size - 1 ? limit : dst_size - 1;
    size_t len = strlen(src);
    if (len > max_len) {
        len = max_len;
    }
    memcpy(dst, src, len);
    dst[len] = '\0';
}

/* Build the disk-insertion prompt for the active resource file and drive letter. */
static void format_disk_prompt(char *out, size_t out_size)
{
    snprintf(out, out_size, "%s%c%s",
             disk_prompt_table[resource_file_number],
             active_drive_letter,
             game_text(TEXT_DRIVE_COLON_SUFFIX));
}

/* Read one field from the archive directory file and verify I/O succeeded. */
static void read_directory_field(struct binary_file *dir_file, void *dest, uint16_t count)
{
    uint16_t bytes_read = 0;
    file_block_read(dir_file, dest, count, &bytes_read);
    file_io_check();
}

/* Abort with a prompt when a directory entry reports a packed block larger than the limit. */
static void report_oversized_block(uint16_t packed_size)
{
    char message[MESSAGE_BUFFER_SIZE];
    snprintf(message, sizeof(message), "%s%6u",
             game_text(TEXT_ARCHIVE_BLOCK_TOO_LARGE),
             (unsigned)packed_size);
    show_status_prompt_wait_and_clear(DISK_PROMPT_ATTR, message);
    restore_sound_and_video_then_quit();
}

/* Probe a data file by path, optionally prompting the user to insert a disk until found, and open it. */
bool open_data_file(const char *path, const char *prompt, bool suppress_prompt,
                    struct binary_file *file)
{
    char local_path[PATH_LIMIT + 1];
    char local_prompt[PATH_LIMIT + 1];
    bool found;

    copy_capped(local_path, sizeof(local_path), path, PATH_LIMIT);
    copy_capped(local_prompt, sizeof(local_prompt), prompt, PATH_LIMIT);

    do {
        found = probe_file_exists(local_path);
        if (!found && !suppress_prompt) {
            show_status_prompt_wait_and_clear(DISK_PROMPT_ATTR, local_prompt);
        }
    } while (!found && !suppress_prompt);

    if (found) {
        file_assign(file, local_path);
        file_reset(file, ARCHIVE_RECORD_SIZE);
    }
    return found;
}

/* Check whether a file exists by attempting to open and close it. */
bool probe_file_exists(const char *path)
{
    char local_path[PATH_LIMIT + 1];
    struct binary_file probe;

    copy_capped(local_path, sizeof(local_path), path, PATH_LIMIT);
    file_assign(&probe, local_path);
    file_reset(&probe, PROBE_RECORD_SIZE);
    file_close(&probe);
    last_io_error = file_io_result();

    return last_io_error == 0 && local_path[0] != '\0';
}

/* Expand literal and repeat runs from a packed archive block into the output buffer. */
void expand_packed_block(uint16_t packed_size, uint8_t *output, const uint8_t *packed)
{
    uint16_t in_pos = 0;
    uint16_t out_pos = 0;

    /* Original drops output_size and does not bounds-check writes into output; caller must size output. */
    /* Even a zero packed length reads one control byte before checking the bound. */
    do {
        int8_t control = (int8_t)packed[in_pos];
        if (control >= 0 && control <= RLE_MAX_LITERAL_CONTROL) {
            uint16_t count = (uint16_t)(control + 1);
            memcpy(output + out_pos, packed + (uint16_t)(in_pos + 1u), count);
            in_pos = (uint16_t)(in_pos + count + 1u);
            out_pos = (uint16_t)(out_pos + count);
        } else if (control >= RLE_MIN_REPEAT_CONTROL && control <= -1) {
            uint16_t count = (uint16_t)(-control);
            uint8_t value = packed[(uint16_t)(in_pos + 1u)];
            memset(output + out_pos, value, count);
            in_pos = (uint16_t)(in_pos + 2u);
            out_pos = (uint16_t)(out_pos + count);
        }
        /* Control values 127 and -128 advance neither index in the original. */
    } while (in_pos < packed_size);
}

/* Open an archive file twice (data and directory handles), read its header word, and seek past it. */
bool open_archive_pair(const char *base_path, const char *extension,
                       uint16_t *header_size, struct binary_file *data_file,
                       struct binary_file *dir_file)
{
    char local_base[PATH_LIMIT + 1];
    char local_ext[PATH_LIMIT + 1];
    char full_path[PATH_BUFFER_SIZE];
    char prompt[PATH_BUFFER_SIZE];
    uint16_t bytes_read = 0;

    copy_capped(local_base, sizeof(local_base), base_path, PATH_LIMIT);
    copy_capped(local_ext, sizeof(local_ext), extension, PATH_LIMIT);
    snprintf(full_path, sizeof(full_path), "%s%s", local_base, local_ext);
    format_disk_prompt(prompt, sizeof(prompt));

    if (!open_data_file(full_path, prompt, disk_prompt_mode != 0, data_file)) {
        return false;
    }

    /* Reopen the same file as a separate handle to walk its directory header. */
    file_assign(dir_file, full_path);
    file_reset(dir_file, ARCHIVE_RECORD_SIZE);
    file_io_check();

    /* Original does not verify bytes_read and wraps header_size + 2 to 16 bits. */
    file_block_read(dir_file, header_size, ARCHIVE_HEADER_WORD_BYTES, &bytes_read);
    file_io_check();

    *header_size = (uint16_t)(*header_size + ARCHIVE_HEADER_WORD_BYTES);
    file_seek(data_file, (uint32_t)*header_size);
    file_io_check();
    return true;
}

/* Close an archive's data handle and directory handle, checking I/O status after each close. */
void close_archive_pair(struct binary_file *data_file, struct binary_file *dir_file)
{
    file_close(data_file);
    file_io_check();
    file_close(dir_file);
    file_io_check();
}

/* Find and decompress a numbered block from an archive into a newly allocated buffer. */
void load_numbered_dax_block(const char *base_path, const char *extension, uint8_t block_id,
                             uint16_t *output_size, uint8_t **output_buffer)
{
    char local_name[ARCHIVE_NAME_LIMIT + 1];
    char local_ext[ARCHIVE_NAME_LIMIT + 1];
    char full_base[ARCHIVE_BASE_BUFFER_SIZE];
    struct binary_file data_file;
    struct binary_file dir_file;
    uint16_t header_size = 0;
    uint8_t entry_id = 0;
    uint32_t entry_offset = 0;
    uint16_t packed_size = 0;

    copy_capped(local_name, sizeof(local_name), base_path, ARCHIVE_NAME_LIMIT);
    copy_capped(local_ext, sizeof(local_ext), extension, ARCHIVE_NAME_LIMIT);
    snprintf(full_base, sizeof(full_base), "%s%s", archive_base_path, local_name);

    if (!open_archive_pair(full_base, local_ext, &header_size, &data_file, &dir_file)) {
        *output_size = 0;
        *output_buffer = NULL;
        return;
    }

    for (;;) {
        read_directory_field(&dir_file, &entry_id, sizeof(entry_id));
        read_directory_field(&dir_file, &entry_offset, ARCHIVE_OFFSET_BYTES);
        read_directory_field(&dir_file, output_size, sizeof(*output_size));
        read_directory_field(&dir_file, &packed_size, sizeof(packed_size));

        if (packed_size > ARCHIVE_MAX_PACKED_SIZE) {
            report_oversized_block(packed_size);
        }
        if (entry_id == block_id) {
            break;
        }

        int32_t pos = (int32_t)file_pos(&dir_file);
        file_io_check();
        /* Original compares header_size against file position as a signed 32-bit integer. */
        if ((int32_t)header_size <= pos) {
            break;
        }
    }

    if (entry_id != block_id) {
        *output_size = 0;
        *output_buffer = NULL;
        close_archive_pair(&data_file, &dir_file);
        return;
    }

    allocate_aligned_block(&archive_decode_buffer, packed_size);
    *output_buffer = (uint8_t *)runtime_alloc_raw(*output_size);

    file_seek(&data_file, (uint32_t)header_size + entry_offset);
    file_io_check();
    read_directory_field(&data_file, archive_decode_buffer, packed_size);

    close_archive_pair(&data_file, &dir_file);
    expand_packed_block(packed_size, *output_buffer, (const uint8_t *)archive_decode_buffer);
    free_aligned_block(&archive_decode_buffer, packed_size);
}

/* Save the active resource file selector and switch to a new selector value. */
void save_and_set_resource_file(uint8_t file_number)
{
    saved_resource_file_number = resource_file_number;
    resource_file_number = file_number;
}

/* Restore the previously saved resource file selector. */
void restore_resource_file(void)
{
    resource_file_number = saved_resource_file_number;
}
