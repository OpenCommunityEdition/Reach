#include "havok/hkinternal/hkSystemTime.h"

extern "C" time_t hkGetSystemTime()
{
    return time(NULL);
}
