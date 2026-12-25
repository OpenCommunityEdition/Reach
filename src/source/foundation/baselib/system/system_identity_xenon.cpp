#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\system\\system_identity_xenon.cpp"

/* ---------- headers */

#include <xtl.h>
#include <xbdm.h>
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_memory.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "foundation\baselib\system\system_identity_xenon.h"
#include "omaha\cseries\cseries.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void system_global_unique_identifier_create(s_system_global_unique_identifier * identifier)
{
    csmemset(identifier, 0, sizeof(*identifier));
}

bool system_global_unique_identifiers_equal(s_system_global_unique_identifier const * identifier1, s_system_global_unique_identifier const * identifier2)
{
    GUID const * guid1 = reinterpret_cast<GUID const *>(identifier1);
    GUID const * guid2 = reinterpret_cast<GUID const *>(identifier2);
    bool equal = false;
    assert_tag_debug_untracked_jul_11_2011(46, identifier1);
    assert_tag_debug_untracked_jul_11_2011(47, identifier2);
    if (!memory_is_zeroed(guid1, sizeof(*guid1)) && IsEqualGUID(*guid1, *guid2))
    {
        equal = true;
    }
    return equal;
}

void system_get_user_name(char * buffer, long maximum_length)
{
    bool success = false;
    success = system_get_console_user_name(buffer, maximum_length);
    if (!success)
    {
        s_static_string<260> user_name;
        for (long user_index = 0; user_index < k_xenon_user_count; user_index++)
        {
            if (XUserGetName(user_index, user_name.get_buffer(), user_name.max_length()) == ERROR_SUCCESS)
            {
                csnzprintf(buffer, maximum_length, "pn-%s", user_name.get_string());
                success = true;
                break;
            }
        }
    }
    if (!success)
    {
        csstrnzcpy(buffer, "unknown_user", maximum_length);
    }
}

void system_get_machine_name(char * buffer, long maximum_length)
{
    bool success = false;
    s_static_string<22> xbox_name;
    unsigned long size = xbox_name.max_length();
    if (DmGetXboxName(xbox_name.get_buffer(), &size) == XBDM_NOERR)
    {
        csstrnzcpy(buffer, xbox_name, maximum_length);
        success = true;
    }
    if (!success)
    {
        XNADDR xnaddr;
        csmemset(&xnaddr, 0, sizeof(xnaddr));
        XNetGetTitleXnAddr(&xnaddr);
        if (!memory_is_zeroed(xnaddr.abEnet, sizeof(xnaddr.abEnet)))
        {
            csnzprintf(
                buffer,
                maximum_length,
                "%02X%02X%02X%02X%02X%02X",
                xnaddr.abEnet[0],
                xnaddr.abEnet[1],
                xnaddr.abEnet[2],
                xnaddr.abEnet[3],
                xnaddr.abEnet[4],
                xnaddr.abEnet[5]);
            success = true;
        }
    }
    if (!success)
    {
        csstrnzcpy(buffer, "unknown_xenon", maximum_length);
    }
}

/* ---------- private code */
