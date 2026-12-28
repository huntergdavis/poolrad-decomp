#include "spells.h"
#include <stdio.h>
#include <string.h>

typedef struct {
    PeValue fields[PE_SCAN + 1];
    PeValue response;
    PeStatus read_status, write_status, service_status, step_status;
    unsigned reads, writes, services, steps;
    int bad;
    unsigned adjusted, roll, cleared;
} Test;

static PeValue number(unsigned n) { return (PeValue){.scalar={(uint16_t)n,1}}; }

static PeStatus read_field(void *p, PeField f, PeRef owner, uint16_t index, PeValue *out)
{
    Test *t = p;
    (void)owner;
    (void)index;
    ++t->reads;
    *out = t->fields[f];
    return t->read_status;
}

static PeStatus write_field(void *p, PeField f, PeRef owner, uint16_t index, const PeValue *in)
{
    Test *t = p;
    (void)owner;
    (void)index;
    ++t->writes;
    if (t->write_status == PE_OK) t->fields[f] = *in;
    return t->write_status;
}

static PeStatus service(void *p, PeService op, const PeRequest *q, PeValue *out)
{
    Test *t = p;
    ++t->services;
    if (op == PE_LATCH_ROLL &&
        (q->first.present != 1 || q->first.value != 0 || q->second.present != 1 || q->second.value != 6))
        t->bad = 1;
    if (t->adjusted) {
        if (op == PE_CLASS_VALUE) *out = number(11);
        else if (op == PE_ROLL) *out = number(t->roll);
        else if (op == PE_CLEAR_PENDING && q->key.present && !q->key.value) ++t->cleared;
        else t->bad = 1;
        return PE_OK;
    }
    *out = t->response;
    return t->service_status;
}

static PeStatus step(void *p)
{
    Test *t = p;
    ++t->steps;
    return t->step_status;
}

static PeHost setup(Test *t)
{
    memset(t, 0, sizeof *t);
    t->fields[PE_COUNT_ARG] = number(0);
    t->fields[PE_RANGE_ARG] = number(6);
    t->response = number(0);
    return (PeHost){t,read_field,write_field,service,step,PE_OK};
}

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "contract failed at %d\n", __LINE__); return 1; } ++checks; } while (0)
int main(void)
{
    Test t;
    unsigned checks = 0;
    PeScalar out = {99,1};
    PeHost h = setup(&t);
    CHECK(pe_run(&h, PE_9E_0E2E, &out) == PE_OK && out.present == 1 && !out.value && !t.bad);
    CHECK(t.writes == 2 && t.services == 1 && t.fields[PE_DICE_COUNT].scalar.present == 1);
    h = setup(&t);
    t.fields[PE_COUNT_ARG].scalar.present = 0;
    CHECK(pe_run(&h, PE_9E_0E2E, &out) == PE_REFUSED && !t.writes && !t.services && !out.present);
    h = setup(&t);
    t.fields[PE_COUNT_ARG].scalar.present = 2;
    CHECK(pe_run(&h, PE_9E_0E2E, &out) == PE_REFUSED && !t.writes);
    h = setup(&t);
    t.fields[PE_COUNT_ARG] = number(256);
    CHECK(pe_run(&h, PE_9E_0E2E, &out) == PE_REFUSED && !t.writes);
    h = setup(&t);
    t.response = (PeValue){0};
    CHECK(pe_run(&h, PE_9E_0E2E, &out) == PE_REFUSED && t.writes == 1 && !out.present);
    h = setup(&t);
    t.response = number(256);
    CHECK(pe_run(&h, PE_9E_0E2E, &out) == PE_REFUSED && t.writes == 1);
    h = setup(&t);
    t.response.ref.role = PE_MEMBER;
    CHECK(pe_run(&h, PE_9E_0E2E, &out) == PE_REFUSED && !out.present);
    h = setup(&t);
    t.service_status = PE_STOP;
    CHECK(pe_run(&h, PE_9E_0E2E, &out) == PE_STOP && t.writes == 1 && !out.present && !out.value);
    CHECK(pe_run(&h, PE_9E_0E2E, &out) == PE_STOP && t.services == 1 && t.writes == 1);
    h = setup(&t);
    t.write_status = PE_REFUSED;
    CHECK(pe_run(&h, PE_9E_0E2E, &out) == PE_REFUSED && !t.services && t.reads == 1);
    h = setup(&t);
    t.read_status = (PeStatus)99;
    CHECK(pe_run(&h, PE_9E_0E2E, &out) == PE_REFUSED && !t.writes);
    h = setup(&t);
    t.fields[PE_COUNTER].ref = (PeRef){0, PE_FLAG};
    CHECK(pe_run(&h, PE_7D_0BB2, &out) == PE_REFUSED && t.reads == 1);
    h = setup(&t);
    t.fields[PE_COUNTER].ref = (PeRef){7, PE_MEMBER};
    CHECK(pe_run(&h, PE_7D_0BB2, &out) == PE_REFUSED && t.reads == 1);
    h = setup(&t);
    t.fields[PE_COUNTER].ref = (PeRef){7, PE_FLAG};
    t.fields[PE_COUNTER_VALUE] = number(255);
    CHECK(pe_run(&h, PE_7D_0BB2, &out) == PE_OK && t.writes == 1 &&
          !t.fields[PE_COUNTER_VALUE].scalar.value && !out.present);
    h = setup(&t);
    t.fields[PE_CALL_MEMBER].ref = (PeRef){0, PE_ITEM};
    CHECK(pe_run(&h, PE_9E_0FD2, &out) == PE_REFUSED && !t.services);
    h = setup(&t);
    t.fields[PE_CALL_MEMBER].ref = (PeRef){0, PE_MEMBER};
    CHECK(pe_run(&h, PE_9E_0FD2, &out) == PE_OK && t.services == 1 && !out.present);
    h = setup(&t);
    t.fields[PE_CALL_MEMBER].ref = (PeRef){7, PE_MEMBER};
    t.fields[PE_CALL_MEMBER].scalar.value = 1;
    CHECK(pe_run(&h, PE_9E_0FD2, &out) == PE_REFUSED && !t.services);
    h = setup(&t);
    t.step_status = PE_STOP;
    CHECK(pe_run(&h, PE_9E_0FD2, &out) == PE_STOP && !t.reads);
    h = setup(&t);
    t.fields[PE_SPELL] = number(0);
    CHECK(pe_run(&h, PE_86_1A4F, &out) == PE_REFUSED && t.services == 1);
    h = setup(&t);
    t.fields[PE_SPELL] = number(0);
    t.response = (PeValue){0};
    CHECK(pe_run(&h, PE_86_1A4F, &out) == PE_OK && t.services == 2 && !out.present);
    h = setup(&t);
    h.service = NULL;
    CHECK(pe_run(&h, PE_86_1A4F, &out) == PE_REFUSED && !t.reads);
    h = setup(&t);
    CHECK(pe_run(&h, (PeRoutine)255, &out) == PE_REFUSED && !t.writes);
    /* A class result of eleven leaves the base unchanged. With seventeen
     * as the pivot, roll 50 would miss against an incorrect threshold 20. */
    for (unsigned roll = 50; roll <= 51; ++roll) {
        h = setup(&t);
        t.adjusted = 1;
        t.roll = roll;
        t.fields[PE_SPELL] = number(7);
        t.fields[PE_BASE] = number(50);
        t.fields[PE_PENDING] = number(1);
        CHECK(pe_run(&h, PE_38_2915, &out) == PE_OK && !t.bad && !out.present);
        CHECK(t.fields[PE_THRESHOLD].scalar.value == 50 && t.cleared == (roll == 50));
    }
    printf("Pack E: %u C contract checks\n", checks);
    return 0;
}
