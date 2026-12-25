#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\tools\\xbox_connection_manager.cpp"

/* ---------- headers */

#include <xtl.h>
#include <xbdm.h>
#include "omaha\networking\tools\xbox_connection_manager.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

char const * k_startup_notification_string = "BLAM!AYBABTU";
bool g_sent_notification_once = false;

/* ---------- public code */

void xbox_connection_initialize(void)
{
}

void xbox_connection_dispose(void)
{
}

void xbox_connection_reset(void)
{
}

void xbox_connection_update(void)
{
    if (!g_sent_notification_once)
    {
        DmSendNotificationString(k_startup_notification_string);
        g_sent_notification_once = true;
    }
}

void xbox_connection_set_xbox_name(char const * name)
{
}

/* ---------- private code */
