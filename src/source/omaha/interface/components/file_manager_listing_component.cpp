/* ---------- headers */

#include "omaha\interface\components\file_manager_listing_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\components\file_share_listing_component.h"
#include "omaha\interface\components\predefined_search_listing_component.h"
#include "omaha\interface\components\recommendation_listing_component.h"
#include "omaha\interface\components\saved_search_listing_component.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_file_manager_listing_component::c_file_manager_listing_component(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_cui_object_component(description, property_table),
    m_status_message(),
    m_page_index(-1),
    m_item_count(0)
{
}

bool file_manager_listing_get_xuid_and_share_id(
    c_file_manager_listing_component const * listing,
    unsigned __int64 * out_xuid,
    unsigned __int64 * out_share_id)
{
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\file_manager_listing_component.cpp"
    assert_tag_debug_untracked_jul_11_2011(49, out_xuid);
    assert_tag_debug_untracked_jul_11_2011(50, out_share_id);

    e_controller_index controller_index = k_no_controller;
    bool result = false;

    *out_xuid = 0;
    *out_share_id = 0;

    if (c_file_share_listing_component const * file_share_listing = cui_dynamic_cast<c_file_share_listing_component const *>(listing))
    {
        controller_index = file_share_listing->get_driving_controller_index();
        *out_share_id = file_share_listing->get_share_id();
    }
    else if (c_saved_search_listing_component const * saved_search_listing = cui_dynamic_cast<c_saved_search_listing_component const *>(listing))
    {
        controller_index = saved_search_listing->get_driving_controller_index();
    }
    else if (c_predefined_search_listing_component const * predefined_search_listing = cui_dynamic_cast<c_predefined_search_listing_component const *>(listing))
    {
        controller_index = predefined_search_listing->get_driving_controller_index();
    }
    else if (c_recommendation_listing_component const * recommendation_listing = cui_dynamic_cast<c_recommendation_listing_component const *>(listing))
    {
        controller_index = recommendation_listing->get_driving_controller_index();
    }

    if (VALID_CONTROLLER(controller_index))
    {
        c_controller_interface * controller = controller_get(controller_index);
        *out_xuid = controller->get_player_xuid();
        if (*out_share_id == 0)
        {
            *out_share_id = *out_xuid;
        }
        result = true;
    }

    return result;
}

/* ---------- private code */
