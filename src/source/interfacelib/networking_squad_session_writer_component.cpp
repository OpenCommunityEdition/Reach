/* ---------- headers */

#include "interfacelib\networking_squad_session_writer_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "interfacelib\film_description_component.h"
#include "interfacelib\game_variant_component.h"
#include "interfacelib\map_variant_component.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_variant.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\interface\user_interface_matchmaking.h"
#include "omaha\interface\user_interface_networking.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\main\levels.h"
#include "omaha\networking\logic\network_lsp_dlc.h"
#include "omaha\scenario\scenario_map_variant.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

static bool game_variant_change_custom_variant_type(c_game_variant * game_variant, e_game_engine_type game_engine_type);

/* ---------- globals */

static s_cui_object_property_table_entry g_networking_squad_session_writer_component_properties[] =
{
    {
        { 0x000E0071, _cui_property_type_long, 1, &g_campaign_difficulty_level_enum_table },
        0,
        cui_get_scalar_property_by_return_value<c_networking_squad_session_reader_component, c_enum<e_campaign_difficulty_level, char, -1, 4>, &c_networking_squad_session_reader_component::get_campaign_difficulty_level>,
        cui_try_set_scalar_property_by_value<c_networking_squad_session_writer_component, c_enum<e_campaign_difficulty_level, char, -1, 4>, &c_networking_squad_session_writer_component::set_campaign_difficulty_level>,
    },
    {
        { 0x000E007A, _cui_property_type_long, 1, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_networking_squad_session_writer_component, long, &c_networking_squad_session_writer_component::get_campaign_id>,
        cui_try_set_scalar_property_by_value<c_networking_squad_session_writer_component, long, &c_networking_squad_session_writer_component::set_campaign_id>,
    },
    {
        { 0x000E007C, _cui_property_type_long, 1, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_networking_squad_session_reader_component, short, &c_networking_squad_session_reader_component::get_campaign_insertion_point>,
        cui_try_set_scalar_property_by_value<c_networking_squad_session_writer_component, short, &c_networking_squad_session_writer_component::set_campaign_insertion_point>,
    },
    {
        { 0x000E0082, _cui_property_type_long, 1, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_networking_squad_session_writer_component, long, &c_networking_squad_session_writer_component::get_map_id>,
        cui_try_set_scalar_property_by_value<c_networking_squad_session_writer_component, long, &c_networking_squad_session_writer_component::set_campaign_map_id>,
    },
    {
        { 0x000E0086, _cui_property_type_long, 1, &g_campaign_metagame_scoring_enum_table },
        0,
        cui_get_scalar_property_by_return_value<c_networking_squad_session_reader_component, c_enum<e_campaign_metagame_scoring, char, 0, 3>, &c_networking_squad_session_reader_component::get_campaign_metagame_scoring>,
        cui_try_set_scalar_property_by_value<c_networking_squad_session_writer_component, c_enum<e_campaign_metagame_scoring, char, 0, 3>, &c_networking_squad_session_writer_component::set_campaign_metagame_scoring>,
    },
    {
        { 0x000E0094, _cui_property_type_long, 1, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_networking_squad_session_reader_component, c_flags<e_game_skulls, unsigned long, 17>, &c_networking_squad_session_reader_component::get_game_skulls>,
        cui_try_set_scalar_property_by_value<c_networking_squad_session_writer_component, c_flags<e_game_skulls, unsigned long, 17>, &c_networking_squad_session_writer_component::set_game_skulls>,
    },
    {
        { 0x000E000E, _cui_property_type_long, 1, &g_network_session_advertisement_mode_enum_table },
        0,
        cui_get_scalar_property_by_return_value<c_networking_squad_session_reader_component, c_enum<e_gui_network_session_advertisement_mode, char, 0, 5>, &c_networking_squad_session_reader_component::get_advertisement_mode>,
        cui_set_scalar_property_by_value<c_networking_squad_session_writer_component, c_enum<e_gui_network_session_advertisement_mode, char, 0, 5>, &c_networking_squad_session_writer_component::set_advertisement_mode>,
    },
    {
        { 0x000E00F1, _cui_property_type_bool, 1, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_networking_squad_session_reader_component, bool, &c_networking_squad_session_reader_component::is_closed>,
        cui_set_scalar_property_by_value<c_networking_squad_session_writer_component, bool, &c_networking_squad_session_writer_component::set_closed>,
    },
    {
        { 0x000E0422, _cui_property_type_long, 1, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_networking_squad_session_reader_component, long, &c_networking_squad_session_reader_component::get_max_player_count>,
        cui_set_scalar_property_by_value<c_networking_squad_session_writer_component, long, &c_networking_squad_session_writer_component::set_max_player_count>,
    },
    {
        { 0x000E02CD, _cui_property_type_long, 1, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_networking_squad_session_reader_component, unsigned short, &c_networking_squad_session_reader_component::get_hopper_id>,
        cui_try_set_scalar_property_by_value<c_networking_squad_session_writer_component, unsigned short, &c_networking_squad_session_writer_component::set_hopper_id>,
    },
    {
        { 0x000E0237, _cui_property_type_long, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_networking_squad_session_writer_component, long, &c_networking_squad_session_writer_component::get_map_id>,
        cui_try_set_scalar_property_by_value<c_networking_squad_session_writer_component, long, &c_networking_squad_session_writer_component::set_firefight_map_id>,
    },
    {
        { 0x000E044D, _cui_property_type_long, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_networking_squad_session_writer_component, long, &c_networking_squad_session_writer_component::get_map_id>,
        cui_try_set_scalar_property_by_value<c_networking_squad_session_writer_component, long, &c_networking_squad_session_writer_component::set_multiplayer_map_id>,
    },
    {
        { 0x000E0279, _cui_property_type_component_ptr, 1, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_networking_squad_session_reader_component, c_game_variant_component *, &c_networking_squad_session_reader_component::get_game_variant>,
        cui_try_set_scalar_property_by_value<c_networking_squad_session_writer_component, c_game_variant_component *, &c_networking_squad_session_writer_component::set_game_variant>,
    },
    {
        { 0x000E044F, _cui_property_type_component_ptr, 1, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_networking_squad_session_reader_component, c_map_variant_component *, &c_networking_squad_session_reader_component::get_multiplayer_map_variant>,
        cui_try_set_scalar_property_by_value<c_networking_squad_session_writer_component, c_map_variant_component *, &c_networking_squad_session_writer_component::set_multiplayer_map_variant>,
    },
    {
        { 0x000E021E, _cui_property_type_component_ptr, 1, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_networking_squad_session_reader_component, c_film_description_component *, &c_networking_squad_session_reader_component::get_film_description>,
        cui_try_set_scalar_property_by_value<c_networking_squad_session_writer_component, c_film_description_component *, &c_networking_squad_session_writer_component::set_film_description>,
    },
    {
        { 0x000E051A, _cui_property_type_long, 1, &g_network_session_privacy_enum_table },
        0,
        cui_get_scalar_property_by_return_value<c_networking_squad_session_reader_component, c_enum<e_network_session_privacy, char, 0, 4>, &c_networking_squad_session_reader_component::get_privacy>,
        cui_try_set_scalar_property_by_value<c_networking_squad_session_writer_component, c_enum<e_network_session_privacy, char, 0, 4>, &c_networking_squad_session_writer_component::set_privacy>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_networking_squad_session_writer_component>::g_instance =
{
    NULL,
    0x001000D0,
    9,
    cui_component_create<c_networking_squad_session_writer_component>,
    cui_component_clone<c_networking_squad_session_writer_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_networking_squad_session_writer_component>::g_instance(
    g_networking_squad_session_writer_component_properties,
    sizeof(g_networking_squad_session_writer_component_properties) / sizeof(g_networking_squad_session_writer_component_properties[0]));

/* ---------- public code */

c_networking_squad_session_writer_component::c_networking_squad_session_writer_component(void) :
    c_networking_squad_session_reader_component(
        c_cui_class_component_description<c_networking_squad_session_writer_component>::get(),
        c_cui_class_property_table<c_networking_squad_session_writer_component>::get_instance()),
    m_campaign_id(static_cast<e_campaign_id>(1)),
    m_map_id(_map_id_first)
{
    user_interface_squad_get_map(&m_campaign_id, &m_map_id);
}

c_networking_squad_session_writer_component::c_networking_squad_session_writer_component(c_networking_squad_session_writer_component const & other) :
    c_networking_squad_session_reader_component(other),
    m_campaign_id(other.m_campaign_id),
    m_map_id(other.m_map_id)
{
}

bool c_networking_squad_session_writer_component::set_campaign_difficulty_level(c_enum<e_campaign_difficulty_level, char, -1, 4> difficulty_level)
{
    return user_interface_squad_set_campaign_difficulty(difficulty_level, true);
}

bool c_networking_squad_session_writer_component::set_campaign_id(long campaign_id)
{
    m_campaign_id = static_cast<e_campaign_id>(campaign_id);
    return user_interface_squad_set_campaign_level(m_campaign_id, m_map_id, true);
}

bool c_networking_squad_session_writer_component::set_campaign_insertion_point(short insertion_point)
{
    return user_interface_squad_set_campaign_insertion_point(insertion_point);
}

bool c_networking_squad_session_writer_component::set_campaign_map_id(long map_id)
{
    m_map_id = static_cast<e_map_id>(map_id);
    bool succeeded = false;
    if (m_campaign_id != -1)
    {
        succeeded = user_interface_squad_set_campaign_level(m_campaign_id, m_map_id, true);
    }
    return succeeded;
}

bool c_networking_squad_session_writer_component::set_campaign_metagame_scoring(c_enum<e_campaign_metagame_scoring, char, 0, 3> metagame_scoring)
{
    return user_interface_squad_set_campaign_metagame_scoring(metagame_scoring, true);
}

bool c_networking_squad_session_writer_component::set_game_skulls(c_flags<e_game_skulls, unsigned long, 17> skulls)
{
    return user_interface_squad_set_active_skulls(skulls, true);
}

void c_networking_squad_session_writer_component::set_advertisement_mode(c_enum<e_gui_network_session_advertisement_mode, char, 0, 5> advertisement_mode)
{
    user_interface_squad_set_session_advertisement(advertisement_mode);
}

void c_networking_squad_session_writer_component::set_closed(bool closed)
{
    user_interface_squad_set_closed_by_user(closed);
}

void c_networking_squad_session_writer_component::set_max_player_count(long max_player_count)
{
    user_interface_squad_set_maximum_party_size(max_player_count);
}

bool c_networking_squad_session_writer_component::set_hopper_id(unsigned short hopper_id)
{
    return user_interface_matchmaking_set_hopper(hopper_id);
}

bool c_networking_squad_session_writer_component::set_firefight_map_id(long map_id)
{
    m_map_id = static_cast<e_map_id>(map_id);
    return user_interface_squad_set_firefight_map(m_map_id, true);
}

bool c_networking_squad_session_writer_component::set_multiplayer_map_id(long map_id)
{
    c_map_variant map_variant;
    bool succeeded = false;
    m_map_id = static_cast<e_map_id>(map_id);
    map_variant.create_default(m_map_id);
    if (map_variant.is_valid())
    {
        succeeded = user_interface_squad_set_multiplayer_map(&map_variant, s_owned_content_item(), true, false);
    }
    return succeeded;
}

bool c_networking_squad_session_writer_component::set_game_variant(c_game_variant_component * game_variant_component)
{
    bool succeeded = false;
    if (game_variant_component != NULL)
    {
        c_game_variant * variant = game_variant_component->get_variant();
        e_game_engine_type game_engine_type = variant->get_game_engine_index();
        if (game_engine_type == 2 || game_engine_type == 1)
        {
            e_gui_game_mode ui_game_mode = user_interface_squad_get_ui_game_mode();
            e_game_engine_type desired_type = ui_game_mode == 3
                ? static_cast<e_game_engine_type>(2)
                : static_cast<e_game_engine_type>(1);
            if (game_variant_change_custom_variant_type(variant, desired_type))
            {
                succeeded = user_interface_squad_set_game_variant(variant, game_variant_component->get_owned_content_item(), true, true);
            }
            else
            {
                generate_event(_event_error, "cui:networking_squad_session_writer_component: failed to change custom variant type");
            }
        }
        else
        {
            succeeded = user_interface_squad_set_game_variant(variant, game_variant_component->get_owned_content_item(), true, true);
        }
        if (!succeeded)
        {
            user_interface_error_manager_get()->post_error(0x0004006A, k_any_controller, false);
        }
    }
    return succeeded;
}

bool c_networking_squad_session_writer_component::set_multiplayer_map_variant(c_map_variant_component * map_variant_component)
{
    bool succeeded = false;
    if (map_variant_component != NULL)
    {
        succeeded = user_interface_squad_set_multiplayer_map(map_variant_component->get_variant(), map_variant_component->get_owned_content_item(), true, true);
        if (!succeeded)
        {
            e_map_id map_id = map_variant_component->get_variant()->get_map_id();
            s_level_datum level_info;
            s_network_lsp_dlc_map lsp_dlc_map;
            if (!levels_try_and_get_multiplayer_map(map_id, &level_info) &&
                network_lsp_dlc_get_map_data(map_id, &lsp_dlc_map) &&
                *reinterpret_cast<long const *>(&lsp_dlc_map) == 2)
            {
                user_interface_networking_handle_missing_required_dlc();
            }
            else
            {
                user_interface_error_manager_get()->post_error(0x00040069, k_any_controller, false);
            }
        }
    }
    return succeeded;
}

bool c_networking_squad_session_writer_component::set_film_description(c_film_description_component * film_description_component)
{
    bool succeeded = false;
    if (film_description_component != NULL)
    {
        succeeded = user_interface_squad_set_complete_film(film_description_component->get_description(), film_description_component->get_options());
    }
    return succeeded;
}

bool c_networking_squad_session_writer_component::set_privacy(c_enum<e_network_session_privacy, char, 0, 4> privacy)
{
    c_enum<e_gui_network_session_advertisement_mode, char, 0, 5> advertisement_mode(_gui_network_session_advertisement_mode_offline);
    switch (privacy)
    {
    case 0:
        advertisement_mode = _gui_network_session_advertisement_mode_offline;
        break;
    case 1:
        advertisement_mode = _gui_network_session_advertisement_mode_xbox_live_friends;
        break;
    case 2:
        advertisement_mode = _gui_network_session_advertisement_mode_1;
        break;
    case 3:
        advertisement_mode = _gui_network_session_advertisement_mode_2;
        break;
    default:
        break;
    }
    set_advertisement_mode(advertisement_mode);
    return true;
}

/* ---------- private code */

static bool game_variant_change_custom_variant_type(c_game_variant * game_variant, e_game_engine_type game_engine_type)
{
    return game_variant_change_custom_variant_type(game_variant, game_engine_type, game_variant);
}
