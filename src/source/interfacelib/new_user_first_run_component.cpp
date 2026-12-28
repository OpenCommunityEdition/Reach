/* ---------- headers */

#include "interfacelib\new_user_first_run_component.h"

#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_screen_manager.h"
#include "omaha\interface\user_interface_controller.h"

/* ---------- constants */

enum
{
    k_new_user_first_run_component_type_name = 0x001000D2,
    k_new_user_first_run_component_category = 9,
    k_new_user_first_run_property_launch_new_user_event = 0x000E045D,
    k_new_user_first_run_launch_event_name = 0x000200DF,
    k_cui_screen_category_new_user_blocking_first = 16,
    k_cui_screen_category_new_user_blocking_second = 15,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

bool g_new_user_experience_suppressed;

static s_cui_object_property_table_entry g_new_user_first_run_component_properties[] =
{
    {
        { k_new_user_first_run_property_launch_new_user_event, _cui_property_type_component_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_new_user_first_run_component, c_input_event_component *, &c_new_user_first_run_component::get_launch_new_user_event>,
        NULL,
    },
};

s_cui_component_description const c_cui_class_component_description<c_new_user_first_run_component>::g_instance =
{
    NULL,
    k_new_user_first_run_component_type_name,
    k_new_user_first_run_component_category,
    &cui_component_create<c_new_user_first_run_component>,
    &cui_component_clone<c_new_user_first_run_component>,
    &cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_new_user_first_run_component>::g_instance(
    g_new_user_first_run_component_properties,
    NUMBEROF(g_new_user_first_run_component_properties));

/* ---------- public code */

c_new_user_first_run_component::c_new_user_first_run_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_new_user_first_run_component>::get(),
        c_cui_class_property_table<c_new_user_first_run_component>::get_instance()),
    m_launch_new_user_event(NULL)
{
}

c_new_user_first_run_component::c_new_user_first_run_component(c_new_user_first_run_component const & other) :
    c_cui_object_component(other),
    m_launch_new_user_event(other.m_launch_new_user_event)
{
}

c_new_user_first_run_component::~c_new_user_first_run_component(void)
{
    if (m_launch_new_user_event != NULL)
    {
        ui_track_delete(m_launch_new_user_event);
        m_launch_new_user_event = NULL;
    }
}

c_input_event_component * c_new_user_first_run_component::get_launch_new_user_event(void) const
{
    return m_launch_new_user_event;
}

/* ---------- private code */

void c_new_user_first_run_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);

    if (!g_new_user_experience_suppressed && get_mode() == _cui_component_mode_running)
    {
        if (m_launch_new_user_event != NULL)
        {
            ui_track_delete(m_launch_new_user_event);
            m_launch_new_user_event = NULL;
        }

        e_controller_index new_user_controller_index = user_interface_controller_get_new_user_controller_index();
        c_cui_screen_manager * screen_manager = cui_screen_manager_get();
        if (VALID_CONTROLLER(new_user_controller_index) &&
            screen_manager->get_active_in_category(_window_console, static_cast<e_cui_screen_category>(k_cui_screen_category_new_user_blocking_first)) == NULL &&
            screen_manager->get_active_in_category(_window_console, static_cast<e_cui_screen_category>(k_cui_screen_category_new_user_blocking_second)) == NULL)
        {
            c_cui_input_event input_event(
                _event_type_none,
                new_user_controller_index,
                k_number_of_controller_components,
                0);
            if (c_input_event_component::create_or_update(&m_launch_new_user_event, &input_event))
            {
                m_launch_new_user_event->set_event_name(k_new_user_first_run_launch_event_name);
            }
        }
    }
}
