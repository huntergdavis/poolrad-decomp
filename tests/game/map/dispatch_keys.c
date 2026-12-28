/* The retained host comparison is only extended Up, not a full key loop. */
#include "dispatch.h"
#include "poolrad/recovered/overlay_u68_entry2_up.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    uint8_t fields[KEY_MESSAGE_CLEAR + 1], next;
    MapKeyCall calls[5], stop;
    unsigned n;
    pr_u68_up_state up;
} Keys;

static bool accept(Keys *k, MapKeyCall call)
{
    assert(k->n < 5);
    k->calls[k->n++] = call;
    return k->stop != call;
}

static int prepare(void *p, pr_u68_e2_up_state *s, uint16_t src)
{
    assert(src == 0x97a && !s->preflight.window1[0x592] && !s->preflight.window1[0x593]);
    return !accept(p, KEY_PROMPT);
}

static int input(void *p, pr_u68_e2_up_state *s, uint16_t msg, const uint8_t controls[5],
                 pr_u68_e2_key_event *event)
{
    (void)s;
    assert(msg == 0x4b6 && !memcmp(controls, (uint8_t[]){13, 10, 15, 1, 0}, 5));
    event->provided = 1;
    event->extended = 0x80;
    event->key_al = 'H';
    return !accept(p, KEY_INPUT);
}

static int display(void *p, pr_u68_e2_up_state *s)
{
    Keys *k = p;
    s->selector_49fa = k->next;
    return !accept(k, KEY_DISPLAY);
}

static int clear(void *p, pr_u68_e2_up_state *s, const uint8_t words[4])
{
    assert(s->previous_selector_49f9 == s->selector_49fa && !s->flag_84e4);
    assert(!memcmp(words, (uint8_t[]){1, 17, 38, 22}, 4));
    return !accept(p, KEY_CLEAR_MESSAGE);
}

static uint8_t read_field(void *p, MapKeyField field) { return ((Keys *)p)->fields[field]; }
static void write_field(void *p, MapKeyField field, uint8_t b) { ((Keys *)p)->fields[field] = b; }
static void reset(void *p) { memset(((Keys *)p)->up.window1 + 0x592, 0, 2); }

static bool service(void *p, MapKeySet set, MapKeyCall call, uint8_t arg, uint8_t *reply)
{
    Keys *k = p;
    assert(!arg);
    if (set == MAP_INACTIVE) {
        assert(call == KEY_CLEAR_MESSAGE);
        k->fields[KEY_SAVED] ^= 0xff;
        return accept(k, call);
    }
    assert(set == MAP_GRID);
    switch (call) {
    case KEY_PROMPT: break;
    case KEY_INPUT: *reply = 'H'; k->fields[KEY_EXTENDED] = 0x80; break;
    case KEY_UP: return pr_u68_up_preflight(&k->up, NULL) == PR_U68_UP_OK;
    case KEY_DISPLAY: k->fields[KEY_MODE] = k->next; break;
    case KEY_CLEAR_MESSAGE: assert(k->fields[KEY_PREVIOUS_MODE] == k->next); break;
    default: assert(0);
    }
    return accept(k, call);
}

int main(void)
{
    static uint8_t page[1024], directions[265];
    uint8_t a[0x600], b[0x600];
    Keys k;
    MapKeyOps ops = {.ctx=&k, .read=read_field, .write=write_field,
                     .clear_counter=reset, .call=service};
    unsigned idle = 0, up = 0;
    for (unsigned mode = 0; mode < 256; ++mode) {
        if (mode && mode <= 4) continue;
        for (unsigned saved = 0; saved < 256; ++saved)
        for (unsigned done = 0; done < 2; ++done) {
            k = (Keys){.up.window1=a};
            k.fields[KEY_MODE] = mode;
            k.fields[KEY_MESSAGE_CLEAR] = done;
            k.fields[KEY_SAVED] = saved;
            a[0x592] = a[0x593] = 1;
            uint8_t out;
            assert(map_dispatch_exploration_keys(&ops, &out));
            assert(out == (done ? saved : (saved ^ 255)) && k.n == 1 - done);
            assert(k.fields[KEY_PREVIOUS_MODE] == mode && k.fields[KEY_MESSAGE_CLEAR] == 1);
            assert(!a[0x592] && !a[0x593]);
            ++idle;
        }
    }

    static const MapKeyCall stops[] = {KEY_BANNER, KEY_PROMPT, KEY_INPUT, KEY_DISPLAY, KEY_CLEAR_MESSAGE};
    directions[6] = 255;
    for (unsigned x = 0; x < 256; ++x)
    for (unsigned i = 0; i < 5; ++i)
    for (unsigned done = 0; done < 2; ++done) {
        memset(a, 0x5a, sizeof a);
        memcpy(b, a, sizeof a);
        k = (Keys){.stop=stops[i], .next=(uint8_t)(x+3),
                   .up={.party_x=x, .party_y=4, .facing=6, .window1=a, .window1_size=sizeof a,
                        .direction_table=directions, .direction_table_size=sizeof directions,
                        .field={.buffer=page, .map_id=1}}};
        k.fields[KEY_MODE] = 1;
        k.fields[KEY_MESSAGE_CLEAR] = done;
        Keys ref = k;
        pr_u68_e2_up_hooks hooks = {prepare, input, display, clear, &ref};
        pr_u68_e2_up_state state = {.selector_49fa=1, .flag_84e4=done, .preflight=k.up, .hooks=&hooks};
        state.preflight.window1 = b;
        uint8_t actual = 0xa7, expected = 0xa7;
        pr_u68_e2_up_status status = pr_u68_entry2_up_slice(&state, &expected, NULL);
        assert(status == PR_U68_E2_UP_OK || status == PR_U68_E2_UP_HOOK);
        assert(map_dispatch_exploration_keys(&ops, &actual) == (status == PR_U68_E2_UP_OK));
        assert(actual == expected && !memcmp(a, b, sizeof a));
        assert(k.n == ref.n && !memcmp(k.calls, ref.calls, k.n * sizeof *k.calls));
        assert(k.fields[KEY_MODE] == state.selector_49fa && k.fields[KEY_MESSAGE_CLEAR] == state.flag_84e4);
        assert(k.fields[KEY_PREVIOUS_MODE] == state.previous_selector_49f9);
        ++up;
    }
    printf("0989 host Up comparisons %u; independent inactive controls %u\n", up, idle);
}
