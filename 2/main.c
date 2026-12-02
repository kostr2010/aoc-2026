#include <stddef.h>

#define ARR_LEN(arr) (sizeof ((arr)) / sizeof ((arr)[0]))

enum Waypoint
{
    WAYPOINT_R = 'r',
    WAYPOINT_O = 'o',
    WAYPOINT_Y = 'y',
    WAYPOINT_G = 'g',
    WAYPOINT_B = 'b',
    WAYPOINT_V = 'v',
};
typedef enum Waypoint Waypoint;

static const char WAYPOINT_PATTERN[] = { WAYPOINT_R, WAYPOINT_O, WAYPOINT_Y,
                                         WAYPOINT_G, WAYPOINT_B, WAYPOINT_V };



size_t
transition (Waypoint from, Waypoint to)
{
    if (from == to)
        {
            return ARR_LEN (WAYPOINT_PATTERN);
        }

        (ARR_LEN (WAYPOINT_PATTERN) + to_idx - from_idx)
                          % ARR_LEN (WAYPOINT_PATTERN);

    // switch (from)
    return 0;
}
