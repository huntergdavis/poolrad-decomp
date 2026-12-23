#include "poolrad/recovered/startup_units.h"

#include <stdio.h>

typedef struct { unsigned calls, stop; uint16_t at[8]; } seen;
static bool real(void *context, const pr_startup_unit *unit)
{
    seen *s = context;
    s->at[s->calls % 8u] = unit->call_at;
    return ++s->calls != s->stop;
}

int main(void)
{
    unsigned empty = 0, failures = 0;
    for (size_t i = 0; i < PR_STARTUP_UNITS; ++i) {
        failures += pr_startup_units[i].call_at != 6u + 5u * i;
        empty += pr_startup_units[i].empty != NULL;
    }
    failures += empty != 44u;
    seen all = {0, 0, {0}}, second = {0, 2u, {0}};
    failures += !pr_startup_run(real, &all) || all.calls != 4u;
    /* the order: SYSTEM, CRT, 042B:00A4, and last the first overlay unit */
    failures += all.at[0] != 0x06u || all.at[1] != 0x0Bu || all.at[2] != 0x2Eu || all.at[3] != 0xF1u;
    failures += pr_startup_run(real, &second) || second.calls != 2u;
    failures += pr_startup_run(NULL, NULL);
    printf("startup units: %u failed\n", failures);
    return failures != 0u;
}
