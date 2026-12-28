/* Synthetic inputs only. Check the shared helpers, not a caller or map mutation. */
#include "poolrad/model/map.h"
#include "poolrad/model/party.h"

_Static_assert(DOOR_OPEN == 1 && DOOR_LOCKED == 2 && DOOR_HELD_FAST == 3, "door codes");
_Static_assert(_Generic(&map_door_state,
    enum door_state (*)(const struct map *, int, int, enum direction): 1,
    default: 0), "door lookup signature");

static int signed_byte(int value)
{
    int low = (uint8_t)value;
    return low < 128 ? low : low - 256;
}

int main(void)
{
    for (int d = 0; d <= UINT8_MAX; ++d) {
        if ((int)opposite_direction((enum direction)d) != (d + 4) % 8)
            return 1;

        int east = d >= 1 && d <= 3;
        int west = d >= 5 && d <= 7;
        int north = d == 7 || d <= 1;
        int south = d >= 3 && d <= 5;
        for (int x = INT8_MIN; x <= INT8_MAX; ++x) {
            for (int y = INT8_MIN; y <= INT8_MAX; ++y) {
                struct party party = {.x = (int8_t)x, .y = (int8_t)y, .facing = (uint8_t)d};
                int next_x = 300, next_y = -300;
                bool known = square_beyond(&party, &next_x, &next_y);
                if (known != (d <= 8))
                    return 2;
                if (!known) {
                    if (next_x != 300 || next_y != -300)
                        return 3;
                } else if (next_x != signed_byte(x + east - west) ||
                           next_y != signed_byte(y + south - north)) {
                    return 4;
                }
            }
        }
    }
    return 0;
}
