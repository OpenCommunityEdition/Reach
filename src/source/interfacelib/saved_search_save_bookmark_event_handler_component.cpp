/* ---------- headers */

#include "interfacelib\saved_search_save_bookmark_event_handler_component.h"

#include "interfacelib\cui_global_enum_tables.h"
#include "interfacelib\saved_search_save_custom_search_event_handler_component.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\components\file_browser_catalog_data.h"
#include "omaha\interface\components\file_browser_pipe_component.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_qword_property.h"
#include "omaha\networking\online\files\online_file_search.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\text\unicode.h"

#include <string.h>

/* ---------- constants */

enum
{
    k_saved_search_save_bookmark_component_type_name = 0x00100124,
    k_saved_search_save_bookmark_component_category = 13,
    k_saved_search_save_bookmark_dialog_name = 0x00060032,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_saved_search_save_bookmark_event_handler_component_properties[] =
{
    {
        { 0x000E01F0, _cui_property_type_long, 1, &g_controller_index_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_saved_search_save_bookmark_event_handler_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller>,
            &c_saved_search_save_bookmark_event_handler_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<
            c_saved_search_save_bookmark_event_handler_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller>,
            &c_saved_search_save_bookmark_event_handler_component::set_driving_controller_index>
    },
    {
        { 0x000E0568, _cui_property_type_component_ptr, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_saved_search_save_bookmark_event_handler_component,
            c_screen_pipe_component *,
            &c_saved_search_save_bookmark_event_handler_component::get_pipe_component>,
        cui_set_scalar_property_by_value<
            c_saved_search_save_bookmark_event_handler_component,
            c_screen_pipe_component *,
            &c_saved_search_save_bookmark_event_handler_component::set_pipe_component>
    },
    {
        { 0x000E05AB, _cui_property_type_qword, 1, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_saved_search_save_bookmark_event_handler_component,
            unsigned __int64,
            &c_saved_search_save_bookmark_event_handler_component::get_share_id>,
        cui_set_scalar_property_by_value<
            c_saved_search_save_bookmark_event_handler_component,
            unsigned __int64,
            &c_saved_search_save_bookmark_event_handler_component::set_share_id>
    },
    {
        { 0x000E05AA, _cui_property_type_const_wchar_ptr, 1, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_saved_search_save_bookmark_event_handler_component,
            wchar_t const *,
            &c_saved_search_save_bookmark_event_handler_component::get_share_gamertag_string>,
        cui_set_scalar_property_by_value<
            c_saved_search_save_bookmark_event_handler_component,
            wchar_t const *,
            &c_saved_search_save_bookmark_event_handler_component::set_share_gamertag_string>
    },
    {
        { 0x000E0560, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_saved_search_save_bookmark_event_handler_component,
            bool,
            &c_saved_search_save_bookmark_event_handler_component::saving_enabled>,
        0
    },
    {
        { 0x000E01DE, _cui_property_type_const_wchar_ptr, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_saved_search_save_bookmark_event_handler_component,
            wchar_t const *,
            &c_saved_search_save_bookmark_event_handler_component::get_desired_name>,
        cui_set_scalar_property_by_value<
            c_saved_search_save_bookmark_event_handler_component,
            wchar_t const *,
            &c_saved_search_save_bookmark_event_handler_component::set_desired_name>
    }
};

s_cui_component_description const c_cui_class_component_description<c_saved_search_save_bookmark_event_handler_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_dialog_event_handler_component>::get()),
    k_saved_search_save_bookmark_component_type_name,
    k_saved_search_save_bookmark_component_category,
    &cui_component_create<c_saved_search_save_bookmark_event_handler_component>,
    &cui_component_clone<c_saved_search_save_bookmark_event_handler_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_saved_search_save_bookmark_event_handler_component>::g_instance(
    c_cui_class_property_table<c_dialog_event_handler_component>::get_instance(),
    g_saved_search_save_bookmark_event_handler_component_properties,
    sizeof(g_saved_search_save_bookmark_event_handler_component_properties) / sizeof(g_saved_search_save_bookmark_event_handler_component_properties[0]));

/* ---------- public code */

c_saved_search_save_bookmark_event_handler_component::c_saved_search_save_bookmark_event_handler_component(void) :
    c_dialog_event_handler_component(
        k_saved_search_save_bookmark_dialog_name,
        c_cui_class_component_description<c_saved_search_save_bookmark_event_handler_component>::get(),
        c_cui_class_property_table<c_saved_search_save_bookmark_event_handler_component>::get_instance()),
    m_pipe_component(0),
    m_driving_controller_index(k_no_controller),
    m_share_id(0),
    m_share_gamertag_string(),
    m_has_share_gamertag(false),
    m_desired_name()
{
}

c_saved_search_save_bookmark_event_handler_component::c_saved_search_save_bookmark_event_handler_component(
    c_saved_search_save_bookmark_event_handler_component const & other) :
    c_dialog_event_handler_component(other),
    m_pipe_component(other.m_pipe_component),
    m_driving_controller_index(other.m_driving_controller_index),
    m_share_id(other.m_share_id),
    m_share_gamertag_string(other.m_share_gamertag_string),
    m_has_share_gamertag(other.m_has_share_gamertag),
    m_desired_name(other.m_desired_name)
{
}

c_screen_pipe_component * c_saved_search_save_bookmark_event_handler_component::get_pipe_component(void) const
{
    return m_pipe_component;
}

void c_saved_search_save_bookmark_event_handler_component::set_pipe_component(c_screen_pipe_component * pipe_component)
{
    m_pipe_component = cui_dynamic_cast<c_file_browser_pipe_component *>(pipe_component);
}

void c_saved_search_save_bookmark_event_handler_component::set_share_gamertag_string(wchar_t const * gamertag)
{
    if (gamertag != 0)
    {
        m_share_gamertag_string.set(gamertag);
        m_has_share_gamertag = true;
    }
}

void c_saved_search_save_bookmark_event_handler_component::set_desired_name(wchar_t const * desired_name)
{
    if (desired_name != 0)
    {
        m_desired_name.set(desired_name);
    }
}

bool c_saved_search_save_bookmark_event_handler_component::saving_enabled(void) const
{
    bool enabled = false;
    if (VALID_CONTROLLER(m_driving_controller_index))
    {
        c_controller_interface * controller = controller_get(m_driving_controller_index);
        if (controller->in_use())
        {
            c_file_browser_catalog_data * catalog_data;
            {
                c_file_browser_pipe * pipe = m_pipe_component != 0 ? m_pipe_component->get_pipe() : 0;
                catalog_data = pipe != 0 ? pipe->get_catalog_data() : 0;
            }
            if (catalog_data != 0)
            {
                enabled = true;
                s_online_file_catalog_listing const * listing;
                e_file_browser_result result = catalog_data->get_catalog_listing_entry(
                    controller->get_player_xuid(),
                    m_share_id,
                    &listing);
                switch (result)
                {
                case _file_browser_result_success:
                case _file_browser_result_success_cached:
                    break;
                default:
                    enabled = false;
                    break;
                }
            }
        }
    }
    return enabled;
}

/* ---------- private code */

void c_saved_search_save_bookmark_event_handler_component::do_handle_dialog_result(
    c_cui_update_context * update_context,
    s_cui_dialog_result * dialog_result)
{
    if (get_mode() == _cui_component_mode_running &&
        dialog_result->selection_index == 0 &&
        m_share_id != 0 &&
        saving_enabled())
    {
        save(
            update_context,
            dialog_result->selection_event.get_controller_index(),
            m_share_id,
            m_has_share_gamertag ? m_share_gamertag_string.get_string() : 0);
    }
}

void c_saved_search_save_bookmark_event_handler_component::do_handle_event(
    c_cui_update_context * update_context,
    c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running)
    {
        c_input_event_component * input_event = cui_dynamic_cast<c_input_event_component *>(event);
        if (saving_enabled() && m_share_id != 0 && input_event != 0)
        {
            bool storage_full = false;
            if (VALID_CONTROLLER(input_event->get_controller_index()))
            {
                c_controller_interface * controller = controller_get(input_event->get_controller_index());
                if (controller->in_use())
                {
                    c_player_profile_interface const * player_profile = controller->get_player_profile_interface();
                    if (player_profile != 0)
                    {
                        storage_full = player_profile->is_saved_search_storage_full();
                    }
                    if (storage_full)
                    {
                        c_dialog_event_handler_component::do_handle_event(update_context, event);
                    }
                    else
                    {
                        save(
                            update_context,
                            input_event->get_controller_index(),
                            m_share_id,
                            m_has_share_gamertag ? m_share_gamertag_string.get_string() : 0);
                    }
                }
            }
        }
    }
}

void c_saved_search_save_bookmark_event_handler_component::save(
    c_cui_update_context * update_context,
    e_controller_index controller_index,
    unsigned __int64 share_id,
    wchar_t const * gamertag)
{
    if (VALID_CONTROLLER(controller_index))
    {
        c_controller_interface * controller = controller_get(controller_index);
        if (controller->in_use())
        {
            c_online_file_search_query query;
            memset(&query, 0, sizeof(query));
            if (gamertag != 0)
            {
                wchar_string_to_ascii_string(gamertag, (query.*(&s_online_file_search_query::gamertag)), sizeof((query.*(&s_online_file_search_query::gamertag))), 0);
            }
            query.filter_by_author = false;
            query.file_type = k_content_item_type_none;
            (query.*(&s_online_file_search_query::game_engine_type)) = _game_engine_type_none;
            (query.*(&s_online_file_search_query::age)) = s_online_file_search_query::_age_all;
            (query.*(&s_online_file_search_query::sort_criteria)) = s_online_file_search_query::_sort_criteria_default;
            query.map_id = NONE;
            query.file_type = k_content_item_type_none;
            if (saving_enabled())
            {
                save_search_to_profile(controller_index, &query, share_id, &m_desired_name, this, update_context);
            }
        }
    }
}
