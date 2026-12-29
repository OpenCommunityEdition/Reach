/* ---------- headers */

#include "omaha\interface\components\upload_autosave_queue_item_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\language.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_marketplace.h"
#include "omaha\interface\components\autosave_queue_data_component.h"
#include "omaha\interface\components\file_browser_catalog_data.h"
#include "omaha\interface\components\file_browser_pipe_component.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_property_editor.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\interface\user_interface_string_verification.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\online\files\online_file_transfer_tracker.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\autosave_queue_tasks.h"
#include "omaha\saved_games\content\content_item_metadata.h"
#include "omaha\shell\shell_xenon.h"
#include "omaha\tag_files\files.h"
#include "omaha\text\static_wchar_string.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\upload_autosave_queue_item_component.cpp"

/* ---------- constants */

enum
{
    k_upload_autosave_queue_item_component_type_name = 0x00100168,
    k_upload_autosave_queue_item_component_category = 9,
    k_upload_autosave_queue_item_property_autosave_queue_data = 0x000E0033,
    k_upload_autosave_queue_item_property_item_index = 0x000E034B,
    k_upload_autosave_queue_item_property_pipe_component = 0x000E0211,

    _string_id_uploading_title = 0x000200EE,
    _string_id_uploading_message = 0x000200EF,
    _string_id_error_description_failed_verification = 0x00040054,
    _string_id_error_name_failed_verification = 0x00040055,
    _string_id_error_creator_failed_verification = 0x00040056,
    _string_id_error_modifier_failed_verification = 0x00040057,
    _string_id_error_verification_task_failed = 0x0004005C,
    _string_id_error_share_insufficient_space_pro = 0x0004005E,
    _string_id_error_share_insufficient_space = 0x0004005F,
    _string_id_error_share_no_slots_pro = 0x00040060,
    _string_id_error_share_no_slots = 0x00040061,
    _string_id_error_not_gold_or_pro_variant_a = 0x000400A3,
    _string_id_error_not_gold_or_pro_variant_b = 0x000400A4,
    _string_id_error_not_signed_in_to_live = 0x000400CD,
    _string_id_error_no_hdd = 0x000400D3,
};

/* ---------- prototypes */

extern bool cui_property_value_get(s_cui_property_value const * property_value, c_file_browser_pipe_component ** out_pipe_component);
extern void cui_property_value_set(s_cui_property_value * property_value, c_file_browser_pipe_component * value);

/* ---------- globals */

template bool cui_get_scalar_property_by_return_value<
    c_upload_autosave_queue_item_component,
    c_autosave_queue_data_component *,
    &c_upload_autosave_queue_item_component::get_autosave_queue_data>(void const *, long, s_cui_property_value *);

template bool cui_set_scalar_property_by_value<
    c_upload_autosave_queue_item_component,
    c_autosave_queue_data_component *,
    &c_upload_autosave_queue_item_component::set_autosave_queue_data>(void *, long, s_cui_property_value const *);

template bool cui_get_scalar_property_by_return_value<
    c_upload_autosave_queue_item_component,
    long,
    &c_upload_autosave_queue_item_component::get_item_index>(void const *, long, s_cui_property_value *);

template bool cui_set_scalar_property_by_value<
    c_upload_autosave_queue_item_component,
    long,
    &c_upload_autosave_queue_item_component::set_item_index>(void *, long, s_cui_property_value const *);

template bool cui_get_scalar_property_by_return_value<
    c_upload_autosave_queue_item_component,
    c_file_browser_pipe_component *,
    &c_upload_autosave_queue_item_component::get_pipe_component>(void const *, long, s_cui_property_value *);

template bool cui_set_scalar_property_by_value<
    c_upload_autosave_queue_item_component,
    c_file_browser_pipe_component *,
    &c_upload_autosave_queue_item_component::set_pipe_component>(void *, long, s_cui_property_value const *);

static s_cui_object_property_table_entry g_upload_autosave_queue_item_component_properties[] =
{
    {
        { k_upload_autosave_queue_item_property_autosave_queue_data, _cui_property_type_component_ptr, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_upload_autosave_queue_item_component,
            c_autosave_queue_data_component *,
            &c_upload_autosave_queue_item_component::get_autosave_queue_data>,
        cui_set_scalar_property_by_value<
            c_upload_autosave_queue_item_component,
            c_autosave_queue_data_component *,
            &c_upload_autosave_queue_item_component::set_autosave_queue_data>
    },
    {
        { k_upload_autosave_queue_item_property_item_index, _cui_property_type_long, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_upload_autosave_queue_item_component,
            long,
            &c_upload_autosave_queue_item_component::get_item_index>,
        cui_set_scalar_property_by_value<
            c_upload_autosave_queue_item_component,
            long,
            &c_upload_autosave_queue_item_component::set_item_index>
    },
    {
        { k_upload_autosave_queue_item_property_pipe_component, _cui_property_type_component_ptr, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_upload_autosave_queue_item_component,
            c_file_browser_pipe_component *,
            &c_upload_autosave_queue_item_component::get_pipe_component>,
        cui_set_scalar_property_by_value<
            c_upload_autosave_queue_item_component,
            c_file_browser_pipe_component *,
            &c_upload_autosave_queue_item_component::set_pipe_component>
    }
};

s_cui_component_description const c_cui_class_component_description<c_upload_autosave_queue_item_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_upload_autosave_queue_item_component_type_name,
    k_upload_autosave_queue_item_component_category,
    &cui_component_create<c_upload_autosave_queue_item_component>,
    &cui_component_clone<c_upload_autosave_queue_item_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_upload_autosave_queue_item_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_upload_autosave_queue_item_component_properties,
    sizeof(g_upload_autosave_queue_item_component_properties) / sizeof(g_upload_autosave_queue_item_component_properties[0]));

/* ---------- public code */

c_upload_autosave_queue_item_component::c_upload_autosave_queue_item_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_upload_autosave_queue_item_component>::get(),
        c_cui_class_property_table<c_upload_autosave_queue_item_component>::get_instance()),
    m_autosave_queue_data(NULL),
    m_item_index(NONE),
    m_controller_index(k_no_controller),
    m_pipe_component(NULL),
    m_transfer(),
    m_in_progress_reference(),
    m_verify_strings_task()
{
}

c_upload_autosave_queue_item_component::c_upload_autosave_queue_item_component(c_upload_autosave_queue_item_component const & other) :
    c_event_handler_component(other),
    m_autosave_queue_data(other.m_autosave_queue_data),
    m_item_index(other.m_item_index),
    m_controller_index(other.m_controller_index),
    m_pipe_component(other.m_pipe_component),
    m_transfer(other.m_transfer),
    m_in_progress_reference(other.m_in_progress_reference),
    m_verify_strings_task(other.m_verify_strings_task)
{
}

c_upload_autosave_queue_item_component::~c_upload_autosave_queue_item_component(void)
{
    if (m_verify_strings_task.busy())
    {
        overlapped_task_block_until_finished(&m_verify_strings_task);
    }
}

/* ---------- private code */

void c_upload_autosave_queue_item_component::do_update(c_cui_update_context * update_context)
{
    c_event_handler_component::do_update(update_context);

    if (!m_verify_strings_task.busy() && m_transfer.get_type() == s_online_file_transfer_types::_type_upload)
    {
        m_in_progress_reference.destroy();

        if (m_verify_strings_task.get_task_state() == _overlapped_task_state_succeeded)
        {
            bool description_ok;
            s_content_item_metadata region;
            bool chunk;
            bool volume;
            bool handle;
            volume = m_verify_strings_task.string_passed_verification(0);
            handle = m_verify_strings_task.string_passed_verification(1);
            chunk = m_verify_strings_task.string_passed_verification(2);
            description_ok = m_verify_strings_task.string_passed_verification(3);
            m_transfer.get_metadata(&region);

            if (!volume)
            {
                user_interface_error_manager_get()->post_error(_string_id_error_creator_failed_verification, m_controller_index, false);
                generate_event(_event_warning, "cui:upload_autosave_queue_item_component: creator gamertag failed string verification");
            }
            else if (!handle)
            {
                user_interface_error_manager_get()->post_error(_string_id_error_modifier_failed_verification, m_controller_index, false);
                generate_event(_event_warning, "cui:upload_autosave_queue_item_component: modifier gamertag failed string verification");
            }
            else if (!chunk && !user_interface_verify_string(region.display.name))
            {
                user_interface_error_manager_get()->post_error(_string_id_error_name_failed_verification, m_controller_index, false);
                generate_event(_event_warning, "cui:upload_autosave_queue_item_component: name failed string verification");
            }
            else if (!description_ok && !user_interface_verify_string(region.display.description))
            {
                user_interface_error_manager_get()->post_error(_string_id_error_description_failed_verification, m_controller_index, false);
                generate_event(_event_warning, "cui:upload_autosave_queue_item_component: description failed string verification");
            }
            else
            {
                online_file_transfer_tracker_get()->enqueue_insert(m_transfer);
            }
        }
        else
        {
            user_interface_error_manager_get()->post_error(_string_id_error_verification_task_failed, m_controller_index, false);
            generate_event(_event_error, "cui:upload_autosave_queue_item_component: string verification task failed");
        }

        m_transfer = c_online_file_transfer();
    }
}

void c_upload_autosave_queue_item_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    c_input_event_component const * tier = cui_dynamic_cast<c_input_event_component const *>(event);
    e_controller_index array = tier != NULL
        ? tier->get_controller_index()
        : c_enum<e_controller_index, short, k_no_controller, k_any_controller>(k_no_controller);

    if (!VALID_CONTROLLER(array))
    {
        generate_event(_event_error, "cui:upload_autosave_queue_item_component: invalid controller");
    }
    else if (m_autosave_queue_data == NULL)
    {
        generate_event(_event_error, "cui:upload_autosave_queue_item_component: missing autosave queue data");
    }
    else if (m_item_index < 0 || m_item_index >= m_autosave_queue_data->get_item_count())
    {
        generate_event(_event_error, "cui:upload_autosave_queue_item_component: invalid item index");
    }
    else if (m_verify_strings_task.busy())
    {
        generate_event(_event_error, "cui:upload_autosave_queue_item_component: prior string verification in progress; aborting");
    }
    else
    {
        c_controller_interface * buffer = controller_get(array);
        c_player_marketplace * list = c_player_marketplace::get(array);
        c_player_marketplace::e_subscription_status subscription_status = list->get_subscription_status();
        bool is_strings_enabled;
        bool subscribed;
        is_strings_enabled = get_network_configuration().strings.strings_enabled;
        subscribed = subscription_status == c_player_marketplace::_subscription_status_subscribed ||
            subscription_status == c_player_marketplace::_subscription_status_subscribed_renew;
        s_autosave_queue_item const * cluster = m_autosave_queue_data->get_item(m_item_index);

        if (!buffer->is_signed_in_to_live())
        {
            user_interface_error_manager_get()->post_error(_string_id_error_not_signed_in_to_live, array, false);
            generate_event(_event_warning, "cui:upload_autosave_queue_item_component: controller %d not signed in to Live", array);
        }
        else if (buffer->is_silver_or_gold_live() && !buffer->is_gold_live() && !subscribed)
        {
            if (is_strings_enabled)
            {
                user_interface_error_manager_get()->post_error(_string_id_error_not_gold_or_pro_variant_a, array, false);
            }
            else
            {
                user_interface_error_manager_get()->post_error(_string_id_error_not_gold_or_pro_variant_b, array, false);
            }
            generate_event(_event_warning, "cui:upload_autosave_queue_item_component: controller %d is not Gold or Pro", array);
        }
        else if (!shell_has_utility_drive())
        {
            user_interface_error_manager_get()->post_error(_string_id_error_no_hdd, array, false);
            generate_event(_event_warning, "cui:upload_autosave_queue_item_component: user does not have hdd", array);
        }
        else if (cluster != NULL && content_item_metadata_valid(&cluster->metadata))
        {
            unsigned __int64 user_xuid = buffer->get_player_xuid();
            c_file_browser_catalog_data::s_catalog_quota_data const * quota = NULL;

            if (m_pipe_component != NULL)
            {
                c_file_browser_pipe * mask = m_pipe_component->get_pipe();
                if (mask != NULL)
                {
                    c_file_browser_catalog_data * secondary = mask->get_catalog_data();
                    e_file_browser_result record = secondary != NULL
                        ? secondary->get_catalog_listing_quota(user_xuid, user_xuid, &quota)
                        : _file_browser_result_unavailable;
                    if (record != _file_browser_result_success && record != _file_browser_result_success_cached)
                    {
                        quota = NULL;
                    }
                }
            }

            if (quota != NULL && quota->slots_used == quota->slots_total)
            {
                long low = subscribed ? _string_id_error_share_no_slots_pro : _string_id_error_share_no_slots;
                user_interface_error_manager_get()->post_error(low, array, false);
                generate_event(_event_warning, "cui:upload_autosave_queue_item_component: share has no remaining slots (%d/%d)", quota->slots_used, quota->slots_total);
            }
            else if (quota != NULL && quota->bytes_used + cluster->metadata.general.file_size > quota->bytes_total)
            {
                long low = subscribed ? _string_id_error_share_insufficient_space_pro : _string_id_error_share_insufficient_space;
                user_interface_error_manager_get()->post_error(low, array, false);
                generate_event(_event_warning, "cui:upload_autosave_queue_item_component: share has insufficient space (%d + %d > %d)", quota->bytes_used, cluster->metadata.general.file_size, quota->bytes_total);
            }
            else
            {
                m_controller_index = array;

                s_static_string<256> layer;
                file_reference_get_path(&cluster->file, layer.get_buffer(), 256);

                m_transfer = c_online_file_transfer(user_xuid, layer.get_string(), &cluster->metadata, user_xuid);

                c_cui_in_progress_parameters entry(_string_id_uploading_title, _string_id_uploading_message);
                cui_in_progress_reference_create(&m_in_progress_reference, update_context, m_controller_index, &entry);

                c_static_wchar_string<16> sector;
                c_static_wchar_string<16> candidate;
                sector.set_char(cluster->metadata.creation_history.author_name);
                candidate.set_char(cluster->metadata.modification_history.author_name);

                wchar_t const * strings[4] =
                {
                    sector.get_string(),
                    candidate.get_string(),
                    cluster->metadata.display.name,
                    cluster->metadata.display.description
                };

                m_verify_strings_task.reset();
                m_verify_strings_task.initialize(get_current_language(), strings, 4);
                overlapped_task_start_internal(&m_verify_strings_task, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 334);
            }
        }
        else
        {
            generate_event(_event_error, "cui:upload_autosave_queue_item_component: can't upload item %d; metadata invalid?", m_item_index);
        }
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
