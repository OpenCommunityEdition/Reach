/* ---------- headers */

#include "omaha\interface\debug_menu\debug_menu_item_hs_command.h"

#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\errors\output\output_globals.h"
#include "omaha\hs\hs.h"
#include "omaha\interface\debug_menu\debug_menu_main.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_debug_menu_item_hs_command::c_debug_menu_item_hs_command(c_debug_menu * menu, char const * name, char const * command) :
    c_debug_menu_item_numbered(menu, name, NULL, false)
{
    assert_decomp(name != NULL && command != NULL && menu != NULL, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\debug_menu\\debug_menu_item_hs_command.cpp", 21);

    long const command_length = static_cast<long>(strlen(command) + 1);
    assert_decomp(command_length > 0, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\debug_menu\\debug_menu_item_hs_command.cpp", 24);

    m_command = static_cast<char *>(debug_menu_malloc(command_length));
    if (m_command != NULL)
    {
        csstrnzcpy(m_command, command, command_length);
    }
}

void c_debug_menu_item_hs_command::notify_selected(void)
{
    if (m_command != NULL)
    {
        hs_compile_and_evaluate(_event_message, "debug_menu", m_command, true);
        output_message(m_command);
    }
}

argb_color const * c_debug_menu_item_hs_command::get_enabled_color(void)
{
    return debug_real_argb_tv_orange;
}

/* ---------- private code */
