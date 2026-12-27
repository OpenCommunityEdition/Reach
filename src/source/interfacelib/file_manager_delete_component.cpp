/* ---------- headers */

#include "interfacelib\file_manager_delete_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\components\file_browser_catalog_data.h"
#include "omaha\interface\components\file_browser_pipe_component.h"
#include "omaha\interface\components\file_share_listing_component.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\networking\online\files\online_file_metadata.h"
#include "omaha\networking\online\online_xenon.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_file_manager_delete_component_type_name = 0x00100059,
    k_file_manager_delete_component_category = 13,
    k_file_share_confirm_delete_dialog_name = 0x0006002F,
    k_online_files_delete_requires_live_error_name = 0x00040047,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_file_manager_delete_component_properties[] =
{
    {
        { 0x000E0568, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_manager_delete_component, c_screen_pipe_component *, &c_file_manager_delete_component::get_pipe_component>,
        cui_set_scalar_property_by_value<c_file_manager_delete_component, c_screen_pipe_component *, &c_file_manager_delete_component::set_pipe_component>,
    },
    {
        { 0x000E0215, _cui_property_type_component_ptr, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_manager_delete_component, c_cui_component *, &c_file_manager_delete_component::get_file_manager_component>,
        cui_set_scalar_property_by_value<c_file_manager_delete_component, c_cui_component *, &c_file_manager_delete_component::set_file_manager_component>,
    },
    {
        { 0x000E021C, _cui_property_type_long, 1, &g_content_item_category_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_manager_delete_component, c_file_manager_delete_component::t_content_item_category_enum, &c_file_manager_delete_component::get_file_type>,
        cui_set_scalar_property_by_value<c_file_manager_delete_component, c_file_manager_delete_component::t_content_item_category_enum, &c_file_manager_delete_component::set_file_type>,
    },
    {
        { 0x000E0214, _cui_property_type_long, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_manager_delete_component, long, &c_file_manager_delete_component::get_file_index>,
        cui_set_scalar_property_by_value<c_file_manager_delete_component, long, &c_file_manager_delete_component::set_file_index>,
    },
    {
        { 0x000E02FE, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_manager_delete_component, bool, &c_file_manager_delete_component::is_busy>,
        NULL,
    },
};

s_cui_component_description const c_cui_class_component_description<c_file_manager_delete_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_dialog_event_handler_component>::get()),
    k_file_manager_delete_component_type_name,
    k_file_manager_delete_component_category,
    cui_component_create<c_file_manager_delete_component>,
    cui_component_clone<c_file_manager_delete_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_file_manager_delete_component>::g_instance(
    c_cui_class_property_table<c_dialog_event_handler_component>::get_instance(),
    g_file_manager_delete_component_properties,
    sizeof(g_file_manager_delete_component_properties) / sizeof(g_file_manager_delete_component_properties[0]));

/* ---------- public code */

c_file_manager_delete_component::c_file_manager_delete_component(void) :
    c_dialog_event_handler_component(
        k_file_share_confirm_delete_dialog_name,
        c_cui_class_component_description<c_file_manager_delete_component>::get(),
        c_cui_class_property_table<c_file_manager_delete_component>::get_instance()),
    m_pipe_component(NULL),
    m_file_share_listing_component(NULL),
    m_file_type(k_content_item_category_none),
    m_file_index(-1)
{
}

c_file_manager_delete_component::c_file_manager_delete_component(c_file_manager_delete_component const & other) :
    c_dialog_event_handler_component(other),
    m_pipe_component(other.m_pipe_component),
    m_file_share_listing_component(other.m_file_share_listing_component),
    m_file_type(other.m_file_type),
    m_file_index(other.m_file_index)
{
}

c_screen_pipe_component * c_file_manager_delete_component::get_pipe_component(void) const
{
    return m_pipe_component;
}

void c_file_manager_delete_component::set_pipe_component(c_screen_pipe_component * pipe_component)
{
    m_pipe_component = cui_dynamic_cast<c_file_browser_pipe_component *>(pipe_component);
}

c_cui_component * c_file_manager_delete_component::get_file_manager_component(void) const
{
    c_cui_component * result = NULL;
    if (m_file_share_listing_component != NULL)
    {
        result = m_file_share_listing_component;
    }
    return result;
}

void c_file_manager_delete_component::set_file_manager_component(c_cui_component * component)
{
    if (get_mode() == _cui_component_mode_running)
    {
        m_file_share_listing_component = cui_dynamic_cast<c_file_share_listing_component *>(component);
    }
}

c_file_manager_delete_component::t_content_item_category_enum c_file_manager_delete_component::get_file_type(void) const
{
    return m_file_type;
}

void c_file_manager_delete_component::set_file_type(t_content_item_category_enum file_type)
{
    m_file_type = file_type;
}

long c_file_manager_delete_component::get_file_index(void) const
{
    return m_file_index;
}

void c_file_manager_delete_component::set_file_index(long file_index)
{
    m_file_index = file_index;
}

bool c_file_manager_delete_component::is_busy(void) const
{
    bool result = false;
    c_file_browser_pipe * file_pipe = m_pipe_component != NULL ? m_pipe_component->get_pipe() : NULL;
    c_file_browser_catalog_data * catalog_data = file_pipe != NULL ? file_pipe->get_catalog_data() : NULL;
    if (catalog_data != NULL)
    {
        result = catalog_data->get_catalog_file_deleting();
    }
    return result;
}

/* ---------- private code */

void c_file_manager_delete_component::do_handle_dialog_result(
    c_cui_update_context * update_context,
    s_cui_dialog_result * dialog_result)
{
    if (get_mode() == _cui_component_mode_running && dialog_result->selection_index == 0)
    {
        if (VALID_CONTROLLER(dialog_result->selection_event.get_controller_index()))
        {
            if (m_pipe_component != NULL && m_file_share_listing_component != NULL)
            {
                delete_shared(
                    dialog_result->selection_event.get_controller_index(),
                    m_pipe_component,
                    m_file_share_listing_component,
                    m_file_index);
            }
            else
            {
                if (m_pipe_component == NULL)
                {
                    generate_event(_event_warning, "UI:c_file_manager_delete_component: no pipe supplied, cannot delete");
                }
                if (m_file_share_listing_component == NULL)
                {
                    generate_event(_event_warning, "UI:c_file_manager_delete_component: no file share listing supplied, cannot delete");
                }
            }
        }
        else
        {
            generate_event(
                _event_warning,
                "UI:c_file_manager_delete_component: invalid controller %d supplied, cannot delete",
                dialog_result->selection_event.get_controller_index());
        }
    }
}

void c_file_manager_delete_component::delete_shared(
    e_controller_index controller_index,
    c_file_browser_pipe_component * pipe_component,
    c_file_share_listing_component * file_share_listing,
    long file_index)
{
    if (VALID_CONTROLLER(controller_index))
    {
        bool online = online_is_connected_to_live() && controller_get(controller_index)->is_signed_in_to_live();
        if (!online)
        {
            user_interface_error_manager_get()->post_error(
                k_online_files_delete_requires_live_error_name,
                controller_index,
                false);
            generate_event(_event_warning, "cui:file_manager_delete_component: cannot delete, not online");
        }
        else
        {
            unsigned __int64 owner_xuid = *file_share_listing->get_owner_xuid();
            unsigned __int64 share_xuid = *file_share_listing->get_share_xuid();
            s_online_file_metadata const * metadata =
                (file_index >= 0 && file_index < file_share_listing->get_item_count())
                    ? file_share_listing->get_item_metadata(file_index)
                    : NULL;
            c_file_browser_pipe * file_pipe = pipe_component != NULL ? pipe_component->get_pipe() : NULL;
            c_file_browser_catalog_data * catalog_data = file_pipe != NULL ? file_pipe->get_catalog_data() : NULL;

            if (catalog_data != NULL &&
                owner_xuid != 0 &&
                share_xuid != 0 &&
                owner_xuid == share_xuid &&
                metadata != NULL)
            {
                bool started = catalog_data->request_catalog_file_delete(
                    owner_xuid,
                    share_xuid,
                    metadata->general.unique_id);
                if (!started)
                {
                    generate_event(_event_warning, "UI:c_file_manager_delete_component: delete in progress, cannot delete");
                }
            }
            else
            {
                if (catalog_data == NULL)
                {
                    generate_event(_event_warning, "UI:c_file_manager_delete_component: no catalog data, cannot delete");
                }
                if (owner_xuid == 0)
                {
                    generate_event(_event_warning, "UI:c_file_manager_delete_component: no owner xuid supplied, cannot delete");
                }
                if (share_xuid == 0)
                {
                    generate_event(_event_warning, "UI:c_file_manager_delete_component: no share xuid supplied, cannot delete");
                }
                if (owner_xuid != 0 && share_xuid != 0 && owner_xuid != share_xuid)
                {
                    generate_event(
                        _event_warning,
                        "UI:c_file_manager_delete_component: you can only delete from your own share. owner %d, share %d",
                        owner_xuid,
                        share_xuid);
                }
                if (metadata == NULL)
                {
                    generate_event(_event_warning, "UI:c_file_manager_delete_component: no metadata available, cannot delete");
                }
            }
        }
    }
}
