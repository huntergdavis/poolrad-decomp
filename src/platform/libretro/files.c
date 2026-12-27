#include "files.h"
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

static int separator(char c)
{
#if defined(_WIN32)
    return c == '/' || c == '\\';
#else
    return c == '/';
#endif
}

static int absolute(const char *path)
{
#if defined(_WIN32)
    if (path[0] && path[1] == ':' && separator(path[2]))
        return 1;
#endif
    return separator(path[0]);
}

int pr_lr_is_dir(const char *path)
{
    struct stat info;
    if (!path || !*path || stat(path, &info) != 0)
        return 0;
#if defined(_WIN32)
    return (info.st_mode & _S_IFMT) == _S_IFDIR;
#else
    return S_ISDIR(info.st_mode);
#endif
}

static char *join(const char *prefix, size_t prefix_len, const char *name)
{
    size_t slash = prefix_len && !separator(prefix[prefix_len - 1]) ? 1u : 0u;
    size_t len = strlen(name);
    char *p;
    if (prefix_len > SIZE_MAX - slash - 1u || len > SIZE_MAX - prefix_len - slash - 1u)
        return NULL;
    p = malloc(prefix_len + slash + len + 1u);
    if (!p)
        return NULL;
    memcpy(p, prefix, prefix_len);
    if (slash)
        p[prefix_len] = '/';
    memcpy(p + prefix_len + slash, name, len + 1u);
    return p;
}

char *pr_lr_content_root(const char *marker)
{
    char *folder, *root;
    FILE *f;
    size_t n = 0, cap = 64;
    int c;
    const char *p, *end;
    if (!marker || !*marker || !(f = fopen(marker, "rb")))
        return NULL;
    folder = malloc(cap);
    if (!folder) {
        fclose(f);
        return NULL;
    }
    while ((c = fgetc(f)) != EOF && c != '\n') {
        if (c == 0)
            goto invalid;
        if (n + 1u == cap) {
            char *next;
            if (cap > SIZE_MAX / 2u || !(next = realloc(folder, cap * 2u)))
                goto invalid;
            folder = next;
            cap *= 2u;
        }
        folder[n++] = (char)c;
    }
    if ((c == '\n' && fgetc(f) != EOF) || ferror(f))
        goto invalid;
    if (n && folder[n - 1] == '\r')
        --n;
    if (!n || memchr(folder, '\r', n))
        goto invalid;
    folder[n] = '\0';
    if (fclose(f) != 0) {
        free(folder);
        return NULL;
    }
    if (absolute(folder)) {
        root = folder;
    } else {
        for (end = p = marker; *p; ++p)
            if (separator(*p))
                end = p + 1;
        root = join(marker, (size_t)(end - marker), folder);
        free(folder);
    }
    if (pr_lr_is_dir(root))
        return root;
    free(root);
    return NULL;

invalid:
    fclose(f);
    free(folder);
    return NULL;
}

static int dos_name(const char *name)
{
    unsigned stem = 0, ext = 0;
    int dot = 0;
    const unsigned char *p = (const unsigned char *)name;
    if (!p)
        return 0;
    for (; *p; ++p) {
        if (*p == '.' && !dot && stem) {
            dot = 1;
        } else {
            if (!((*p >= 'A' && *p <= 'Z') || (*p >= '0' && *p <= '9') ||
                  *p == '_' || *p == '-' || *p == '$'))
                return 0;
            if (dot ? ++ext > 3u : ++stem > 8u)
                return 0;
        }
    }
    return stem && (!dot || ext);
}

static pr_file open_file(void *user, unsigned area, const char *name, unsigned mode)
{
    pr_lr_files *s = user;
    const char *dir = area == PR_AREA_SAVE ? s->save_root : area == PR_AREA_GAME ? s->game_root : NULL;
    FILE *f;
    char *path;
    size_t i;
    if (!dir || !dos_name(name) || mode > PR_OPEN_UPDATE || (area != PR_AREA_SAVE && mode != PR_OPEN_READ))
        return -1;
    for (i = 0; i < s->count && s->handles[i]; ++i)
        ;
    if (i > (size_t)INT32_MAX)
        return -1;
    if (i == s->count) {
        FILE **slots;
        if (i >= SIZE_MAX / sizeof *slots || !(slots = realloc(s->handles, (i + 1u) * sizeof *slots)))
            return -1;
        s->handles = slots;
        s->handles[s->count++] = NULL;
    }
    path = join(dir, strlen(dir), name);
    if (!path)
        return -1;
    f = fopen(path, mode == PR_OPEN_WRITE ? "wb" : mode == PR_OPEN_UPDATE ? "r+b" : "rb");
    free(path);
    if (!f)
        return -1;
    s->handles[i] = f;
    return (pr_file)i;
}

static FILE *handle(pr_lr_files *s, pr_file file)
{
    return file >= 0 && (size_t)file < s->count ? s->handles[file] : NULL;
}

static size_t count32(uint32_t n)
{
    return n > (uint32_t)INT32_MAX ? (size_t)INT32_MAX : (size_t)n;
}

static int32_t read_file(void *user, pr_file file, void *data, uint32_t n)
{
    FILE *f = handle(user, file);
    size_t got;
    if (!f || (!data && n))
        return -1;
    got = n ? fread(data, 1, count32(n), f) : 0;
    return !got && ferror(f) ? -1 : (int32_t)got;
}

static int32_t write_file(void *user, pr_file file, const void *data, uint32_t n)
{
    FILE *f = handle(user, file);
    size_t put;
    if (!f || (!data && n))
        return -1;
    put = n ? fwrite(data, 1, count32(n), f) : 0;
    return !put && ferror(f) ? -1 : (int32_t)put;
}

static int32_t seek_file(void *user, pr_file file, uint32_t offset)
{
    FILE *f = handle(user, file);
#if LONG_MAX < UINT32_MAX
    if (offset > (uint32_t)LONG_MAX)
        return -1;
#endif
    return f && fseek(f, (long)offset, SEEK_SET) == 0 ? 0 : -1;
}

static int32_t size_file(void *user, pr_file file)
{
    FILE *f = handle(user, file);
    long old, size;
    if (!f || (old = ftell(f)) < 0 || fseek(f, 0, SEEK_END) != 0)
        return -1;
    size = ftell(f);
    if (fseek(f, old, SEEK_SET) != 0 || size < 0 || size > INT32_MAX)
        return -1;
    return (int32_t)size;
}

static int32_t close_file(void *user, pr_file file)
{
    pr_lr_files *s = user;
    FILE *f = handle(s, file);
    if (!f)
        return -1;
    s->handles[file] = NULL;
    return fclose(f) == 0 ? PR_CLOSE_COMPLETE : -1;
}

int pr_lr_files_open(pr_lr_files *s, char *game_root, const char *save_root)
{
    s->game_root = game_root;
    s->save_root = save_root ? join("", 0, save_root) : NULL;
    s->service = (pr_storage){s, open_file, read_file, write_file, seek_file, size_file, close_file};
    return !save_root || s->save_root;
}

int pr_lr_files_close(pr_lr_files *s)
{
    size_t i;
    int ok = 1;
    for (i = 0; i < s->count; ++i)
        if (s->handles[i] && fclose(s->handles[i]) != 0)
            ok = 0;
    free(s->handles);
    free(s->game_root);
    free(s->save_root);
    memset(s, 0, sizeof *s);
    return ok;
}
