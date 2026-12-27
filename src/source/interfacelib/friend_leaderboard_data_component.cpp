/* ---------- headers */

#include <string.h>
#include "interfacelib\cui_global_enum_tables.h"
#include "interfacelib\friend_leaderboard_data_component.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\campaign_metagame.h"
#include "omaha\game\player_mapping.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_char_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\networking\logic\network_friends_leaderboard.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_friend_leaderboard_data_component_type_name = 0x00100081,
    k_friend_leaderboard_data_component_category = 9,
    k_friend_leaderboard_property_controller_index = 0x000E017E,
    k_friend_leaderboard_property_player_name = 0x000E04CF,
    k_friend_leaderboard_property_score = 0x000E04E0,
    k_friend_leaderboard_property_is_valid = 0x000E0675
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_friend_leaderboard_data_component_properties[] =
{
    {
        { k_friend_leaderboard_property_controller_index, _cui_property_type_long, 3, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_friend_leaderboard_data_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller>,
            &c_friend_leaderboard_data_component::get_controller_index>,
        cui_set_scalar_property_by_value<
            c_friend_leaderboard_data_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller>,
            &c_friend_leaderboard_data_component::set_controller_index>
    },
    {
        { k_friend_leaderboard_property_player_name, _cui_property_type_const_char_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_friend_leaderboard_data_component,
            char const *,
            &c_friend_leaderboard_data_component::get_player_name>,
        NULL
    },
    {
        { k_friend_leaderboard_property_score, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_friend_leaderboard_data_component,
            long,
            &c_friend_leaderboard_data_component::get_score>,
        NULL
    },
    {
        { k_friend_leaderboard_property_is_valid, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_friend_leaderboard_data_component,
            bool,
            &c_friend_leaderboard_data_component::is_valid>,
        NULL
    }
};

s_cui_component_description const c_cui_class_component_description<c_friend_leaderboard_data_component>::g_instance =
{
    NULL,
    k_friend_leaderboard_data_component_type_name,
    k_friend_leaderboard_data_component_category,
    cui_component_create<c_friend_leaderboard_data_component>,
    cui_component_clone<c_friend_leaderboard_data_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_friend_leaderboard_data_component>::g_instance(
    g_friend_leaderboard_data_component_properties,
    sizeof(g_friend_leaderboard_data_component_properties) / sizeof(g_friend_leaderboard_data_component_properties[0]));

/* ---------- public code */

c_friend_leaderboard_data_component::c_friend_leaderboard_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_friend_leaderboard_data_component>::get(),
        c_cui_class_property_table<c_friend_leaderboard_data_component>::get_instance()),
    m_controller_index(k_no_controller),
    m_is_valid(false)
{
    memset(&m_friend_score, 0, sizeof(m_friend_score));
}

c_friend_leaderboard_data_component::c_friend_leaderboard_data_component(c_friend_leaderboard_data_component const & other) :
    c_cui_object_component(other),
    m_controller_index(other.m_controller_index),
    m_friend_score(other.m_friend_score),
    m_is_valid(other.m_is_valid)
{
}

c_enum<e_controller_index, short, k_no_controller, k_any_controller> c_friend_leaderboard_data_component::get_controller_index(void) const
{
    return m_controller_index;
}

void c_friend_leaderboard_data_component::set_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index)
{
    m_controller_index = controller_index;
}

char const * c_friend_leaderboard_data_component::get_player_name(void) const
{
    return m_friend_score.gamertag;
}

long c_friend_leaderboard_data_component::get_score(void) const
{
    return m_friend_score.high_score;
}

bool c_friend_leaderboard_data_component::is_valid(void) const
{
    return m_is_valid;
}

/* ---------- private code */

void c_friend_leaderboard_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);

    long player_index = player_mapping_get_player_by_input_controller(m_controller_index);
    m_is_valid = false;
    if (VALID_CONTROLLER(m_controller_index) && player_index != NONE)
    {
        c_controller_interface const * controller = controller_get(m_controller_index);
        m_is_valid = network_friends_leaderboard_get_ui_friend_score(
            controller->get_player_xuid(),
            campaign_metagame_get_player_score(player_index),
            &m_friend_score);
    }
}
