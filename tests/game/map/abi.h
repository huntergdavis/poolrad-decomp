/* Test-only ABI bridge. No oracle functions are linked into the adapter. */
#ifndef TRIAL_ABI_H
#define TRIAL_ABI_H

#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"
#include "map.h"

typedef struct {
    uint8_t page0[256], page1[256], page3[256];
} Pages;

MapView read_view(machine *m, cpu *c, Pages *pages);
MapQuery enter_field(machine *m, cpu *c, const MapView *view, PartyPosition p, uint8_t residue);

#endif
