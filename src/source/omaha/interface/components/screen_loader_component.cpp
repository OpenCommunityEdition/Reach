/* ---------- headers */

#include "omaha\interface\components\screen_loader_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_definitions.h"
#include "omaha\interface\cui\cui_screen_widget.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\cui\properties\cui_tag_reference_property.h"
#include "omaha\interface\user_interface_memory.h"
#include "omaha\interface\user_interface_messages.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#define k_screen_loader_component_file "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\screen_loader_component.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

static e_controller_index get_first_in_use_controller_index(void);

/* ---------- globals */

static s_cui_object_property_table_entry g_screen_loader_component_properties[] =
{
    {
        { 0x000E0569, _cui_property_type_tag_reference, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_screen_loader_component, s_tag_reference const *, &c_screen_loader_component::get_screen_reference>,
        cui_try_set_scalar_property_by_const_pointer<c_screen_loader_component, s_tag_reference, &c_screen_loader_component::set_screen_reference>,
    },
    {
        { 0x000E0566, _cui_property_type_string_id, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_screen_loader_component, c_cui_string_id, &c_screen_loader_component::get_screen_name>,
        cui_set_scalar_property_by_value<c_screen_loader_component, c_cui_string_id, &c_screen_loader_component::set_screen_name>,
    },
    {
        { 0x000E064E, _cui_property_type_string_id, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_screen_loader_component, c_cui_string_id, &c_screen_loader_component::get_transition_in_animation_name>,
        cui_set_scalar_property_by_value<c_screen_loader_component, c_cui_string_id, &c_screen_loader_component::set_transition_in_animation_name>,
    },
    {
        { 0x000E00EE, _cui_property_type_bool, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_screen_loader_component, bool, &c_screen_loader_component::get_close_screen>,
        cui_set_scalar_property_by_value<c_screen_loader_component, bool, &c_screen_loader_component::set_close_screen>,
    },
    {
        { 0x000E064F, _cui_property_type_string_id, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_screen_loader_component, c_cui_string_id, &c_screen_loader_component::get_transition_out_animation_name>,
        cui_set_scalar_property_by_value<c_screen_loader_component, c_cui_string_id, &c_screen_loader_component::set_transition_out_animation_name>,
    },
    {
        { 0x000E0568, _cui_property_type_component_ptr, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_screen_loader_component, c_screen_pipe_component *, &c_screen_loader_component::get_screen_pipe>,
        cui_set_scalar_property_by_value<c_screen_loader_component, c_screen_pipe_component *, &c_screen_loader_component::set_screen_pipe>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_screen_loader_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    0x0010012A,
    0x0000000D,
    cui_component_create<c_screen_loader_component>,
    cui_component_clone<c_screen_loader_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_screen_loader_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_screen_loader_component_properties,
    sizeof(g_screen_loader_component_properties) / sizeof(g_screen_loader_component_properties[0]));

/* ---------- public code */

c_screen_loader_component::c_screen_loader_component(void) :
    c_event_handler_component(c_cui_class_component_description<c_screen_loader_component>::get(), c_cui_class_property_table<c_screen_loader_component>::get_instance()),
    m_screen_name(-1),
    m_transition_in_animation_name(0x000A000A),
    m_close_screen(false),
    m_transition_out_animation_name(0x000A000B),
    m_screen_pipe(NULL)
{
    tag_reference_initialize(&m_screen_reference);
}

bool c_screen_loader_component::set_screen_reference(s_tag_reference const * screen_reference)
{
    assert_decomp(screen_reference, k_screen_loader_component_file, 153);
    bool success = false;
    if (cui_tag_reference_property_valid(get_name(), "c_screen_loader_component::set_screen_reference", screen_reference, 'cusc'))
    {
        m_screen_reference = *screen_reference;
        success = true;
    }
    return success;
}

/* ---------- protected code */

c_screen_loader_component::c_screen_loader_component(s_cui_component_description const * description, c_cui_object_property_table * property_table) :
    c_event_handler_component(description, property_table),
    m_screen_name(-1),
    m_transition_in_animation_name(0x000A000A),
    m_close_screen(false),
    m_transition_out_animation_name(0x000A000B),
    m_screen_pipe(NULL)
{
    tag_reference_initialize(&m_screen_reference);
}

void c_screen_loader_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event_component)
{
    if (get_mode() == _cui_component_mode_running)
    {
        e_window_index window_index = update_context->get_window_index();
        c_input_event_component * input_event = cui_dynamic_cast<c_input_event_component *>(event_component);
        e_controller_index controller_index = input_event != NULL
            ? input_event->get_controller_index()
            : t_controller_index_enum(get_first_in_use_controller_index());
        c_cui_screen_widget * screen = NULL;
        bool load_requested = false;
        if (m_screen_reference.index != NONE)
        {
            screen = update_context->load_and_add_screen_by_tag_index(window_index, m_screen_reference.index, k_cui_default_theme);
        }
        else if (m_screen_name != -1 && m_screen_name != 0)
        {
            screen = update_context->load_and_add_screen_by_name(window_index, m_screen_name, k_cui_default_theme);
            if (screen == NULL && ((controller_index >= 0 && controller_index < 4) || controller_index == 255))
            {
                c_load_screen_message * message = new (k_screen_loader_component_file, 192, _ui_allocation_marker) c_load_screen_message(m_screen_name, controller_index, window_index, 0x0002000C);
                if (message != NULL)
                {
                    user_interface_messaging_post(message);
                    load_requested = true;
                }
            }
        }
        if (screen != NULL)
        {
            screen->set_screen_name(m_screen_name);
            screen->set_controller_index_input(controller_index, true);
            if (m_screen_pipe != NULL && !c_screen_pipe_component::connect(m_screen_pipe, screen))
            {
                generate_event(_event_error, "cui:screen_loader_component: failed to connect pipe");
            }
            screen->pre_update(update_context);
            screen->update(update_context);
            screen->initialize(update_context);
            screen->transition_in(m_transition_in_animation_name);
        }
        if ((screen != NULL || load_requested) && m_close_screen)
        {
            update_context->close_screen(m_transition_out_animation_name);
        }
    }
}

/* ---------- private code */

static e_controller_index get_first_in_use_controller_index(void)
{
    e_controller_index result = k_no_controller;
    for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
    {
        if (controller_get(controller_index)->in_use())
        {
            result = controller_index;
            break;
        }
    }
    return result;
}
