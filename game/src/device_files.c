#define _POSIX_C_SOURCE 200809L
#include "device.h"

#include <ctype.h>
#include <dirent.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum {
    IO_ERR_OK = 0,
    IO_ERR_FILE_NOT_FOUND = 2,
    IO_ERR_READ_ERROR = 100
};

/* Compare two ASCII strings ignoring letter case. */
static bool ascii_iequal(const char *a, const char *b)
{
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
            return false;
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

/* Strip DOS drive prefixes and directory slashes, leaving the base filename. */
static const char *dos_basename(const char *dos_path)
{
    if (!dos_path)
        return "";
    const char *p = dos_path;
    if (isalpha((unsigned char)p[0]) && p[1] == ':')
        p += 2;
    const char *last = p;
    for (; *p; p++) {
        if (*p == '\\' || *p == '/')
            last = p + 1;
    }
    return last;
}

/* Resolve a DOS filename case-insensitively inside dir. */
bool dev_resolve_case_insensitive_path(const char *dir, const char *dos_path,
                                       char *out, size_t out_size)
{
    if (!dir || !dos_path || !out || out_size == 0)
        return false;

    const char *base = dos_basename(dos_path);
    if (base[0] == '\0')
        return false;

    DIR *dp = opendir(dir);
    if (!dp)
        return false;

    bool found = false;
    struct dirent *ent;
    while ((ent = readdir(dp)) != NULL) {
        if (ascii_iequal(ent->d_name, base)) {
            int n = snprintf(out, out_size, "%s/%s", dir, ent->d_name);
            found = (n > 0 && (size_t)n < out_size);
            break;
        }
    }
    closedir(dp);
    return found;
}

/* Track the resolved host path inside the opaque Pascal file handle. */
struct dev_file_handle {
    FILE *fp;
    char path[DEV_PATH_MAX];
    bool is_open;
    uint16_t record_size;
};

/* Allocate or reuse the backing file descriptor struct for a binary_file. */
static struct dev_file_handle *ensure_binary_handle(struct binary_file *file)
{
    if (!file->handle)
        file->handle = calloc(1, sizeof(struct dev_file_handle));
    return (struct dev_file_handle *)file->handle;
}

/* Allocate or reuse the backing file descriptor struct for a text_file. */
static struct dev_file_handle *ensure_text_handle(struct text_file *file)
{
    if (!file->handle)
        file->handle = calloc(1, sizeof(struct dev_file_handle));
    return (struct dev_file_handle *)file->handle;
}

/* Assign a DOS path to a binary file handle, checking save_dir first then game_dir. */
void file_assign(struct binary_file *file, const char *path)
{
    if (!file)
        return;
    /* Pascal Assign initializes an uninitialized FileRec, so never trust prior handle bits. */
    struct dev_file_handle *h = calloc(1, sizeof(struct dev_file_handle));
    file->handle = h;
    if (!h)
        return;
    h->fp = NULL;
    h->is_open = false;
    h->record_size = 1;
    h->path[0] = '\0';
    if (!path)
        return;
    if (g_dev.opts.save_dir[0] &&
        dev_resolve_case_insensitive_path(g_dev.opts.save_dir, path, h->path, sizeof(h->path)))
        return;
    if (!dev_resolve_case_insensitive_path(g_dev.opts.game_dir, path, h->path, sizeof(h->path))) {
        const char *base = dos_basename(path);
        const char *dir = g_dev.opts.save_dir[0] ? g_dev.opts.save_dir : g_dev.opts.game_dir;
        int n = snprintf(h->path, sizeof(h->path), "%.*s/%.*s",
                         (int)(DEV_PATH_MAX / 2), dir,
                         (int)(DEV_PATH_MAX / 2 - 2), base);
        (void)n;
    }
}

/* Open a binary file for reading using the requested Pascal record size. */
bool file_reset(struct binary_file *file, uint16_t record_size)
{
    if (!file || !file->handle) {
        g_dev.io_error = IO_ERR_FILE_NOT_FOUND;
        return false;
    }
    struct dev_file_handle *h = (struct dev_file_handle *)file->handle;
    if (h->fp)
        fclose(h->fp);
    h->fp = fopen(h->path, "rb");
    if (!h->fp) {
        h->is_open = false;
        g_dev.io_error = IO_ERR_FILE_NOT_FOUND;
        return false;
    }
    h->is_open = true;
    h->record_size = record_size ? record_size : 1;
    g_dev.io_error = IO_ERR_OK;
    return true;
}

/* Close an open binary file handle and release its backing descriptor. */
void file_close(struct binary_file *file)
{
    if (!file || !file->handle)
        return;
    struct dev_file_handle *h = (struct dev_file_handle *)file->handle;
    if (h->fp) {
        fclose(h->fp);
        h->fp = NULL;
    }
    h->is_open = false;
    free(h);
    file->handle = NULL;
}

/* Seek to an absolute record offset in a binary file. */
bool file_seek(struct binary_file *file, uint32_t position)
{
    if (!file || !file->handle) {
        g_dev.io_error = IO_ERR_READ_ERROR;
        return false;
    }
    struct dev_file_handle *h = (struct dev_file_handle *)file->handle;
    if (!h->fp || fseek(h->fp, (long)(position * h->record_size), SEEK_SET) != 0) {
        g_dev.io_error = IO_ERR_READ_ERROR;
        return false;
    }
    g_dev.io_error = IO_ERR_OK;
    return true;
}

/* Return the current record position in a binary file. */
uint32_t file_pos(struct binary_file *file)
{
    if (!file || !file->handle) {
        g_dev.io_error = IO_ERR_READ_ERROR;
        return 0;
    }
    struct dev_file_handle *h = (struct dev_file_handle *)file->handle;
    if (!h->fp)
        return 0;
    long pos = ftell(h->fp);
    if (pos < 0) {
        g_dev.io_error = IO_ERR_READ_ERROR;
        return 0;
    }
    g_dev.io_error = IO_ERR_OK;
    return (uint32_t)(pos / (h->record_size ? h->record_size : 1));
}

/* Read count records from a binary file into buffer. */
bool file_block_read(struct binary_file *file, void *buffer, uint16_t count, uint16_t *bytes_read)
{
    if (bytes_read)
        *bytes_read = 0;
    if (!file || !file->handle || !buffer) {
        g_dev.io_error = IO_ERR_READ_ERROR;
        return false;
    }
    struct dev_file_handle *h = (struct dev_file_handle *)file->handle;
    if (!h->fp) {
        g_dev.io_error = IO_ERR_READ_ERROR;
        return false;
    }
    size_t got = fread(buffer, h->record_size ? h->record_size : 1, count, h->fp);
    if (bytes_read)
        *bytes_read = (uint16_t)got;
    if (ferror(h->fp)) {
        g_dev.io_error = IO_ERR_READ_ERROR;
        return false;
    }
    g_dev.io_error = IO_ERR_OK;
    return true;
}

/* Return and clear the last Pascal I/O error code. */
uint16_t file_io_result(void)
{
    uint16_t err = g_dev.io_error;
    g_dev.io_error = IO_ERR_OK;
    return err;
}

/* Abort if the most recent Pascal I/O operation failed. */
void file_io_check(void)
{
    if (g_dev.io_error != IO_ERR_OK) {
        fprintf(stderr, "I/O error %u\n", (unsigned)g_dev.io_error);
        exit(1);
    }
}

/* Assign a DOS path to a text file handle, checking save_dir first then game_dir. */
void text_assign(struct text_file *file, const char *path)
{
    if (!file)
        return;
    /* Pascal Assign initializes an uninitialized TextRec, so never trust prior handle bits. */
    struct dev_file_handle *h = calloc(1, sizeof(struct dev_file_handle));
    file->handle = h;
    if (!h)
        return;
    h->fp = NULL;
    h->is_open = false;
    h->record_size = 1;
    h->path[0] = '\0';
    if (!path)
        return;
    if (g_dev.opts.save_dir[0] &&
        dev_resolve_case_insensitive_path(g_dev.opts.save_dir, path, h->path, sizeof(h->path)))
        return;
    if (!dev_resolve_case_insensitive_path(g_dev.opts.game_dir, path, h->path, sizeof(h->path))) {
        const char *base = dos_basename(path);
        const char *dir = g_dev.opts.save_dir[0] ? g_dev.opts.save_dir : g_dev.opts.game_dir;
        int n = snprintf(h->path, sizeof(h->path), "%.*s/%.*s",
                         (int)(DEV_PATH_MAX / 2), dir,
                         (int)(DEV_PATH_MAX / 2 - 2), base);
        (void)n;
    }
}

/* Open a text file for reading. */
void text_reset(struct text_file *file)
{
    if (!file || !file->handle) {
        g_dev.io_error = IO_ERR_FILE_NOT_FOUND;
        return;
    }
    struct dev_file_handle *h = (struct dev_file_handle *)file->handle;
    if (h->fp)
        fclose(h->fp);
    h->fp = fopen(h->path, "rb");
    if (!h->fp) {
        h->is_open = false;
        g_dev.io_error = IO_ERR_FILE_NOT_FOUND;
        return;
    }
    h->is_open = true;
    g_dev.io_error = IO_ERR_OK;
}

/* Close an open text file handle and release its backing descriptor. */
void text_close(struct text_file *file)
{
    if (!file || !file->handle)
        return;
    struct dev_file_handle *h = (struct dev_file_handle *)file->handle;
    if (h->fp) {
        fclose(h->fp);
        h->fp = NULL;
    }
    h->is_open = false;
    free(h);
    file->handle = NULL;
}

/* Read one character from an open text file, returning NUL on EOF. */
char text_read_char(struct text_file *file)
{
    if (!file || !file->handle)
        return '\0';
    struct dev_file_handle *h = (struct dev_file_handle *)file->handle;
    if (!h->fp)
        return '\0';
    int ch = fgetc(h->fp);
    if (ch == EOF)
        return '\0';
    return (char)ch;
}

/* Read characters up to CR/LF/EOF into out without consuming the newline delimiter. */
void text_read_line(struct text_file *file, char *out, size_t out_size)
{
    if (!out || out_size == 0)
        return;
    out[0] = '\0';
    if (!file || !file->handle)
        return;
    struct dev_file_handle *h = (struct dev_file_handle *)file->handle;
    if (!h->fp)
        return;

    size_t len = 0;
    for (;;) {
        int ch = fgetc(h->fp);
        if (ch == EOF)
            break;
        if (ch == '\r' || ch == '\n') {
            ungetc(ch, h->fp);
            break;
        }
        if (len + 1 < out_size)
            out[len++] = (char)ch;
    }
    out[len] = '\0';
}

/* Skip through the end of the current CR/LF or LF line. */
void text_skip_line(struct text_file *file)
{
    if (!file || !file->handle)
        return;
    struct dev_file_handle *h = (struct dev_file_handle *)file->handle;
    if (!h->fp)
        return;

    for (;;) {
        int ch = fgetc(h->fp);
        if (ch == EOF)
            return;
        if (ch == '\r') {
            int next = fgetc(h->fp);
            if (next != '\n' && next != EOF)
                ungetc(next, h->fp);
            return;
        }
        if (ch == '\n')
            return;
    }
}

/* Print a console line (platform/outside.h 1-arg signature). */
void console_write_line(const char *message)
{
    if (message)
        fprintf(stderr, "%s\n", message);
    else
        fputc('\n', stderr);
}

/* Resolve output only under the save directory, even after reading a game file. */
static void resolve_write_path(const char *existing_path, char *out, size_t out_size)
{
    const char *base = dos_basename(existing_path);
    out[0] = '\0';
    if (!g_dev.opts.save_dir[0] || !*base || !strcmp(base, ".") || !strcmp(base, ".."))
        return;
    if (dev_resolve_case_insensitive_path(g_dev.opts.save_dir, base, out, out_size))
        return;
    int n = snprintf(out, out_size, "%s/%s", g_dev.opts.save_dir, base);
    if (n < 0 || (size_t)n >= out_size)
        out[0] = '\0';
}

/* Do not truncate links to other files or write to special devices. */
FILE *dev_open_output(const char *path)
{
    int fd = open(path, O_WRONLY | O_CREAT | O_NOFOLLOW | O_NONBLOCK, 0600);
    if (fd < 0)
        return NULL;
    struct stat st;
    if (fstat(fd, &st) != 0 || !S_ISREG(st.st_mode) ||
        st.st_nlink != 1 || ftruncate(fd, 0) != 0) {
        close(fd);
        return NULL;
    }
    FILE *fp = fdopen(fd, "wb");
    if (!fp)
        close(fd);
    return fp;
}

/* Open a binary file for writing (creating/truncating in save_dir when configured). */
void file_rewrite(struct binary_file *file, uint16_t record_size)
{
    if (!file || !file->handle) {
        g_dev.io_error = IO_ERR_FILE_NOT_FOUND;
        return;
    }
    struct dev_file_handle *h = (struct dev_file_handle *)file->handle;
    if (h->fp)
        fclose(h->fp);
    char wpath[DEV_PATH_MAX];
    resolve_write_path(h->path, wpath, sizeof(wpath));
    h->fp = dev_open_output(wpath);
    if (!h->fp) {
        h->is_open = false;
        g_dev.io_error = IO_ERR_FILE_NOT_FOUND;
        return;
    }
    h->is_open = true;
    h->record_size = record_size ? record_size : 1;
    g_dev.io_error = IO_ERR_OK;
}

/* Write count records to a binary file. */
void file_block_write(struct binary_file *file, const void *buffer, uint16_t count)
{
    if (!file || !file->handle || !buffer) {
        g_dev.io_error = IO_ERR_READ_ERROR;
        return;
    }
    struct dev_file_handle *h = (struct dev_file_handle *)file->handle;
    if (!h->fp) {
        g_dev.io_error = IO_ERR_READ_ERROR;
        return;
    }
    size_t wrote = fwrite(buffer, h->record_size ? h->record_size : 1, count, h->fp);
    g_dev.io_error = (wrote == count && !ferror(h->fp)) ? IO_ERR_OK : IO_ERR_READ_ERROR;
}

/* Erase a file (only inside save_dir so owner game files are never deleted). */
void file_erase(struct binary_file *file)
{
    if (!file || !file->handle || !g_dev.opts.save_dir[0]) {
        g_dev.io_error = IO_ERR_OK;
        return;
    }
    struct dev_file_handle *h = (struct dev_file_handle *)file->handle;
    char wpath[DEV_PATH_MAX];
    resolve_write_path(h->path, wpath, sizeof(wpath));
    if (wpath[0])
        (void)unlink(wpath);
    g_dev.io_error = IO_ERR_OK;
}

/* Return true when a binary file is at EOF. */
bool file_eof(struct binary_file *file)
{
    if (!file || !file->handle)
        return true;
    struct dev_file_handle *h = (struct dev_file_handle *)file->handle;
    if (!h->fp)
        return true;
    int ch = fgetc(h->fp);
    if (ch == EOF)
        return true;
    ungetc(ch, h->fp);
    return false;
}

/* Open a text file for writing (in save_dir when configured). */
void text_rewrite(struct text_file *file)
{
    if (!file || !file->handle) {
        g_dev.io_error = IO_ERR_FILE_NOT_FOUND;
        return;
    }
    struct dev_file_handle *h = (struct dev_file_handle *)file->handle;
    if (h->fp)
        fclose(h->fp);
    char wpath[DEV_PATH_MAX];
    resolve_write_path(h->path, wpath, sizeof(wpath));
    h->fp = dev_open_output(wpath);
    h->is_open = (h->fp != NULL);
    g_dev.io_error = h->fp ? IO_ERR_OK : IO_ERR_FILE_NOT_FOUND;
}

/* Return true when a text file is at EOF. */
bool text_eof(struct text_file *file)
{
    if (!file || !file->handle)
        return true;
    struct dev_file_handle *h = (struct dev_file_handle *)file->handle;
    if (!h->fp)
        return true;
    int ch = fgetc(h->fp);
    if (ch == EOF)
        return true;
    ungetc(ch, h->fp);
    return false;
}

/* Write a line followed by CRLF to a text file (save/outside.h 2-arg signature). */
void text_write_line(struct text_file *file, const char *line)
{
    if (!file || !file->handle) {
        g_dev.io_error = IO_ERR_READ_ERROR;
        return;
    }
    struct dev_file_handle *h = (struct dev_file_handle *)file->handle;
    if (!h->fp) {
        g_dev.io_error = IO_ERR_READ_ERROR;
        return;
    }
    if (line)
        fputs(line, h->fp);
    fputs("\r\n", h->fp);
    g_dev.io_error = ferror(h->fp) ? IO_ERR_READ_ERROR : IO_ERR_OK;
}

/* Change DOS directory (ignored when running against explicit --game / --save dirs). */
void dos_change_directory(const char *path)
{
    (void)path;
    g_dev.io_error = IO_ERR_OK;
}

/* Print a message and terminate the program (used by the sound watchdog). */
void dos_clear_screen_and_print_exit(const char *message, size_t len, uint8_t exit_code)
{
    if (message && len > 0)
        fwrite(message, 1, len, stderr);
    exit(exit_code);
}
