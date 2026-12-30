/* ---------- headers */

#include "interfacelib\saved_search_summary_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "interfacelib\file_browser_new_item_data.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\components\file_browser_catalog_data.h"
#include "omaha\interface\components\file_browser_pipe_component.h"
#include "omaha\interface\components\file_browser_remote_search_data.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\networking\logic\network_leaderboard.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\shell\shell_xenon.h"

#include <string.h>

/* ---------- constants */

enum
{
    k_error_search_lsp_failure = 0x0004004E,
    k_error_search_service_unavailable = 0x00040053,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_saved_search_summary_component_properties[] =
{
    {
        { 0x000E01F0, _cui_property_type_long, 1, &g_controller_index_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_saved_search_summary_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller>,
            &c_saved_search_summary_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<
            c_saved_search_summary_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller>,
            &c_saved_search_summary_component::set_driving_controller_index>
    },
    {
        { 0x000E0568, _cui_property_type_component_ptr, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_saved_search_summary_component,
            c_screen_pipe_component *,
            &c_saved_search_summary_component::get_pipe_component>,
        cui_set_scalar_property_by_value<
            c_saved_search_summary_component,
            c_screen_pipe_component *,
            &c_saved_search_summary_component::set_pipe_component>
    },
    {
        { 0x000E0572, _cui_property_type_long, 1, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_saved_search_summary_component,
            long,
            &c_saved_search_summary_component::get_search_index>,
        cui_set_scalar_property_by_value<
            c_saved_search_summary_component,
            long,
            &c_saved_search_summary_component::set_search_index>
    },
    {
        { 0x000E01FF, _cui_property_type_bool, 1, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_saved_search_summary_component,
            bool,
            &c_saved_search_summary_component::get_enabled>,
        cui_set_scalar_property_by_value<
            c_saved_search_summary_component,
            bool,
            &c_saved_search_summary_component::set_enabled>
    },
    {
        { 0x000E001D, _cui_property_type_bool, 1, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_saved_search_summary_component,
            bool,
            &c_saved_search_summary_component::get_always_refresh>,
        cui_set_scalar_property_by_value<
            c_saved_search_summary_component,
            bool,
            &c_saved_search_summary_component::set_always_refresh>
    }
};

s_cui_component_description const c_cui_class_component_description<c_saved_search_summary_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_file_manager_summary_component>::get()),
    0x00100126,
    9,
    cui_component_create<c_saved_search_summary_component>,
    cui_component_clone<c_saved_search_summary_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_saved_search_summary_component>::g_instance(
    g_saved_search_summary_component_properties,
    sizeof(g_saved_search_summary_component_properties) / sizeof(g_saved_search_summary_component_properties[0]));

/* ---------- public code */

c_saved_search_summary_component::c_saved_search_summary_component(void) :
    c_file_manager_summary_component(
        c_cui_class_component_description<c_saved_search_summary_component>::get(),
        c_cui_class_property_table<c_saved_search_summary_component>::get_instance()),
    m_enumeration_state(_enumeration_state_none),
    m_driving_controller_index(_controller_0),
    m_current_user_xuid(0),
    m_search_index(NONE),
    m_enabled(true),
    m_always_refresh(false),
    m_refresh_requested(false),
    m_enumerated_search_index(NONE),
    m_search_share_id(0),
    m_search_query_valid(false),
    m_summary_listing_valid(false),
    m_summary_listing_complete(false),
    m_pipe_component(0)
{
}

c_saved_search_summary_component::c_saved_search_summary_component(c_saved_search_summary_component const & other) :
    c_file_manager_summary_component(other),
    m_enumeration_state(other.m_enumeration_state),
    m_driving_controller_index(other.m_driving_controller_index),
    m_current_user_xuid(other.m_current_user_xuid),
    m_search_index(other.m_search_index),
    m_always_refresh(other.m_always_refresh),
    m_refresh_requested(other.m_refresh_requested),
    m_enumerated_search_index(other.m_enumerated_search_index),
    m_search_share_id(other.m_search_share_id),
    m_search_query_valid(other.m_search_query_valid),
    m_summary_listing_valid(other.m_summary_listing_valid),
    m_summary_listing_complete(other.m_summary_listing_complete),
    m_pipe_component(other.m_pipe_component)
{
    memcpy(&m_search_query, &other.m_search_query, sizeof(m_search_query));
    memcpy(&m_summary_listing, &other.m_summary_listing, sizeof(m_summary_listing));
}

c_enum<e_controller_index, short, k_no_controller, k_any_controller> c_saved_search_summary_component::get_driving_controller_index(void) const
{
    return m_driving_controller_index;
}

void c_saved_search_summary_component::set_driving_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index)
{
    m_driving_controller_index = controller_index;
}

c_screen_pipe_component * c_saved_search_summary_component::get_pipe_component(void) const
{
    return m_pipe_component;
}

void c_saved_search_summary_component::set_pipe_component(c_screen_pipe_component * pipe_component)
{
    m_pipe_component = cui_dynamic_cast<c_file_browser_pipe_component *>(pipe_component);
}

long c_saved_search_summary_component::get_search_index(void) const
{
    return m_search_index;
}

void c_saved_search_summary_component::set_search_index(long search_index)
{
    m_search_index = search_index;
}

bool c_saved_search_summary_component::get_enabled(void) const
{
    return m_enabled;
}

void c_saved_search_summary_component::set_enabled(bool enabled)
{
    m_enabled = enabled;
}

bool c_saved_search_summary_component::get_always_refresh(void) const
{
    return m_always_refresh;
}

void c_saved_search_summary_component::set_always_refresh(bool always_refresh)
{
    m_always_refresh = always_refresh;
}

c_file_manager_summary_component::t_enumeration_state_enum c_saved_search_summary_component::get_enumeration_state(void) const
{
    return m_enumeration_state;
}

bool c_saved_search_summary_component::has_new_items(void) const
{
    bool has_new = false;
    s_online_file_summary_listing_entry const * summary_listing = get_search_summary_listing();
    return has_new;
}

long c_saved_search_summary_component::get_item_count(e_content_item_category category) const
{
    long item_count = 0;
    {
        s_online_file_summary_listing_entry const * summary_listing = get_search_summary_listing();
        if (summary_listing != 0)
        {
            switch (category)
            {
            case _content_item_category_screenshot:
                item_count = summary_listing->screenshot_count;
                break;
            case _content_item_category_film:
                item_count = summary_listing->film_count;
                break;
            case _content_item_category_map_variant:
                item_count = summary_listing->map_variant_count;
                break;
            case _content_item_category_game_variant:
                item_count = summary_listing->game_variant_count;
                break;
            }
        }
    }
    return item_count;
}

/* ---------- private code */

void c_saved_search_summary_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        update_internal();
    }
}

void c_saved_search_summary_component::initialize_internal(void)
{
    c_file_browser_pipe * pipe;
    c_file_browser_remote_search_data * remote_search_data;
    bool user_meets_requirements = false;

    pipe = m_pipe_component != 0 ? m_pipe_component->get_pipe() : 0;
    remote_search_data = pipe != 0 ? pipe->get_remote_search_data() : 0;

    m_current_user_xuid = 0;
    if (VALID_CONTROLLER(m_driving_controller_index))
    {
        c_controller_interface * controller = controller_get(m_driving_controller_index);
        m_current_user_xuid = controller->get_player_xuid();
        user_meets_requirements =
            controller->is_silver_or_gold_live() &&
            !online_xuid_is_guest_account(controller->get_player_xuid()) &&
            shell_has_utility_drive();
    }

    if (m_current_user_xuid != 0 &&
        remote_search_data != 0 &&
        user_meets_requirements &&
        m_enabled)
    {
        m_enumeration_state = _enumeration_state_busy;
        remote_search_data->clear_failures();
        m_enumerated_search_index = NONE;
        m_search_query_valid = false;
        m_summary_listing_complete = false;
    }
}

void c_saved_search_summary_component::update_internal(void)
{
    if (!VALID_CONTROLLER(m_driving_controller_index))
    {
        static long s_missing_controller_warning_count = 0;
        if (s_missing_controller_warning_count++ < 1)
        {
            generate_event(_event_warning, "UI:File Share Enumerator: no driving controller bound, I will not work properly");
        }
    }

    if (VALID_CONTROLLER(m_driving_controller_index))
    {
        if (m_enumeration_state == _enumeration_state_none)
        {
            initialize_internal();
        }
        if (m_enumeration_state != _enumeration_state_none)
        {
            update_user();
            update_enumeration();
        }
    }
}

void c_saved_search_summary_component::update_user(void)
{
}

void c_saved_search_summary_component::update_enumeration(void)
{
    if ((m_enumeration_state == _enumeration_state_ready || m_enumeration_state == _enumeration_state_failed) &&
        m_enumerated_search_index != m_search_index)
    {
        m_enumeration_state = _enumeration_state_none;
    }

    if (m_enumeration_state == _enumeration_state_busy)
    {
        if (!m_search_query_valid)
        {
            s_online_file_search_query const * query = fetch_search_query(m_current_user_xuid, &m_search_share_id, m_search_index);
            if (query != 0)
            {
                memcpy(&m_search_query, query, sizeof(m_search_query));
                m_enumerated_search_index = m_search_index;
                m_search_query_valid = true;
                m_summary_listing_complete = false;
            }
        }

        s_online_file_search_query const * query = get_search_query();
        if (query != 0 && !m_summary_listing_complete)
        {
            s_online_file_summary_listing_entry const * summary_listing;
            e_file_browser_result result = fetch_search_summary_listing(m_current_user_xuid, m_search_share_id, query, &summary_listing);
            switch (result)
            {
            case _file_browser_result_success:
            case _file_browser_result_success_cached:
                memcpy(&m_summary_listing, summary_listing, sizeof(m_summary_listing));
                m_summary_listing_valid = true;
                m_summary_listing_complete = (result == _file_browser_result_success);
                if (VALID_CONTROLLER(m_driving_controller_index) &&
                    m_always_refresh)
                {
                    c_file_browser_pipe * pipe = m_pipe_component != 0 ? m_pipe_component->get_pipe() : 0;
                    c_file_browser_new_item_data * new_item_data = pipe != 0 ? pipe->get_new_item_data() : 0;
                    if (new_item_data != 0)
                    {
                        new_item_data->viewed_remote_search(m_driving_controller_index, m_search_index);
                    }
                }
                break;

            case _file_browser_result_unavailable:
            case _file_browser_result_service_unavailable:
                m_enumeration_state = _enumeration_state_failed;
                if (VALID_CONTROLLER(m_driving_controller_index) &&
                    m_always_refresh)
                {
                    long error_code = (result == _file_browser_result_service_unavailable) ? k_error_search_service_unavailable : k_error_search_lsp_failure;
                    user_interface_error_manager_get()->post_error(error_code, m_driving_controller_index, false);
                    generate_event(_event_warning, "cui:search_summary_listing_downloader: failed to contact LSP");
                }
                break;

            case _file_browser_result_failed:
            case _file_browser_result_in_progress:
                break;
            }
        }

        if (m_summary_listing_complete)
        {
            m_enumeration_state = _enumeration_state_ready;
        }
    }
}

s_online_file_search_query const * c_saved_search_summary_component::get_search_query(void) const
{
    s_online_file_search_query const * result = 0;
    if (m_search_query_valid)
    {
        result = &m_search_query;
    }
    return result;
}

s_online_file_summary_listing_entry const * c_saved_search_summary_component::get_search_summary_listing(void) const
{
    s_online_file_summary_listing_entry const * result = 0;
    if (m_summary_listing_valid)
    {
        result = &m_summary_listing;
    }
    return result;
}

s_online_file_search_query const * c_saved_search_summary_component::fetch_search_query(
    unsigned __int64 user_xuid,
    unsigned __int64 * out_share_id,
    long search_index)
{
    s_online_file_search_query const * result = 0;
    *out_share_id = 0;
    if (search_index == NONE)
    {
        c_file_browser_pipe * pipe = m_pipe_component != 0 ? m_pipe_component->get_pipe() : 0;
        if (pipe != 0)
        {
            result = pipe->get_custom_search_entry();
        }
    }
    else if (VALID_CONTROLLER(m_driving_controller_index))
    {
        c_player_profile_interface const * player_profile;
        {
            c_controller_interface * controller = controller_get(m_driving_controller_index);
            if (controller->in_use())
            {
                player_profile = controller->get_player_profile_interface();
                if (player_profile != 0)
                {
                    long count = player_profile->get_saved_search_count();
                    if (search_index >= 0 && search_index < count)
                    {
                        result = player_profile->get_saved_search_query(search_index);
                        *out_share_id = player_profile->get_saved_search_share_id(search_index);
                    }
                }
            }
        }
    }
    return result;
}

e_file_browser_result c_saved_search_summary_component::fetch_search_summary_listing(
    unsigned __int64 user_xuid,
    unsigned __int64 share_id,
    s_online_file_search_query const * query,
    s_online_file_summary_listing_entry const ** out_listing)
{
    c_file_browser_pipe * pipe;
    c_file_browser_remote_search_data * remote_search_data;
    e_file_browser_result result = _file_browser_result_failed;

    pipe = m_pipe_component != 0 ? m_pipe_component->get_pipe() : 0;
    remote_search_data = pipe != 0 ? pipe->get_remote_search_data() : 0;
    *out_listing = 0;

    if (share_id != 0)
    {
        c_file_browser_catalog_data * catalog_data = pipe != 0 ? pipe->get_catalog_data() : 0;
        if (catalog_data != 0)
        {
            result = catalog_data->get_catalog_summary_listing_entry(user_xuid, share_id, out_listing);
            if (result == _file_browser_result_failed ||
                (result == _file_browser_result_success && m_always_refresh && !m_refresh_requested))
            {
                m_refresh_requested = catalog_data->request_catalog_summary_listing_entry(user_xuid, share_id);
                if (result == _file_browser_result_success)
                {
                    result = _file_browser_result_success_cached;
                }
            }
        }
    }
    else
    {
        c_file_browser_remote_search_data * remote_search_data = pipe != 0 ? pipe->get_remote_search_data() : 0;
        if (remote_search_data != 0)
        {
            result = remote_search_data->get_search_summary_listing_entry(user_xuid, query, out_listing);
            if (result == _file_browser_result_failed ||
                (result == _file_browser_result_success && m_always_refresh && !m_refresh_requested))
            {
                m_refresh_requested = remote_search_data->request_search_summary_listing_entry(user_xuid, query);
                if (result == _file_browser_result_success)
                {
                    result = _file_browser_result_success_cached;
                }
            }
        }
    }

    return result;
}
