#ifndef POOLRAD_MODEL_PARTY_H
#define POOLRAD_MODEL_PARTY_H

#include <stdint.h>

struct character;

struct party {
    struct character *members;
    struct character *active;
    uint16_t size;

    int8_t x;
    int8_t y;
    uint8_t facing;  /* Measured in eighth turns. */
    uint8_t facing_wall;
    uint8_t cell;
};

#endif
