/* ---------- headers */

#include "interfacelib\loadout_select_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_engine_loadout_traits.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_loadout_utilities.h"
#include "omaha\game\player_mapping.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\units\units.h"

/* ---------- constants */

enum
{
    k_loadout_select_component_type_name = 0x001000AE,
    k_loadout_select_component_category = 9,
    k_loadout_select_property_loadout_index = 0x000E03BF,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_loadout_select_component_properties[] =
{
    {
        { k_loadout_select_property_loadout_index, _cui_property_type_long, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_loadout_select_component, long, &c_loadout_select_component::get_loadout_index>,
        cui_set_scalar_property_by_value<c_loadout_select_component, long, &c_loadout_select_component::set_loadout_index>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_loadout_select_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_loadout_select_component_type_name,
    k_loadout_select_component_category,
    &cui_component_create<c_loadout_select_component>,
    &cui_component_clone<c_loadout_select_component>,
    &cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_loadout_select_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_loadout_select_component_properties,
    sizeof(g_loadout_select_component_properties) / sizeof(g_loadout_select_component_properties[0]));

/* ---------- public code */

c_loadout_select_component::c_loadout_select_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_loadout_select_component>::get(),
        c_cui_class_property_table<c_loadout_select_component>::get_instance()),
    m_loadout_index(0)
{
}

c_loadout_select_component::c_loadout_select_component(c_loadout_select_component const & other) :
    c_event_handler_component(other),
    m_loadout_index(other.m_loadout_index)
{
}

long c_loadout_select_component::get_loadout_index(void) const
{
    return m_loadout_index;
}

void c_loadout_select_component::set_loadout_index(long loadout_index)
{
    m_loadout_index = loadout_index;
}

/* ---------- private code */

void c_loadout_select_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running)
    {
        c_input_event_component * input_event = cui_dynamic_cast<c_input_event_component *>(event);
        if (input_event != NULL)
        {
            long player_index = player_mapping_get_player_by_input_controller(input_event->get_controller_index());
            if (player_index != NONE)
            {
                long loadout_index = loadout_palette_remap_visible_loadout_index(player_get_loadout_palette(player_index), m_loadout_index);
                if (loadout_index >= 0 && loadout_index < k_maximum_loadouts_per_palette)
                {
                    player_set_starting_loadout_index_networked(player_index, loadout_index);
                }
                else
                {
                    generate_event(_event_error, "cui:loadout_select_component: palette loadout index %d out of range (%d)", loadout_index, k_maximum_loadouts_per_palette);
                }
            }
        }
    }
}
