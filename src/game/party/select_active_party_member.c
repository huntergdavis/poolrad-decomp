/* OVL_0077_27DF: GAME.OVR 77h [27DFh,28BEh). DS:5D92 is the selection; DS:5D96 is the list head.
 * Keys and party links:
 * docs/re/U77_ACTIVE_SELECT_27DF.md. Wrapped return profile:
 * docs/re/U77_27DF_RETF_NATIVE_PROFILE.md. */
#include "dos16.h"

enum {
    DS_ACTIVE = 0x5D92, DS_HEAD = 0x5D96, NEXT = 0x104,
    ARG_KEY = 6, LOCAL_SELECTION = 4
};

typedef struct {
    uint16_t off, seg;
} party_ptr;

/* Effective offsets wrap, but the two bytes of a word stay adjacent.
 * Rebase to the containing paragraph so even offset FFFFh has a high byte. */
static uint16_t word_at(machine *m, uint16_t seg, uint16_t off)
{
    return rd16(m, (uint16_t)(seg + (off >> 4)), off & 15u);
}

static void stack_word(machine *m, cpu *c, uint16_t off, uint16_t value)
{
    wr16(m, (uint16_t)(c->ss + (off >> 4)), off & 15u, value);
}

static party_ptr read_pointer(machine *m, uint16_t seg, uint16_t off)
{
    party_ptr p;
    p.off = word_at(m, seg, off);
    p.seg = word_at(m, seg, (uint16_t)(off + 2));
    return p;
}

static void select_record(machine *m, cpu *c, party_ptr p)
{
    stack_word(m, c, (uint16_t)(c->bp - LOCAL_SELECTION), p.off);
    stack_word(m, c, (uint16_t)(c->bp - LOCAL_SELECTION + 2), p.seg);
}

static party_ptr selection(machine *m, cpu *c)
{
    return read_pointer(m, c->ss, (uint16_t)(c->bp - LOCAL_SELECTION));
}

static bool present(cpu *c, party_ptr p)
{
    return or16(c, p.off, p.seg) != 0;
}

static bool is_active(machine *m, cpu *c, party_ptr p)
{
    uint16_t seg = rd16(m, c->ds, DS_ACTIVE + 2);
    cmp16(c, p.seg, seg);
    if (p.seg != seg)
        return false;
    uint16_t off = rd16(m, c->ds, DS_ACTIVE);
    cmp16(c, p.off, off);
    return p.off == off;
}

static party_ptr next_record(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    /* Unlike two separate word reads, the entire LES operand is contiguous. */
    c->di = les(m, c, (uint16_t)(seg + (off >> 4)), off & 15u);
    return read_pointer(m, c->es, (uint16_t)(c->di + NEXT));
}

static void select_previous(machine *m, cpu *c)
{
    uint16_t local = (uint16_t)(c->bp - LOCAL_SELECTION);
    if (is_active(m, c, selection(m, c))) {
        /* From the head, wrap around to the last record. */
        for (;;) {
            party_ptr next = next_record(m, c, c->ss, local);
            if (!present(c, next))
                return;
            select_record(m, c, next_record(m, c, c->ss, local));
        }
    }

    /* Stop one link before the active record, or at the null end. */
    while (present(c, selection(m, c))) {
        party_ptr next = next_record(m, c, c->ss, local);
        if (is_active(m, c, next))
            return;
        select_record(m, c, next_record(m, c, c->ss, local));
    }
}

static void select_by_key(machine *m, cpu *c, uint8_t key)
{
    cmp8(c, key, 'G');
    if (key == 'G') {
        select_previous(m, c);
        return;
    }
    cmp8(c, key, 'O');
    if (key == 'O') {
        party_ptr next = next_record(m, c, c->ds, DS_ACTIVE);
        if (present(c, next))
            select_record(m, c, next_record(m, c, c->ds, DS_ACTIVE));
    } else {
        select_record(m, c, read_pointer(m, c->ds, DS_HEAD));
    }
}

static void active_select(machine *m, cpu *c)
{
    c->sp = (uint16_t)(c->sp - 2);
    stack_word(m, c, c->sp, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, LOCAL_SELECTION);

    select_record(m, c, read_pointer(m, c->ds, DS_HEAD));
    if (present(c, selection(m, c)))
        select_by_key(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_KEY)));

    party_ptr chosen = selection(m, c);
    c->ax = chosen.off;
    c->dx = chosen.seg;
    wr16(m, c->ds, DS_ACTIVE, chosen.off);
    wr16(m, c->ds, DS_ACTIVE + 2, chosen.seg);

    /* Each word starts at a separately wrapped stack offset. */
    c->sp = (uint16_t)(c->bp + 2);
    c->bp = word_at(m, c->ss, c->bp);
    c->ip = word_at(m, c->ss, c->sp);
    c->cs = word_at(m, c->ss, (uint16_t)(c->sp + 2));
    c->sp = (uint16_t)(c->sp + 6);
}

DOS16_HANDLER(pr_select_active_party_member, 0x27DF, active_select)
