#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\debug_menu_sandbox_confirmation.cpp"

/* ---------- headers */

#include "interfacelib\debug_menu_sandbox_confirmation.h"

#include "omaha\interface\debug_menu\debug_menu_item.h"
#include "omaha\scenario\scenario_map_variant_action.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_debug_menu_sandbox_confirmation::c_debug_menu_sandbox_confirmation(char const * name) :
    c_debug_menu(NULL, name)
{
    add_item(new c_debug_menu_item(this, "yes", NULL, true, true));
    add_item(new c_debug_menu_item(this, "no", NULL, true, true));
}

void c_debug_menu_sandbox_confirmation::notify_yes(void)
{
}

void c_debug_menu_sandbox_confirmation::notify_selected(short selection)
{
    if (selection == 0)
    {
        notify_yes();
    }
    else
    {
        notify_no();
    }
    close(false);
}

void c_debug_menu_sandbox_delete_all_confirmation::notify_yes(void)
{
    c_sandbox_action action;
    action.construct_delete_all_of_type(m_player_index, m_object_definition_index, m_object_type, m_team_index);
    action.execute();
}

/* ---------- private code */
