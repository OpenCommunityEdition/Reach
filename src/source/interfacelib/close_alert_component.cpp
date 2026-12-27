/* ---------- headers */

#include "interfacelib\close_alert_component.h"

#include "omaha\interface\components\alert_pipe_component.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_alert.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_screen_widget.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\user_interface_error_manager.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

template bool cui_get_scalar_property_by_return_value<
    c_close_alert_component,
    c_screen_pipe_component *,
    &c_close_alert_component::get_screen_pipe_component>(void const *, long, s_cui_property_value *);

template bool cui_set_scalar_property_by_value<
    c_close_alert_component,
    c_screen_pipe_component *,
    &c_close_alert_component::set_screen_pipe_component>(void *, long, s_cui_property_value const *);

static s_cui_object_property_table_entry g_close_alert_component_properties[] =
{
    {
        {
            0x000E0014,
            _cui_property_type_component_ptr,
            3,
            0
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_close_alert_component,
            c_screen_pipe_component *,
            &c_close_alert_component::get_screen_pipe_component>,
        cui_set_scalar_property_by_value<
            c_close_alert_component,
            c_screen_pipe_component *,
            &c_close_alert_component::set_screen_pipe_component>
    }
};

s_cui_component_description const c_cui_class_component_description<c_close_alert_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    0x00100023,
    13,
    &cui_component_create<c_close_alert_component>,
    &cui_component_clone<c_close_alert_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_close_alert_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_close_alert_component_properties,
    sizeof(g_close_alert_component_properties) / sizeof(g_close_alert_component_properties[0]));

/* ---------- public code */

c_close_alert_component::c_close_alert_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_close_alert_component>::get(),
        c_cui_class_property_table<c_close_alert_component>::get_instance()),
    m_screen_pipe_component(0)
{
}

c_close_alert_component::c_close_alert_component(c_close_alert_component const & other) :
    c_event_handler_component(other),
    m_screen_pipe_component(other.m_screen_pipe_component)
{
}

/* ---------- private code */

void c_close_alert_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running)
    {
        c_cui_alert_pipe * alert_pipe = get_alert_pipe();
        if (alert_pipe != 0)
        {
            c_cui_screen_widget * screen = update_context->get_screen();
            e_controller_index controller_index = (screen != 0) ? screen->get_controller_index() : k_no_controller;
            s_cui_alert_parameters const * alert_parameters = &alert_pipe->m_parameters;
            c_gui_error_manager * error_manager = user_interface_error_manager_get();
            c_gui_queued_error const * queued_error = error_manager->get_error(controller_index, alert_parameters);
            if (queued_error != 0 && queued_error->get_resolved())
            {
                error_manager->clear_error_with_custom_message(
                    queued_error->get_error_name(),
                    queued_error->get_controller_index(),
                    queued_error->get_custom_message());
            }
        }
    }
}

c_cui_alert_pipe * c_close_alert_component::get_alert_pipe(void) const
{
    c_alert_pipe_component const * alert_pipe_component = cui_dynamic_cast<c_alert_pipe_component const *>(m_screen_pipe_component);
    return (alert_pipe_component != 0) ? alert_pipe_component->get_pipe() : 0;
}
