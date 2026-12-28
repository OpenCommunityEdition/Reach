/* ---------- headers */

#include "omaha\interface\components\loadout_list_data_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_memory.h"
#include "omaha\game\game_engine_player_traits_structures.h"
#include "omaha\game\game_engine_util.h"
#include "omaha\game\multiplayer_object_list_definitions.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_loadout_utilities.h"
#include "omaha\game\player_mapping.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\units\units.h"

/* ---------- constants */

enum
{
    k_unchanged_weapon_absolute_index = _multiplayer_object_selection_unchanged,
    k_default_weapon_absolute_index = _multiplayer_object_selection_default,
    k_none_weapon_absolute_index = _multiplayer_object_selection_none,
    k_random_weapon_absolute_index = _multiplayer_object_selection_random,
    k_unchanged_equipment_absolute_index = _multiplayer_object_selection_unchanged,
    k_none_equipment_absolute_index = _multiplayer_object_selection_none,
    k_random_equipment_absolute_index = _multiplayer_object_selection_random,
    k_unchanged_vehicle_absolute_index = _multiplayer_object_selection_unchanged,
    k_default_vehicle_absolute_index = _multiplayer_object_selection_default,
    k_none_vehicle_absolute_index = _multiplayer_object_selection_none,
    k_random_vehicle_absolute_index = _multiplayer_object_selection_random,
};

/* ---------- definitions */

class c_cui_long_property_enum_table;

/* ---------- prototypes */

extern void player_get_initial_loadout_definition(
    long player_index,
    e_loadout_palette_type loadout_palette_type,
    long loadout_index,
    s_player_loadout_definition * out_loadout_definition);

extern void cui_property_value_set(s_cui_property_value * property_value, long value);
extern void cui_property_value_set(s_cui_property_value * property_value, bool value);
extern void cui_property_value_set(s_cui_property_value * property_value, c_cui_string_id value);

template<typename t_enum, typename t_storage, t_storage k_min, t_storage k_max_plus_one, typename t_string_resolver>
extern void cui_property_value_set(
    s_cui_property_value * property_value,
    c_enum<t_enum, t_storage, k_min, k_max_plus_one, t_string_resolver> const & value);

template<typename t_enum, typename t_storage, t_storage k_min, t_storage k_max_plus_one, typename t_string_resolver>
extern bool cui_property_value_get(
    s_cui_property_value const * property_value,
    c_enum<t_enum, t_storage, k_min, k_max_plus_one, t_string_resolver> * out_value);

/* ---------- globals */

extern c_cui_long_property_enum_table g_controller_index_enum_table;

s_cui_component_description const c_cui_class_component_description<c_loadout_list_data_component>::g_instance =
{
    NULL,
    0x001000AD,
    9,
    cui_component_create<c_loadout_list_data_component>,
    cui_component_clone<c_loadout_list_data_component>,
    cui_component_destroy
};

static s_cui_object_property_table_entry g_loadout_list_data_component_properties[] =
{
    {
        { 0x000E01F0, _cui_property_type_long, 3, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_loadout_list_data_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver>,
            &c_loadout_list_data_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<
            c_loadout_list_data_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver>,
            &c_loadout_list_data_component::set_driving_controller_index>,
    },
    {
        { 0x000E0510, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_loadout_list_data_component,
            long,
            &c_loadout_list_data_component::get_previous_loadout_index>,
        NULL,
    },
    {
        { 0x000E032F, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_loadout_list_data_component,
            long,
            &c_loadout_list_data_component::get_item_count>,
        NULL,
    },
    {
        { 0x000E036B, _cui_property_type_string_id, 2, NULL },
        cui_object_component_get_property_element_count<
            c_loadout_list_data_component,
            &c_loadout_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_loadout_list_data_component,
            c_cui_string_id,
            &c_loadout_list_data_component::get_item_count,
            &c_loadout_list_data_component::get_display_name>,
        NULL,
    },
    {
        { 0x000E0516, _cui_property_type_string_id, 2, NULL },
        cui_object_component_get_property_element_count<
            c_loadout_list_data_component,
            &c_loadout_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_loadout_list_data_component,
            c_cui_string_id,
            &c_loadout_list_data_component::get_item_count,
            &c_loadout_list_data_component::get_primary_weapon_name>,
        NULL,
    },
    {
        { 0x000E0588, _cui_property_type_string_id, 2, NULL },
        cui_object_component_get_property_element_count<
            c_loadout_list_data_component,
            &c_loadout_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_loadout_list_data_component,
            c_cui_string_id,
            &c_loadout_list_data_component::get_item_count,
            &c_loadout_list_data_component::get_secondary_weapon_name>,
        NULL,
    },
    {
        { 0x000E0202, _cui_property_type_string_id, 2, NULL },
        cui_object_component_get_property_element_count<
            c_loadout_list_data_component,
            &c_loadout_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_loadout_list_data_component,
            c_cui_string_id,
            &c_loadout_list_data_component::get_item_count,
            &c_loadout_list_data_component::get_equipment_name>,
        NULL,
    },
    {
        { 0x000E0680, _cui_property_type_string_id, 2, NULL },
        cui_object_component_get_property_element_count<
            c_loadout_list_data_component,
            &c_loadout_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_loadout_list_data_component,
            c_cui_string_id,
            &c_loadout_list_data_component::get_item_count,
            &c_loadout_list_data_component::get_vehicle_name>,
        NULL,
    },
    {
        { 0x000E0254, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<
            c_loadout_list_data_component,
            &c_loadout_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_loadout_list_data_component,
            long,
            &c_loadout_list_data_component::get_item_count,
            &c_loadout_list_data_component::get_frag_grenade_count>,
        NULL,
    },
    {
        { 0x000E0483, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<
            c_loadout_list_data_component,
            &c_loadout_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_loadout_list_data_component,
            long,
            &c_loadout_list_data_component::get_item_count,
            &c_loadout_list_data_component::get_plasma_grenade_count>,
        NULL,
    },
    {
        { 0x000E0519, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<
            c_loadout_list_data_component,
            &c_loadout_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_loadout_list_data_component,
            long,
            &c_loadout_list_data_component::get_item_count,
            &c_loadout_list_data_component::get_primary_weapon_sprite_frame>,
        NULL,
    },
    {
        { 0x000E058B, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<
            c_loadout_list_data_component,
            &c_loadout_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_loadout_list_data_component,
            long,
            &c_loadout_list_data_component::get_item_count,
            &c_loadout_list_data_component::get_secondary_weapon_sprite_frame>,
        NULL,
    },
    {
        { 0x000E0204, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<
            c_loadout_list_data_component,
            &c_loadout_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_loadout_list_data_component,
            long,
            &c_loadout_list_data_component::get_item_count,
            &c_loadout_list_data_component::get_equipment_sprite_frame>,
        NULL,
    },
    {
        { 0x000E0682, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<
            c_loadout_list_data_component,
            &c_loadout_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_loadout_list_data_component,
            long,
            &c_loadout_list_data_component::get_item_count,
            &c_loadout_list_data_component::get_vehicle_sprite_frame>,
        NULL,
    },
    {
        { 0x000E06AD, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<
            c_loadout_list_data_component,
            &c_loadout_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_loadout_list_data_component,
            bool,
            &c_loadout_list_data_component::get_item_count,
            &c_loadout_list_data_component::get_was_loadout_selected>,
        NULL,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_loadout_list_data_component>::g_instance(
    g_loadout_list_data_component_properties,
    NUMBEROF(g_loadout_list_data_component_properties));

/* ---------- public code */

c_loadout_list_data_component::c_loadout_list_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_loadout_list_data_component>::get(),
        c_cui_class_property_table<c_loadout_list_data_component>::get_instance()),
    m_item_count(0),
    m_driving_controller_index(k_no_controller),
    m_previous_loadout_index(NONE)
{
    memset(&m_loadouts, 0, sizeof(m_loadouts));
}

c_loadout_list_data_component::c_loadout_list_data_component(c_loadout_list_data_component const & other) :
    c_cui_object_component(other),
    m_loadouts(other.m_loadouts),
    m_item_count(other.m_item_count),
    m_driving_controller_index(other.m_driving_controller_index),
    m_previous_loadout_index(other.m_previous_loadout_index)
{
}

c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver>
c_loadout_list_data_component::get_driving_controller_index(void) const
{
    return m_driving_controller_index;
}

void c_loadout_list_data_component::set_driving_controller_index(
    c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver> controller_index)
{
    if (controller_index != m_driving_controller_index)
    {
        m_driving_controller_index = controller_index;
    }
}

long c_loadout_list_data_component::get_previous_loadout_index(void) const
{
    return m_previous_loadout_index;
}

long c_loadout_list_data_component::get_item_count(void) const
{
    return m_item_count;
}

c_cui_string_id c_loadout_list_data_component::get_display_name(long element_index) const
{
#line 328 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\loadout_list_data_component.cpp"
    assert(VALID_INDEX(element_index, m_item_count));
    return c_cui_string_id(m_loadouts[element_index].name);
}

c_cui_string_id c_loadout_list_data_component::get_primary_weapon_name(long element_index) const
{
#line 336 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\loadout_list_data_component.cpp"
    assert(VALID_INDEX(element_index, m_item_count));
    long primary_weapon_absolute_index = m_loadouts[element_index].weapons[_respawn_weapon_slot_primary].absolute_index;
#line 340 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\loadout_list_data_component.cpp"
    assert(primary_weapon_absolute_index!=k_unchanged_weapon_absolute_index);
#line 341 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\loadout_list_data_component.cpp"
    assert(primary_weapon_absolute_index!=k_default_weapon_absolute_index);
    return c_cui_string_id(game_engine_get_multiplayer_weapon_selection_name(primary_weapon_absolute_index));
}

long c_loadout_list_data_component::get_primary_weapon_sprite_frame(long element_index) const
{
#line 349 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\loadout_list_data_component.cpp"
    assert(VALID_INDEX(element_index, m_item_count));
    long sprite_frame = NONE;
    long primary_weapon_absolute_index = m_loadouts[element_index].weapons[_respawn_weapon_slot_primary].absolute_index;
#line 354 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\loadout_list_data_component.cpp"
    assert(primary_weapon_absolute_index!=k_unchanged_weapon_absolute_index);
    s_multiplayer_object_type_list const * motl = try_and_get_global_multiplayer_object_type_list();
    if (motl != NULL)
    {
        if (primary_weapon_absolute_index == k_none_weapon_absolute_index)
        {
            sprite_frame = NONE;
        }
        else if (primary_weapon_absolute_index == k_random_weapon_absolute_index)
        {
            sprite_frame = motl->random_weapon_menu_sprite_frame;
        }
        else if (VALID_INDEX(primary_weapon_absolute_index, motl->get_multiplayer_weapon_count()))
        {
            sprite_frame = motl->get_multiplayer_weapon(primary_weapon_absolute_index)->loadout_menu_sprite_frame;
        }
        else
        {
            generate_event(_event_warning, "Cannot display weapon absolute index %d", primary_weapon_absolute_index);
        }
    }
    else
    {
        generate_event(_event_error, "cui: could not retrieve the global multiplayer object type list!");
    }
    return sprite_frame;
}

c_cui_string_id c_loadout_list_data_component::get_secondary_weapon_name(long element_index) const
{
#line 388 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\loadout_list_data_component.cpp"
    assert(VALID_INDEX(element_index, m_item_count));
    long secondary_weapon_absolute_index = m_loadouts[element_index].weapons[_respawn_weapon_slot_secondary].absolute_index;
#line 392 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\loadout_list_data_component.cpp"
    assert(secondary_weapon_absolute_index!=k_unchanged_weapon_absolute_index);
#line 393 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\loadout_list_data_component.cpp"
    assert(secondary_weapon_absolute_index!=k_default_weapon_absolute_index);
    return c_cui_string_id(game_engine_get_multiplayer_weapon_selection_name(secondary_weapon_absolute_index));
}

long c_loadout_list_data_component::get_secondary_weapon_sprite_frame(long element_index) const
{
#line 401 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\loadout_list_data_component.cpp"
    assert(VALID_INDEX(element_index, m_item_count));
    long sprite_frame = NONE;
    long secondary_weapon_absolute_index = m_loadouts[element_index].weapons[_respawn_weapon_slot_secondary].absolute_index;
#line 406 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\loadout_list_data_component.cpp"
    assert(secondary_weapon_absolute_index!=k_unchanged_weapon_absolute_index);
    s_multiplayer_object_type_list const * motl = try_and_get_global_multiplayer_object_type_list();
    if (motl != NULL)
    {
        if (secondary_weapon_absolute_index == k_none_weapon_absolute_index)
        {
            sprite_frame = NONE;
        }
        else if (secondary_weapon_absolute_index == k_random_weapon_absolute_index)
        {
            sprite_frame = motl->random_weapon_menu_sprite_frame;
        }
        else if (VALID_INDEX(secondary_weapon_absolute_index, motl->get_multiplayer_weapon_count()))
        {
            sprite_frame = motl->get_multiplayer_weapon(secondary_weapon_absolute_index)->loadout_menu_sprite_frame;
        }
        else
        {
            generate_event(_event_warning, "Cannot display weapon absolute index %d", secondary_weapon_absolute_index);
        }
    }
    else
    {
        generate_event(_event_error, "cui: could not retrieve the global multiplayer object type list!");
    }
    return sprite_frame;
}

c_cui_string_id c_loadout_list_data_component::get_equipment_name(long element_index) const
{
#line 440 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\loadout_list_data_component.cpp"
    assert(VALID_INDEX(element_index, m_item_count));
    long equipment_absolute_index = m_loadouts[element_index].equipment_absolute_index;
#line 444 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\loadout_list_data_component.cpp"
    assert(equipment_absolute_index!=k_unchanged_weapon_absolute_index);
#line 445 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\loadout_list_data_component.cpp"
    assert(equipment_absolute_index!=k_default_weapon_absolute_index);
    return c_cui_string_id(game_engine_get_multiplayer_equipment_selection_name(equipment_absolute_index));
}

long c_loadout_list_data_component::get_equipment_sprite_frame(long element_index) const
{
#line 453 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\loadout_list_data_component.cpp"
    assert(VALID_INDEX(element_index, m_item_count));
    long sprite_frame = NONE;
    long equipment_absolute_index = m_loadouts[element_index].equipment_absolute_index;
#line 458 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\loadout_list_data_component.cpp"
    assert(equipment_absolute_index!=k_unchanged_equipment_absolute_index);
    s_multiplayer_object_type_list const * motl = try_and_get_global_multiplayer_object_type_list();
    if (motl != NULL)
    {
        if (equipment_absolute_index == k_none_equipment_absolute_index)
        {
            sprite_frame = NONE;
        }
        else if (equipment_absolute_index == k_random_equipment_absolute_index)
        {
            sprite_frame = motl->random_equipment_menu_sprite_frame;
        }
        else if (VALID_INDEX(equipment_absolute_index, motl->get_multiplayer_equipment_count()))
        {
            sprite_frame = motl->get_multiplayer_equipment(equipment_absolute_index)->loadout_menu_sprite_frame;
        }
        else
        {
            generate_event(_event_warning, "Cannot display equipment absolute index %d", equipment_absolute_index);
        }
    }
    else
    {
        generate_event(_event_error, "cui: could not retrieve the global multiplayer object type list!");
    }
    return sprite_frame;
}

c_cui_string_id c_loadout_list_data_component::get_vehicle_name(long element_index) const
{
#line 492 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\loadout_list_data_component.cpp"
    assert(VALID_INDEX(element_index, m_item_count));
    long equipment_absolute_index = m_loadouts[element_index].equipment_absolute_index;
#line 496 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\loadout_list_data_component.cpp"
    assert(equipment_absolute_index!=k_unchanged_weapon_absolute_index);
#line 497 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\loadout_list_data_component.cpp"
    assert(equipment_absolute_index!=k_default_weapon_absolute_index);
    return c_cui_string_id(game_engine_get_multiplayer_vehicle_selection_name(equipment_absolute_index));
}

long c_loadout_list_data_component::get_vehicle_sprite_frame(long element_index) const
{
#line 505 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\loadout_list_data_component.cpp"
    assert(VALID_INDEX(element_index, m_item_count));
    long sprite_frame = NONE;
    long vehicle_absolute_index = m_loadouts[element_index].unknown_34;
#line 510 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\loadout_list_data_component.cpp"
    assert(vehicle_absolute_index!=k_unchanged_vehicle_absolute_index);
    s_multiplayer_object_type_list const * motl = try_and_get_global_multiplayer_object_type_list();
    if (motl != NULL)
    {
        if (vehicle_absolute_index == k_none_vehicle_absolute_index || vehicle_absolute_index == k_default_vehicle_absolute_index)
        {
            sprite_frame = NONE;
        }
        else if (vehicle_absolute_index == k_random_vehicle_absolute_index)
        {
            sprite_frame = NONE;
        }
        else if (VALID_INDEX(vehicle_absolute_index, motl->get_multiplayer_vehicle_count()))
        {
            sprite_frame = motl->get_multiplayer_vehicle(vehicle_absolute_index)->loadout_menu_sprite_frame;
        }
    }
    else
    {
        generate_event(_event_error, "cui: could not retrieve the global multiplayer object type list!");
    }
    return sprite_frame;
}

long c_loadout_list_data_component::get_frag_grenade_count(long element_index) const
{
#line 541 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\loadout_list_data_component.cpp"
    assert(VALID_INDEX(element_index, m_item_count));
    return grenade_count_setting_get_frag_count(m_loadouts[element_index].grenade_count);
}

long c_loadout_list_data_component::get_plasma_grenade_count(long element_index) const
{
#line 549 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\loadout_list_data_component.cpp"
    assert(VALID_INDEX(element_index, m_item_count));
    return grenade_count_setting_get_plasma_count(m_loadouts[element_index].grenade_count);
}

bool c_loadout_list_data_component::get_was_loadout_selected(long element_index) const
{
    return element_index == m_previous_loadout_index;
}

/* ---------- private code */

void c_loadout_list_data_component::do_update(c_cui_update_context * update_context)
{
    if (VALID_CONTROLLER(m_driving_controller_index) && m_item_count == 0)
    {
        long player_index = player_mapping_get_player_by_input_controller(m_driving_controller_index);
        long last_loadout_index;
        if (player_index != NONE)
        {
            e_loadout_palette_type palette_type = player_get_loadout_palette(player_index);
            e_loadout_palette_type last_palette_type = player_get_last_loadout_palette(player_index);
            last_loadout_index = player_get_last_loadout_index(player_index);
            m_item_count = 0;
            for (long loadout_index = 0; loadout_index < k_maximum_loadouts_per_palette; loadout_index++)
            {
                s_player_loadout_definition loadout_definition;
                loadout_definition.clear();
                if (loadout_is_enabled(palette_type, loadout_index))
                {
                    player_get_initial_loadout_definition(player_index, palette_type, loadout_index, &loadout_definition);
                    m_loadouts[m_item_count] = loadout_definition;
                    if (palette_type == last_palette_type && loadout_index == last_loadout_index)
                    {
                        m_previous_loadout_index = m_item_count;
                    }
                    m_item_count++;
                }
                else
                {
                    generate_event(_event_error, "cui: failed to resolve player loadout!");
                }
            }
        }
    }
}
