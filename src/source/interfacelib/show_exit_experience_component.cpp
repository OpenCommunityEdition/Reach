/* ---------- headers */

#include "interfacelib\show_exit_experience_component.h"

#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\gui_location_manager.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_show_exit_experience_component_type_name = 0x00100137,
    k_show_exit_experience_component_category = 13,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_show_exit_experience_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_show_exit_experience_component_type_name,
    k_show_exit_experience_component_category,
    &cui_component_create<c_show_exit_experience_component>,
    &cui_component_clone<c_show_exit_experience_component>,
    &cui_component_destroy,
};

/* ---------- public code */

c_show_exit_experience_component::c_show_exit_experience_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_show_exit_experience_component>::get(),
        c_cui_class_property_table<c_event_handler_component>::get_instance())
{
}

c_show_exit_experience_component::c_show_exit_experience_component(c_show_exit_experience_component const & other) :
    c_event_handler_component(other)
{
}

/* ---------- private code */

void c_show_exit_experience_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running)
    {
        location_manager_get()->set_show_postgame_stats_upon_lobby_entrance(true);
    }
}
