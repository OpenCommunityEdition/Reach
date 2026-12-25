#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\debug_menu_create_zone_set.cpp"

/* ---------- headers */

#include "interfacelib\debug_menu_create_zone_set.h"

#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\debug_menu\debug_menu_item_numbered.h"
#include "omaha\interface\debug_menu\debug_menu_item_type.h"
#include "omaha\interface\debug_menu\debug_menu_main.h"
#include "omaha\main\main.h"
#include "omaha\scenario\scenario.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_debug_menu_create_zone_set::c_debug_menu_create_zone_set(c_debug_menu * parent, short num_visible, char const * name) :
    c_debug_menu_scroll(parent, num_visible, name)
{
    m_structure_bsp_flags.set_all(false);
    m_structure_design_flags.set_all(false);
    m_item_storage_used = 0;
}

void c_debug_menu_create_zone_set::rebuild_menu(void)
{
    long const item_size = sizeof(c_debug_menu_item_type_bool) / sizeof(long);
    scenario * scenario = global_scenario_get();

    strncpy(m_caption, "", NUMBEROF(m_caption));
    set_num_items(0);
    m_item_storage_used = 0;

    add_item(new (debug_menu_malloc(sizeof(c_debug_menu_item_numbered))) c_debug_menu_item_numbered(this, "Switch", NULL, false));

    for (long structure_bsp_index = 0; structure_bsp_index < scenario->structure_bsp_references.count; structure_bsp_index++)
    {
        if (m_item_storage_used + item_size < NUMBEROF(m_item_storage) && get_num_items() < k_debug_menu_maximum_items)
        {
            s_tag_reference const * reference = global_structure_bsp_tag_reference_get(scenario, structure_bsp_index);
            char tag_name[1024];

            memcpy(tag_name, reference->name, CEILING(reference->name_length, sizeof(tag_name)));
            tag_name[CEILING(reference->name_length, sizeof(tag_name) - 1)] = 0;
            add_item(new (&m_item_storage[m_item_storage_used]) c_debug_menu_item_type_bool(this, tag_name, false, "", &m_structure_bsp_flags[structure_bsp_index]));
            m_item_storage_used += item_size;
        }
    }

    for (long structure_design_index = 0; structure_design_index < scenario->structure_design_references.count; structure_design_index++)
    {
        if (m_item_storage_used + item_size < NUMBEROF(m_item_storage) && get_num_items() < k_debug_menu_maximum_items)
        {
            s_tag_reference const * reference = global_structure_design_tag_reference_get(scenario, structure_design_index);
            char tag_name[1024];

            memcpy(tag_name, reference->name, CEILING(reference->name_length, sizeof(tag_name)));
            tag_name[CEILING(reference->name_length, sizeof(tag_name) - 1)] = 0;
            add_item(new (&m_item_storage[m_item_storage_used]) c_debug_menu_item_type_bool(this, tag_name, false, "", &m_structure_design_flags[structure_design_index]));
            m_item_storage_used += item_size;
        }
    }
}

void c_debug_menu_create_zone_set::notify_up(void)
{
    c_debug_menu::notify_up();
    update_caption();
}

void c_debug_menu_create_zone_set::notify_down(void)
{
    c_debug_menu::notify_down();
    update_caption();
}

void c_debug_menu_create_zone_set::open(void)
{
    c_debug_menu_scroll::open();
    update_caption();
    rebuild_menu();
}

void c_debug_menu_create_zone_set::notify_selected(short selection)
{
    if (selection == 0)
    {
        scenario * scenario = global_scenario_get();
        unsigned long bsp_mask = 0;
        unsigned long design_mask = 0;

        for (long structure_bsp_index = 0; structure_bsp_index < k_debug_menu_create_zone_set_maximum_structure_bsps; structure_bsp_index++)
        {
            if (m_structure_bsp_flags[structure_bsp_index] && VALID_INDEX(structure_bsp_index, scenario->structure_bsp_references.count))
            {
                s_tag_reference const * reference = global_structure_bsp_tag_reference_get(scenario, structure_bsp_index);
                if (reference_is_valid(reference))
                {
                    SET_FLAG(bsp_mask, structure_bsp_index, true);
                }
            }
        }

        for (long structure_design_index = 0; structure_design_index < scenario->structure_design_references.count; structure_design_index++)
        {
            if (m_structure_design_flags[structure_design_index] && VALID_INDEX(structure_design_index, scenario->structure_design_references.count))
            {
                s_tag_reference const * reference = global_structure_design_tag_reference_get(scenario, structure_design_index);
                if (reference_is_valid(reference))
                {
                    SET_FLAG(design_mask, structure_design_index, true);
                }
            }
        }

        if (bsp_mask != 0)
        {
            main_switch_zone_set_by_mask(bsp_mask, design_mask);
        }
    }

    update_caption();
}

void c_debug_menu_create_zone_set::update_caption(void)
{
    char caption[1024] = "";
    unsigned long structure_bsp_mask = 0;

    for (long structure_bsp_index = 0; structure_bsp_index < k_debug_menu_create_zone_set_maximum_structure_bsps; structure_bsp_index++)
    {
        SET_FLAG(structure_bsp_mask, structure_bsp_index, m_structure_bsp_flags[structure_bsp_index]);
    }

    scenario_get_structure_bsp_string_from_mask(structure_bsp_mask, caption, sizeof(caption));
    strncpy(m_caption, caption, NUMBEROF(m_caption));
}

char const * c_debug_menu_create_zone_set::get_caption(void)
{
    return m_caption;
}

/* ---------- private code */
