#include "../common/runtime.h"
#include <string.h>

/* OVL_0036 seeks two bytes into ITEMS, requests 0x810, and the owner
   file returns 0x800. Entry zero starts at DS:5582, not DS:5592. */
struct item_type_entry item_type_table[129];
bool poolrad_load_item_types(const uint8_t *bytes, size_t length)
{
    _Static_assert(sizeof(struct item_type_entry)==16, "ITEMS record layout");
    if (!bytes || (length!=0x800 && length!=0x810))
        return false;
    memcpy(item_type_table, bytes, length);
    return true;
}

/* 006C:056C. DOS indexing includes class 7 at the next race's first
   four bytes; keep a native column for that alias, not a 32-byte stride. */
struct age_range race_class_age_ranges[8][8];
uint16_t age_modifier_thresholds[8][5];
uint8_t race_class_choices[8][12], class_alignment_choices[17][10];
uint8_t class_ready_mask[8], creation_hit_die_count[8], creation_hit_die_sides[8];

/* 006C:29AE, 0038:2002, 0086:2C43 all read DS:409B+56*class+4*level. */
uint32_t class_level_xp_table[8][15];

int32_t class_xp_threshold(uint8_t slot, uint8_t level)
{
    return (int32_t)class_level_xp_table[slot][level];
}

static uint16_t word(const uint8_t *p)
{
    return p[0] | (uint16_t)p[1]<<8;
}

void load_creation_tables(const uint8_t *ds)
{
    memcpy(class_ready_mask, ds+0x5d6, sizeof class_ready_mask);
    memcpy(race_class_choices, ds+0x3e17, sizeof race_class_choices);
    memcpy(class_alignment_choices, ds+0x3fe7, sizeof class_alignment_choices);
    for (unsigned i=0;i<8;i++) {
        creation_hit_die_count[i]=ds[0x4263+2*i];
        creation_hit_die_sides[i]=ds[0x4264+2*i];
        for (unsigned j=0;j<8;j++) {
            const uint8_t *p=ds+0x3e5b+28*i+4*j;
            race_class_age_ranges[i][j]=(struct age_range){word(p),p[2],p[3]};
        }
        for (unsigned j=0;j<5;j++)
            age_modifier_thresholds[i][j]=word(ds+0x3f31+10*i+2*j);
        for (unsigned j=0;j<15;j++) {
            const uint8_t *p=ds+0x409b+56*i+4*j;
            class_level_xp_table[i][j]=word(p) | (uint32_t)word(p+2)<<16;
        }
    }
}
