/* ---------- headers */

#include "interfacelib\film_control_pad_start_preview_event_handler_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\saved_film_manager.h"

/* ---------- constants */

enum
{
    k_cui_component_type_film_control_pad_start_preview_event_handler = 0x00100074,
    k_cui_component_category_event_handler = 13,
};

/* ---------- definitions */

/* ---------- prototypes */

void saved_film_manager_preview_snippet_start(void);

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_film_control_pad_start_preview_event_handler_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_cui_component_type_film_control_pad_start_preview_event_handler,
    k_cui_component_category_event_handler,
    &cui_component_create<c_film_control_pad_start_preview_event_handler_component>,
    &cui_component_clone<c_film_control_pad_start_preview_event_handler_component>,
    &cui_component_destroy,
};

/* ---------- public code */

c_film_control_pad_start_preview_event_handler_component::c_film_control_pad_start_preview_event_handler_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_film_control_pad_start_preview_event_handler_component>::get(),
        c_cui_class_property_table<c_event_handler_component>::get_instance())
{
}

c_film_control_pad_start_preview_event_handler_component::c_film_control_pad_start_preview_event_handler_component(
    c_film_control_pad_start_preview_event_handler_component const & other) :
    c_event_handler_component(other)
{
}

/* ---------- private code */

void c_film_control_pad_start_preview_event_handler_component::do_handle_event(
    c_cui_update_context * update_context,
    c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running)
    {
        e_saved_film_snippet_state snippet_state = saved_film_manager_get_snippet_state();
        if (snippet_state != _saved_film_snippet_state_previewing)
        {
            saved_film_manager_preview_snippet_start();
        }
        else
        {
            generate_event(_event_message, "c_film_control_pad_start_preview_event_handler: can't start preview, preview already running");
        }
    }
}

void saved_film_manager_preview_snippet_start(void)
{
}
