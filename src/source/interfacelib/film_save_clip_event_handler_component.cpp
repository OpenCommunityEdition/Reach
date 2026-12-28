/* ---------- headers */

#include "interfacelib\film_save_clip_event_handler_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\interface\user_interface_utilities.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\content\content.h"

/* ---------- constants */

enum
{
    k_cui_component_type_film_save_clip_event_handler = 0x00100079,
    k_cui_component_category_event_handler = 13,

    k_property_controller_index = 0x000E017E,
    k_property_title_id = 0x000E0641,
    k_property_title = 0x000E0640,
    k_property_description_id = 0x000E01DC,
    k_property_description = 0x000E01DB,

    k_cui_property_flags_read_write = 3,

    k_string_id_empty_local = 0,
    k_string_id_content_need_profile_to_save = 0x000400A5,
};

/* ---------- definitions */

/* ---------- prototypes */

void saved_film_snippet_build_auto_name(e_controller_index controller_index, c_static_wchar_string<256> * out_name);
void saved_film_snippet_build_auto_description(e_controller_index controller_index, c_static_wchar_string<256> * out_description);
void saved_film_manager_commit_snippet(e_controller_index controller_index, wchar_t const * title, wchar_t const * description);

/* ---------- globals */

static s_cui_object_property_table_entry g_film_save_clip_event_handler_component_properties[] =
{
    {
        { k_property_controller_index, _cui_property_type_long, k_cui_property_flags_read_write, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_film_save_clip_event_handler_component, t_film_save_clip_controller_index, &c_film_save_clip_event_handler_component::get_controller_index>,
        cui_set_scalar_property_by_value<c_film_save_clip_event_handler_component, t_film_save_clip_controller_index, &c_film_save_clip_event_handler_component::set_controller_index>,
    },
    {
        { k_property_title_id, _cui_property_type_string_id, k_cui_property_flags_read_write, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_film_save_clip_event_handler_component, c_cui_string_id, &c_film_save_clip_event_handler_component::get_title_id>,
        cui_set_scalar_property_by_value<c_film_save_clip_event_handler_component, c_cui_string_id, &c_film_save_clip_event_handler_component::set_title_id>,
    },
    {
        { k_property_title, _cui_property_type_const_wchar_ptr, k_cui_property_flags_read_write, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_film_save_clip_event_handler_component, wchar_t const *, &c_film_save_clip_event_handler_component::get_title>,
        cui_set_scalar_property_by_value<c_film_save_clip_event_handler_component, wchar_t const *, &c_film_save_clip_event_handler_component::set_title>,
    },
    {
        { k_property_description_id, _cui_property_type_string_id, k_cui_property_flags_read_write, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_film_save_clip_event_handler_component, c_cui_string_id, &c_film_save_clip_event_handler_component::get_description_id>,
        cui_set_scalar_property_by_value<c_film_save_clip_event_handler_component, c_cui_string_id, &c_film_save_clip_event_handler_component::set_description_id>,
    },
    {
        { k_property_description, _cui_property_type_const_wchar_ptr, k_cui_property_flags_read_write, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_film_save_clip_event_handler_component, wchar_t const *, &c_film_save_clip_event_handler_component::get_description>,
        cui_set_scalar_property_by_value<c_film_save_clip_event_handler_component, wchar_t const *, &c_film_save_clip_event_handler_component::set_description>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_film_save_clip_event_handler_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_cui_component_type_film_save_clip_event_handler,
    k_cui_component_category_event_handler,
    &cui_component_create<c_film_save_clip_event_handler_component>,
    &cui_component_clone<c_film_save_clip_event_handler_component>,
    &cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_film_save_clip_event_handler_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_film_save_clip_event_handler_component_properties,
    NUMBEROF(g_film_save_clip_event_handler_component_properties));

/* ---------- public code */

c_film_save_clip_event_handler_component::c_film_save_clip_event_handler_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_film_save_clip_event_handler_component>::get(),
        c_cui_class_property_table<c_film_save_clip_event_handler_component>::get_instance()),
    m_controller_index(k_no_controller),
    m_title_id(NONE),
    m_description_id(NONE),
    m_title(),
    m_description()
{
}

c_film_save_clip_event_handler_component::c_film_save_clip_event_handler_component(
    c_film_save_clip_event_handler_component const & other) :
    c_event_handler_component(other),
    m_controller_index(other.m_controller_index),
    m_title_id(other.m_title_id),
    m_description_id(other.m_description_id),
    m_title(other.m_title),
    m_description(other.m_description)
{
}

void saved_film_snippet_build_auto_name(
    e_controller_index controller_index,
    c_static_wchar_string<256> * out_name)
{
}

void saved_film_snippet_build_auto_description(
    e_controller_index controller_index,
    c_static_wchar_string<256> * out_description)
{
}

void saved_film_manager_commit_snippet(
    e_controller_index controller_index,
    wchar_t const * title,
    wchar_t const * description)
{
}

/* ---------- private code */

void c_film_save_clip_event_handler_component::do_initialize(c_cui_update_context * update_context)
{
    c_cui_component::do_initialize(update_context);
    if (m_controller_index >= _controller_0 && m_controller_index < k_number_of_controllers)
    {
        if (m_title.is_empty())
        {
            if (m_title_id != -1 && m_title_id != k_string_id_empty_local)
            {
                update_context->evaluate_string(this, m_title_id, m_title.get_buffer(), m_title.max_length());
            }
            else
            {
                saved_film_snippet_build_auto_name(m_controller_index, &m_title);
            }
        }
        if (m_description.is_empty())
        {
            if (m_description_id != -1 && m_description_id != k_string_id_empty_local)
            {
                update_context->evaluate_string(this, m_description_id, m_description.get_buffer(), m_description.max_length());
            }
            else
            {
                saved_film_snippet_build_auto_description(m_controller_index, &m_description);
            }
        }
    }
    else
    {
        generate_event(
            _event_warning,
            "cui:film_save_clip_event_handler_component: ControllerIndex invalid; can't initialize default name and description");
    }
}

void c_film_save_clip_event_handler_component::do_handle_event(
    c_cui_update_context * update_context,
    c_event_component * event)
{
    c_input_event_component const * input_event = cui_dynamic_cast<c_input_event_component const *>(event);
    if (get_mode() != _cui_component_mode_running)
    {
        generate_event(_event_error, "cui:film_save_clip_event_handler_component: Can't use in bonobo");
    }
    else if (input_event == NULL)
    {
        generate_event(_event_error, "cui:film_save_clip_event_handler_component: invalid event");
    }
    else
    {
        e_controller_index controller_index = input_event->get_controller_index();
        c_controller_interface * controller = controller_get(controller_index);
        if (controller->is_unsigned_in_user() || controller->is_guest())
        {
            user_interface_error_manager_get()->post_error(
                k_string_id_content_need_profile_to_save,
                controller_index,
                false);
            generate_event(_event_error, "cui:film_save_clip_event_handler_component: Temp or guest profiles cannot save content.");
        }
        else if (content_get_controller_state(controller_index) != _content_controller_state_ready)
        {
            user_interface_offer_opportunity_to_select_storage_device(controller_index, NONE, NONE);
        }
        else
        {
            saved_film_manager_commit_snippet(controller_index, m_title.get_string(), m_description.get_string());
        }
    }
}
