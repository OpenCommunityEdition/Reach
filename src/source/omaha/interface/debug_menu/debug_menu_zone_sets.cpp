/* ---------- headers */

#include "omaha\interface\debug_menu\debug_menu_zone_sets.h"

#include <string.h>

#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\interface\debug_menu\debug_menu_item_numbered.h"
#include "omaha\main\main.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\string_ids.h"

/* ---------- public code */

c_debug_menu_zone_sets::c_debug_menu_zone_sets(
    c_debug_menu * parent,
    short num_visible,
    char const * name) :
    c_debug_menu_scroll(parent, num_visible, name)
{
    scenario const * scenario_definition = global_scenario_get();
    strncpy(m_caption, "", sizeof(m_caption));
    for (long zone_set_index = 0; zone_set_index < scenario_definition->zone_sets.count; zone_set_index++)
    {
        s_scenario_zone_set const * zone_set = static_cast<s_scenario_zone_set const *>(
            tag_block_get_element_with_size(&scenario_definition->zone_sets, zone_set_index, sizeof(s_scenario_zone_set)));
        char const * zone_set_name = string_id_get_string_const(zone_set->name);
        add_item(new (debug_menu_malloc(sizeof(c_debug_menu_item_numbered)))
            c_debug_menu_item_numbered(this, zone_set_name, NULL, false));
    }
}

void c_debug_menu_zone_sets::notify_up(void)
{
    c_debug_menu::notify_up();
    update_caption();
}

void c_debug_menu_zone_sets::notify_down(void)
{
    c_debug_menu::notify_down();
    update_caption();
}

void c_debug_menu_zone_sets::open(void)
{
    c_debug_menu_scroll::open();
    update_caption();
}

void c_debug_menu_zone_sets::notify_selected(short selection)
{
    scenario const * scenario_definition = global_scenario_get();
    if (VALID_INDEX(get_selection(), scenario_definition->zone_sets.count))
    {
        main_switch_zone_set(get_item(get_selection())->get_name());
    }
    else
    {
        generate_event(_event_critical, "this should be a valid zone set index WTF???");
    }
}

/* ---------- private code */

void c_debug_menu_zone_sets::update_caption(void)
{
    char zone_set_caption[1024] = "";
    scenario const * scenario_definition = global_scenario_get();
    if (VALID_INDEX(get_selection(), scenario_definition->zone_sets.count))
    {
        s_scenario_zone_set const * zone_set = static_cast<s_scenario_zone_set const *>(
            tag_block_get_element_with_size(&scenario_definition->zone_sets, get_selection(), sizeof(s_scenario_zone_set)));
        scenario_get_structure_bsp_string_from_mask(zone_set->bsp_zone_flags, zone_set_caption, sizeof(zone_set_caption));
    }
    strncpy(m_caption, zone_set_caption, sizeof(m_caption));
}

char const * c_debug_menu_zone_sets::get_caption(void)
{
    return m_caption;
}
