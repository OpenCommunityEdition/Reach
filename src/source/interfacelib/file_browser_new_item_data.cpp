#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\file_browser_new_item_data.cpp"

/* ---------- headers */

#include "interfacelib\file_browser_new_item_data.h"

#include "baselib\system_time_windows.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "networkinglib\online_file_predefined_search_queries.h"
#include "networkinglib\online_file_summary_listing.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_marketplace.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\components\file_browser_catalog_data.h"
#include "omaha\interface\components\file_browser_predefined_search_data.h"
#include "omaha\interface\components\file_browser_remote_search_data.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_file_browser_new_item_data::c_file_browser_new_item_data(void)
{
    memset(this, 0, sizeof(*this));
}

bool c_file_browser_new_item_data::get_new_file_share(void)
{
    return m_new_file_share;
}

bool c_file_browser_new_item_data::get_new_recommended(void)
{
    return m_new_recommended;
}

bool c_file_browser_new_item_data::get_new_remote_search(long saved_search_index)
{
    bool result = false;

    if (VALID_INDEX(saved_search_index, NUMBEROF(m_new_remote_search)))
    {
        result = m_new_remote_search[saved_search_index];
    }

    return result;
}

bool c_file_browser_new_item_data::get_new_predefined_search(long predefined_search_index)
{
    bool result = false;

    if (VALID_INDEX(predefined_search_index, NUMBEROF(m_new_predefined_search)))
    {
        result = m_new_predefined_search[predefined_search_index];
    }

    return result;
}

void c_file_browser_new_item_data::viewed_file_share(e_controller_index controller_index)
{
    c_controller_interface * controller = controller_get(controller_index);

    if (controller->in_use())
    {
        c_player_profile_interface * profile = controller->get_player_profile_interface_writable();

        if (profile)
        {
            profile->set_file_share_timestamp(system_seconds_since_1970(), true);
        }
    }
}

void c_file_browser_new_item_data::viewed_recommended(e_controller_index controller_index)
{
    c_controller_interface * controller = controller_get(controller_index);

    if (controller->in_use())
    {
        c_player_profile_interface * profile = controller->get_player_profile_interface_writable();

        if (profile)
        {
            profile->set_recommendations_timestamp(system_seconds_since_1970(), true);
        }
    }
}

void c_file_browser_new_item_data::viewed_remote_search(e_controller_index controller_index, long saved_search_index)
{
    c_controller_interface * controller = controller_get(controller_index);

    if (controller->in_use())
    {
        c_player_profile_interface * profile = controller->get_player_profile_interface_writable();

        if (profile)
        {
            profile->set_saved_search_timestamp(saved_search_index, system_seconds_since_1970(), true);
        }
    }
}

void c_file_browser_new_item_data::viewed_predefined_search(e_controller_index controller_index, unsigned __int64 predefined_search_id)
{
    c_controller_interface * controller = controller_get(controller_index);

    if (controller->in_use())
    {
        c_player_profile_interface * profile = controller->get_player_profile_interface_writable();

        if (profile)
        {
            profile->set_predefined_search_timestamp(predefined_search_id, system_seconds_since_1970(), true);
        }
    }
}

void c_file_browser_new_item_data::update(
    e_controller_index controller_index,
    c_file_browser_catalog_data * catalog_data,
    c_file_browser_remote_search_data * remote_search_data,
    c_file_browser_predefined_search_data * predefined_search_data,
    c_file_browser_recommendation_data * recommendation_data)
{
    unsigned __int64 player_xuid = 0;
    c_player_profile_interface const * player_profile = NULL;
    s_online_file_summary_listing_entry const * summary_entry;
    e_file_browser_result result;

    if (VALID_CONTROLLER(controller_index))
    {
        c_controller_interface * controller = controller_get(controller_index);

        if (controller->in_use())
        {
            player_profile = controller->get_player_profile_interface();
            player_xuid = controller->get_player_xuid();
        }
    }

    memset(this, 0, sizeof(*this));

    if (player_profile && player_xuid != 0)
    {
        result = catalog_data->get_catalog_summary_listing_entry(player_xuid, player_xuid, &summary_entry);
        switch (result)
        {
        case _file_browser_result_success:
        case _file_browser_result_success_cached:
            m_new_file_share = summary_entry ? summary_entry->timestamp > player_profile->get_file_share_timestamp() : false;
            break;
        }

        c_player_marketplace * marketplace = c_player_marketplace::get(controller_index);
        if (marketplace)
        {
            m_new_recommended = marketplace->get_last_recommendation_timestamp() > player_profile->get_recommendations_timestamp();
        }

        long saved_search_count = player_profile->get_saved_search_count();
        unsigned __int64 search_share_id;

        for (long saved_search_index = 0; saved_search_index < saved_search_count; saved_search_index++)
        {
            search_share_id = player_profile->get_saved_search_share_id(saved_search_index);
            if (search_share_id != 0)
            {
                result = catalog_data->get_catalog_summary_listing_entry(player_xuid, search_share_id, &summary_entry);
            }
            else
            {
                s_online_file_search_query const * query = player_profile->get_saved_search_query(saved_search_index);
                if (query)
                {
                    result = remote_search_data->get_search_summary_listing_entry(player_xuid, query, &summary_entry);
                }
                else
                {
                    result = _file_browser_result_unavailable;
                }
            }

            switch (result)
            {
            case _file_browser_result_success:
            case _file_browser_result_success_cached:
                m_new_remote_search[saved_search_index] = summary_entry ? summary_entry->timestamp > player_profile->get_saved_search_timestamp(saved_search_index) : false;
                break;
            }
        }

        {
            long predefined_search_count;
            s_online_file_predefined_search_query const * predefined_search_query;

            result = predefined_search_data->get_predefined_search_queries_count(&predefined_search_count);
            switch (result)
            {
            case _file_browser_result_success:
            case _file_browser_result_success_cached:
                for (long predefined_search_index = 0; predefined_search_index < predefined_search_count; predefined_search_index++)
                {
                    result = predefined_search_data->get_predefined_search_queries_entry(predefined_search_index, &predefined_search_query);
                    switch (result)
                    {
                    case _file_browser_result_success:
                    case _file_browser_result_success_cached:
                        if (predefined_search_query->share_id != 0)
                        {
                            result = catalog_data->get_catalog_summary_listing_entry(player_xuid, predefined_search_query->share_id, &summary_entry);
                        }
                        else
                        {
                            result = predefined_search_data->get_predefined_search_summary_listing_entry(player_xuid, predefined_search_query->predefined_search_id, &summary_entry);
                        }

                        switch (result)
                        {
                        case _file_browser_result_success:
                        case _file_browser_result_success_cached:
                            m_new_predefined_search[predefined_search_index] = summary_entry ? summary_entry->timestamp > player_profile->get_predefined_search_timestamp(predefined_search_query->predefined_search_id) : false;
                            break;
                        }
                        break;
                    }
                }
                break;
            }
        }
    }
}

/* ---------- private code */

