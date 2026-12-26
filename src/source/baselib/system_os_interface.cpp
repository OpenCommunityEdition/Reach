#include "baselib\system_os_interface.h"

static system_halt_function g_system_halt_function;

void system_register_halt_function(system_halt_function const halt_function)
{
    g_system_halt_function = halt_function;
}

system_halt_function system_get_halt_function(void)
{
    return g_system_halt_function;
}
