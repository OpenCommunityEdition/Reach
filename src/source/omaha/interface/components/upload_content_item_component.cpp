/* ---------- headers */

#include "omaha\interface\components\upload_content_item_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\language.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_marketplace.h"
#include "omaha\interface\components\content_item_full_data_component.h"
#include "omaha\interface\components\file_browser_catalog_data.h"
#include "omaha\interface\components\file_browser_pipe_component.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\interface\user_interface_string_verification.h"
#include "omaha\main\main.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\online\files\online_file_transfer_tracker.h"
#include "omaha\saved_games\content\content.h"
#include "omaha\shell\shell_xenon.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

enum
{
    k_upload_content_item_component_type_name = 0x00100169,
    k_upload_content_item_component_category = 9,

    k_upload_content_item_property_content_item_full_data = 0x000E0128,
    k_upload_content_item_property_item_index = 0x000E034B,
    k_upload_content_item_property_pipe_component = 0x000E0211,

    k_upload_in_progress_title_string_id = 0x000200EE,
    k_upload_in_progress_message_string_id = 0x000200EF,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

template bool cui_get_scalar_property_by_return_value<
    c_upload_content_item_component,
    c_content_item_full_data_component *,
    &c_upload_content_item_component::get_content_item_full_data>(void const *, long, s_cui_property_value *);

template bool cui_set_scalar_property_by_value<
    c_upload_content_item_component,
    c_content_item_full_data_component *,
    &c_upload_content_item_component::set_content_item_full_data>(void *, long, s_cui_property_value const *);

template bool cui_get_scalar_property_by_return_value<
    c_upload_content_item_component,
    long,
    &c_upload_content_item_component::get_item_index>(void const *, long, s_cui_property_value *);

template bool cui_set_scalar_property_by_value<
    c_upload_content_item_component,
    long,
    &c_upload_content_item_component::set_item_index>(void *, long, s_cui_property_value const *);

template bool cui_get_scalar_property_by_return_value<
    c_upload_content_item_component,
    c_file_browser_pipe_component *,
    &c_upload_content_item_component::get_pipe_component>(void const *, long, s_cui_property_value *);

template bool cui_set_scalar_property_by_value<
    c_upload_content_item_component,
    c_file_browser_pipe_component *,
    &c_upload_content_item_component::set_pipe_component>(void *, long, s_cui_property_value const *);

static s_cui_object_property_table_entry g_upload_content_item_component_properties[] =
{
    {
        { k_upload_content_item_property_content_item_full_data, _cui_property_type_component_ptr, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_upload_content_item_component, c_content_item_full_data_component *, &c_upload_content_item_component::get_content_item_full_data>,
        cui_set_scalar_property_by_value<c_upload_content_item_component, c_content_item_full_data_component *, &c_upload_content_item_component::set_content_item_full_data>
    },
    {
        { k_upload_content_item_property_item_index, _cui_property_type_long, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_upload_content_item_component, long, &c_upload_content_item_component::get_item_index>,
        cui_set_scalar_property_by_value<c_upload_content_item_component, long, &c_upload_content_item_component::set_item_index>
    },
    {
        { k_upload_content_item_property_pipe_component, _cui_property_type_component_ptr, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_upload_content_item_component, c_file_browser_pipe_component *, &c_upload_content_item_component::get_pipe_component>,
        cui_set_scalar_property_by_value<c_upload_content_item_component, c_file_browser_pipe_component *, &c_upload_content_item_component::set_pipe_component>
    }
};

s_cui_component_description const c_cui_class_component_description<c_upload_content_item_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_upload_content_item_component_type_name,
    k_upload_content_item_component_category,
    &cui_component_create<c_upload_content_item_component>,
    &cui_component_clone<c_upload_content_item_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_upload_content_item_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_upload_content_item_component_properties,
    sizeof(g_upload_content_item_component_properties) / sizeof(g_upload_content_item_component_properties[0]));

/* ---------- public code */

c_upload_content_item_component::c_upload_content_item_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_upload_content_item_component>::get(),
        c_cui_class_property_table<c_upload_content_item_component>::get_instance()),
    m_content_item_full_data(NULL),
    m_item_index(-1),
    m_controller_index(k_no_controller),
    m_pipe_component(NULL),
    m_file_transfer(),
    m_in_progress_reference(),
    m_verify_strings_task()
{
}

c_upload_content_item_component::c_upload_content_item_component(c_upload_content_item_component const & other) :
    c_event_handler_component(other),
    m_content_item_full_data(other.m_content_item_full_data),
    m_item_index(other.m_item_index),
    m_controller_index(other.m_controller_index),
    m_pipe_component(other.m_pipe_component),
    m_file_transfer(other.m_file_transfer),
    m_in_progress_reference(other.m_in_progress_reference),
    m_verify_strings_task(other.m_verify_strings_task)
{
}

c_upload_content_item_component::~c_upload_content_item_component(void)
{
    if (m_verify_strings_task.busy())
    {
        overlapped_task_block_until_finished(&m_verify_strings_task);
    }
}

void c_upload_content_item_component::do_update(c_cui_update_context * update_context)
{
    c_event_handler_component::do_update(update_context);

    if (!m_verify_strings_task.busy() && m_file_transfer.get_type() == c_online_file_transfer::_type_upload)
    {
        m_in_progress_reference.destroy();

        if (m_verify_strings_task.get_task_state() == _overlapped_task_state_succeeded)
        {
            bool description_passed;
            {
                bool creator_passed = m_verify_strings_task.string_passed_verification(0);
                bool modifier_passed = m_verify_strings_task.string_passed_verification(1);
                bool name_passed = m_verify_strings_task.string_passed_verification(2);
                description_passed = m_verify_strings_task.string_passed_verification(3);
                s_content_item_metadata metadata;
                m_file_transfer.get_metadata(&metadata);

                if (!creator_passed)
                {
                    user_interface_error_manager_get()->post_error(0x00040056, m_controller_index, false);
                    generate_event(_event_warning, "cui:upload_content_item_component: creator gamertag failed string verification");
                }
                else if (!modifier_passed)
                {
                    user_interface_error_manager_get()->post_error(0x00040057, m_controller_index, false);
                    generate_event(_event_warning, "cui:upload_content_item_component: modifier gamertag failed string verification");
                }
                else if (!name_passed && !user_interface_verify_string(metadata.display.name))
                {
                    user_interface_error_manager_get()->post_error(0x00040055, m_controller_index, false);
                    generate_event(_event_warning, "cui:upload_content_item_component: name failed string verification");
                }
                else if (!description_passed && !user_interface_verify_string(metadata.display.description))
                {
                    user_interface_error_manager_get()->post_error(0x00040054, m_controller_index, false);
                    generate_event(_event_warning, "cui:upload_content_item_component: description failed string verification");
                }
                else
                {
                    online_file_transfer_tracker_get()->enqueue_insert(m_file_transfer);
                }
            }
        }
        else
        {
            user_interface_error_manager_get()->post_error(0x0004005C, m_controller_index, false);
            generate_event(_event_error, "cui:upload_content_item_component: string verification task failed");
        }

        m_file_transfer = c_online_file_transfer();
    }
}

void c_upload_content_item_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    c_input_event_component const * input_event = cui_dynamic_cast<c_input_event_component const *>(event);
    e_controller_index controller_index = input_event != NULL
        ? input_event->get_controller_index()
        : c_enum<e_controller_index, short, -1, 255>(k_no_controller);

    if (!VALID_CONTROLLER(controller_index))
    {
        generate_event(_event_error, "cui:upload_content_item_component: invalid controller");
    }
    else if (m_content_item_full_data == NULL)
    {
        generate_event(_event_error, "cui:upload_content_item_component: missing content item full data");
    }
    else if (m_item_index < 0 || m_item_index >= m_content_item_full_data->get_item_count())
    {
        generate_event(_event_error, "cui:upload_content_item_component: invalid item index");
    }
    else if (m_verify_strings_task.busy())
    {
        generate_event(_event_error, "cui:upload_content_item_component: prior string verification in progress; aborting");
    }
    else
    {
        bool is_pro;
        c_controller_interface * controller = controller_get(controller_index);
        c_player_marketplace * marketplace = c_player_marketplace::get(controller_index);
        c_player_marketplace::e_subscription_status subscription_status = marketplace->get_subscription_status();
        is_pro = get_network_configuration().strings.strings_enabled;
        bool subscribed = (subscription_status == c_player_marketplace::_subscription_status_subscribed
            || subscription_status == c_player_marketplace::_subscription_status_subscribed_renew);
        c_content_item_full_data_component::s_item const * item = m_content_item_full_data->get_item(m_item_index);

        if (!controller->is_signed_in_to_live())
        {
            user_interface_error_manager_get()->post_error(0x000400CD, controller_index, false);
            generate_event(_event_warning, "cui:upload_content_item_component: controller %d not signed in to Live", controller_index);
        }
        else if (controller->is_silver_or_gold_live() && !controller->is_gold_live() && !subscribed)
        {
            if (is_pro)
            {
                user_interface_error_manager_get()->post_error(0x000400A3, controller_index, false);
            }
            else
            {
                user_interface_error_manager_get()->post_error(0x000400A4, controller_index, false);
            }
            generate_event(_event_warning, "cui:upload_content_item_component: controller %d is not Gold or Pro", controller_index);
        }
        else if (!shell_has_utility_drive())
        {
            user_interface_error_manager_get()->post_error(0x000400D3, controller_index, false);
            generate_event(_event_warning, "cui:upload_content_item_component: user does not have hdd", controller_index);
        }
        else if (item != NULL && item->platform_handle.is_valid() && item->metadata_valid)
        {
            unsigned __int64 user_xuid = controller->get_player_xuid();
            c_file_browser_catalog_data::s_catalog_quota_data const * quota_data = NULL;
            e_content_item_type type = item->metadata.general.type;

            if (m_pipe_component != NULL)
            {
                c_file_browser_pipe * pipe = m_pipe_component->get_pipe();
                if (pipe != NULL)
                {
                    c_file_browser_catalog_data * catalog_info = pipe->get_catalog_data();
                    e_file_browser_result result = catalog_info != NULL
                        ? catalog_info->get_catalog_listing_quota(user_xuid, user_xuid, &quota_data)
                        : _file_browser_result_unavailable;
                    if (result != _file_browser_result_success && result != _file_browser_result_success_cached)
                    {
                        quota_data = NULL;
                    }
                }
            }

            if (quota_data != NULL && quota_data->slots_used == quota_data->slots_total)
            {
                long error_id = subscribed ? 0x00040060 : 0x00040061;
                user_interface_error_manager_get()->post_error(error_id, controller_index, false);
                generate_event(
                    _event_warning,
                    "cui:upload_content_item_component: share has no remaining slots (%d/%d)",
                    quota_data->slots_used,
                    quota_data->slots_total);
            }
            else if (quota_data != NULL && quota_data->bytes_used + item->metadata.general.file_size > quota_data->bytes_total)
            {
                long error_id = subscribed ? 0x0004005E : 0x0004005F;
                user_interface_error_manager_get()->post_error(error_id, controller_index, false);
                generate_event(
                    _event_warning,
                    "cui:upload_content_item_component: share has insufficient space (%d + %d > %d)",
                    quota_data->bytes_used,
                    item->metadata.general.file_size,
                    quota_data->bytes_total);
            }
            else if ((type == _content_item_type_screenshot && get_network_configuration().sub_1B94.m_u8_1B94 && !item->metadata.modification_history.author_flags.test(_content_item_author_signed_in_to_live_bit))
                || (type == _content_item_type_film_clip && get_network_configuration().sub_1B94.m_u8_1B95 && !item->metadata.modification_history.author_flags.test(_content_item_author_signed_in_to_live_bit)))
            {
                user_interface_error_manager_get()->post_error(0x000400CF, controller_index, false);
                generate_event(_event_warning, "cui:upload_content_item_component: content item not signed; not uploading");
            }
            else
            {
                m_controller_index = controller_index;
                m_file_transfer = c_online_file_transfer(
                    user_xuid,
                    &item->platform_handle,
                    &item->metadata,
                    user_xuid);

                c_cui_in_progress_parameters in_progress_parameters(
                    k_upload_in_progress_title_string_id,
                    k_upload_in_progress_message_string_id);
                cui_in_progress_reference_create(
                    &m_in_progress_reference,
                    update_context,
                    m_controller_index,
                    &in_progress_parameters);

                c_static_wchar_string<16> creator_gamertag;
                c_static_wchar_string<16> modifier_gamertag;
                creator_gamertag.set_char(item->metadata.creation_history.author_name);
                modifier_gamertag.set_char(item->metadata.modification_history.author_name);

                wchar_t const * verification_strings[4];
                verification_strings[0] = creator_gamertag.get_string();
                verification_strings[1] = modifier_gamertag.get_string();
                verification_strings[2] = item->metadata.display.name;
                verification_strings[3] = item->metadata.display.description;

                m_verify_strings_task.reset();
                m_verify_strings_task.initialize(get_current_language(), verification_strings, 4);
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\upload_content_item_component.cpp"
                overlapped_task_start_internal(&m_verify_strings_task, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 351);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
            }
        }
        else
        {
            generate_event(_event_error, "cui:upload_content_item_component: can't upload item %d; metadata invalid?", m_item_index);
        }
    }
}
