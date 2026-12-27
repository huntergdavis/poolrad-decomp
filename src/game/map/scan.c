/* OVL_0068_0294. The role of the record fields, thresholds and
 * byte_6dde is unknown. Preserve the two distinct sets of comparisons. */
#include "map.h"

static bool compare_result(MapScan *scan, const MapAccess *access,
                           uint8_t bound, uint8_t limit)
{
    uint8_t value;
    if (!access->call_00b0_0048(access->context, 1, bound, &value))
        return false;
    /* The limit-1 sites test equality, not <= (zero must fail). */
    if (limit == 1 ? value == 1 : value <= limit)
        scan->found = 1;
    return true;
}

static bool field_three(MapScan *scan, const MapAccess *access, MapFields f)
{
    switch (f.byte_10) {
    case 0x12:
        if (f.byte_16 >= 0x5b && f.byte_16 <= 0x63)
            return compare_result(scan, access, 6, 1);
        if (f.byte_16 == 0x64)
            return compare_result(scan, access, 6, 2);
        break;
    case 0x13: case 0x14: return compare_result(scan, access, 6, 3);
    case 0x15: case 0x16: return compare_result(scan, access, 6, 4);
    case 0x17: return compare_result(scan, access, 6, 5);
    case 0x18: return compare_result(scan, access, 8, 7);
    case 0x19:
        scan->found = 1;
        return true;
    }
    *scan->byte_6dde = 0;
    return true;
}

static bool other_field(MapScan *scan, const MapAccess *access, MapFields f)
{
    if (f.byte_10 < 3) return true;
    if (f.byte_10 <= 7) return compare_result(scan, access, 6, 1);
    if (f.byte_10 <= 15) return compare_result(scan, access, 6, 2);
    if (f.byte_10 <= 17) return compare_result(scan, access, 6, 3);
    if (f.byte_10 != 0x12) return true;
    if (f.byte_16 <= 0x32) return compare_result(scan, access, 6, 3);
    if (f.byte_16 <= 0x63) return compare_result(scan, access, 6, 4);
    if (f.byte_16 == 0x64) return compare_result(scan, access, 6, 5);
    return true;
}

static int signed_byte(uint8_t value)
{
    return value < 128 ? value : (int)value - 256;
}

ScanStatus map_scan(MapScan *scan, const MapAccess *access)
{
    scan->found = 0;
    while (scan->current && !scan->found) {
        scan->selected = scan->current;
        MapQuery q = map_field(&scan->view, scan->party, scan->residue);
        if (q.source == MAP_MISSING) return SCAN_MISSING_PAGE;

        MapFields f = access->fields(access->context, scan->selected);
        bool ok = q.value == 3 ? field_three(scan, access, f)
                               : other_field(scan, access, f);
        if (!ok) return SCAN_STOPPED;
        scan->current = access->next(access->context, scan->current);
    }

    if (scan->found) {
        PartyPosition p = scan->party;
        if (!access->call_0109(access->context, p.x, p.y, p.facing))
            return SCAN_STOPPED;

        /* Read again after the call. Index with the full unsigned byte;
         * only the third argument is reduced modulo eight. */
        p = scan->party;
        int16_t x = p.x + signed_byte(scan->indexed_2736[p.facing]);
        int16_t y = p.y + signed_byte(scan->indexed_273f[p.facing]);
        if (!access->call_0109(access->context, x, y, (p.facing + 4) % 8))
            return SCAN_STOPPED;
    }
    return SCAN_COMPLETE;
}
