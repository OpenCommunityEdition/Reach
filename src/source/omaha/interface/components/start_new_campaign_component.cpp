/* ---------- headers */

#include "omaha\interface\components\start_new_campaign_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\gui_pregame_setup_manager.h"
#include "omaha\interface\user_interface_networking.h"
#include "omaha\main\game_preferences.h"
#include "omaha\main\levels.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\start_new_campaign_component.cpp"

/* ---------- constants */

/* ---------- definitions */

struct s_campaign_game_setup_overlay
{
    s_gui_game_setup_storage::s_campaign_settings campaign;
    short insertion_point;
    short m_campaign_padding;
    e_campaign_difficulty_level difficulty;
    e_campaign_metagame_scoring metagame_scoring_policy;
    unsigned long active_skulls;
    s_gui_game_setup_storage::c_game_variant_settings game_variant_settings;
};

/* ---------- prototypes */

/* ---------- globals */

template bool cui_get_scalar_property_by_return_value<
    c_start_new_campaign_component,
    c_start_new_campaign_component::t_campaign_difficulty,
    &c_start_new_campaign_component::get_campaign_difficulty>(void const *, long, s_cui_property_value *);

template bool cui_set_scalar_property_by_value<
    c_start_new_campaign_component,
    c_start_new_campaign_component::t_campaign_difficulty,
    &c_start_new_campaign_component::set_campaign_difficulty>(void *, long, s_cui_property_value const *);

static s_cui_object_property_table_entry g_start_new_campaign_component_properties[] =
{
    {
        {
            0x000E0071,
            _cui_property_type_long,
            3,
            &g_campaign_difficulty_level_enum_table
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_start_new_campaign_component,
            c_start_new_campaign_component::t_campaign_difficulty,
            &c_start_new_campaign_component::get_campaign_difficulty>,
        cui_set_scalar_property_by_value<
            c_start_new_campaign_component,
            c_start_new_campaign_component::t_campaign_difficulty,
            &c_start_new_campaign_component::set_campaign_difficulty>
    }
};

s_cui_component_description const c_cui_class_component_description<c_start_new_campaign_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    0x0002011E,
    9,
    &cui_component_create<c_start_new_campaign_component>,
    &cui_component_clone<c_start_new_campaign_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_start_new_campaign_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_start_new_campaign_component_properties,
    sizeof(g_start_new_campaign_component_properties) / sizeof(g_start_new_campaign_component_properties[0]));

/* ---------- public code */

c_start_new_campaign_component::c_start_new_campaign_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_start_new_campaign_component>::get(),
        c_cui_class_property_table<c_start_new_campaign_component>::get_instance()),
    m_campaign_difficulty(static_cast<e_campaign_difficulty_level>(-1))
{
}

c_start_new_campaign_component::c_start_new_campaign_component(c_start_new_campaign_component const & other) :
    c_event_handler_component(other),
    m_campaign_difficulty(other.m_campaign_difficulty)
{
}

c_start_new_campaign_component::t_campaign_difficulty c_start_new_campaign_component::get_campaign_difficulty(void) const
{
    return m_campaign_difficulty;
}

void c_start_new_campaign_component::set_campaign_difficulty(t_campaign_difficulty difficulty)
{
    m_campaign_difficulty = difficulty;
}

/* ---------- private code */

void c_start_new_campaign_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running)
    {
        c_input_event_component const * input_event = cui_dynamic_cast<c_input_event_component const *>(event);
        if (input_event != 0 && m_campaign_difficulty >= 0 && m_campaign_difficulty < k_campaign_difficulty_levels_count)
        {
            s_gui_game_setup_storage game_setup_storage;
            global_preferences_get_last_game_setup(&game_setup_storage);
            reinterpret_cast<s_campaign_game_setup_overlay *>(&game_setup_storage)->insertion_point = 0;
            reinterpret_cast<s_campaign_game_setup_overlay *>(&game_setup_storage)->game_variant_settings.create_default_variant(_game_engine_type_campaign);
            game_setup_storage.campaign.campaign_id = _campaign_id_default;
            game_setup_storage.campaign.map_id = _map_id_first;
            reinterpret_cast<s_campaign_game_setup_overlay *>(&game_setup_storage)->difficulty = m_campaign_difficulty;
            assert_tag_debug_untracked_jul_11_2011(85, game_setup_storage.campaign.is_valid());
            global_preferences_set_last_game_setup(&game_setup_storage);
            if (user_interface_networking_enter_pregame_location(_gui_game_mode_campaign_lobby))
            {
                c_gui_pregame_setup_manager::get()->restore_from_last(_gui_game_mode_campaign_lobby);
                global_preferences_set_last_title_menu_item(0);
                user_interface_networking_set_start_game_when_ready(true, input_event->get_controller_index());
            }
        }
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
