/* ---------- headers */

#include "interfacelib\film_control_pad_record_clip_event_handler_component.h"

#include "omaha\interface\c_controller.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\user_interface.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\saved_film_manager.h"
#include "omaha\shell\shell_xenon.h"

/* ---------- constants */

enum
{
    k_cui_component_type_film_control_pad_record_clip_event_handler = 0x00100070,
    k_cui_component_category_event_handler = 13,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_film_control_pad_record_clip_event_handler_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_cui_component_type_film_control_pad_record_clip_event_handler,
    k_cui_component_category_event_handler,
    &cui_component_create<c_film_control_pad_record_clip_event_handler_component>,
    &cui_component_clone<c_film_control_pad_record_clip_event_handler_component>,
    &cui_component_destroy,
};

/* ---------- public code */

c_film_control_pad_record_clip_event_handler_component::c_film_control_pad_record_clip_event_handler_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_film_control_pad_record_clip_event_handler_component>::get(),
        c_cui_class_property_table<c_event_handler_component>::get_instance())
{
}

c_film_control_pad_record_clip_event_handler_component::c_film_control_pad_record_clip_event_handler_component(
    c_film_control_pad_record_clip_event_handler_component const & other) :
    c_event_handler_component(other)
{
}

void saved_film_manager_start_recording_snippet(e_controller_index controller_index)
{
}

/* ---------- private code */

void c_film_control_pad_record_clip_event_handler_component::do_handle_event(
    c_cui_update_context * update_context,
    c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running)
    {
        c_input_event_component * input_event = cui_dynamic_cast<c_input_event_component *>(event);
        if (input_event != 0)
        {
            c_controller_interface * controller = controller_get(input_event->get_controller_index());
            if (shell_has_utility_drive() && controller->is_signed_in_to_machine())
            {
                saved_film_manager_start_recording_snippet(input_event->get_controller_index());
            }
            else
            {
                update_context->play_sound(_ui_global_sound_effect_failure);
            }
        }
    }
}
