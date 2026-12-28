/* ---------- headers */

#include "interfacelib\saved_search_edit_text_event_handler_component.h"

#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_saved_search_edit_text_component_type_name = 0x00100121,
    k_saved_search_edit_text_component_category = 13,
    k_saved_search_edit_text_property_driving_controller_index = 0x000E01F0,
    k_saved_search_edit_text_property_saved_search_index = 0x000E055F,
    k_saved_search_edit_text_property_name = 0x000E0456,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_saved_search_edit_text_event_handler_component_properties[] =
{
    {
        { k_saved_search_edit_text_property_driving_controller_index, _cui_property_type_long, 1, &g_controller_index_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_saved_search_edit_text_event_handler_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller>,
            &c_saved_search_edit_text_event_handler_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<
            c_saved_search_edit_text_event_handler_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller>,
            &c_saved_search_edit_text_event_handler_component::set_driving_controller_index>
    },
    {
        { k_saved_search_edit_text_property_saved_search_index, _cui_property_type_long, 1, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_saved_search_edit_text_event_handler_component,
            long,
            &c_saved_search_edit_text_event_handler_component::get_saved_search_index>,
        cui_set_scalar_property_by_value<
            c_saved_search_edit_text_event_handler_component,
            long,
            &c_saved_search_edit_text_event_handler_component::set_saved_search_index>
    },
    {
        { k_saved_search_edit_text_property_name, _cui_property_type_const_wchar_ptr, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_saved_search_edit_text_event_handler_component,
            wchar_t const *,
            &c_saved_search_edit_text_event_handler_component::get_name>,
        cui_try_set_scalar_property_by_value<
            c_saved_search_edit_text_event_handler_component,
            wchar_t const *,
            &c_saved_search_edit_text_event_handler_component::set_name>
    }
};

s_cui_component_description const c_cui_class_component_description<c_saved_search_edit_text_event_handler_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_saved_search_edit_text_component_type_name,
    k_saved_search_edit_text_component_category,
    &cui_component_create<c_saved_search_edit_text_event_handler_component>,
    &cui_component_clone<c_saved_search_edit_text_event_handler_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_saved_search_edit_text_event_handler_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_saved_search_edit_text_event_handler_component_properties,
    sizeof(g_saved_search_edit_text_event_handler_component_properties) / sizeof(g_saved_search_edit_text_event_handler_component_properties[0]));

/* ---------- public code */

c_saved_search_edit_text_event_handler_component::c_saved_search_edit_text_event_handler_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_saved_search_edit_text_event_handler_component>::get(),
        c_cui_class_property_table<c_saved_search_edit_text_event_handler_component>::get_instance()),
    m_driving_controller_index(k_no_controller),
    m_saved_search_index(NONE),
    m_name_dirty(false),
    m_name()
{
}

c_saved_search_edit_text_event_handler_component::c_saved_search_edit_text_event_handler_component(
    c_saved_search_edit_text_event_handler_component const & other) :
    c_event_handler_component(other),
    m_driving_controller_index(other.m_driving_controller_index),
    m_saved_search_index(other.m_saved_search_index),
    m_name_dirty(other.m_name_dirty),
    m_name(other.m_name)
{
}

wchar_t const * c_saved_search_edit_text_event_handler_component::get_name(void) const
{
    return m_name.get_string();
}

bool c_saved_search_edit_text_event_handler_component::set_name(wchar_t const * name)
{
    bool result = false;
    if (name != 0 && get_mode() != _cui_component_mode_inactive)
    {
        m_name.set(name);
        m_name_dirty = true;
        result = true;
    }
    return result;
}

/* ---------- private code */

void c_saved_search_edit_text_event_handler_component::do_update(c_cui_update_context * update_context)
{
    c_event_handler_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        update_internal(update_context);
    }
}

void c_saved_search_edit_text_event_handler_component::do_handle_event(
    c_cui_update_context * update_context,
    c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running && m_name_dirty)
    {
        c_input_event_component * input_event = cui_dynamic_cast<c_input_event_component *>(event);
        if (input_event != 0)
        {
            c_controller_interface * controller = controller_get(input_event->get_controller_index());
            if (controller->in_use())
            {
                c_player_profile_interface * player_profile = controller->get_player_profile_interface_writable();
                if (player_profile != 0 &&
                    m_saved_search_index >= 0 &&
                    m_saved_search_index < player_profile->get_saved_search_count())
                {
                    player_profile->set_saved_search_name(m_saved_search_index, m_name.get_string(), true);
                }
            }
        }
    }
}

void c_saved_search_edit_text_event_handler_component::update_internal(c_cui_update_context * update_context)
{
    if (VALID_CONTROLLER(m_driving_controller_index))
    {
        c_controller_interface * controller = controller_get(m_driving_controller_index);
        if (controller->in_use())
        {
            c_player_profile_interface const * player_profile = controller->get_player_profile_interface();
            if (player_profile != 0 &&
                m_saved_search_index >= 0 &&
                m_saved_search_index < player_profile->get_saved_search_count())
            {
                wchar_t const * name = player_profile->get_saved_search_name(m_saved_search_index);
                m_name.set(name);
            }
        }
    }
}
