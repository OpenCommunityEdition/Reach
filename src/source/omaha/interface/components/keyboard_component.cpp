/* ---------- headers */

#include "omaha\interface\components\keyboard_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\async_xoverlapped.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\interface\user_interface_memory.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\text\unicode.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\keyboard_component.cpp"

/* ---------- constants */

enum
{
    k_keyboard_component_type_name = 0x0010009D,
    k_keyboard_component_category = 13,
    k_keyboard_string_id_empty = 1,
    k_keyboard_string_id_none = -1,
    k_keyboard_text_buffer_length = 1024,
    k_keyboard_select_ok_flag = 1 << _virtual_keyboard_character_flag_select_ok,
    k_keyboard_highlight_initial_flag = 1 << _virtual_keyboard_character_flag_highlight_initial,
};

enum
{
    k_property_keyboard_mode = 0x000E03A6,
    k_property_max_length = 0x000E0421,
    k_property_select_ok = 0x000E058D,
    k_property_highlight_initial = 0x000E02C9,
    k_property_sanitized = 0x000E0556,
    k_property_validation_type = 0x000E0676,
    k_property_ready = 0x000E0538,
    k_property_string = 0x000E060C,
    k_property_default_text_id = 0x000E01D7,
    k_property_default_text = 0x000E01D6,
    k_property_title_id = 0x000E0641,
    k_property_title = 0x000E0640,
    k_property_description_id = 0x000E01DC,
    k_property_description = 0x000E01DB,
    k_property_temp_profile_alert_name = 0x000E062B,
    k_property_completed_input_event = 0x000E010F,
    k_property_completed_input_event_name = 0x000E0110,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static c_cui_long_property_enum_table::s_entry g_keyboard_type_enum_entries[] =
{
    { 0, k_keyboard_string_id_none },
    { 1, k_keyboard_string_id_none },
    { 2, k_keyboard_string_id_none },
    { 3, k_keyboard_string_id_none },
    { 4, k_keyboard_string_id_none },
    { 5, k_keyboard_string_id_none },
    { 6, k_keyboard_string_id_none },
    { 7, k_keyboard_string_id_none },
    { 8, k_keyboard_string_id_none },
    { 9, k_keyboard_string_id_none },
    { 10, k_keyboard_string_id_none },
    { 11, k_keyboard_string_id_none },
    { 12, k_keyboard_string_id_none },
    { 13, k_keyboard_string_id_none },
    { 14, k_keyboard_string_id_none },
    { 15, k_keyboard_string_id_none },
    { 16, k_keyboard_string_id_none },
    { 17, k_keyboard_string_id_none },
};

static c_cui_long_property_enum_table g_keyboard_type_enum_table(
    g_keyboard_type_enum_entries,
    NUMBEROF(g_keyboard_type_enum_entries));

static c_cui_long_property_enum_table::s_entry g_max_length_enum_entries[] =
{
    { -1, k_keyboard_string_id_none },
};

static c_cui_long_property_enum_table g_max_length_enum_table(
    g_max_length_enum_entries,
    NUMBEROF(g_max_length_enum_entries));

static c_cui_long_property_enum_table::s_entry g_validation_type_enum_entries[] =
{
    { 0, k_keyboard_string_id_none },
    { 1, k_keyboard_string_id_none },
    { 2, k_keyboard_string_id_none },
};

static c_cui_long_property_enum_table g_validation_type_enum_table(
    g_validation_type_enum_entries,
    NUMBEROF(g_validation_type_enum_entries));

static s_cui_object_property_table_entry g_keyboard_component_properties[] =
{
    {
        { k_property_keyboard_mode, _cui_property_type_long, 1, &g_keyboard_type_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_keyboard_component,
            c_keyboard_component::t_keyboard_mode_enum,
            &c_keyboard_component::get_keyboard_mode>,
        cui_set_scalar_property_by_value<
            c_keyboard_component,
            c_keyboard_component::t_keyboard_mode_enum,
            &c_keyboard_component::set_keyboard_mode>,
    },
    {
        { k_property_max_length, _cui_property_type_long, 1, &g_max_length_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_keyboard_component,
            long,
            &c_keyboard_component::get_max_length>,
        cui_set_scalar_property_by_value<
            c_keyboard_component,
            long,
            &c_keyboard_component::set_max_length>,
    },
    {
        { k_property_select_ok, _cui_property_type_bool, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_keyboard_component,
            bool,
            &c_keyboard_component::get_select_ok>,
        cui_set_scalar_property_by_value<
            c_keyboard_component,
            bool,
            &c_keyboard_component::set_select_ok>,
    },
    {
        { k_property_highlight_initial, _cui_property_type_bool, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_keyboard_component,
            bool,
            &c_keyboard_component::get_highlight_initial>,
        cui_set_scalar_property_by_value<
            c_keyboard_component,
            bool,
            &c_keyboard_component::set_highlight_initial>,
    },
    {
        { k_property_sanitized, _cui_property_type_bool, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_keyboard_component,
            bool,
            &c_keyboard_component::get_sanitized>,
        cui_set_scalar_property_by_value<
            c_keyboard_component,
            bool,
            &c_keyboard_component::set_sanitized>,
    },
    {
        { k_property_validation_type, _cui_property_type_long, 3, &g_validation_type_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_keyboard_component,
            c_keyboard_component::t_validation_type_enum,
            &c_keyboard_component::get_validation_type>,
        cui_set_scalar_property_by_value<
            c_keyboard_component,
            c_keyboard_component::t_validation_type_enum,
            &c_keyboard_component::set_validation_type>,
    },
    {
        { k_property_ready, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_keyboard_component,
            bool,
            &c_keyboard_component::get_ready>,
        NULL,
    },
    {
        { k_property_string, _cui_property_type_const_wchar_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_keyboard_component,
            wchar_t const *,
            &c_keyboard_component::get_string>,
        NULL,
    },
    {
        { k_property_default_text_id, _cui_property_type_string_id, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_keyboard_component,
            c_cui_string_id,
            &c_keyboard_component::get_default_text_id>,
        cui_set_scalar_property_by_value<
            c_keyboard_component,
            c_cui_string_id,
            &c_keyboard_component::set_default_text_id>,
    },
    {
        { k_property_default_text, _cui_property_type_const_wchar_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_keyboard_component,
            wchar_t const *,
            &c_keyboard_component::get_default_text>,
        cui_try_set_scalar_property_by_value<
            c_keyboard_component,
            wchar_t const *,
            &c_keyboard_component::set_default_text>,
    },
    {
        { k_property_title_id, _cui_property_type_string_id, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_keyboard_component,
            c_cui_string_id,
            &c_keyboard_component::get_title_id>,
        cui_set_scalar_property_by_value<
            c_keyboard_component,
            c_cui_string_id,
            &c_keyboard_component::set_title_id>,
    },
    {
        { k_property_title, _cui_property_type_const_wchar_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_keyboard_component,
            wchar_t const *,
            &c_keyboard_component::get_title>,
        cui_try_set_scalar_property_by_value<
            c_keyboard_component,
            wchar_t const *,
            &c_keyboard_component::set_title>,
    },
    {
        { k_property_description_id, _cui_property_type_string_id, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_keyboard_component,
            c_cui_string_id,
            &c_keyboard_component::get_description_id>,
        cui_set_scalar_property_by_value<
            c_keyboard_component,
            c_cui_string_id,
            &c_keyboard_component::set_description_id>,
    },
    {
        { k_property_description, _cui_property_type_const_wchar_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_keyboard_component,
            wchar_t const *,
            &c_keyboard_component::get_description>,
        cui_try_set_scalar_property_by_value<
            c_keyboard_component,
            wchar_t const *,
            &c_keyboard_component::set_description>,
    },
    {
        { k_property_temp_profile_alert_name, _cui_property_type_string_id, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_keyboard_component,
            c_cui_string_id,
            &c_keyboard_component::get_temp_profile_alert_name>,
        cui_set_scalar_property_by_value<
            c_keyboard_component,
            c_cui_string_id,
            &c_keyboard_component::set_temp_profile_alert_name>,
    },
    {
        { k_property_completed_input_event, _cui_property_type_component_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_keyboard_component,
            c_input_event_component *,
            &c_keyboard_component::get_completed_input_event>,
        NULL,
    },
    {
        { k_property_completed_input_event_name, _cui_property_type_string_id, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_keyboard_component,
            c_cui_string_id,
            &c_keyboard_component::get_completed_input_event_name>,
        cui_set_scalar_property_by_value<
            c_keyboard_component,
            c_cui_string_id,
            &c_keyboard_component::set_completed_input_event_name>,
    },
};

template<>
s_cui_component_description const c_cui_class_component_description<c_keyboard_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_keyboard_component_type_name,
    k_keyboard_component_category,
    cui_component_create<c_keyboard_component>,
    cui_component_clone<c_keyboard_component>,
    cui_component_destroy,
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_keyboard_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_keyboard_component_properties,
    NUMBEROF(g_keyboard_component_properties));

/* ---------- public code */

c_keyboard_component::c_keyboard_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_keyboard_component>::get(),
        c_cui_class_property_table<c_keyboard_component>::get_instance()),
    m_keyboard_task(NULL),
    m_string(),
    m_keyboard_mode(_virtual_keyboard_character_flag_default),
    m_max_length(-1),
    m_select_ok(false),
    m_highlight_initial(false),
    m_sanitized(false),
    m_ready(false),
    m_validation_type(_validation_type_none),
    m_pending_launch(false),
    m_default_text_id(k_keyboard_string_id_none),
    m_title_id(k_keyboard_string_id_none),
    m_description_id(k_keyboard_string_id_none),
    m_default_text(),
    m_title(),
    m_description(),
    m_temp_profile_alert_name(k_keyboard_string_id_none),
    m_completed_input_event(NULL),
    m_completed_input_event_name(k_keyboard_string_id_none)
{
}

c_keyboard_component::~c_keyboard_component(void)
{
    if (m_completed_input_event != NULL)
    {
        ui_track_delete(m_completed_input_event);
        m_completed_input_event = NULL;
    }
}

void c_keyboard_component::do_update(c_cui_update_context * update_context)
{
    c_event_handler_component::do_update(update_context);

    if (get_mode() == _cui_component_mode_running)
    {
        m_ready = false;

        if (m_completed_input_event != NULL)
        {
            ui_track_delete(m_completed_input_event);
            m_completed_input_event = NULL;
        }

        if (m_keyboard_task != NULL)
        {
            if (m_keyboard_task->get_task_state() != _overlapped_task_state_none && !m_keyboard_task->busy())
            {
                if (m_keyboard_task->get_task_state() == _overlapped_task_state_succeeded)
                {
                    bool result_valid = false;
                    switch (m_validation_type)
                    {
                    case _validation_type_none:
                        result_valid = true;
                        break;
                    case _validation_type_non_empty:
                    case _validation_type_non_whitespace:
                        result_valid = ustrlen(m_keyboard_task->get_keyboard_results()) > 0;
                        break;
                    }

                    if (result_valid)
                    {
                        m_string.set(m_keyboard_task->get_keyboard_results());
                        m_ready = true;

                        c_cui_input_event completed_event(
                            static_cast<e_event_type>(0),
                            m_keyboard_task->get_controller_index(),
                            static_cast<e_controller_component>(30),
                            0);
                        c_input_event_component::create_or_update(&m_completed_input_event, &completed_event);
                        if (m_completed_input_event != NULL)
                        {
                            if (m_completed_input_event_name != k_keyboard_string_id_none && m_completed_input_event_name != 0)
                            {
                                m_completed_input_event->set_event_name(m_completed_input_event_name);
                            }
                            else
                            {
                                generate_event(_event_warning, "c_keyboard_component: completed event name is not set, setting a default ");
                                m_completed_input_event->set_event_name(k_keyboard_string_id_empty);
                            }
                        }
                    }
                    else
                    {
                        m_pending_launch = true;
                    }
                }
                else if (m_keyboard_task->get_task_state() == _overlapped_task_state_failed && m_keyboard_task->get_cancelled())
                {
                }
                else
                {
                    m_pending_launch = true;
                }

                m_keyboard_task->reset();
                if (!m_pending_launch)
                {
                    m_keyboard_task = NULL;
                }
            }

            if (m_pending_launch && !m_keyboard_task->busy())
            {
                assert_tag_debug_untracked_jul_11_2011(521, VALID_CONTROLLER(m_controller_index));
                c_controller_interface * controller = controller_get(m_controller_index);
                if (controller->is_unsigned_in_user())
                {
                    if (m_temp_profile_alert_name != k_keyboard_string_id_none && m_temp_profile_alert_name != 0)
                    {
                        user_interface_error_manager_get()->post_error(m_temp_profile_alert_name, m_controller_index, false);
                    }
                    generate_event(_event_warning, "cui:keyboard_component: keyboard inaccessible to temp profiles");
                    m_pending_launch = false;
                }
                else
                {
                    if (launch(update_context, m_controller_index))
                    {
                        m_pending_launch = false;
                    }
                }
            }
        }
    }
}

void c_keyboard_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running)
    {
        if (m_keyboard_task == NULL)
        {
            m_keyboard_task = c_virtual_keyboard_task::get_instance(
                __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
                556,
                k_no_controller,
                NULL,
                NULL,
                NULL,
                256,
                0,
                true);
        }

        c_input_event_component * input_event = cui_dynamic_cast<c_input_event_component *>(event);
        m_controller_index = (input_event != NULL)
            ? input_event->get_controller_index()
            : t_input_event_controller_index(k_no_controller);
        m_pending_launch = true;
    }
}

bool c_keyboard_component::launch(c_cui_update_context * update_context, e_controller_index controller_index)
{
    bool launched = false;

    if (get_mode() == _cui_component_mode_running && m_keyboard_task != NULL)
    {
        wchar_t default_text[k_keyboard_text_buffer_length] = L"";
        wchar_t title[k_keyboard_text_buffer_length] = L"";
        wchar_t description[k_keyboard_text_buffer_length] = L"";

        long max_length;
        if (m_max_length > 0)
        {
            max_length = MIN(MAX(m_max_length + 1, 1), m_string.max_length());
        }
        else
        {
            max_length = m_string.max_length();
        }

        if (m_default_text_id != k_keyboard_string_id_none && m_default_text_id != 0)
        {
            if (!update_context->evaluate_string(this, m_default_text_id, default_text, k_keyboard_text_buffer_length))
            {
                ustrnzcpy(default_text, L"", k_keyboard_text_buffer_length);
            }
        }
        else
        {
            ustrnzcpy(default_text, m_default_text.get_string(), k_keyboard_text_buffer_length);
        }

        if (m_title_id != k_keyboard_string_id_none && m_title_id != 0)
        {
            if (!update_context->evaluate_string(this, m_title_id, title, k_keyboard_text_buffer_length))
            {
                ustrnzcpy(title, L"", k_keyboard_text_buffer_length);
            }
        }
        else
        {
            ustrnzcpy(title, m_title.get_string(), k_keyboard_text_buffer_length);
        }

        if (m_description_id != k_keyboard_string_id_none && m_description_id != 0)
        {
            if (!update_context->evaluate_string(this, m_description_id, description, k_keyboard_text_buffer_length))
            {
                ustrnzcpy(description, L"", k_keyboard_text_buffer_length);
            }
        }
        else
        {
            ustrnzcpy(description, m_description.get_string(), k_keyboard_text_buffer_length);
        }

        if (controller_index != k_no_controller)
        {
            m_keyboard_task->set_controller_index(controller_index);
            m_keyboard_task->set_default_text(default_text);
            m_keyboard_task->set_title_text(title);
            m_keyboard_task->set_description_text(description);
            m_keyboard_task->set_maximum_input_characters(max_length);
            m_keyboard_task->set_character_flags(
                (1 << m_keyboard_mode) |
                (m_select_ok ? k_keyboard_select_ok_flag : 0) |
                (m_highlight_initial ? k_keyboard_highlight_initial_flag : 0));
            m_keyboard_task->set_sanitize_result(m_sanitized);
            launched = overlapped_task_start_internal(m_keyboard_task, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 678);
        }
    }

    return launched;
}

c_keyboard_component::t_keyboard_mode_enum c_keyboard_component::get_keyboard_mode(void) const
{
    return t_keyboard_mode_enum(m_keyboard_mode);
}

void c_keyboard_component::set_keyboard_mode(t_keyboard_mode_enum keyboard_mode)
{
    m_keyboard_mode = keyboard_mode;
}

long c_keyboard_component::get_max_length(void) const
{
    return m_max_length;
}

void c_keyboard_component::set_max_length(long max_length)
{
    m_max_length = max_length;
}

bool c_keyboard_component::get_select_ok(void) const
{
    return m_select_ok;
}

void c_keyboard_component::set_select_ok(bool select_ok)
{
    m_select_ok = select_ok;
}

bool c_keyboard_component::get_highlight_initial(void) const
{
    return m_highlight_initial;
}

void c_keyboard_component::set_highlight_initial(bool highlight_initial)
{
    m_highlight_initial = highlight_initial;
}

bool c_keyboard_component::get_sanitized(void) const
{
    return m_sanitized;
}

void c_keyboard_component::set_sanitized(bool sanitized)
{
    m_sanitized = sanitized;
}

c_keyboard_component::t_validation_type_enum c_keyboard_component::get_validation_type(void) const
{
    return t_validation_type_enum(m_validation_type);
}

void c_keyboard_component::set_validation_type(t_validation_type_enum validation_type)
{
    m_validation_type = validation_type;
}

bool c_keyboard_component::get_ready(void) const
{
    return m_ready;
}

wchar_t const * c_keyboard_component::get_string(void) const
{
    return m_string.get_string();
}

c_cui_string_id c_keyboard_component::get_default_text_id(void) const
{
    return c_cui_string_id(m_default_text_id);
}

void c_keyboard_component::set_default_text_id(c_cui_string_id default_text_id)
{
    m_default_text_id = default_text_id;
    m_default_text.clear();
}

wchar_t const * c_keyboard_component::get_default_text(void) const
{
    return m_default_text;
}

bool c_keyboard_component::set_default_text(wchar_t const * default_text)
{
    bool success = false;
    if (get_mode() != _cui_component_mode_inactive && default_text != NULL)
    {
        wchar_string_to_clean_wchar_string(default_text, m_default_text.get_buffer(), m_default_text.max_length(), NULL);
        m_default_text_id = k_keyboard_string_id_none;
        success = true;
    }
    return success;
}

c_cui_string_id c_keyboard_component::get_title_id(void) const
{
    return c_cui_string_id(m_title_id);
}

void c_keyboard_component::set_title_id(c_cui_string_id title_id)
{
    m_title_id = title_id;
    m_title.clear();
}

wchar_t const * c_keyboard_component::get_title(void) const
{
    return m_title;
}

bool c_keyboard_component::set_title(wchar_t const * title)
{
    bool success = false;
    if (get_mode() != _cui_component_mode_inactive)
    {
        m_title = title;
        m_title_id = k_keyboard_string_id_none;
        success = true;
    }
    return success;
}

c_cui_string_id c_keyboard_component::get_description_id(void) const
{
    return c_cui_string_id(m_description_id);
}

void c_keyboard_component::set_description_id(c_cui_string_id description_id)
{
    m_description_id = description_id;
    m_description.clear();
}

wchar_t const * c_keyboard_component::get_description(void) const
{
    return m_description;
}

bool c_keyboard_component::set_description(wchar_t const * description)
{
    bool success = false;
    if (get_mode() != _cui_component_mode_inactive)
    {
        m_description = description;
        m_description_id = k_keyboard_string_id_none;
        success = true;
    }
    return success;
}

c_cui_string_id c_keyboard_component::get_temp_profile_alert_name(void) const
{
    return c_cui_string_id(m_temp_profile_alert_name);
}

void c_keyboard_component::set_temp_profile_alert_name(c_cui_string_id temp_profile_alert_name)
{
    m_temp_profile_alert_name = temp_profile_alert_name;
}

c_input_event_component * c_keyboard_component::get_completed_input_event(void) const
{
    return m_completed_input_event;
}

c_cui_string_id c_keyboard_component::get_completed_input_event_name(void) const
{
    return c_cui_string_id(m_completed_input_event_name);
}

void c_keyboard_component::set_completed_input_event_name(c_cui_string_id completed_input_event_name)
{
    m_completed_input_event_name = completed_input_event_name;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
