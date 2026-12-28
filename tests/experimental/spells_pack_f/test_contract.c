#include "spells.h"
#include <stdio.h>

typedef struct {
    unsigned reads, writes, calls;
    PfStatus terminal;
    PfValue scalar;
    PfScalar cell;
    PfRole role;
    int bad;
} Test;

static PfStatus rd(void *p, PfField field, PfRef owner, uint16_t index, PfValue *out)
{
    Test *t = p;
    ++t->reads;
    if (field == PF_RECORD_ARG || field == PF_TARGET_ARG || field == PF_OUTPUT_LOCAL)
        out->ref = (PfRef){1, field == PF_RECORD_ARG ? t->role :
                              field == PF_OUTPUT_LOCAL ? PF_LOCAL_OUTPUT : PF_TARGET};
    else if (field == PF_MODE_ARG)
        *out = t->scalar;
    else if (field == PF_RESULT_LOCAL)
        out->scalar = t->cell;
    else
        t->bad = 1;
    if (owner.token || owner.role != PF_ROOT || index)
        t->bad = 1;
    return PF_OK;
}

static PfStatus wr(void *p, PfField field, PfRef owner, uint16_t i, const PfValue *v)
{
    Test *t = p;
    ++t->writes;
    if (field != PF_RESULT_LOCAL || owner.token || owner.role != PF_ROOT || i ||
        v->scalar.present != 1 || v->ref.role != PF_ROOT || v->ref.token)
        t->bad = 1;
    t->cell = v->scalar;
    return PF_OK;
}

static PfStatus service(void *p, PfService op, const PfRequest *q, PfValue *out)
{
    Test *t = p;
    ++t->calls;
    if (op == PF_APPLY_FIXED_RECORD_EFFECT) {
        if (q->object.role != PF_RECORD || !q->object.token ||
            q->key.present != 1 || q->key.value != 0x3c)
            t->bad = 1;
    } else if (op == PF_FIND_OUTPUT_TARGET) {
        if (q->object.role != PF_TARGET || q->other.role != PF_LOCAL_OUTPUT ||
            q->key.present != 1 || q->key.value != 3)
            t->bad = 1;
        out->scalar = (PfScalar){0,1};
    } else {
        t->bad = 1;
    }
    return t->terminal;
}

static PfHost setup(Test *t)
{
    *t = (Test){.role=PF_RECORD,.scalar={.scalar={3,1}}};
    return (PfHost){t,rd,wr,service,0,PF_OK};
}

#define CHECK(x) do { if (!(x)) { fprintf(stderr,"F control line %d\n",__LINE__); return 1; } ++checks; } while (0)
int main(void)
{
    Test t;
    unsigned checks=0;
    PfScalar out={99,1};
    PfHost h=setup(&t);
    CHECK(PF_ROUTINE_COUNT==28);
    CHECK(pf_run(&h,PF_86_3092,&out)==PF_OK && !out.present && !out.value && !t.calls && !t.reads);
    CHECK(pf_run(&h,PF_38_2901,&out)==PF_OK && !out.present && !t.bad && t.calls==1 && t.reads==1);
    h=setup(&t);
    t.terminal=PF_STOP;
    CHECK(pf_run(&h,PF_38_2901,&out)==PF_STOP && !t.bad && t.calls==1 && !out.present);
    CHECK(pf_run(&h,PF_38_2901,&out)==PF_STOP && t.calls==1 && t.reads==1);
    h=setup(&t);
    t.terminal=(PfStatus)77;
    CHECK(pf_run(&h,PF_38_2901,&out)==PF_REFUSED && t.calls==1 && !out.present);
    h=setup(&t);
    t.role=PF_TARGET;
    CHECK(pf_run(&h,PF_38_2901,&out)==PF_REFUSED && !t.calls && t.reads==1);
    h=setup(&t);
    CHECK(pf_run(&h,PF_9E_1081,&out)==PF_OK && out.present && !out.value &&
          !t.bad && t.writes==1 && t.calls==1);
    h=setup(&t);
    t.scalar.scalar.present=2;
    CHECK(pf_run(&h,PF_9E_1081,&out)==PF_REFUSED && !out.present && !t.calls && t.writes==1);
    h=setup(&t);
    t.scalar.scalar.value=256;
    CHECK(pf_run(&h,PF_9E_1081,&out)==PF_REFUSED && !out.present && !t.calls);
    h=setup(&t);
    CHECK(pf_run(&h,PF_ROUTINE_COUNT,&out)==PF_REFUSED && !t.calls && !t.reads);
    CHECK(pf_run(0,PF_38_2901,&out)==PF_REFUSED && !out.present);
    printf("Pack F: %u native controls passed\n",checks);
    return 0;
}
