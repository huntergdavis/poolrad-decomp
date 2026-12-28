#ifndef POOLRAD_GAME_MAP_ROUTE_H
#define POOLRAD_GAME_MAP_ROUTE_H

#include <stdbool.h>
#include "poolrad/recovered/dos16_handlers.h"

/* A trusted owner supplies live ranges in guest physical bytes. This entry
 * binds one grid member. It does not infer ownership from a segment value. */
/* Services for the checked route only. bool reports completion/refusal,
 * never a DOS register. Strings are length-prefixed; views are borrowed
 * synchronously. No callback may retain a view after it returns. */
typedef struct {
    uint8_t *key, *decision;
} pr_map_input_locals;
typedef struct {
    bool (*load)(void *, uint8_t *dst, const uint8_t *src);
    bool (*append)(void *, uint8_t *dst, const uint8_t *src);
    bool (*assign)(void *, uint8_t *dst, const uint8_t *src, uint16_t limit);
    bool (*compare)(void *, const uint8_t *left, const uint8_t *right, bool *equal);
    bool (*input)(void *, const uint8_t *prompt, const uint8_t *choices,
                  uint8_t, uint8_t, uint8_t, uint8_t, uint8_t, uint8_t *extended,
                  pr_map_input_locals parent, uint8_t *key);
    bool (*display)(void *);
    bool (*clear)(void *, uint8_t, uint8_t, uint8_t, uint8_t);
    /* 08AE:00DC reads one word and has no game result (RETF 2). */
    bool (*resident)(void *, uint16_t command);
    bool (*fill)(void *, uint8_t *dst, uint16_t count, uint8_t value);
    bool (*clock)(void *, uint8_t first, uint8_t second);
    bool (*finish)(void *, uint8_t buffer[66]);
    bool (*release)(void *, uint8_t pointer_slot[4]);
} pr_map_services;

typedef struct { size_t start, length; } pr_map_span;
typedef struct {
    uint16_t load, area_cs;
    pr_map_span geo, window[2], member;
    pr_dos16_call outside; /* retained caller and OFF machine services */
    const pr_map_services *services;
    void *context;
} pr_map_binding;

typedef enum {
    PR_MAP_INVALID, PR_MAP_STACK, PR_MAP_POINTER, PR_MAP_UNBOUND,
    PR_MAP_REFUSED, PR_MAP_TRANSFER, PR_MAP_RETURNED
} pr_map_result;

/* Enter the existing 001C:32F8 caller. External code owns script/input,
 * UI, strings, time and cleanup. A refusal leaves the actual stop state. */
pr_map_result pr_map_explore(const pr_map_binding *, uint8_t *ram,
                             size_t size, pr_dos16_cpu *cpu);

#endif
