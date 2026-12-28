/* ---------- headers */

#include "interfacelib\mark_challenges_as_viewed_component.h"

#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\game\challenges\challenges.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_cui_component_type_mark_challenges_as_viewed = 0x001000B6,
    k_cui_component_category_data = 9,
    k_cui_property_driving_controller_index = 0x000E01F0,
    k_cui_property_flag_read_write = 3,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_mark_challenges_as_viewed_component_properties[] =
{
    {
        {
            k_cui_property_driving_controller_index,
            _cui_property_type_long,
            k_cui_property_flag_read_write,
            &g_controller_index_enum_table,
        },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_mark_challenges_as_viewed_component,
            c_mark_challenges_as_viewed_component::t_controller_index_enum,
            &c_mark_challenges_as_viewed_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<
            c_mark_challenges_as_viewed_component,
            c_mark_challenges_as_viewed_component::t_controller_index_enum,
            &c_mark_challenges_as_viewed_component::set_driving_controller_index>,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_mark_challenges_as_viewed_component>::g_instance(
    g_mark_challenges_as_viewed_component_properties,
    sizeof(g_mark_challenges_as_viewed_component_properties) / sizeof(g_mark_challenges_as_viewed_component_properties[0]));

s_cui_component_description const c_cui_class_component_description<c_mark_challenges_as_viewed_component>::g_instance =
{
    NULL,
    k_cui_component_type_mark_challenges_as_viewed,
    k_cui_component_category_data,
    &cui_component_create<c_mark_challenges_as_viewed_component>,
    &cui_component_clone<c_mark_challenges_as_viewed_component>,
    &cui_component_destroy,
};

/* ---------- public code */

c_mark_challenges_as_viewed_component::c_mark_challenges_as_viewed_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_mark_challenges_as_viewed_component>::get(),
        c_cui_class_property_table<c_mark_challenges_as_viewed_component>::get_instance()),
    m_driving_controller_index(k_no_controller),
    m_challenges_marked_as_viewed(false)
{
}

c_mark_challenges_as_viewed_component::c_mark_challenges_as_viewed_component(
    c_mark_challenges_as_viewed_component const & other) :
    c_cui_object_component(other),
    m_driving_controller_index(other.m_driving_controller_index),
    m_challenges_marked_as_viewed(other.m_challenges_marked_as_viewed)
{
}

/* ---------- private code */

void c_mark_challenges_as_viewed_component::do_update(c_cui_update_context * update_context)
{
    if (get_mode() == _cui_component_mode_running &&
        VALID_CONTROLLER(m_driving_controller_index) &&
        !m_challenges_marked_as_viewed)
    {
        c_controller_interface * controller = controller_get(m_driving_controller_index);
        if (controller->in_use() && controller->player_profile_interface_has_valid_contents())
        {
            c_player_profile_interface * player_profile = controller->get_player_profile_interface_writable();
            if (player_profile != NULL && controller_has_valid_challenge_state(m_driving_controller_index))
            {
                long daily_set_id = challenges_get_set_id(_challenge_set_daily);
                long weekly_set_id = challenges_get_set_id(_challenge_set_weekly);
                player_profile->set_viewed_daily_challenge(daily_set_id);
                player_profile->set_viewed_weekly_challenge(weekly_set_id);
                m_challenges_marked_as_viewed = true;
            }
        }
    }
}
