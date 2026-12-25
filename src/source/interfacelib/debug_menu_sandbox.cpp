#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\debug_menu_sandbox.cpp"

/* ---------- headers */

#include "interfacelib\debug_menu_sandbox.h"

#include "interfacelib\debug_menu_sandbox_object_list.h"
#include "interfacelib\debug_menu_sandbox_tools.h"
#include "omaha\interface\debug_menu\debug_menu_main.h"
#include "omaha\interface\debug_menu\debug_menu_sandbox_object_properties.h"
#include "omaha\main\main_game.h"
#include "omaha\objects\objects.h"
#include "omaha\scenario\scenario_map_variant.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static c_debug_menu_sandbox_object_list * g_sandbox_object_list_menu = NULL;
static c_debug_menu_sandbox_tools * g_sandbox_tools_menu = NULL;
static c_debug_menu_sandbox_object_properties * g_sandbox_object_properties_menu = NULL;

/* ---------- public code */

void sandbox_menu_initialize_for_new_map(void)
{
    if (!game_is_ui_shell())
    {
        g_sandbox_object_properties_menu = new c_debug_menu_sandbox_object_properties();
        g_sandbox_tools_menu = new c_debug_menu_sandbox_tools();
        g_sandbox_object_list_menu = new c_debug_menu_sandbox_object_list();
    }
}

void sandbox_menu_show_object_properties(long player_index, long object_index)
{
    object_datum * object = (object_datum *)object_get_and_verify_type(object_index, NONE);
    if (object->object.map_variant_index != NONE)
    {
        s_variant_object_datum const * variant_object = game_engine_get_runtime_map_variant()->get_variant_object_datum(object->object.map_variant_index);
        g_sandbox_object_properties_menu->initialize(player_index, object_index, &variant_object->multiplayer_properties);
        debug_menu_set_active_menu(g_sandbox_object_properties_menu, false);
    }
}

void sandbox_menu_show_tool_menu(long player_index, long object_index)
{
    g_sandbox_tools_menu->initialize(player_index, object_index);
    debug_menu_set_active_menu(g_sandbox_tools_menu, false);
}

void sandbox_menu_show_create_object(long player_index)
{
    g_sandbox_object_list_menu->initialize(player_index);
    debug_menu_set_active_menu(g_sandbox_object_list_menu, false);
}

/* ---------- private code */
