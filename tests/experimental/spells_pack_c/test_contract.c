#include "spells.h"
#include <stdio.h>
#include <stdlib.h>

#define CHECK(test) do { if (!(test)) { \
    fprintf(stderr, "%s:%d contract check failed: %s\n", __FILE__, __LINE__, #test); \
    exit(EXIT_FAILURE); \
} } while (0)

typedef struct {
    unsigned reads, writes, calls, stop_call;
    PcRef record;
    PcScalar byte;
    uint8_t phase;
    PcStatus service_status;
} Fake;

static PcStatus read_field(void *user, PcField field, PcRef owner, uint8_t index, PcValue *v)
{
    Fake *f = user;
    ++f->reads;
    CHECK(!index);
    if (f->phase == 1 && field == PC_CALL_RECORD) {
        CHECK(!owner.token && owner.role == PC_SCALAR);
        v->ref = f->record;
    } else if (f->phase == 2 && field == PC_LIVE_MEMBER) {
        v->ref = f->record;
    } else if (f->phase == 2 && field == PC_MEMBER_LINK) {
        CHECK(owner.token == 7 && owner.role == PC_MEMBER);
        v->ref = (PcRef){3, PC_LINK};
    } else if (f->phase == 2 && field == PC_SAVED_LINK) {
        v->ref = (PcRef){3, PC_LINK};
    } else if (f->phase == 2 && field == PC_LINK_CODE) {
        CHECK(owner.token == 3 && owner.role == PC_LINK);
        v->scalar = (PcScalar){0x55, 1};
    } else if (field == PC_SPELL_ID || field == PC_SAVE_CATEGORY || field == PC_TARGET_COUNT) {
        v->scalar = f->byte;
    } else {
        CHECK(0);
    }
    return PC_OK;
}

static PcStatus write_field(void *user, PcField field, PcRef owner, uint8_t index, const PcValue *v)
{
    Fake *f = user;
    CHECK(!index && !owner.token && owner.role == PC_SCALAR);
    ++f->writes;
    if (field == PC_SAVED_LINK) {
        CHECK(v->ref.token == 3 && v->ref.role == PC_LINK && !v->scalar.present);
    } else if (field == PC_DAMAGE) {
        CHECK(v->scalar.present == 1 && v->scalar.value == 1);
    } else {
        CHECK(field == PC_SAVE_ROLL && v->scalar.present == 1 && v->scalar.value == 100);
    }
    return PC_OK;
}

static PcStatus call_service(void *user, PcService service, const PcRequest *q, PcValue *v)
{
    Fake *f = user;
    ++f->calls;
    switch (service) {
    case PC_POISON:
        CHECK(q->object.role == PC_RECORD && q->object.token == f->record.token);
        CHECK(q->first.present == 1 && q->first.value == 2);
        break;
    case PC_CLEAR_KEY:
        CHECK(q->key.present == 1);
        if (f->phase == 3)
            CHECK(q->key.value == 0);
        else
            CHECK(q->key.value == (f->calls == 1 ? 0x37 : 0x34));
        break;
    case PC_ROLL_LATCHED:
        CHECK(q->first.present == 1 && q->first.value == 1 &&
              q->second.present == 1 && q->second.value == 6);
        // The same numeric result, zero, is either explicitly present or absent.
        v->scalar = f->byte;
        break;
    default:
        CHECK(0);
    }
    return f->calls == f->stop_call ? PC_STOP : f->service_status;
}

static PcStatus step(void *user)
{
    (void)user;
    CHECK(0);
    return PC_REFUSED;
}

static PcStatus run(Fake *fake, PcRoutine routine)
{
    PcHost host = {fake, read_field, write_field, call_service, step, PC_OK};
    PcScalar result = {0xffff, 1};
    PcStatus status = pc_run(&host, routine, &result);
    CHECK(result.present == 0 && result.value == 0);
    CHECK(status == host.status);
    if (status != PC_OK) {
        unsigned before = fake->reads + fake->writes + fake->calls;
        CHECK(pc_run(&host, routine, &result) == status);
        CHECK(fake->reads + fake->writes + fake->calls == before);
    }
    return status;
}

int main(void)
{
    Fake f = {.phase = 1, .record = {7, PC_RECORD}};
    CHECK(run(&f, PC_38_1685) == PC_OK && f.calls == 1);
    f = (Fake){.phase = 1, .record = {7, PC_ITEM}};
    CHECK(run(&f, PC_38_1685) == PC_REFUSED && f.calls == 0); // equal token, wrong role
    f = (Fake){.phase = 1, .record = {0, PC_RECORD}};
    CHECK(run(&f, PC_38_1685) == PC_OK && f.calls == 1); // nullable pointer forwarding
    f = (Fake){.phase = 1, .record = {0, PC_ITEM}};
    CHECK(run(&f, PC_38_1685) == PC_REFUSED && f.calls == 0);
    f = (Fake){.phase = 2, .record = {0, PC_MEMBER}};
    CHECK(run(&f, PC_38_2B20) == PC_REFUSED && f.reads == 1 && !f.calls && !f.writes);
    f = (Fake){.phase = 2, .record = {7, PC_MEMBER}, .byte = {0, 1}};
    CHECK(run(&f, PC_38_2B20) == PC_OK && f.calls == 1 && f.writes == 2);
    f = (Fake){.phase = 2, .record = {7, PC_MEMBER}, .byte = {0, 0}};
    CHECK(run(&f, PC_38_2B20) == PC_REFUSED && f.calls == 1 && f.writes == 1);
    f = (Fake){.phase = 2, .record = {7, PC_MEMBER}, .byte = {0, 2}};
    CHECK(run(&f, PC_38_2B20) == PC_REFUSED && f.calls == 1 && f.writes == 1);
    f = (Fake){.phase = 2, .record = {7, PC_MEMBER}, .byte = {256, 1}};
    CHECK(run(&f, PC_38_2B20) == PC_REFUSED && f.calls == 1 && f.writes == 1);
    f = (Fake){.byte = {0, 1}};
    CHECK(run(&f, PC_86_106B) == PC_OK && f.reads == 1 && !f.calls);
    f = (Fake){.byte = {0, 0}};
    CHECK(run(&f, PC_86_106B) == PC_REFUSED && f.reads == 1 && !f.calls);
    f = (Fake){.phase = 3, .byte = {15, 1}, .stop_call = 1};
    CHECK(run(&f, PC_38_2556) == PC_STOP && f.reads == 1 && f.calls == 1 && !f.writes);
    f = (Fake){.byte = {0, 1}, .stop_call = 1};
    CHECK(run(&f, PC_38_29F0) == PC_STOP && !f.reads && f.calls == 1 && !f.writes);
    f = (Fake){.byte = {0, 1}, .stop_call = 2};
    CHECK(run(&f, PC_38_29F0) == PC_STOP && !f.reads && f.calls == 2 && !f.writes);
    f = (Fake){.byte = {0, 1}, .service_status = (PcStatus)42};
    CHECK(run(&f, PC_38_29F0) == PC_REFUSED && !f.reads && f.calls == 1 && !f.writes);
    f = (Fake){.byte = {0, 1}};
    CHECK(run(&f, PC_38_29F0) == PC_OK && f.reads == 1 && f.calls == 2 && f.writes == 1);
    f = (Fake){0};
    CHECK(run(&f, (PcRoutine)999) == PC_REFUSED && !f.reads && !f.calls && !f.writes);
    puts("Pack C: 16 assertion-independent contract controls");
    return EXIT_SUCCESS;
}
