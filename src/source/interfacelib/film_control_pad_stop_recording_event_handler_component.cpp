/* ---------- headers */

#include "interfacelib\film_control_pad_stop_recording_event_handler_component.h"

#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\saved_film_manager.h"

/* ---------- constants */

enum
{
    k_film_control_pad_stop_recording_event_handler_component_type_name = 0x00100075,
    k_film_control_pad_stop_recording_event_handler_component_category = 13,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_film_control_pad_stop_recording_event_handler_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_film_control_pad_stop_recording_event_handler_component_type_name,
    k_film_control_pad_stop_recording_event_handler_component_category,
    cui_component_create<c_film_control_pad_stop_recording_event_handler_component>,
    cui_component_clone<c_film_control_pad_stop_recording_event_handler_component>,
    cui_component_destroy,
};

/* ---------- public code */

c_film_control_pad_stop_recording_event_handler_component::c_film_control_pad_stop_recording_event_handler_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_film_control_pad_stop_recording_event_handler_component>::get(),
        c_cui_class_property_table<c_event_handler_component>::get_instance())
{
}

c_film_control_pad_stop_recording_event_handler_component::c_film_control_pad_stop_recording_event_handler_component(
    c_film_control_pad_stop_recording_event_handler_component const & other) :
    c_event_handler_component(other)
{
}

/* ---------- private code */

void c_film_control_pad_stop_recording_event_handler_component::do_handle_event(
    c_cui_update_context * update_context,
    c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running)
    {
        e_saved_film_snippet_state snippet_state = saved_film_manager_get_snippet_state();
        if (snippet_state == _saved_film_snippet_state_recording)
        {
            saved_film_manager_stop_recording_snippet();
        }
    }
}
