/* ---------- headers */

#include "interfacelib\team_switcher_container_widget.h"

#include "omaha\interface\components\active_roster_list_data_component.h"
#include "omaha\interface\components\roster_list_data_component.h"
#include "omaha\interface\components\team_utilities.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_input_event.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\user_interface_controller.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

template c_cui_component * cui_component_create<c_team_switcher_container_widget>(void);
template c_cui_component * cui_component_clone<c_team_switcher_container_widget>(c_cui_component const *);

template bool cui_get_scalar_property_by_return_value<
    c_team_switcher_container_widget,
    c_roster_list_data_component *,
    &c_team_switcher_container_widget::get_roster_list_data>(void const *, long, s_cui_property_value *);

template bool cui_set_scalar_property_by_value<
    c_team_switcher_container_widget,
    c_roster_list_data_component *,
    &c_team_switcher_container_widget::set_roster_list_data>(void *, long, s_cui_property_value const *);

template bool cui_get_scalar_property_by_return_value<
    c_team_switcher_container_widget,
    c_active_roster_list_data_component *,
    &c_team_switcher_container_widget::get_active_roster_list_data>(void const *, long, s_cui_property_value *);

template bool cui_set_scalar_property_by_value<
    c_team_switcher_container_widget,
    c_active_roster_list_data_component *,
    &c_team_switcher_container_widget::set_active_roster_list_data>(void *, long, s_cui_property_value const *);

template bool cui_get_scalar_property_by_return_value<
    c_team_switcher_container_widget,
    c_cui_widget *,
    &c_team_switcher_container_widget::get_forwarding_widget>(void const *, long, s_cui_property_value *);

template bool cui_set_scalar_property_by_value<
    c_team_switcher_container_widget,
    c_cui_widget *,
    &c_team_switcher_container_widget::set_forwarding_widget>(void *, long, s_cui_property_value const *);

static s_cui_object_property_table_entry g_team_switcher_container_widget_properties[] =
{
    {
        { 0x000E054D, _cui_property_type_component_ptr, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_team_switcher_container_widget,
            c_roster_list_data_component *,
            &c_team_switcher_container_widget::get_roster_list_data>,
        cui_set_scalar_property_by_value<
            c_team_switcher_container_widget,
            c_roster_list_data_component *,
            &c_team_switcher_container_widget::set_roster_list_data>
    },
    {
        { 0x000E0006, _cui_property_type_component_ptr, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_team_switcher_container_widget,
            c_active_roster_list_data_component *,
            &c_team_switcher_container_widget::get_active_roster_list_data>,
        cui_set_scalar_property_by_value<
            c_team_switcher_container_widget,
            c_active_roster_list_data_component *,
            &c_team_switcher_container_widget::set_active_roster_list_data>
    },
    {
        { 0x000E0253, _cui_property_type_component_ptr, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_team_switcher_container_widget,
            c_cui_widget *,
            &c_team_switcher_container_widget::get_forwarding_widget>,
        cui_set_scalar_property_by_value<
            c_team_switcher_container_widget,
            c_cui_widget *,
            &c_team_switcher_container_widget::set_forwarding_widget>
    }
};

s_cui_component_description const c_cui_class_component_description<c_team_switcher_container_widget>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_cui_container_widget>::get()),
    0x00100160,
    30,
    &cui_component_create<c_team_switcher_container_widget>,
    &cui_component_clone<c_team_switcher_container_widget>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_team_switcher_container_widget>::g_instance(
    c_cui_class_property_table<c_cui_container_widget>::get_instance(),
    g_team_switcher_container_widget_properties,
    sizeof(g_team_switcher_container_widget_properties) / sizeof(g_team_switcher_container_widget_properties[0]));

/* ---------- public code */

c_team_switcher_container_widget::c_team_switcher_container_widget(void) :
    c_cui_container_widget(
        c_cui_class_component_description<c_team_switcher_container_widget>::get(),
        c_cui_class_property_table<c_team_switcher_container_widget>::get_instance()),
    m_roster_list_data(0),
    m_active_roster_list_data(0),
    m_forwarding_widget(0)
{
}

c_team_switcher_container_widget::c_team_switcher_container_widget(c_team_switcher_container_widget const & other) :
    c_cui_container_widget(other),
    m_roster_list_data(other.m_roster_list_data),
    m_active_roster_list_data(other.m_active_roster_list_data),
    m_forwarding_widget(other.m_forwarding_widget)
{
}

c_roster_list_data_component * c_team_switcher_container_widget::get_roster_list_data(void) const
{
    return m_roster_list_data;
}

void c_team_switcher_container_widget::set_roster_list_data(c_roster_list_data_component * roster_list_data)
{
    m_roster_list_data = roster_list_data;
}

c_active_roster_list_data_component * c_team_switcher_container_widget::get_active_roster_list_data(void) const
{
    return m_active_roster_list_data;
}

void c_team_switcher_container_widget::set_active_roster_list_data(c_active_roster_list_data_component * active_roster_list_data)
{
    m_active_roster_list_data = active_roster_list_data;
}

c_cui_widget * c_team_switcher_container_widget::get_forwarding_widget(void) const
{
    return m_forwarding_widget;
}

void c_team_switcher_container_widget::set_forwarding_widget(c_cui_widget * forwarding_widget)
{
    m_forwarding_widget = forwarding_widget;
}

/* ---------- private code */

bool c_team_switcher_container_widget::do_handle_input_event(c_cui_update_context * update_context, c_cui_input_event * input_event)
{
    e_controller_component component = input_event->get_controller_component();
    {
        bool handled = false;
        if (is_enabled() && !user_interface_squad_in_or_after_countdown() && input_event->get_event_type() == _event_type_button_press)
        {
            if (component == _controller_component_button_left_shoulder || component == _controller_component_button_right_shoulder)
            {
                e_controller_index controller_index = input_event->get_controller_index();
                if (m_active_roster_list_data)
                {
                    if (component == _controller_component_button_left_shoulder)
                    {
                        handled = m_active_roster_list_data->request_controller_team_switch_prev(controller_index);
                    }
                    else
                    {
                        handled = m_active_roster_list_data->request_controller_team_switch_next(controller_index);
                    }
                }
                else if (m_roster_list_data)
                {
                    if (component == _controller_component_button_left_shoulder)
                    {
                        handled = m_roster_list_data->request_controller_team_switch_prev(controller_index);
                    }
                    else
                    {
                        handled = m_roster_list_data->request_controller_team_switch_next(controller_index);
                    }
                }
            }
            else if (component == _controller_component_button_a)
            {
                e_controller_index controller_index = input_event->get_controller_index();
                {
                    c_team_switch_request_manager * requestor = 0;
                    if (m_active_roster_list_data)
                    {
                        requestor = m_active_roster_list_data->get_team_switch_requestor();
                    }
                    else if (m_roster_list_data)
                    {
                        requestor = m_roster_list_data->get_team_switch_requestor();
                    }

                    if (requestor && requestor->is_controller_switching_teams(controller_index))
                    {
                        handled = true;
                        requestor->immediate_switch(
                            controller_index,
                            get_milliseconds(),
                            user_interface_controller_get_team_index(controller_index),
                            requestor->get_requested_team(controller_index));
                    }
                }
            }
        }

        if (!handled && m_forwarding_widget)
        {
            handled = m_forwarding_widget->handle_local_input_event(update_context, input_event);
        }
        return handled;
    }
}
