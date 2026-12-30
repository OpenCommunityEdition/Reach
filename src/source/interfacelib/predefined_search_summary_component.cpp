#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\predefined_search_summary_component.cpp"

/* ---------- headers */

#include "interfacelib\predefined_search_summary_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "interfacelib\file_browser_new_item_data.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\components\file_browser_pipe_component.h"
#include "omaha\interface\components\file_browser_predefined_search_data.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\shell\shell_xenon.h"

#include <string.h>

/* ---------- constants */

enum
{
    k_predefined_search_summary_component_type_name = 0x0010010B,
    k_predefined_search_summary_component_category = 9,
    k_error_predefined_search_lsp_failure = 0x0004004C,
};

/* ---------- definitions */

/* ---------- prototypes */

extern bool online_xuid_is_guest_account(unsigned __int64 xuid);

/* ---------- globals */

static s_cui_object_property_table_entry g_predefined_search_summary_component_properties[] =
{
    {
        { 0x000E01F0, _cui_property_type_long, 1, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_predefined_search_summary_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller>,
            &c_predefined_search_summary_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<
            c_predefined_search_summary_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller>,
            &c_predefined_search_summary_component::set_driving_controller_index>,
    },
    {
        { 0x000E0568, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_predefined_search_summary_component,
            c_screen_pipe_component *,
            &c_predefined_search_summary_component::get_pipe_component>,
        cui_set_scalar_property_by_value<
            c_predefined_search_summary_component,
            c_screen_pipe_component *,
            &c_predefined_search_summary_component::set_pipe_component>,
    },
    {
        { 0x000E0572, _cui_property_type_long, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_predefined_search_summary_component,
            long,
            &c_predefined_search_summary_component::get_search_index>,
        cui_set_scalar_property_by_value<
            c_predefined_search_summary_component,
            long,
            &c_predefined_search_summary_component::set_search_index>,
    },
    {
        { 0x000E01FF, _cui_property_type_bool, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_predefined_search_summary_component,
            bool,
            &c_predefined_search_summary_component::get_enabled>,
        cui_set_scalar_property_by_value<
            c_predefined_search_summary_component,
            bool,
            &c_predefined_search_summary_component::set_enabled>,
    },
    {
        { 0x000E001D, _cui_property_type_bool, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_predefined_search_summary_component,
            bool,
            &c_predefined_search_summary_component::get_always_refresh>,
        cui_set_scalar_property_by_value<
            c_predefined_search_summary_component,
            bool,
            &c_predefined_search_summary_component::set_always_refresh>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_predefined_search_summary_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_file_manager_summary_component>::get()),
    k_predefined_search_summary_component_type_name,
    k_predefined_search_summary_component_category,
    cui_component_create<c_predefined_search_summary_component>,
    cui_component_clone<c_predefined_search_summary_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_predefined_search_summary_component>::g_instance(
    g_predefined_search_summary_component_properties,
    sizeof(g_predefined_search_summary_component_properties) / sizeof(g_predefined_search_summary_component_properties[0]));

/* ---------- public code */

c_predefined_search_summary_component::c_predefined_search_summary_component(void) :
    c_file_manager_summary_component(
        c_cui_class_component_description<c_predefined_search_summary_component>::get(),
        c_cui_class_property_table<c_predefined_search_summary_component>::get_instance()),
    m_enumeration_state(_enumeration_state_none),
    m_driving_controller_index(_controller_0),
    m_current_user_xuid(0),
    m_search_index(NONE),
    m_enabled(true),
    m_always_refresh(false),
    m_refresh_requested(false),
    m_enumerated_search_index(NONE),
    m_search_query_valid(false),
    m_summary_listing_valid(false),
    m_summary_listing_complete(false),
    m_pipe_component(NULL)
{
}

c_predefined_search_summary_component::c_predefined_search_summary_component(
    c_predefined_search_summary_component const & other) :
    c_file_manager_summary_component(other),
    m_enumeration_state(other.m_enumeration_state),
    m_driving_controller_index(other.m_driving_controller_index),
    m_current_user_xuid(other.m_current_user_xuid),
    m_search_index(other.m_search_index),
    m_enabled(other.m_enabled),
    m_always_refresh(other.m_always_refresh),
    m_refresh_requested(other.m_refresh_requested),
    m_enumerated_search_index(other.m_enumerated_search_index),
    m_search_query_valid(other.m_search_query_valid),
    m_summary_listing_valid(other.m_summary_listing_valid),
    m_summary_listing_complete(other.m_summary_listing_complete),
    m_pipe_component(other.m_pipe_component)
{
    memcpy(&m_search_query, &other.m_search_query, sizeof(m_search_query));
    memcpy(&m_summary_listing, &other.m_summary_listing, sizeof(m_summary_listing));
}

c_enum<e_controller_index, short, k_no_controller, k_any_controller> c_predefined_search_summary_component::get_driving_controller_index(void) const
{
    return m_driving_controller_index;
}

void c_predefined_search_summary_component::set_driving_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> driving_controller_index)
{
    m_driving_controller_index = driving_controller_index;
}

c_screen_pipe_component * c_predefined_search_summary_component::get_pipe_component(void) const
{
    return m_pipe_component;
}

void c_predefined_search_summary_component::set_pipe_component(c_screen_pipe_component * pipe_component)
{
    m_pipe_component = cui_dynamic_cast<c_file_browser_pipe_component *>(pipe_component);
}

long c_predefined_search_summary_component::get_search_index(void) const
{
    return m_search_index;
}

void c_predefined_search_summary_component::set_search_index(long search_index)
{
    m_search_index = search_index;
}

bool c_predefined_search_summary_component::get_enabled(void) const
{
    return m_enabled;
}

void c_predefined_search_summary_component::set_enabled(bool enabled)
{
    m_enabled = enabled;
}

bool c_predefined_search_summary_component::get_always_refresh(void) const
{
    return m_always_refresh;
}

void c_predefined_search_summary_component::set_always_refresh(bool always_refresh)
{
    m_always_refresh = always_refresh;
}

c_file_manager_summary_component::t_enumeration_state_enum c_predefined_search_summary_component::get_enumeration_state(void) const
{
    return m_enumeration_state;
}

bool c_predefined_search_summary_component::has_new_items(void) const
{
    bool has_new = false;
    s_online_file_summary_listing_entry const * summary_listing = get_search_summary_listing();
    return has_new;
}

long c_predefined_search_summary_component::get_item_count(e_content_item_category category) const
{
    long item_count = 0;
    {
        s_online_file_summary_listing_entry const * summary_listing = get_search_summary_listing();
        if (summary_listing != NULL)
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

void c_predefined_search_summary_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        update_internal();
    }
}

void c_predefined_search_summary_component::initialize_internal(void)
{
    c_file_browser_catalog_data * catalog_data;
    {
        c_file_browser_pipe * pipe;
        {
            bool valid_user = false;
            c_file_browser_predefined_search_data * predefined_search_data;
            pipe = m_pipe_component != NULL ? m_pipe_component->get_pipe() : NULL;
            catalog_data = pipe != NULL ? pipe->get_catalog_data() : NULL;
            predefined_search_data = pipe != NULL ? pipe->get_predefined_search_data() : NULL;

            m_current_user_xuid = 0;
            if (VALID_CONTROLLER(m_driving_controller_index))
            {
                c_controller_interface * controller = controller_get(m_driving_controller_index);
                m_current_user_xuid = controller->get_player_xuid();
                valid_user = controller->is_silver_or_gold_live() && !online_xuid_is_guest_account(controller->get_player_xuid()) && shell_has_utility_drive();
            }

            if (m_current_user_xuid != 0 && m_search_index != NONE && catalog_data != NULL && predefined_search_data != NULL && valid_user && m_enabled)
            {
                m_enumeration_state = _enumeration_state_busy;
                catalog_data->clear_failures();
                predefined_search_data->clear_failures();
                m_enumerated_search_index = NONE;
                m_search_query_valid = false;
                m_summary_listing_complete = false;
            }
        }
    }
}

void c_predefined_search_summary_component::update_internal(void)
{
    if (m_driving_controller_index < _controller_0 || m_driving_controller_index >= k_number_of_controllers)
    {
        static long s_missing_controller_warning_count = 0;
        if (s_missing_controller_warning_count++ < 1)
        {
            generate_event(_event_warning, "UI:File Share Enumerator: no driving controller bound, I will not work properly");
        }
    }

    if (m_driving_controller_index >= _controller_0 && m_driving_controller_index < k_number_of_controllers)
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

void c_predefined_search_summary_component::update_user(void)
{
}

void c_predefined_search_summary_component::update_enumeration(void)
{
    if ((m_enumeration_state == _enumeration_state_ready || m_enumeration_state == _enumeration_state_failed) &&
        m_enumerated_search_index != m_search_index)
    {
        m_enumeration_state = _enumeration_state_none;
    }

    if (m_enumeration_state == _enumeration_state_busy)
    {
        s_online_file_predefined_search_query const * query;
        if (!m_search_query_valid)
        {
            e_file_browser_result result;
            result = fetch_search_query(m_current_user_xuid, m_search_index, &query);
            switch (result)
            {
            case _file_browser_result_success:
            case _file_browser_result_success_cached:
                memcpy(&m_search_query, query, sizeof(m_search_query));
                m_enumerated_search_index = m_search_index;
                m_search_query_valid = true;
                m_summary_listing_complete = false;
                break;

            case _file_browser_result_unavailable:
                m_enumerated_search_index = m_search_index;
                m_enumeration_state = _enumeration_state_failed;
                if (VALID_CONTROLLER(m_driving_controller_index) && m_always_refresh)
                {
                    user_interface_error_manager_get()->post_error(k_error_predefined_search_lsp_failure, m_driving_controller_index, false);
                    generate_event(_event_warning, "cui:predefined_search_summary_listing_downloader: failed to contact LSP");
                }
                break;
            }
        }

        query = get_search_query();
        if (query != NULL && !m_summary_listing_complete)
        {
            s_online_file_summary_listing_entry const * summary_listing;
            e_file_browser_result result = fetch_search_summary_listing(m_current_user_xuid, query, &summary_listing);
            switch (result)
            {
            case _file_browser_result_success:
            case _file_browser_result_success_cached:
                memcpy(&m_summary_listing, summary_listing, sizeof(m_summary_listing));
                m_summary_listing_valid = true;
                m_summary_listing_complete = (result == _file_browser_result_success);
                if (m_search_query.share_id == 0 && VALID_CONTROLLER(m_driving_controller_index) && m_always_refresh)
                {
                    c_file_browser_pipe * pipe = m_pipe_component != NULL ? m_pipe_component->get_pipe() : NULL;
                    c_file_browser_new_item_data * new_item_data = pipe != NULL ? pipe->get_new_item_data() : NULL;
                    if (new_item_data != NULL)
                    {
                        new_item_data->viewed_predefined_search(m_driving_controller_index, m_search_query.predefined_search_id);
                    }
                }
                break;

            case _file_browser_result_unavailable:
                m_enumeration_state = _enumeration_state_failed;
                if (VALID_CONTROLLER(m_driving_controller_index) && m_always_refresh)
                {
                    user_interface_error_manager_get()->post_error(k_error_predefined_search_lsp_failure, m_driving_controller_index, false);
                    generate_event(_event_warning, "cui:predefined_search_summary_listing_downloader: failed to contact LSP");
                }
                break;
            }
        }

        if (m_summary_listing_complete)
        {
            m_enumeration_state = _enumeration_state_ready;
        }
    }
}

s_online_file_predefined_search_query const * c_predefined_search_summary_component::get_search_query(void) const
{
    s_online_file_predefined_search_query const * result = NULL;
    if (m_search_query_valid)
    {
        result = &m_search_query;
    }
    return result;
}

s_online_file_summary_listing_entry const * c_predefined_search_summary_component::get_search_summary_listing(void) const
{
    s_online_file_summary_listing_entry const * result = NULL;
    if (m_summary_listing_valid)
    {
        result = &m_summary_listing;
    }
    return result;
}

e_file_browser_result c_predefined_search_summary_component::fetch_search_query(
    unsigned __int64 user_xuid,
    long search_index,
    s_online_file_predefined_search_query const ** out_query)
{
    e_file_browser_result result = _file_browser_result_failed;
    c_file_browser_pipe * pipe = m_pipe_component != NULL ? m_pipe_component->get_pipe() : NULL;
    c_file_browser_predefined_search_data * predefined_search_data = pipe != NULL ? pipe->get_predefined_search_data() : NULL;
    *out_query = NULL;

    if (predefined_search_data != NULL)
    {
        long count;
        result = predefined_search_data->get_predefined_search_queries_count(&count);
        if (result == _file_browser_result_success && search_index >= 0 && search_index < count)
        {
            result = predefined_search_data->get_predefined_search_queries_entry(search_index, out_query);
        }
        if (result == _file_browser_result_failed)
        {
            predefined_search_data->request_predefined_search_queries();
        }
    }
    return result;
}

e_file_browser_result c_predefined_search_summary_component::fetch_search_summary_listing(
    unsigned __int64 user_xuid,
    s_online_file_predefined_search_query const * query,
    s_online_file_summary_listing_entry const ** out_listing)
{
    c_file_browser_catalog_data * catalog_data;
    {
        c_file_browser_pipe * pipe;
        {
            e_file_browser_result result = _file_browser_result_failed;
            c_file_browser_predefined_search_data * predefined_search_data;
            pipe = m_pipe_component != NULL ? m_pipe_component->get_pipe() : NULL;
            catalog_data = pipe != NULL ? pipe->get_catalog_data() : NULL;
            predefined_search_data = pipe != NULL ? pipe->get_predefined_search_data() : NULL;
            *out_listing = NULL;

            if (catalog_data != NULL && predefined_search_data != NULL)
            {
                if (query->share_id != 0)
                {
                    result = catalog_data->get_catalog_summary_listing_entry(user_xuid, query->share_id, out_listing);
                    if (result == _file_browser_result_failed ||
                        (result == _file_browser_result_success && m_always_refresh && !m_refresh_requested))
                    {
                        m_refresh_requested = catalog_data->request_catalog_summary_listing_entry(user_xuid, query->share_id);
                        if (result == _file_browser_result_success)
                        {
                            result = _file_browser_result_success_cached;
                        }
                    }
                }
                else
                {
                    result = predefined_search_data->get_predefined_search_summary_listing_entry(user_xuid, query->predefined_search_id, out_listing);
                    if (result == _file_browser_result_failed ||
                        (result == _file_browser_result_success && m_always_refresh && !m_refresh_requested))
                    {
                        m_refresh_requested = predefined_search_data->request_predefined_search_summary_listing_entry(user_xuid, query->predefined_search_id);
                        if (result == _file_browser_result_success)
                        {
                            result = _file_browser_result_success_cached;
                        }
                    }
                }
            }
            return result;
        }
    }
}
