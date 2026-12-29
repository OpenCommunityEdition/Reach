/* ---------- headers */

#include "omaha\interface\components\player_model_purchase_event_handler_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_player_configuration_ptr_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\user_interface_memory.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\player_model_purchase_event_handler_component.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

static void build_missing_prerequsites_string(
    c_cui_component const * component,
    c_cui_update_context * update_context,
    e_controller_index controller_index,
    s_purchasable_item_handle item_handle,
    c_static_wchar_string<256> & out_string);
static void append_string(
    c_cui_component const * component,
    c_cui_update_context * update_context,
    long string_id,
    c_static_wchar_string<256> & out_string);
static void append_string_wrapped(
    c_cui_component const * component,
    c_cui_update_context * update_context,
    long header_string_id,
    long string_id,
    long footer_string_id,
    c_static_wchar_string<256> & out_string);
static void build_missing_prerequsites_grades_string(
    c_cui_component const * component,
    c_cui_update_context * update_context,
    e_controller_index controller_index,
    s_purchasable_item_handle item_handle,
    c_static_wchar_string<256> & out_string);
static void build_missing_prerequsites_item_string(
    c_cui_component const * component,
    c_cui_update_context * update_context,
    e_controller_index controller_index,
    s_purchasable_item_handle item_handle,
    c_static_wchar_string<256> & out_string);
static void build_missing_prerequsites_unlockables_string(
    c_cui_component const * component,
    c_cui_update_context * update_context,
    e_controller_index controller_index,
    s_purchasable_item_handle item_handle,
    c_static_wchar_string<256> & out_string);

/* ---------- globals */

static s_cui_object_property_table_entry const g_player_model_purchase_event_handler_properties[] =
{
    {
        { 0x000E01F0, _cui_property_type_long, 3, &g_controller_index_enum_table },
        0,
        cui_get_scalar_property_by_return_value<c_player_model_purchase_event_handler_component, t_controller_index_enum, &c_player_model_purchase_event_handler_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<c_player_model_purchase_event_handler_component, t_controller_index_enum, &c_player_model_purchase_event_handler_component::set_driving_controller_index>
    },
    {
        { 0x000E049D, _cui_property_type_player_configuration_ptr, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_player_model_purchase_event_handler_component, s_player_configuration const *, &c_player_model_purchase_event_handler_component::get_player_configuration>,
        cui_set_scalar_property_by_value<c_player_model_purchase_event_handler_component, s_player_configuration const *, &c_player_model_purchase_event_handler_component::set_player_configuration>
    },
    {
        { 0x000E01B1, _cui_property_type_long, 3, &g_purchase_category_enum_table },
        0,
        cui_get_scalar_property_by_return_value<c_player_model_purchase_event_handler_component, t_purchase_category_enum, &c_player_model_purchase_event_handler_component::get_current_purchase_category>,
        cui_set_scalar_property_by_value<c_player_model_purchase_event_handler_component, t_purchase_category_enum, &c_player_model_purchase_event_handler_component::set_current_purchase_category>
    },
    {
        { 0x000E019A, _cui_property_type_long, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_player_model_purchase_event_handler_component, long, &c_player_model_purchase_event_handler_component::get_current_base>,
        cui_set_scalar_property_by_value<c_player_model_purchase_event_handler_component, long, &c_player_model_purchase_event_handler_component::set_current_base>
    },
    {
        { 0x000E01AC, _cui_property_type_long, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_player_model_purchase_event_handler_component, long, &c_player_model_purchase_event_handler_component::get_current_piece>,
        cui_set_scalar_property_by_value<c_player_model_purchase_event_handler_component, long, &c_player_model_purchase_event_handler_component::set_current_piece>
    },
    {
        { 0x000E06B9, _cui_property_type_component_ptr, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_player_model_purchase_event_handler_component, c_input_event_component *, &c_player_model_purchase_event_handler_component::get_worn_event>,
        0
    },
};

s_cui_component_description const c_cui_class_component_description<c_player_model_purchase_event_handler_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_dialog_event_handler_component>::get()),
    k_cui_player_model_purchase_event_handler_id,
    13,
    &cui_component_create<c_player_model_purchase_event_handler_component>,
    &cui_component_clone<c_player_model_purchase_event_handler_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_player_model_purchase_event_handler_component>::g_instance(
    c_cui_class_property_table<c_dialog_event_handler_component>::get_instance(),
    const_cast<s_cui_object_property_table_entry *>(g_player_model_purchase_event_handler_properties),
    6);

/* ---------- public code */

c_player_model_purchase_event_handler_component::c_player_model_purchase_event_handler_component(void) :
    c_dialog_event_handler_component(
        c_cui_class_component_description<c_player_model_purchase_event_handler_component>::get(),
        c_cui_class_property_table<c_player_model_purchase_event_handler_component>::get_instance()),
    m_driving_controller_index(k_no_controller),
    m_current_purchase_category(_purchase_category_none),
    m_current_base(NONE),
    m_current_piece(NONE),
    m_worn_purchase_category(_purchase_category_none),
    m_worn_event(0)
{
    memset(&m_player_configuration, 0, sizeof(m_player_configuration));
}

c_player_model_purchase_event_handler_component::c_player_model_purchase_event_handler_component(c_player_model_purchase_event_handler_component const & other) :
    c_dialog_event_handler_component(other),
    m_driving_controller_index(other.m_driving_controller_index),
    m_current_purchase_category(other.m_current_purchase_category),
    m_current_base(other.m_current_base),
    m_current_piece(other.m_current_piece),
    m_player_configuration(other.m_player_configuration),
    m_worn_purchase_category(other.m_worn_purchase_category),
    m_worn_event(other.m_worn_event)
{
}

c_player_model_purchase_event_handler_component::~c_player_model_purchase_event_handler_component(void)
{
    if (m_worn_event != 0)
    {
        ui_track_delete(m_worn_event);
        m_worn_event = 0;
    }
}

s_player_configuration const * c_player_model_purchase_event_handler_component::get_player_configuration(void) const
{
    return &m_player_configuration;
}

void c_player_model_purchase_event_handler_component::set_player_configuration(s_player_configuration const * player_configuration)
{
    if (player_configuration != 0)
    {
        memcpy(&m_player_configuration, player_configuration, sizeof(m_player_configuration));
    }
}

t_controller_index_enum c_player_model_purchase_event_handler_component::get_driving_controller_index(void) const
{
    return m_driving_controller_index;
}

void c_player_model_purchase_event_handler_component::set_driving_controller_index(t_controller_index_enum controller_index)
{
    m_driving_controller_index = controller_index;
}

t_purchase_category_enum c_player_model_purchase_event_handler_component::get_current_purchase_category(void) const
{
    return m_current_purchase_category;
}

void c_player_model_purchase_event_handler_component::set_current_purchase_category(t_purchase_category_enum purchase_category)
{
    m_current_purchase_category = purchase_category;
}

long c_player_model_purchase_event_handler_component::get_current_base(void) const
{
    return m_current_base;
}

void c_player_model_purchase_event_handler_component::set_current_base(long base)
{
    m_current_base = base;
}

long c_player_model_purchase_event_handler_component::get_current_piece(void) const
{
    return m_current_piece;
}

void c_player_model_purchase_event_handler_component::set_current_piece(long piece)
{
    m_current_piece = piece;
}

c_input_event_component * c_player_model_purchase_event_handler_component::get_worn_event(void) const
{
    return m_worn_event;
}

/* ---------- private code */

void c_player_model_purchase_event_handler_component::do_update(c_cui_update_context * update_context)
{
    c_dialog_event_handler_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        if (m_worn_event != 0)
        {
            ui_track_delete(m_worn_event);
            m_worn_event = 0;
        }
        if (m_worn_purchase_category != _purchase_category_none)
        {
            c_cui_input_event input_event(static_cast<e_event_type>(0), m_driving_controller_index, static_cast<e_controller_component>(30), 0);
            c_input_event_component::create_or_update(&m_worn_event, &input_event);
            if (m_worn_event != 0)
            {
                long event_name = cookie_purchase_get_string_id_for_purchase_category(m_worn_purchase_category);
                if (event_name != -1)
                {
                    m_worn_event->set_event_name(event_name);
                }
            }
            m_worn_purchase_category = _purchase_category_none;
        }
        s_purchasable_item_handle item_handle;
        if (get_family_item_handle(&item_handle))
        {
            cookie_purchase_item_set_player_appearance(item_handle, &m_player_configuration);
            if (VALID_INDEX(m_driving_controller_index, k_number_of_controllers))
            {
                c_controller_interface * controller = controller_get(m_driving_controller_index);
                c_player_profile_interface * player_profile = controller->get_player_profile_interface_writable();
                if (player_profile != 0)
                {
                    long family_item_absolute_index = cookie_purchase_item_get_absolute_index(item_handle);
                    c_big_flags<256> viewed_flags = player_profile->get_viewed_purchase_flags();
                    assert_tag_debug_untracked_jul_11_2011(500, family_item_absolute_index != NONE);
                    if (!viewed_flags.test(family_item_absolute_index))
                    {
                        viewed_flags.set(family_item_absolute_index, true);
                        player_profile->set_viewed_purchase_flags(viewed_flags, true);
                    }
                }
            }
        }
    }
}

void c_player_model_purchase_event_handler_component::do_handle_dialog_result(c_cui_update_context * update_context, s_cui_dialog_result * dialog_result)
{
    if (dialog_result->dialog_name == 0x00060061 && dialog_result->selection_index == 0)
    {
        e_controller_index controller_index;
        s_purchasable_item_handle item_handle;
        if (get_family_item_handle(&item_handle))
        {
            controller_index = dialog_result->selection_event.get_controller_index();
            if (VALID_INDEX(controller_index, k_number_of_controllers))
            {
                cookie_purchase_item_buy(controller_index, item_handle);
                if (cookie_purchase_item_is_owned(controller_index, item_handle))
                {
                    cookie_purchase_item_set_player_appearance(controller_index, item_handle, true);
                    m_worn_purchase_category = m_current_purchase_category;
                    cookie_purchase_item_do_auto_buy(controller_index);
                    c_controller_interface * controller = controller_get(controller_index);
                    c_player_profile_interface * player_profile = controller->get_player_profile_interface_writable();
                    if (player_profile != 0)
                    {
                        c_big_flags<256> notified_flags = player_profile->get_notified_purchase_flags();
                        c_big_flags<256> new_flags;
                        cookie_purchase_item_test_new_items(m_driving_controller_index, notified_flags, true, true, false, true, &new_flags);
                        notified_flags |= new_flags;
                        player_profile->set_notified_purchase_flags(notified_flags, true);
                    }
                }
            }
        }
    }
}

void c_player_model_purchase_event_handler_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running)
    {
        c_input_event_component * input_event = cui_dynamic_cast<c_input_event_component *>(event);
        if (input_event != 0)
        {
            s_purchasable_item_handle item_handle;
            e_controller_index controller_index = input_event->get_controller_index();
            if (get_family_item_handle(&item_handle))
            {
                s_cookie_purchase_definition const * definition = cookie_purchase_item_get_definition(item_handle);
                if (definition != 0)
                {
                    if (!cookie_purchase_item_is_owned(controller_index, item_handle))
                    {
                        if (cookie_purchase_item_is_purchasable(controller_index, item_handle))
                        {
                            show_dialog(controller_index, update_context, 0x00060061);
                        }
                        else if (!cookie_purchase_item_is_purchasable_prerequisites(controller_index, item_handle))
                        {
                            c_static_wchar_string<256> error_string;
                            build_missing_prerequsites_string(this, update_context, controller_index, item_handle, error_string);
                            show_alert(controller_index, 0x0004003C, error_string.get_string());
                        }
                        else if (!cookie_purchase_item_is_purchasable_lsp(controller_index, item_handle))
                        {
                            show_alert(controller_index, 0x00040023);
                        }
                        else
                        {
                            show_alert(controller_index, 0x00040046);
                        }
                    }
                    if (cookie_purchase_item_is_owned(controller_index, item_handle))
                    {
                        if (!cookie_purchase_item_is_worn(item_handle, &m_player_configuration))
                        {
                            m_worn_purchase_category = m_current_purchase_category;
                        }
                        cookie_purchase_item_set_player_appearance(controller_index, item_handle, true);
                    }
                }
            }
        }
    }
}

bool c_player_model_purchase_event_handler_component::get_family_item_handle(s_purchasable_item_handle * out_item_handle)
{
    bool result = false;
    if (VALID_INDEX(m_current_purchase_category, k_purchase_category_count) && m_current_piece != NONE)
    {
        if (m_current_base == NONE)
        {
            *out_item_handle = cookie_purchase_get_top_level_item_handle(m_current_purchase_category, m_current_piece);
            result = true;
        }
        else
        {
            s_purchasable_family_handle family_handle;
            family_handle = cookie_purchase_get_family_handle(m_current_purchase_category, m_current_base);
            *out_item_handle = cookie_purchase_get_family_item_handle(family_handle, m_current_piece);
            result = true;
        }
    }
    return result;
}

static void build_missing_prerequsites_string(
    c_cui_component const * component,
    c_cui_update_context * update_context,
    e_controller_index controller_index,
    s_purchasable_item_handle item_handle,
    c_static_wchar_string<256> & out_string)
{
    append_string(component, update_context, 0x00020195, out_string);
    append_string(component, update_context, 0x00020196, out_string);
    build_missing_prerequsites_grades_string(component, update_context, controller_index, item_handle, out_string);
    build_missing_prerequsites_item_string(component, update_context, controller_index, item_handle, out_string);
    build_missing_prerequsites_unlockables_string(component, update_context, controller_index, item_handle, out_string);
    append_string(component, update_context, 0x00020197, out_string);
}

static void append_string(
    c_cui_component const * component,
    c_cui_update_context * update_context,
    long string_id,
    c_static_wchar_string<256> & out_string)
{
    c_static_wchar_string<256> temp_string;
    if (update_context->evaluate_string(component, string_id, temp_string.get_buffer(), temp_string.max_length()))
    {
        out_string.append(temp_string);
    }
}

static void append_string_wrapped(
    c_cui_component const * component,
    c_cui_update_context * update_context,
    long header_string_id,
    long string_id,
    long footer_string_id,
    c_static_wchar_string<256> & out_string)
{
    append_string(component, update_context, header_string_id, out_string);
    append_string(component, update_context, string_id, out_string);
    append_string(component, update_context, footer_string_id, out_string);
}

static void build_missing_prerequsites_grades_string(
    c_cui_component const * component,
    c_cui_update_context * update_context,
    e_controller_index controller_index,
    s_purchasable_item_handle item_handle,
    c_static_wchar_string<256> & out_string)
{
    long grade_error = NONE;
    long sub_grade_error = NONE;
    if (cookie_purchase_item_get_purchasable_prerequisite_grades_error(controller_index, item_handle, &grade_error, &sub_grade_error))
    {
        if (grade_error == -1 || grade_error == 0)
        {
            append_string_wrapped(component, update_context, 0x0002019A, 0x000201A1, 0x0002019B, out_string);
        }
        else if (sub_grade_error == -1)
        {
            append_string_wrapped(component, update_context, 0x0002019A, grade_error, 0x0002019B, out_string);
        }
        else
        {
            append_string_wrapped(component, update_context, 0x0002019C, grade_error, 0x0002019D, out_string);
            append_string(component, update_context, sub_grade_error, out_string);
            append_string(component, update_context, 0x0002019E, out_string);
        }
    }
}

static void build_missing_prerequsites_item_string(
    c_cui_component const * component,
    c_cui_update_context * update_context,
    e_controller_index controller_index,
    s_purchasable_item_handle item_handle,
    c_static_wchar_string<256> & out_string)
{
    long error_string = NONE;
    long name_string = NONE;
    if (cookie_purchase_item_get_purchasable_prerequisite_items_error(controller_index, item_handle, &error_string, &name_string))
    {
        append_string(component, update_context, 0x00020198, out_string);
        if (error_string == -1 || error_string == 0)
        {
            if (name_string == -1 || name_string == 0)
            {
                generate_event(_event_warning, "UI:c_player_model_purchase_event_handler_component: An item is missing the prerequisites error string");
                append_string(component, update_context, 0x000201A2, out_string);
            }
            else
            {
                append_string_wrapped(component, update_context, 0x0002019F, name_string, 0x000201A0, out_string);
            }
        }
        else
        {
            append_string(component, update_context, error_string, out_string);
        }
        append_string(component, update_context, 0x00020199, out_string);
    }
}

static void build_missing_prerequsites_unlockables_string(
    c_cui_component const * component,
    c_cui_update_context * update_context,
    e_controller_index controller_index,
    s_purchasable_item_handle item_handle,
    c_static_wchar_string<256> & out_string)
{
    long unlockables_error = NONE;
    if (cookie_purchase_item_get_purchasable_prerequisite_unlockables_error(controller_index, item_handle, &unlockables_error))
    {
        if (unlockables_error == -1 || unlockables_error == 0)
        {
            generate_event(_event_warning, "UI:c_player_model_purchase_event_handler_component: An item is missing the unlockables error string");
            unlockables_error = 0x000201A3;
        }
        append_string_wrapped(component, update_context, 0x00020198, unlockables_error, 0x00020199, out_string);
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
