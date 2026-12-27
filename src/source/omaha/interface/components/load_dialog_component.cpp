/* ---------- headers */

#include "omaha\interface\components\load_dialog_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "interfacelib\dialog_event_handler_component.h"
#include "omaha\cseries\cseries.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_screen_parameters.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\cui\properties\cui_tag_reference_property.h"
#include "omaha\interface\user_interface_memory.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\load_dialog_component.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

e_controller_index get_first_in_use_controller_index(void);

/* ---------- globals */

static s_cui_object_property_table_entry g_load_dialog_component_properties[] =
{
    {
        { 0x000E0569, _cui_property_type_tag_reference, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_load_dialog_component, s_tag_reference const *, &c_load_dialog_component::get_screen_reference>,
        cui_try_set_scalar_property_by_const_pointer<c_load_dialog_component, s_tag_reference, &c_load_dialog_component::set_screen_reference>,
    },
    {
        { 0x000E064E, _cui_property_type_string_id, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_load_dialog_component, c_cui_string_id, &c_load_dialog_component::get_transition_in_animation_name>,
        cui_set_scalar_property_by_value<c_load_dialog_component, c_cui_string_id, &c_load_dialog_component::set_transition_in_animation_name>,
    },
    {
        { 0x000E01DF, _cui_property_type_string_id, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_load_dialog_component, c_cui_string_id, &c_load_dialog_component::get_dialog_name>,
        cui_set_scalar_property_by_value<c_load_dialog_component, c_cui_string_id, &c_load_dialog_component::set_dialog_name>,
    },
    {
        { 0x000E0545, _cui_property_type_component_ptr, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_load_dialog_component, c_event_component *, &c_load_dialog_component::get_result_event>,
        0,
    },
};

s_cui_component_description const c_cui_class_component_description<c_load_dialog_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    0x001000AC,
    0x0000000D,
    cui_component_create<c_load_dialog_component>,
    cui_component_clone<c_load_dialog_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_load_dialog_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_load_dialog_component_properties,
    sizeof(g_load_dialog_component_properties) / sizeof(g_load_dialog_component_properties[0]));

/* ---------- public code */

c_load_dialog_component::c_load_dialog_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_load_dialog_component>::get(),
        c_cui_class_property_table<c_load_dialog_component>::get_instance()),
    m_transition_in_animation_name(0x000A000A),
    m_dialog_name(-1),
    m_dialog_reference(),
    m_result_event(0)
{
    cui_tag_reference_initialize(&m_screen_reference);
}

c_load_dialog_component::~c_load_dialog_component(void)
{
    destroy_result_event();
}

c_load_dialog_component::c_load_dialog_component(c_load_dialog_component const & other) :
    c_event_handler_component(other),
    m_screen_reference(other.m_screen_reference),
    m_transition_in_animation_name(other.m_transition_in_animation_name),
    m_dialog_name(other.m_dialog_name),
    m_dialog_reference(),
    m_result_event(0)
{
}

bool c_load_dialog_component::set_screen_reference(s_tag_reference const * screen_reference)
{
    assert_decomp(screen_reference, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 114);
    bool success = false;
    if (cui_tag_reference_property_valid(get_name(), "c_load_dialog_component::set_screen_reference", screen_reference, 'cusc'))
    {
        m_screen_reference = *screen_reference;
        success = true;
    }
    return success;
}

/* ---------- protected code */

void c_load_dialog_component::do_update(c_cui_update_context * update_context)
{
    c_event_handler_component::do_update(update_context);
    s_cui_dialog_result dialog_result;
    if (m_dialog_reference.get_result(&dialog_result))
    {
        if (c_input_event_component::create_or_update(&m_result_event, &dialog_result.selection_event))
        {
            m_result_event->set_event_name(dialog_result.selection_value);
        }
        else
        {
            generate_event(_event_error, "cui:load_dialog_component: couldn't create input event component");
        }
    }
    else
    {
        destroy_result_event();
    }
}

void c_load_dialog_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running)
    {
        e_window_index window_index = update_context->get_window_index();
        c_input_event_component * input_event_component = cui_dynamic_cast<c_input_event_component *>(event);
        e_controller_index controller_index = (input_event_component != 0) ? input_event_component->get_controller_index() : get_first_in_use_controller_index();
        c_cui_screen_parameters screen_parameters(window_index, controller_index);
        c_cui_dialog_parameters dialog_parameters;
        bool created = false;
        screen_parameters.m_unknown_0C = m_transition_in_animation_name;
        cui_dialog_parameters_load(m_dialog_name, &dialog_parameters);
        if (m_screen_reference.index != NONE)
        {
            created = m_dialog_reference.create_by_tag_index(
                update_context->get_screen_manager(),
                m_screen_reference.index,
                &screen_parameters,
                &dialog_parameters);
        }
        else
        {
            created = m_dialog_reference.create(
                update_context->get_screen_manager(),
                &screen_parameters,
                &dialog_parameters);
        }
        if (!created)
        {
            generate_event(_event_error, "cui:load_dialog_component: error creating dialog reference");
        }
    }
}

/* ---------- private code */

void c_load_dialog_component::destroy_result_event(void)
{
    if (m_result_event != 0)
    {
        ui_track_delete(m_result_event);
    }
    m_result_event = 0;
}

e_controller_index get_first_in_use_controller_index(void)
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

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
