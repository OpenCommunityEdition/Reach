/* ---------- headers */

#include "interfacelib\file_manager_download_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\components\file_manager_listing_component.h"
#include "omaha\interface\components\file_share_listing_component.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\interface\user_interface_utilities.h"
#include "omaha\networking\online\files\online_file_metadata.h"
#include "omaha\networking\online\files\online_file_transfer.h"
#include "omaha\networking\online\online_files.h"
#include "omaha\networking\online\online_user_xenon.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\storage_device.h"
#include "omaha\saved_games\storage_device_manager.h"

/* ---------- constants */

enum
{
    k_file_manager_download_component_type_name = 0x0010005A,
    k_file_manager_download_component_category = 13,
    k_property_file_share_listing = 0x000E0219,
    k_property_item_index = 0x000E034B,
    k_error_content_download_not_allowed = 0x00040015,
    k_error_online_files_not_enough_space_for_download = 0x000400AF,
    k_online_file_download_safety_margin = 0x00100000,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_file_manager_download_component_properties[] =
{
    {
        { k_property_file_share_listing, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_manager_download_component, c_file_manager_listing_component *, &c_file_manager_download_component::get_file_manager_listing>,
        cui_set_scalar_property_by_value<c_file_manager_download_component, c_file_manager_listing_component *, &c_file_manager_download_component::set_file_manager_listing>,
    },
    {
        { k_property_item_index, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_manager_download_component, long, &c_file_manager_download_component::get_item_index>,
        cui_set_scalar_property_by_value<c_file_manager_download_component, long, &c_file_manager_download_component::set_item_index>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_file_manager_download_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_file_manager_download_component_type_name,
    k_file_manager_download_component_category,
    &cui_component_create<c_file_manager_download_component>,
    &cui_component_clone<c_file_manager_download_component>,
    &cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_file_manager_download_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_file_manager_download_component_properties,
    sizeof(g_file_manager_download_component_properties) / sizeof(g_file_manager_download_component_properties[0]));

/* ---------- public code */

c_file_manager_download_component::c_file_manager_download_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_file_manager_download_component>::get(),
        c_cui_class_property_table<c_file_manager_download_component>::get_instance()),
    m_file_manager_listing(NULL),
    m_item_index(NONE)
{
}

c_file_manager_download_component::c_file_manager_download_component(c_file_manager_download_component const & other) :
    c_event_handler_component(other),
    m_file_manager_listing(other.m_file_manager_listing),
    m_item_index(other.m_item_index)
{
}

/* ---------- private code */

void c_file_manager_download_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    c_input_event_component const * input_event = cui_dynamic_cast<c_input_event_component const *>(event);
    long absolute_index = m_file_manager_listing != NULL ? m_file_manager_listing->relative_index_to_absolute_index(m_item_index) : NONE;
    if (input_event != NULL && m_file_manager_listing != NULL && m_file_manager_listing->is_valid_absolute_index(absolute_index))
    {
        e_controller_index controller_index = input_event->get_controller_index();
        s_online_file_metadata const * metadata = m_file_manager_listing->get_item_metadata(absolute_index);
        unsigned long file_size = metadata != NULL ? metadata->general.file_size + k_online_file_download_safety_margin : 0;
        c_controller_interface * controller = controller_get(controller_index);
        bool valid_device = false;
        unsigned __int64 free_bytes = 0;

        if (metadata != NULL && online_file_metadata_valid(metadata))
        {
            {
                c_storage_device_accessor storage_device_accessor(controller_index);
                valid_device = storage_device_accessor->is_valid();
                if (valid_device)
                {
                    free_bytes = storage_device_accessor->get_total_free_bytes();
                }
            }

            if (!online_user_get_content_created_by_xuid_allowed(controller_index, metadata->modification_history.author_xuid))
            {
                user_interface_error_manager_get()->post_error(k_error_content_download_not_allowed, controller_index, false);
                generate_event(_event_message, "ui: user is not allowed to download user created content");
            }
            else if (!valid_device)
            {
                user_interface_offer_opportunity_to_select_storage_device(controller_index, NONE, NONE);
            }
            else if (free_bytes < file_size)
            {
                user_interface_error_manager_get()->post_error(k_error_online_files_not_enough_space_for_download, controller_index, false);
            }
            else
            {
                c_file_share_listing_component const * file_share_listing = cui_dynamic_cast<c_file_share_listing_component const *>(m_file_manager_listing);
                unsigned __int64 xuid = controller->get_player_xuid();
                unsigned __int64 share_id = file_share_listing != NULL ? file_share_listing->get_share_id() : xuid;
                c_online_file_transfer transfer(xuid, share_id, metadata);
                online_files_create_transfer(&transfer);
            }
        }
        else
        {
            generate_event(_event_error, "cui:file_manager_download_component: item %d metadata missing or invalid", absolute_index);
        }
    }
}
