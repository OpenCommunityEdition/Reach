#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\recommendation_listing_component.cpp"

/* ---------- headers */

#include "omaha\interface\components\recommendation_listing_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "interfacelib\file_browser_new_item_data.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\components\file_browser_details_cache.h"
#include "omaha\interface\components\file_browser_pipe_component.h"
#include "omaha\interface\components\file_browser_recommendation_data.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\math\integer_math.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\shell\shell_xenon.h"

#include <string.h>

/* ---------- constants */

enum
{
    k_recommendation_listing_component_type_name = 0x00100111,
    k_recommendation_listing_component_category = 9,
    k_error_recommendation_lsp_failure = 0x0004004D,

    k_recommendation_listing_property_controller = 0x000E01F0,
    k_recommendation_listing_property_category = 0x000E0212,
    k_recommendation_listing_property_pipe_component = 0x000E0568,
    k_recommendation_listing_property_always_refresh = 0x000E001D,
};

/* ---------- definitions */

/* ---------- prototypes */

extern bool online_xuid_is_guest_account(unsigned __int64 xuid);

/* ---------- globals */

static s_cui_object_property_table_entry g_recommendation_listing_component_properties[] =
{
    {
        { k_recommendation_listing_property_controller, _cui_property_type_long, 1, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_recommendation_listing_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller>,
            &c_recommendation_listing_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<
            c_recommendation_listing_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller>,
            &c_recommendation_listing_component::set_driving_controller_index>,
    },
    {
        { k_recommendation_listing_property_category, _cui_property_type_long, 1, &g_content_item_category_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_file_manager_listing_component,
            c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count>,
            &c_file_manager_listing_component::get_category>,
        cui_set_scalar_property_by_value<
            c_file_manager_listing_component,
            c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count>,
            &c_file_manager_listing_component::set_category>,
    },
    {
        { k_recommendation_listing_property_pipe_component, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_recommendation_listing_component,
            c_screen_pipe_component *,
            &c_recommendation_listing_component::get_pipe_component>,
        cui_set_scalar_property_by_value<
            c_recommendation_listing_component,
            c_screen_pipe_component *,
            &c_recommendation_listing_component::set_pipe_component>,
    },
    {
        { k_recommendation_listing_property_always_refresh, _cui_property_type_bool, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_recommendation_listing_component,
            bool,
            &c_recommendation_listing_component::get_always_refresh>,
        cui_set_scalar_property_by_value<
            c_recommendation_listing_component,
            bool,
            &c_recommendation_listing_component::set_always_refresh>,
    },
};

template<>
s_cui_component_description const c_cui_class_component_description<c_recommendation_listing_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_file_manager_listing_component>::get()),
    k_recommendation_listing_component_type_name,
    k_recommendation_listing_component_category,
    cui_component_create<c_recommendation_listing_component>,
    cui_component_clone<c_recommendation_listing_component>,
    cui_component_destroy,
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_recommendation_listing_component>::g_instance(
    g_recommendation_listing_component_properties,
    NUMBEROF(g_recommendation_listing_component_properties));

/* ---------- public code */

c_recommendation_listing_component::c_recommendation_listing_component(void) :
    c_file_manager_listing_component(
        c_cui_class_component_description<c_recommendation_listing_component>::get(),
        c_cui_class_property_table<c_recommendation_listing_component>::get_instance()),
    m_enumeration_state(_enumeration_state_none),
    m_driving_controller_index(_controller_0),
    m_user_xuid(0),
    m_always_refresh(false),
    m_refresh_requested(false),
    m_recommendation_summary_listing_valid(false),
    m_recommendation_summary_listing_complete(false),
    m_recommendation_listing_valid(false),
    m_recommendation_listing_complete(false),
    m_pipe_component(NULL),
    m_transfer_enumerator()
{
}

c_recommendation_listing_component::c_recommendation_listing_component(
    c_recommendation_listing_component const & other) :
    c_file_manager_listing_component(other),
    m_enumeration_state(other.m_enumeration_state),
    m_driving_controller_index(other.m_driving_controller_index),
    m_user_xuid(other.m_user_xuid),
    m_always_refresh(other.m_always_refresh),
    m_refresh_requested(other.m_refresh_requested),
    m_recommendation_summary_listing_valid(other.m_recommendation_summary_listing_valid),
    m_recommendation_summary_listing_complete(other.m_recommendation_summary_listing_complete),
    m_recommendation_listing_valid(other.m_recommendation_listing_valid),
    m_recommendation_listing_complete(other.m_recommendation_listing_complete),
    m_pipe_component(other.m_pipe_component),
    m_transfer_enumerator()
{
    memcpy(&m_recommendation_summary_listing, &other.m_recommendation_summary_listing, sizeof(m_recommendation_summary_listing));
    memcpy(&m_transfer_statuses, &other.m_transfer_statuses, sizeof(m_transfer_statuses));
    memcpy(&m_recommendation_listing, &other.m_recommendation_listing, sizeof(m_recommendation_listing));
}

unsigned __int64 c_recommendation_listing_component::get_owner_id(void) const
{
    return m_user_xuid;
}

unsigned __int64 c_recommendation_listing_component::get_share_id(void) const
{
    return get_owner_id();
}

bool c_recommendation_listing_component::file_share_is_owned_by_current_user(void) const
{
    return false;
}

long c_recommendation_listing_component::get_page_item_count(void) const
{
    return k_page_item_count;
}

long c_recommendation_listing_component::get_page_count(void) const
{
    return 1;
}

c_enum<c_file_manager_listing_component::e_enumeration_state, unsigned char, 0, c_file_manager_listing_component::k_enumeration_state_count>
c_recommendation_listing_component::get_enumeration_state(void) const
{
    return c_enum<e_enumeration_state, unsigned char, 0, k_enumeration_state_count>(m_enumeration_state);
}

long c_recommendation_listing_component::get_item_count(void) const
{
    long result = 0;
    if (s_online_file_recommendations_listing const * recommendation_listing = get_recommendation_listing())
    {
        if (recommendation_listing->entry_count < c_online_file_recommendations_fetch::k_max_entry_count)
        {
            result = int_min<long>(c_online_file_recommendations_fetch::k_max_entry_count, recommendation_listing->first_entry_index + recommendation_listing->entry_count);
        }
    }
    if (m_enumeration_state == _enumeration_state_failed)
    {
        result = 0;
    }
    return result;
}

bool c_recommendation_listing_component::get_item_is_new(long item_index) const
{
    return false;
}

s_online_file_metadata const * c_recommendation_listing_component::get_item_metadata(long element_index) const
{
    s_online_file_metadata const * result = NULL;
    if (s_online_file_recommendations_listing const * recommendation_listing = get_recommendation_listing(element_index))
    {
        vassert_tag_debug_untracked_jul_11_2011(
            431,
            ITERATOR_IN_RANGE(element_index, recommendation_listing->first_entry_index, recommendation_listing->first_entry_index + recommendation_listing->entry_count),
            "IN_RANGE_ARRAY(element_index, recommendation_listing->entry_first_index, recommendation_listing->entry_first_index+recommendation_listing->entry_count)");
        result = &recommendation_listing->entries[element_index - recommendation_listing->first_entry_index];
    }
    return result;
}

c_enum<c_file_manager_listing_component::e_transfer_state, unsigned char, 0, c_file_manager_listing_component::k_transfer_state_count>
c_recommendation_listing_component::get_item_slot_type(long item_index) const
{
    return c_enum<e_transfer_state, unsigned char, 0, k_transfer_state_count>(_transfer_state_empty);
}

e_content_item_type c_recommendation_listing_component::get_item_type(long item_index) const
{
    s_online_file_metadata const * metadata = get_item_metadata(item_index);
    e_content_item_type result = k_content_item_type_none;
    if (metadata != NULL)
    {
        result = metadata->general.type;
    }
    return result;
}

e_content_item_category c_recommendation_listing_component::get_item_file_category(long item_index) const
{
    s_online_file_metadata const * metadata = get_item_metadata(item_index);
    e_content_item_category result = k_content_item_category_none;
    if (metadata != NULL)
    {
        result = content_item_metadata_get_category(metadata->general.type);
    }
    return result;
}

wchar_t const * c_recommendation_listing_component::get_item_name(long item_index) const
{
    s_online_file_metadata const * item_metadata = get_item_metadata(item_index);
    wchar_t const * name = NULL;
    if (item_metadata != NULL)
    {
        name = item_metadata->display.name;
    }
    return name;
}

wchar_t const * c_recommendation_listing_component::get_item_description(long item_index) const
{
    s_online_file_metadata const * item_metadata = get_item_metadata(item_index);
    wchar_t const * item_description = NULL;
    if (item_metadata != NULL)
    {
        item_description = item_metadata->display.description;
    }
    return item_description;
}

char const * c_recommendation_listing_component::get_item_authored_by(long item_index) const
{
    s_online_file_metadata const * item_metadata = get_item_metadata(item_index);
    char const * author = NULL;
    if (item_metadata != NULL)
    {
        author = item_metadata->creation_history.author_name;
    }
    return author;
}

char const * c_recommendation_listing_component::get_item_modified_by(long item_index) const
{
    s_online_file_metadata const * item_metadata = get_item_metadata(item_index);
    char const * author = NULL;
    if (item_metadata != NULL)
    {
        author = item_metadata->modification_history.author_name;
    }
    return author;
}

char const * c_recommendation_listing_component::get_item_recommended_by(long item_index) const
{
    return "Todo: Recommended by";
}

bool c_recommendation_listing_component::is_item_tag_busy(long item_index) const
{
    bool busy = false;
    s_online_file_metadata const * metadata = get_item_metadata(item_index);
    c_file_browser_pipe * file_browser_pipe = m_pipe_component != NULL
        ? m_pipe_component->get_pipe()
        : NULL;
    c_file_browser_details_cache * details_cache = file_browser_pipe != NULL
        ? file_browser_pipe->get_details_cache()
        : NULL;
    if (metadata != NULL && details_cache != NULL)
    {
        long tag_count;
        e_file_browser_result result = details_cache->get_tag_count(
            m_user_xuid,
            m_user_xuid,
            metadata->general.unique_id,
            &tag_count);
        switch (result)
        {
        case _file_browser_result_in_progress:
        case _file_browser_result_success_cached:
            busy = true;
            break;
        }
    }
    return busy;
}

long c_recommendation_listing_component::get_item_tag_count(long item_index) const
{
    long count = 0;
    s_online_file_metadata const * metadata = get_item_metadata(item_index);
    c_file_browser_pipe * file_browser_pipe = m_pipe_component != NULL
        ? m_pipe_component->get_pipe()
        : NULL;
    c_file_browser_details_cache * details_cache = file_browser_pipe != NULL
        ? file_browser_pipe->get_details_cache()
        : NULL;
    if (metadata != NULL && details_cache != NULL)
    {
        details_cache->get_tag_count(
            m_user_xuid,
            m_user_xuid,
            metadata->general.unique_id,
            &count);
    }
    return count;
}

s_online_file_tag const * c_recommendation_listing_component::get_item_tag(long item_index, long tag_index) const
{
    s_online_file_tag const * tag = NULL;
    s_online_file_metadata const * metadata = get_item_metadata(item_index);
    c_file_browser_pipe * file_browser_pipe = m_pipe_component != NULL
        ? m_pipe_component->get_pipe()
        : NULL;
    c_file_browser_details_cache * details_cache = file_browser_pipe != NULL
        ? file_browser_pipe->get_details_cache()
        : NULL;
    if (metadata != NULL && details_cache != NULL)
    {
        details_cache->get_tag(
            m_user_xuid,
            m_user_xuid,
            metadata->general.unique_id,
            tag_index,
            &tag);
    }
    return tag;
}

c_enum<s_online_file_transfer_types::e_type, char, s_online_file_transfer_types::_type_none, s_online_file_transfer_types::k_type_count>
c_recommendation_listing_component::get_item_transfer_type(long item_index) const
{
    s_online_file_metadata const * item_metadata = get_item_metadata(item_index);
    c_enum<s_online_file_transfer_types::e_type, char, s_online_file_transfer_types::_type_none, s_online_file_transfer_types::k_type_count> transfer_status(s_online_file_transfer_types::_type_none);
    if (item_metadata != NULL)
    {
        c_enum<s_online_file_transfer_types::e_type, char, s_online_file_transfer_types::_type_none, s_online_file_transfer_types::k_type_count> item_transfer_status(
            m_transfer_statuses[item_index].transfer_type);
        transfer_status = item_transfer_status;
    }
    return transfer_status;
}

c_enum<s_online_file_transfer_types::e_status, char, s_online_file_transfer_types::_status_none, s_online_file_transfer_types::k_status_count>
c_recommendation_listing_component::get_item_transfer_status(long item_index) const
{
    s_online_file_metadata const * item_metadata = get_item_metadata(item_index);
    c_enum<s_online_file_transfer_types::e_status, char, s_online_file_transfer_types::_status_none, s_online_file_transfer_types::k_status_count> transfer_status(s_online_file_transfer_types::_status_none);
    if (item_metadata != NULL)
    {
        c_enum<s_online_file_transfer_types::e_status, char, s_online_file_transfer_types::_status_none, s_online_file_transfer_types::k_status_count> item_transfer_status(
            m_transfer_statuses[item_index].transfer_status);
        transfer_status = item_transfer_status;
    }
    return transfer_status;
}

float c_recommendation_listing_component::get_item_transfer_progress(long item_index) const
{
    s_online_file_metadata const * item_metadata = get_item_metadata(item_index);
    float progress = 0.0f;
    if (item_metadata != NULL)
    {
        progress = m_transfer_statuses[item_index].transfer_progress;
    }
    return progress;
}

long c_recommendation_listing_component::get_item_bungie_rating(long item_index) const
{
    s_online_file_metadata const * item_metadata = get_item_metadata(item_index);
    long rating = 0;
    if (item_metadata != NULL)
    {
        rating = item_metadata->general.m_pad_13[0];
    }
    return rating;
}

long c_recommendation_listing_component::get_item_downloads(long item_index) const
{
    s_online_file_metadata const * item_metadata = get_item_metadata(item_index);
    long downloads = 0;
    if (item_metadata != NULL)
    {
        downloads = *reinterpret_cast<long const *>(item_metadata->general.m_pad_13 + 5);
    }
    return downloads;
}

long c_recommendation_listing_component::get_item_size(long item_index) const
{
    s_online_file_metadata const * item_metadata = get_item_metadata(item_index);
    long file_size = -1;
    if (item_metadata != NULL)
    {
        file_size = item_metadata->general.file_size;
    }
    return file_size;
}

long c_recommendation_listing_component::get_item_date(long item_index) const
{
    s_online_file_metadata const * item_metadata = get_item_metadata(item_index);
    long item_date = -1;
    if (item_metadata != NULL)
    {
        item_date = static_cast<long>(item_metadata->modification_history.timestamp);
    }
    return item_date;
}

long c_recommendation_listing_component::get_item_length(long item_index) const
{
    s_online_file_metadata const * item_metadata = get_item_metadata(item_index);
    long length = -1;
    if (item_metadata != NULL)
    {
        length = item_metadata->film.length_seconds;
    }
    return length;
}

long c_recommendation_listing_component::get_item_map_id(long item_index) const
{
    s_online_file_metadata const * item_metadata = get_item_metadata(item_index);
    long map_identifier = -1;
    if (item_metadata != NULL)
    {
        map_identifier = item_metadata->general.map_id;
    }
    return map_identifier;
}

c_enum<e_controller_index, short, k_no_controller, k_any_controller>
c_recommendation_listing_component::get_driving_controller_index(void) const
{
    return c_enum<e_controller_index, short, k_no_controller, k_any_controller>(m_driving_controller_index);
}

void c_recommendation_listing_component::set_driving_controller_index(
    c_enum<e_controller_index, short, k_no_controller, k_any_controller> driving_controller_index)
{
    m_driving_controller_index = driving_controller_index;
}

c_screen_pipe_component * c_recommendation_listing_component::get_pipe_component(void) const
{
    return m_pipe_component;
}

void c_recommendation_listing_component::set_pipe_component(c_screen_pipe_component * pipe_component)
{
    m_pipe_component = cui_dynamic_cast<c_file_browser_pipe_component *>(pipe_component);
}

bool c_recommendation_listing_component::get_always_refresh(void) const
{
    return m_always_refresh;
}

void c_recommendation_listing_component::set_always_refresh(bool always_refresh)
{
    m_always_refresh = always_refresh;
}

/* ---------- private code */

void c_recommendation_listing_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        update_internal();
    }
}

void c_recommendation_listing_component::initialize_internal(void)
{
    bool valid_user = false;
    c_file_browser_pipe * pipe = m_pipe_component != NULL ? m_pipe_component->get_pipe() : NULL;
    c_file_browser_recommendation_data * recommendation_data = pipe != NULL ? pipe->get_recommendation_data() : NULL;

    m_user_xuid = 0;
    if (VALID_CONTROLLER(m_driving_controller_index))
    {
        c_controller_interface * controller = controller_get(m_driving_controller_index);
        m_user_xuid = controller->get_player_xuid();
        valid_user = controller->is_silver_or_gold_live()
            && !online_xuid_is_guest_account(controller->get_player_xuid())
            && shell_has_utility_drive();
    }

    if (m_user_xuid != 0 && recommendation_data != NULL && valid_user)
    {
        m_enumeration_state = _enumeration_state_in_progress;
        recommendation_data->clear_failures();
        m_recommendation_summary_listing_valid = false;
        m_recommendation_summary_listing_complete = false;
        m_recommendation_listing_valid = false;
        m_recommendation_listing_complete = false;
    }
}

void c_recommendation_listing_component::update_internal(void)
{
    if (!VALID_CONTROLLER(m_driving_controller_index))
    {
        static long s_no_controller_warning_count = 0;
        if (s_no_controller_warning_count++ < 1)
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
        update_transfers();
    }
}

void c_recommendation_listing_component::update_user(void)
{
}

void c_recommendation_listing_component::update_enumeration(void)
{
    if (m_enumeration_state == _enumeration_state_in_progress)
    {
        if (!m_recommendation_summary_listing_complete)
        {
            s_online_file_summary_listing_entry const * summary_listing;
            e_file_browser_result result = fetch_recommendation_summary_listing(m_user_xuid, &summary_listing);
            switch (result)
            {
            case _file_browser_result_success:
            case _file_browser_result_success_cached:
                memcpy(&m_recommendation_summary_listing, summary_listing, sizeof(m_recommendation_summary_listing));
                m_recommendation_summary_listing_valid = true;
                m_recommendation_summary_listing_complete = (result == _file_browser_result_success);
                break;

            case _file_browser_result_unavailable:
                m_enumeration_state = _enumeration_state_failed;
                if (VALID_CONTROLLER(m_driving_controller_index) && m_always_refresh)
                {
                    user_interface_error_manager_get()->post_error(
                        k_error_recommendation_lsp_failure,
                        m_driving_controller_index,
                        false);
                    generate_event(_event_warning, "cui:recommendation_listing_downloader: failed to contact LSP");
                }
                break;
            }
        }
        if (!m_recommendation_listing_complete)
        {
            s_online_file_recommendations_listing const * recommendation_listing;
            e_file_browser_result result = fetch_recommendation_listing(m_user_xuid, &recommendation_listing);
            switch (result)
            {
            case _file_browser_result_success:
            case _file_browser_result_success_cached:
                assert_tag_debug_untracked_jul_11_2011(277, recommendation_listing);
                m_recommendation_listing.first_entry_index = 0;
                m_recommendation_listing.entry_count = 0;
                if (recommendation_listing != NULL)
                {
                    for (long entry_index = 0; entry_index < recommendation_listing->entry_count; ++entry_index)
                    {
                        if (m_page_index == k_content_item_category_none
                            || content_item_metadata_get_category(recommendation_listing->entries[entry_index].general.type) == m_page_index)
                        {
                            m_recommendation_listing.entries[m_recommendation_listing.entry_count] = recommendation_listing->entries[entry_index];
                            ++m_recommendation_listing.entry_count;
                        }
                    }
                }
                m_recommendation_listing_valid = true;
                m_recommendation_listing_complete = (result == _file_browser_result_success);
                if (VALID_CONTROLLER(m_driving_controller_index) && m_always_refresh)
                {
                    c_file_browser_pipe * pipe = m_pipe_component != NULL ? m_pipe_component->get_pipe() : NULL;
                    c_file_browser_new_item_data * new_item_data = pipe != NULL ? pipe->get_new_item_data() : NULL;
                    if (new_item_data != NULL)
                    {
                        new_item_data->viewed_recommended(m_driving_controller_index);
                    }
                }
                break;

            case _file_browser_result_unavailable:
                m_enumeration_state = _enumeration_state_failed;
                if (VALID_CONTROLLER(m_driving_controller_index) && m_always_refresh)
                {
                    user_interface_error_manager_get()->post_error(
                        k_error_recommendation_lsp_failure,
                        m_driving_controller_index,
                        false);
                    generate_event(_event_warning, "cui:recommendation_listing_downloader: failed to contact LSP");
                }
                break;
            }
        }
        if (m_recommendation_summary_listing_complete && m_recommendation_listing_complete)
        {
            m_enumeration_state = _enumeration_state_succeeded;
        }
    }
}

void c_recommendation_listing_component::update_transfers(void)
{
    long entry_count = 0;
    s_online_file_recommendations_listing const * recommendation_listing = get_recommendation_listing();
    if (recommendation_listing != NULL)
    {
        m_transfer_enumerator.set_controller_index(m_driving_controller_index);
        m_transfer_enumerator.update();
        entry_count = recommendation_listing->entry_count;
        s_online_file_metadata const * metadata;
        c_online_file_transfer const * transfer;
        for (long entry_index = 0; entry_index < recommendation_listing->entry_count; ++entry_index)
        {
            metadata = &recommendation_listing->entries[entry_index];
            transfer = metadata != NULL
                ? m_transfer_enumerator.get_by_online_file_metadata(metadata)
                : NULL;
            if (transfer != NULL)
            {
                m_transfer_statuses[entry_index].transfer_type = transfer->get_type();
                m_transfer_statuses[entry_index].transfer_status = transfer->get_status();
                m_transfer_statuses[entry_index].transfer_progress = transfer->get_progress();
            }
            else
            {
                m_transfer_statuses[entry_index].transfer_type = s_online_file_transfer_types::_type_none;
                m_transfer_statuses[entry_index].transfer_status = s_online_file_transfer_types::_status_none;
                m_transfer_statuses[entry_index].transfer_progress = 0.0f;
            }
        }
    }
    for (long entry_index = entry_count; entry_index < c_online_file_recommendations_fetch::k_max_entry_count; ++entry_index)
    {
        m_transfer_statuses[entry_index].transfer_type = s_online_file_transfer_types::_type_none;
        m_transfer_statuses[entry_index].transfer_status = s_online_file_transfer_types::_status_none;
        m_transfer_statuses[entry_index].transfer_progress = 0.0f;
    }
}

s_online_file_summary_listing_entry const * c_recommendation_listing_component::get_recommendation_summary_listing(void) const
{
    s_online_file_summary_listing_entry const * result = NULL;
    if (m_recommendation_summary_listing_valid)
    {
        result = &m_recommendation_summary_listing;
    }
    return result;
}

s_online_file_recommendations_listing const * c_recommendation_listing_component::get_recommendation_listing(void) const
{
    s_online_file_recommendations_listing const * result = NULL;
    if (m_recommendation_listing_valid)
    {
        result = &m_recommendation_listing;
    }
    return result;
}

s_online_file_recommendations_listing const * c_recommendation_listing_component::get_recommendation_listing(long element_index) const
{
    s_online_file_recommendations_listing const * result = NULL;
    s_online_file_recommendations_listing const * recommendation_listing = get_recommendation_listing();
    if (recommendation_listing != NULL
        && element_index >= recommendation_listing->first_entry_index
        && element_index < recommendation_listing->first_entry_index + recommendation_listing->entry_count)
    {
        result = recommendation_listing;
    }
    return result;
}

e_file_browser_result c_recommendation_listing_component::fetch_recommendation_summary_listing(
    unsigned __int64 user_xuid,
    s_online_file_summary_listing_entry const ** out_summary_listing)
{
    e_file_browser_result result = _file_browser_result_failed;
    c_file_browser_pipe * pipe = m_pipe_component != NULL ? m_pipe_component->get_pipe() : NULL;
    c_file_browser_recommendation_data * recommendation_data = pipe != NULL ? pipe->get_recommendation_data() : NULL;
    *out_summary_listing = NULL;

    if (recommendation_data != NULL)
    {
        result = recommendation_data->get_recommendation_summary_listing_entry(user_xuid, user_xuid, out_summary_listing);
        if (result == _file_browser_result_failed)
        {
            recommendation_data->request_recommendation_listing_entry(m_driving_controller_index, user_xuid, user_xuid);
        }
    }
    return result;
}

e_file_browser_result c_recommendation_listing_component::fetch_recommendation_listing(
    unsigned __int64 user_xuid,
    s_online_file_recommendations_listing const ** out_listing)
{
    e_file_browser_result result = _file_browser_result_failed;
    c_file_browser_pipe * pipe = m_pipe_component != NULL ? m_pipe_component->get_pipe() : NULL;
    c_file_browser_recommendation_data * recommendation_data = pipe != NULL ? pipe->get_recommendation_data() : NULL;
    *out_listing = NULL;

    if (recommendation_data != NULL)
    {
        result = recommendation_data->get_recommendation_listing_entry(user_xuid, user_xuid, out_listing);
        if (result == _file_browser_result_failed
            || (result == _file_browser_result_success && m_always_refresh && !m_refresh_requested))
        {
            m_refresh_requested = recommendation_data->request_recommendation_listing_entry(m_driving_controller_index, user_xuid, user_xuid);
            if (result == _file_browser_result_success)
            {
                result = _file_browser_result_success_cached;
            }
        }
    }
    return result;
}
