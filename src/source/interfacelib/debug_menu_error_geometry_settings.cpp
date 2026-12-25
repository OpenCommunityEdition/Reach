#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\debug_menu_error_geometry_settings.cpp"

/* ---------- headers */

#include "interfacelib\debug_menu_error_geometry_settings.h"

#include <string.h>

#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\errors\error_report_render.h"
#include "omaha\interface\debug_menu\debug_menu_item_hs_command.h"
#include "omaha\interface\debug_menu\debug_menu_item_type.h"
#include "omaha\interface\debug_menu\debug_menu_main.h"
#include "omaha\scenario\scenario.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_debug_menu_error_geometry_settings::c_debug_menu_error_geometry_settings(c_debug_menu * parent, short num_visible, char const * name) :
    c_debug_menu_scroll(parent, num_visible, name)
{
    scenario * scenario = global_scenario_get();

    add_item(new (debug_menu_malloc(sizeof(c_debug_menu_item_hs_command))) c_debug_menu_item_hs_command(this, "error geometry hide all", "error_geometry_hide_all"));
    add_item(new (debug_menu_malloc(sizeof(c_debug_menu_item_hs_command))) c_debug_menu_item_hs_command(this, "error geometry show all", "error_geometry_show_all"));
    add_item(new (debug_menu_malloc(sizeof(c_debug_menu_item_hs_command))) c_debug_menu_item_hs_command(this, "error geometry show pathfinding breakers", "begin (error_geometry_hide_all)(error_geometry_show \"open edge\")"));
    add_item(new (debug_menu_malloc(sizeof(c_debug_menu_item_type_bool))) c_debug_menu_item_type_bool(this, "show structure errors", false, "error_geometry_environment_enabled", NULL));
    add_item(new (debug_menu_malloc(sizeof(c_debug_menu_item_type_bool))) c_debug_menu_item_type_bool(this, "show lightmap errors", false, "error_geometry_lightmap_enabled", NULL));
    add_item(new (debug_menu_malloc(sizeof(c_debug_menu_item_type_bool))) c_debug_menu_item_type_bool(this, "show seam errors", false, "error_geometry_seam_enabled", NULL));
    add_item(new (debug_menu_malloc(sizeof(c_debug_menu_item_type_bool))) c_debug_menu_item_type_bool(this, "show instance errors", false, "error_geometry_instance_enabled", NULL));
    add_item(new (debug_menu_malloc(sizeof(c_debug_menu_item_type_bool))) c_debug_menu_item_type_bool(this, "show object errors", false, "error_geometry_object_enabled", NULL));

    for (long structure_bsp_index = 0; structure_bsp_index < scenario->structure_bsp_references.count; structure_bsp_index++)
    {
        s_tag_reference const * structure_bsp_reference = global_structure_bsp_tag_reference_get(scenario, structure_bsp_index);
        char structure_bsp_name[1024];
        char item_name[1024];

        memcpy(structure_bsp_name, structure_bsp_reference->name, CEILING(structure_bsp_reference->name_length, sizeof(structure_bsp_name)));
        structure_bsp_name[CEILING(structure_bsp_reference->name_length, sizeof(structure_bsp_name) - 1)] = 0;
        csnzprintf(item_name, sizeof(item_name), "enbable structure: %s", structure_bsp_name);
        add_item(new (debug_menu_malloc(sizeof(c_debug_menu_item_type_bool))) c_debug_menu_item_type_bool(this, item_name, false, "", &error_geometry_structure_enabled_get()[structure_bsp_index]));
    }
}

void c_debug_menu_error_geometry_settings::notify_up(void)
{
    c_debug_menu::notify_up();
    update_caption();
}

void c_debug_menu_error_geometry_settings::notify_down(void)
{
    c_debug_menu::notify_down();
    update_caption();
}

void c_debug_menu_error_geometry_settings::open(void)
{
    c_debug_menu_scroll::open();
    update_caption();
}

void c_debug_menu_error_geometry_settings::notify_selected(short selection)
{
    c_debug_menu::notify_selected(selection);
    update_caption();
}

void c_debug_menu_error_geometry_settings::update_caption(void)
{
    unsigned long structure_bsp_mask = 0;
    char structure_bsp_string[1024] = "";

    for (long structure_bsp_index = 0; structure_bsp_index < MAXIMUM_STRUCTURE_BSPS_PER_SCENARIO; structure_bsp_index++)
    {
        if (error_geometry_structure_enabled_get()[structure_bsp_index])
        {
            SET_FLAG(structure_bsp_mask, structure_bsp_index, true);
        }
    }

    scenario_get_structure_bsp_string_from_mask(structure_bsp_mask, structure_bsp_string, sizeof(structure_bsp_string));
    csnzprintf(m_caption, sizeof(m_caption), "errors active for: %s", structure_bsp_string);
}

char const * c_debug_menu_error_geometry_settings::get_caption(void)
{
    return m_caption;
}

/* ---------- private code */
