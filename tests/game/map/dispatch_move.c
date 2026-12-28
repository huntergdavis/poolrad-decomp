/* Compare policy with the retained bounded host entry, not its DOS16 ABI. */
#include "dispatch.h"
#include "poolrad/recovered/overlay_u68_entry1.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    uint8_t field[MOVE_SECOND_MARKER + 1], door, key, result, available;
    uint8_t message[41], x;
    uint16_t word;
    unsigned count, block;
    bool refuse;
    pr_u68_e1_call log[16];
} Move;

static const uint8_t parts[][43] = {{2, 'a', 'a'}, {3, 'b', 'b', 'b'}, {42, 'c'}, {1, 'd'}};

static uint8_t read_byte(void *p, MapMoveByte field) { return ((Move *)p)->field[field]; }
static void write_byte(void *p, MapMoveByte field, uint8_t b) { ((Move *)p)->field[field] = b; }
static uint16_t counter(void *p) { return ((Move *)p)->word; }
static void reset(void *p) { ((Move *)p)->word = 0; }
static void begin(void *p, MapDoorMenu field) { ((Move *)p)->block = 1 + field; }

static bool offer(void *p, MapMenuPart part)
{
    uint8_t *m = ((Move *)p)->message;
    for (unsigned i = 1; i <= parts[part][0] && m[0] < 40; ++i) {
        ++m[0];
        m[m[0]] = parts[part][i];
    }
    return true;
}

static bool only_end(void *p, bool *same)
{
    *same = !memcmp(((Move *)p)->message, parts[3], 2);
    return true;
}

static bool service(void *p, MapMoveCall call, uint8_t *reply)
{
    static const pr_u68_e1_call ids[] = {
        [MOVE_FIELD]=PR_U68_E1_CALL_ENTRY3, [MOVE_CHECK_PICK]=PR_U68_E1_CALL_0236,
        [MOVE_FIND_KNOCK]=PR_U68_E1_CALL_05EE, [MOVE_CHECK_KNOCK]=PR_U68_E1_CALL_0236,
        [MOVE_CLEAR]=PR_U68_E1_CALL_0000, [MOVE_PROMPT]=PR_U68_E1_CALL_KEY,
        [MOVE_BASH]=PR_U68_E1_CALL_0294, [MOVE_PICK]=PR_U68_E1_CALL_04DF,
        [MOVE_KNOCK]=PR_U68_E1_CALL_0648, [MOVE_COMMIT]=PR_U68_E1_CALL_073B,
        [MOVE_BLOCKED]=PR_U68_E1_CALL_8AE, [MOVE_TILE_STEP]=PR_U68_E1_CALL_0818,
        [MOVE_GRID_DISPLAY]=PR_U68_E1_CALL_290B, [MOVE_TILE_DISPLAY]=PR_U68_E1_CALL_290B,
        [MOVE_FINISH_BUFFER]=PR_U68_E1_CALL_3D0, [MOVE_RELEASE_FIRST]=PR_U68_E1_CALL_464,
        [MOVE_RELEASE_SECOND]=PR_U68_E1_CALL_464
    };
    Move *m = p;
    assert(m->count < 16);
    m->log[m->count++] = ids[call];
    switch (call) {
    case MOVE_FIELD: *reply = m->door; break;
    case MOVE_CHECK_PICK: *reply = m->available & 1; break;
    case MOVE_CHECK_KNOCK: *reply = m->available & 2; break;
    case MOVE_FIND_KNOCK: *reply = m->available & 4; break;
    case MOVE_PROMPT: *reply = m->key; break;
    case MOVE_BASH: case MOVE_PICK: case MOVE_KNOCK: *reply = m->result; break;
    case MOVE_COMMIT: m->x = 9; return !m->refuse;
    default: assert(!reply);
    }
    return true;
}

static uint8_t check(void *p, pr_u68_e1_state *s, uint8_t arg)
{
    (void)s;
    assert(arg == 5 || arg == 6);
    return ((Move *)p)->available & (arg == 6 ? 1 : 2);
}

static int find(void *p, pr_u68_e1_state *s, uint8_t arg)
{
    (void)s;
    assert(arg == 31);
    return ((Move *)p)->available & 4;
}

static uint8_t prompt(void *p, pr_u68_e1_state *s, const uint8_t *literal, const uint8_t *message,
                      uint8_t a, uint8_t b, uint8_t c, uint8_t d, uint8_t e)
{
    (void)s;
    assert(!literal && message[0] && a == 13 && b == 10 && c == 15 && !d && !e);
    return ((Move *)p)->key;
}

static uint8_t action(void *p, pr_u68_e1_state *s) { (void)s; return ((Move *)p)->result; }
static int commit(void *p, pr_u68_e1_state *s) { s->party_x = 9; return ((Move *)p)->refuse; }

static unsigned cases, refused;

static void compare(unsigned mode, uint16_t word, unsigned door, unsigned flags, unsigned available,
                    uint8_t key, uint8_t result, bool refuse)
{
    static const pr_u68_e1_hooks hooks = {
        .near_0236=check, .near_05ee=find, .near_0294=action, .near_04df=action,
        .near_0648=action, .key_input=prompt
    };
    Move m = {.door=door, .key=key, .result=result, .available=available, .word=word, .refuse=refuse};
    m.field[MOVE_MODE] = mode;
    m.field[MOVE_RESULT] = 0x77;
    uint8_t window[0x594] = {[0x592]=(uint8_t)word, [0x593]=(uint8_t)(word >> 8)};
    uint8_t page[1024] = {[0]=255, [256]=255, [768]=(uint8_t)door};
    pr_u68_e1_state s = {.selector=mode, .field={.buffer=page}, .hooks=&hooks, .ctx=&m,
                         .window1=window, .window1_size=sizeof window,
                         .lit={parts[0], parts[1], parts[2], parts[3]}};
    for (unsigned i = 0; i < 3; ++i)
        s.ds_6dde[i] = m.field[MOVE_BASH_ENABLED+i] = flags & (1u << i);
    pr_u68_e1_report r;
    pr_u68_e1_status status = pr_u68_entry1_fallible_step(&s, &r, commit);
    assert(status == PR_U68_E1_OK || status == PR_U68_E1_STEP_REFUSED);
    MapMoveOps ops = {&m, read_byte, write_byte, counter, reset, begin, offer, only_end, service, NULL};
    assert(map_dispatch_movement(&ops) == (status == PR_U68_E1_OK));
    assert(m.count == r.calls_n && !memcmp(m.log, r.calls, m.count * sizeof *m.log));
    assert(m.block == r.block && !memcmp(m.message, r.message, sizeof m.message));
    assert(m.field[MOVE_RESULT] == r.move_flag && m.x == s.party_x);
    assert(m.word == (window[0x592] | window[0x593] << 8));
    assert(m.field[MOVE_FIRST_MARKER] == s.ds_6b00 && m.field[MOVE_SECOND_MARKER] == s.ds_6b05);
    assert(!memcmp(&m.field[MOVE_BASH_ENABLED], s.ds_6dde, 3));
    ++cases;
    refused += status == PR_U68_E1_STEP_REFUSED;
}

int main(void)
{
    static const uint8_t keys[] = {'B', 'P', 'K', 'E', 0, 255};
    for (unsigned mode = 0; mode < 256; ++mode)
        compare(mode, 254, 1, 7, 7, 'B', 1, false);
    for (unsigned word = 0; word < 65536; ++word) {
        compare(1, word, 1, 0, 0, 0, 0, false);
        compare(4, word, 0, 0, 0, 0, 0, false);
    }
    for (unsigned door = 0; door < 4; ++door)
    for (unsigned flags = 0; flags < 8; ++flags)
    for (unsigned avail = 0; avail < 8; ++avail)
    for (unsigned key = 0; key < sizeof keys; ++key)
    for (unsigned bits = 0; bits < 4; ++bits)
        compare(1, 0, door, flags, avail, keys[key], bits & 1 ? 0x80 : 0, bits & 2);
    printf("0D6D host comparisons %u including %u step refusals\n", cases, refused);
}
