#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\debug_menu_sandbox_object_list.cpp"

/* ---------- headers */

#include "interfacelib\debug_menu_sandbox_object_list.h"

#include "omaha\cseries\cseries.h"
#include "omaha\game\game_engine_sandbox.h"
#include "omaha\interface\debug_menu\debug_menu_item.h"
#include "omaha\math\real_math.h"
#include "omaha\scenario\scenario.h"
#include "omaha\scenario\scenario_map_variant_action.h"
#include "omaha\scenario\scenario_map_variant_definitions.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_debug_menu_sandbox_object_list::c_debug_menu_sandbox_object_list(void) :
    c_debug_menu(NULL, "Objects")
{
    scenario * scenario = global_scenario_get();
    for (long palette_index = 0; palette_index < scenario->map_variant_palettes.count; palette_index++)
    {
        s_map_variant_palette const * palette = static_cast<s_map_variant_palette const *>(tag_block_get_element_with_size(&scenario->map_variant_palettes, palette_index, sizeof(s_map_variant_palette)));
        if (superforge || !palette->flags.test(_map_variant_palette_superforge_only_bit))
        {
            char const * palette_name = string_id_get_string_const(palette->name);
            c_debug_menu * palette_menu = new c_debug_menu_sandbox_object_palette(this, palette_index, palette_name);
            add_item(new c_debug_menu_item(this, palette_name, palette_menu, true, true));
        }
    }
}

void c_debug_menu_sandbox_object_list::initialize(long player_index)
{
    for (long item_index = 0; item_index < get_num_items(); item_index++)
    {
        c_debug_menu_sandbox_object_palette * palette_menu = static_cast<c_debug_menu_sandbox_object_palette *>(get_item(static_cast<short>(item_index))->get_child());
        palette_menu->initialize(player_index);
    }
}

c_debug_menu_sandbox_object_palette::c_debug_menu_sandbox_object_palette(c_debug_menu * parent, long palette_index, char const * name) :
    c_debug_menu(parent, name)
{
    m_palette_index = palette_index;

    scenario * scenario = global_scenario_get();
    s_map_variant_palette const * palette = static_cast<s_map_variant_palette const *>(tag_block_get_element_with_size(&scenario->map_variant_palettes, m_palette_index, sizeof(s_map_variant_palette)));
    for (long entry_index = 0; entry_index < palette->entries.count; entry_index++)
    {
        s_map_variant_palette_entry const * entry = palette->get_entry(entry_index);
        char const * entry_name = string_id_get_string_const(entry->name);
        if (entry->variants.count == 1)
        {
            if (entry->get_variant(0)->object.index != NONE)
            {
                add_item(new c_debug_menu_item(this, entry_name, NULL, true, true));
            }
            else
            {
                add_item(new c_debug_menu_item(this, "MISSING MP PROPERTIES", NULL, true, true));
            }
        }
        else
        {
            c_debug_menu * variant_menu = new c_debug_menu_sandbox_variant_list(this, palette_index, entry_index, entry_name);
            add_item(new c_debug_menu_item(this, entry_name, variant_menu, true, true));
        }
    }
}

void c_debug_menu_sandbox_object_palette::initialize(long player_index)
{
    m_player_index = player_index;

    scenario * scenario = global_scenario_get();
    s_map_variant_palette const * palette = static_cast<s_map_variant_palette const *>(tag_block_get_element_with_size(&scenario->map_variant_palettes, m_palette_index, sizeof(s_map_variant_palette)));
    for (long entry_index = 0; entry_index < palette->entries.count; entry_index++)
    {
        s_map_variant_palette_entry const * entry = palette->get_entry(entry_index);
        if (entry->variants.count != 1)
        {
            c_debug_menu_sandbox_variant_list * variant_menu = static_cast<c_debug_menu_sandbox_variant_list *>(get_item(static_cast<short>(entry_index))->get_child());
            variant_menu->initialize(player_index, NONE);
        }
    }
}

void c_debug_menu_sandbox_object_palette::notify_selected(short selection)
{
    scenario * scenario = global_scenario_get();
    s_map_variant_palette const * palette = static_cast<s_map_variant_palette const *>(tag_block_get_element_with_size(&scenario->map_variant_palettes, m_palette_index, sizeof(s_map_variant_palette)));
    s_map_variant_palette_entry const * entry = palette->get_entry(selection);
    if (entry->variants.count == 1)
    {
        c_sandbox_action sandbox_action;
        real_point3d position;
        game_engine_sandbox_get_player_object_creation_position(m_player_index, &position, NONE);
        sandbox_action.construct_create_object(m_player_index, m_palette_index, selection, 0, &position);
        sandbox_action.execute();
        m_parent = NULL;
        close(false);
    }
}

c_debug_menu_sandbox_variant_list::c_debug_menu_sandbox_variant_list(c_debug_menu * parent, long palette_index, long entry_index, char const * name) :
    c_debug_menu(parent, name)
{
    m_palette_index = palette_index;
    m_entry_index = entry_index;

    scenario * scenario = global_scenario_get();
    s_map_variant_palette const * palette = static_cast<s_map_variant_palette const *>(tag_block_get_element_with_size(&scenario->map_variant_palettes, m_palette_index, sizeof(s_map_variant_palette)));
    s_map_variant_palette_entry const * entry = palette->get_entry(entry_index);
    for (long variant_index = 0; variant_index < entry->variants.count; variant_index++)
    {
        s_map_variant_object_variant const * variant = entry->get_variant(variant_index);
        if (variant->object.index != NONE)
        {
            add_item(new c_debug_menu_item(this, string_id_get_string_const(variant->name), NULL, true, true));
        }
        else
        {
            add_item(new c_debug_menu_item(this, "MISSING MP PROPERTIES", NULL, true, true));
        }
    }
}

void c_debug_menu_sandbox_variant_list::initialize(long player_index, long object_index)
{
    m_player_index = player_index;
    m_object_index = object_index;
}

void c_debug_menu_sandbox_variant_list::notify_selected(short selection)
{
    if (m_object_index == NONE)
    {
        c_sandbox_action sandbox_action;
        real_point3d position;
        game_engine_sandbox_get_player_object_creation_position(m_player_index, &position, NONE);
        sandbox_action.construct_create_object(m_player_index, m_palette_index, m_entry_index, selection, &position);
        sandbox_action.execute();
        m_parent = NULL;
        close(false);
    }
}

/* ---------- private code */
