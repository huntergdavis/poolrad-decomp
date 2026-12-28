#include "spells.h"
#include <stdio.h>
#include <stdlib.h>

#define CHECK(test) do { if (!(test)) { \
    fprintf(stderr,"%s:%d Pack D check failed: %s\n",__FILE__,__LINE__,#test); \
    exit(EXIT_FAILURE); \
} } while (0)

typedef struct {
    PdScalar flag;
    PdRef record;
    unsigned calls,reads,writes,stop_at;
    PdStatus reply;
} Fake;

static PdStatus read_field(void *user,PdField field,PdRef owner,uint16_t i,PdValue *v)
{
    Fake *f=user;
    CHECK(!i && !owner.token && owner.role==PD_SCALAR);
    ++f->reads;
    switch(field) {
    case PD_CALL_RECORD: v->ref=f->record; break;
    case PD_CALL_FLAG: if(f->record.role==PD_OUT_A) v->ref=f->record; else v->scalar=f->flag; break;
    case PD_BUSY: case PD_SAVE_CATEGORY: v->scalar=f->flag; break;
    case PD_CALL_KEY: case PD_CALL_SECOND: case PD_CALL_AMOUNT: v->scalar=(PdScalar){0,1}; break;
    case PD_MARK: v->scalar=(PdScalar){(uint16_t)!f->flag.value,1}; break;
    default: CHECK(0);
    }
    return PD_OK;
}
static PdStatus write_field(void *user,PdField field,PdRef owner,uint16_t i,const PdValue *v)
{
    Fake *f=user;
    ++f->writes;
    CHECK(!i && !owner.token && owner.role==PD_SCALAR && v->scalar.present==1);
    if(field==PD_MARK) CHECK(v->scalar.value==(uint16_t)!f->flag.value);
    else CHECK(field==PD_SAVE_ROLL && v->scalar.value==100);
    return PD_OK;
}
static PdStatus helper(void *user,PdService op,const PdRequest *q,PdValue *v)
{
    (void)v;
    Fake *f=user;
    static const uint8_t keys[]={0x0b,0x35,0x34,0x37};
    ++f->calls;
    CHECK(q->key.present==1);
    if(op==PD_CLEAR_LATCH) CHECK(f->calls<=4 && q->key.value==keys[f->calls-1]);
    else if(op==PD_REMOVE_KEY) CHECK(q->object.role==PD_RECORD && q->object.token==f->record.token && q->key.value==0x17);
    else CHECK(op==PD_APPEND_EFFECT && q->object.role==PD_RECORD && q->key.value==0 &&
               q->amount.present==1 && q->amount.value==0 && q->first.present==1 && q->first.value==0 &&
               q->second.present==1 && q->second.value==1);
    return f->calls==f->stop_at ? PD_STOP : f->reply;
}
static PdStatus step(void *user)
{
    (void)user;
    CHECK(0);
    return PD_REFUSED;
}
static PdStatus run(Fake *f,PdRoutine routine,int expected)
{
    PdHost host={f,read_field,write_field,helper,step,PD_OK};
    PdScalar result={0xffff,1};
    PdStatus status=pd_run(&host,routine,&result);
    CHECK(status==host.status);
    if(expected<0) CHECK(!result.present && !result.value);
    else CHECK(result.present==1 && result.value==(uint16_t)expected);
    if(status!=PD_OK) {
        unsigned before=f->calls+f->reads+f->writes;
        CHECK(pd_run(&host,routine,&result)==status && !result.present && !result.value);
        CHECK(f->calls+f->reads+f->writes==before);
    }
    return status;
}
int main(void)
{
    Fake f={.flag={1,1},.record={7,PD_RECORD}};
    CHECK(run(&f,PD_38_317A,-1)==PD_OK && f.calls==1);
    f=(Fake){.flag={1,1},.record={7,PD_MEMBER}};
    CHECK(run(&f,PD_38_317A,-1)==PD_REFUSED && !f.calls);
    f=(Fake){.flag={1,1},.record={0,PD_RECORD}};
    CHECK(run(&f,PD_38_317A,-1)==PD_OK && f.calls==1);
    f=(Fake){.flag={1,1},.record={0,PD_MEMBER}};
    CHECK(run(&f,PD_38_317A,-1)==PD_REFUSED && !f.calls);
    f=(Fake){.record={0,PD_OUT_A}};
    CHECK(run(&f,PD_9E_110D,-1)==PD_REFUSED && f.reads==1 && !f.calls && !f.writes);
    f=(Fake){.flag={0,1},.record={7,PD_RECORD}};
    CHECK(run(&f,PD_38_001F,1)==PD_OK && f.calls==1 && f.writes==1);
    f=(Fake){.flag={1,1},.record={7,PD_RECORD}};
    CHECK(run(&f,PD_38_001F,0)==PD_OK && !f.calls && f.writes==1);
    f=(Fake){.flag={0,0},.record={7,PD_RECORD}};
    CHECK(run(&f,PD_38_001F,-1)==PD_REFUSED && !f.calls && !f.writes);
    f=(Fake){.flag={0,2},.record={7,PD_RECORD}};
    CHECK(run(&f,PD_38_001F,-1)==PD_REFUSED && !f.calls && !f.writes);
    f=(Fake){.flag={256,1},.record={7,PD_RECORD}};
    CHECK(run(&f,PD_38_001F,-1)==PD_REFUSED && !f.calls && !f.writes);
    for(unsigned ordinal=1;ordinal<=4;ordinal++) {
        f=(Fake){.flag={0,1},.stop_at=ordinal};
        CHECK(run(&f,PD_38_2E08,-1)==PD_STOP && f.calls==ordinal && !f.reads && !f.writes);
    }
    f=(Fake){.flag={0,1}};
    CHECK(run(&f,PD_38_2E08,-1)==PD_OK && f.calls==4 && f.reads==1 && f.writes==1);
    f=(Fake){.flag={0,1},.reply=(PdStatus)42};
    CHECK(run(&f,PD_38_2E08,-1)==PD_REFUSED && f.calls==1 && !f.reads && !f.writes);
    puts("Pack D: 16 assertion-independent controls");
    return EXIT_SUCCESS;
}
