#include "internal.h"
#include <string.h>

pr_u3bd_wallset_status map_geometry_sequence(const MapLoaderOps *ops, pr_u3bd_wallset_report *report)
{
    pr_u3bd_wallset_report local;
    pr_u3bd_wallset_report *r = report ? report : &local;
    memset(r, 0, sizeof *r);
    if (!ops) return PR_U3BD_WALLSET_ARGUMENT;

    void *ctx = ops->context;
    uint16_t size;
    if (!ops->request(ctx, &size)) return PR_U3BD_WALLSET_CALLOUT;
    r->read_size = size;
    if (size != PR_U3BD_WALLSET_BLOCK_SIZE) {
        pr_u3bd_wallset_status stop = ops->notice(ctx, r);
        if (stop != PR_U3BD_WALLSET_OK) return stop;
    }

    /* Source skips two header bytes. Only the destination advances
     * unconditionally by page; the source local is live after each call. */
    const uint16_t page = PR_U3BD_WALLSET_QUARTER;
    for (uint16_t dst = 0; dst < PR_U3BD_WALLSET_BUFFER_SIZE; dst += page) {
        uint16_t src = dst ? (uint16_t)(ops->position(ctx) + page) : PR_U3BD_WALLSET_DATA_OFFSET;
        pr_u3bd_wallset_status stop = ops->move(ctx, src, dst, page);
        if (stop != PR_U3BD_WALLSET_OK) return stop;
    }
    r->copied = 1;
    if (!ops->release(ctx)) return PR_U3BD_WALLSET_CALLOUT;
    r->stored_id = ops->store_id(ctx);
    return PR_U3BD_WALLSET_OK;
}

typedef struct {
    pr_u3bd_wallset_state *state;
    const pr_u3bd_wallset_callouts *calls;
    uint8_t id;
    const uint8_t *block;
    uint16_t size, position;
    size_t capacity;
} Load;

static bool request(void *ctx, uint16_t *size)
{
    Load *load = ctx;
    const pr_u3bd_wallset_callouts *h = load->calls;
    if (!h->read_block) return false;
    h->read_block(h->ctx, load->state->file_number, load->id,
                  &load->block, &load->size, &load->capacity);
    *size = load->size;
    return true;
}

static pr_u3bd_wallset_status notice(void *ctx, pr_u3bd_wallset_report *report)
{
    Load *load = ctx;
    const pr_u3bd_wallset_callouts *h = load->calls;
    if (!h->error_notice) return PR_U3BD_WALLSET_CALLOUT;
    h->error_notice(h->ctx);
    report->notice = 1;
    if (!h->exit_program) return PR_U3BD_WALLSET_CALLOUT;
    h->exit_program(h->ctx);
    report->exited = 1;
    return PR_U3BD_WALLSET_EXITED;
}

static uint16_t position(void *ctx)
{
    Load *load = ctx;
    return load->position;
}

static pr_u3bd_wallset_status move_page(void *ctx, uint16_t src, uint16_t dst, uint16_t count)
{
    Load *load = ctx;
    if (!load->state->buffer) return PR_U3BD_WALLSET_ARGUMENT;
    if (!load->block || load->capacity < PR_U3BD_WALLSET_BLOCK_SIZE)
        return PR_U3BD_WALLSET_BLOCK_BOUNDS;
    load->position = src;
    memcpy(load->state->buffer + dst, load->block + src, count);
    return PR_U3BD_WALLSET_OK;
}

static bool release(void *ctx)
{
    Load *load = ctx;
    const pr_u3bd_wallset_callouts *h = load->calls;
    if (!h->release) return false;
    h->release(h->ctx, load->block, load->size);
    return true;
}

static uint8_t store_id(void *ctx)
{
    Load *load = ctx;
    load->state->window0_word_c5 = load->id;
    return load->id;
}

/* The portable view requires a writable 1 KiB buffer disjoint from
 * the supplied block and control structures, as in pr_u3bd_entry7. */
pr_u3bd_wallset_status map_load_3d_map_geometry(pr_u3bd_wallset_state *state, uint8_t id,
                                              const pr_u3bd_wallset_callouts *calls,
                                              pr_u3bd_wallset_report *report)
{
    Load load = {.state = state, .id = id, .calls = calls};
    const MapLoaderOps ops = {&load, request, notice, position, move_page, release, store_id};
    return map_geometry_sequence(state && calls ? &ops : NULL, report);
}
