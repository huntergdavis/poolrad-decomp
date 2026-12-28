/* Adapter bridge: storage for copies of scoped DOS representations.
 * Only this translation unit owns the native objects. The Python adapter gets
 * addresses to the declared members, never an address into the DOS bytearray. */
#include "effects_types.h"
#include <stdbool.h>
#include <string.h>

struct pilot_objects {
    pr_effect_member member;
    pr_effect_charm_prefix charm;
    pr_effect_ds_6816 window;
    uint8_t argument_byte;
    uint8_t out_byte;
};

int pilot_with_objects(int (*use)(void *))
{
    struct pilot_objects objects;
    return use(&objects);
}

static void *slot(struct pilot_objects *p, unsigned which, size_t extent)
{
#define ENTRY(enum_value, field) case enum_value: return extent == sizeof p->field ? &p->field : NULL
    switch (which) {
        ENTRY(1, member);
        ENTRY(2, charm);
        ENTRY(3, window);
        ENTRY(4, argument_byte);
        ENTRY(5, out_byte);
        default: return NULL;
    }
#undef ENTRY
}

void *pilot_import_object(void *objects, unsigned which, const uint8_t *bytes, size_t n)
{
    void *out = slot(objects, which, n);
    if (out)
        memcpy(out, bytes, n);
    return out;
}

bool pilot_export_object(void *objects, unsigned which, uint8_t *bytes, size_t n)
{
    const void *from = slot(objects, which, n);
    if (!from)
        return false;
    memcpy(bytes, from, n);
    return true;
}
