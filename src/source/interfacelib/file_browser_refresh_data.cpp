#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\file_browser_refresh_data.cpp"
/* ---------- headers */

#include "interfacelib\file_browser_refresh_data.h"

#include "omaha\input\controllers.h"
#include "omaha\interface\c_player_marketplace.h"
#include "omaha\networking\online\files\online_file_transfer.h"
#include "omaha\networking\online\files\online_file_transfer_manager.h"
#include "omaha\networking\online\files\online_file_transfer_tracker.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\interface\c_player_profile.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_file_browser_refresh_data::c_file_browser_refresh_data(void)
{
    m_controller_index = k_no_controller;
    m_transfer_id_valid = false;
    m_transfers_changed_dirty_token = 0;
    m_subscription_details_cookie = 0;
    m_deletion_token = 0;
}

void c_file_browser_refresh_data::update(e_controller_index controller_index)
{
    if (VALID_CONTROLLER(controller_index))
    {
        bool unchanged = false;
        c_online_file_transfer const* transfer = online_file_transfer_manager_get_transfer();
        if (transfer && transfer->is_valid())
        {
            if (!m_transfer_id_valid || m_transfer_id == transfer->get_id())
            {
                unchanged = true;
            }
            m_transfer_id = transfer->get_id();
            m_transfer_id_valid = true;
        }
        else
        {
            m_transfer_id_valid = false;
        }

        if (!unchanged || m_controller_index != controller_index)
        {
            m_controller_index = controller_index;
            m_transfers_changed_dirty_token = online_file_transfer_tracker_get_token();
            m_subscription_details_cookie = c_player_marketplace::get(controller_index)->subscription_get_cookie();
        }
    }
}

/* ---------- private code */
