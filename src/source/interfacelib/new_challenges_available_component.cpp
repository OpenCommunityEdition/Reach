/* ---------- headers */

#include "interfacelib\new_challenges_available_component.h"

#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\game\challenges\challenges.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_new_challenges_available_component_type_name = 0x001000D1,
    k_new_challenges_available_component_category = 9,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_new_challenges_available_component_properties[] =
{
    {
        { 0x000E01F0, _cui_property_type_long, 3, &g_controller_index_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_new_challenges_available_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller>,
            &c_new_challenges_available_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<
            c_new_challenges_available_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller>,
            &c_new_challenges_available_component::set_driving_controller_index>
    },
    {
        { 0x000E0026, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_new_challenges_available_component,
            bool,
            &c_new_challenges_available_component::get_are_new_challenges_available>,
        0
    },
};

s_cui_component_description const c_cui_class_component_description<c_new_challenges_available_component>::g_instance =
{
    0,
    k_new_challenges_available_component_type_name,
    k_new_challenges_available_component_category,
    &cui_component_create<c_new_challenges_available_component>,
    &cui_component_clone<c_new_challenges_available_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_new_challenges_available_component>::g_instance(
    g_new_challenges_available_component_properties,
    sizeof(g_new_challenges_available_component_properties) / sizeof(g_new_challenges_available_component_properties[0]));

/* ---------- public code */

c_new_challenges_available_component::c_new_challenges_available_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_new_challenges_available_component>::get(),
        c_cui_class_property_table<c_new_challenges_available_component>::get_instance()),
    m_are_new_challenges_available(false),
    m_driving_controller_index(k_no_controller)
{
}

c_new_challenges_available_component::c_new_challenges_available_component(c_new_challenges_available_component const & other) :
    c_cui_object_component(other),
    m_are_new_challenges_available(other.m_are_new_challenges_available),
    m_driving_controller_index(other.m_driving_controller_index)
{
}

/* ---------- private code */

void c_new_challenges_available_component::do_update(c_cui_update_context * update_context)
{
    if (get_mode() == _cui_component_mode_running &&
        m_driving_controller_index >= _controller_0 &&
        m_driving_controller_index < k_number_of_controllers)
    {
        c_controller_interface const * controller = controller_get(m_driving_controller_index);
        if (controller->in_use() && controller->player_profile_interface_has_valid_contents())
        {
            c_player_profile_interface const * profile = controller->get_player_profile_interface();
            if (profile != 0 && controller_has_valid_challenge_state(m_driving_controller_index))
            {
                long last_viewed_daily_challenge_set_id = profile->get_last_viewed_daily_challenge_set_id();
                long last_viewed_weekly_challenge_set_id = profile->get_last_viewed_weekly_challenge_set_id();
                m_are_new_challenges_available =
                    (challenges_get_set_id(_challenge_set_daily) != last_viewed_daily_challenge_set_id) ||
                    (challenges_get_set_id(_challenge_set_weekly) != last_viewed_weekly_challenge_set_id);
            }
        }
    }
}
