#include "baselib\system_identity.h"

#include "foundation\baselib\multithreading\datatypes\initialization_lock.h"
#include "foundation\baselib\system\system_identity_xenon.h"

static t_initialization_lock<s_system_identity_globals> system_identity_globals;

void system_get_system_identifier(char * buffer, long maximum_length)
{
    s_static_string<260> user_name;
    s_static_string<32> machine_name;
    system_get_user_name(user_name.get_buffer(), user_name.max_length());
    system_get_machine_name(machine_name.get_buffer(), machine_name.max_length());
    csnzprintf(buffer, maximum_length, "%s@%s@%s", "xe", user_name.get_string(), machine_name.get_string());
}

void system_set_console_user_name(char const * name)
{
    s_system_identity_globals * globals = system_identity_globals.get_writable_UNSAFE();
    globals->console_user_name.set(name);
}

bool system_get_console_user_name(char * buffer, long maximum_length)
{
    bool result = false;
    s_system_identity_globals const * globals = system_identity_globals.get_const();
    if (!globals->console_user_name.is_empty())
    {
        csstrnzcpy(buffer, globals->console_user_name.get_string(), maximum_length);
        result = true;
    }
    return result;
}
