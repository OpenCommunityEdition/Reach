/* ---------- headers */

#include "baselib\system_executable_windows.h"

/* ---------- public code */

bool system_executable_is_address_constant_and_static(void const volatile * address)
{
    return address >= &k_read_only_data_start && address <= &k_read_only_data_end;
}
