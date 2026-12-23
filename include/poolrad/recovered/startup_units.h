#ifndef POOLRAD_RECOVERED_STARTUP_UNITS_H
#define POOLRAD_RECOVERED_STARTUP_UNITS_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* The unit initializations that START.EXE's main program calls before anything else, in its
 * order. docs/re/STARTUP_UNITS.md has the evidence. No strict credit: 44 of them are empty. */
typedef struct {
    uint16_t call_at;     /* image offset of the far call, 0006h to 00F1h */
    uint16_t seg, off;    /* its target; off is 0020h, entry 0, for an overlay stub */
    const char *id;       /* the routine reached; NULL when the backlog has no row for it */
    void (*empty)(void);  /* the empty stub; NULL where the original has real code, not translated here */
} pr_startup_unit;

#define PR_STARTUP_UNITS 48u
extern const pr_startup_unit pr_startup_units[PR_STARTUP_UNITS];

/* Calls the empty stubs in order and real(context, unit) for each unit with real code.
 * Stops and returns false when real is NULL or returns false. */
bool pr_startup_run(bool (*real)(void *context, const pr_startup_unit *unit), void *context);

#endif
