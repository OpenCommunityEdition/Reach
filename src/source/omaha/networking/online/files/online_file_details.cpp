#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\files\\online_file_details.cpp"

/* ---------- headers */

#include "omaha\networking\online\files\online_file_details.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\language.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\online\files\online_file_summary_listing.h"
#include "omaha\networking\online\files\online_file_tag.h"
#include "omaha\networking\online\online_url.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool c_online_file_details::start_download(void)
{
#line 26
    assert_tag_debug_untracked_jul_11_2011(26, m_user_xuid);
    assert_tag_debug_untracked_jul_11_2011(27, m_server_file_id);
    c_url_string url;
    m_listing = NULL;
    online_url_make_shared_files_get_details(&url, m_user_xuid, m_share_id, m_server_file_id, get_current_language_suffix(false));
    c_network_http_request_description description(url.get_string(), _http_request_type_get);
    return m_request.start(&description, _online_lsp_service_type_mass_storage);
}

void c_online_file_details::update(void)
{
    if (m_request.is_busy())
    {
        long response_size = 0;
        e_network_http_request_result result = m_request.get_status(&response_size, NULL, NULL);
        if (result == _network_http_request_result_succeeded && response_size != 0)
        {
            if (process_response(response_size))
            {
                generate_event(_event_message, "online_files:file_details: succeeded");
            }
            else
            {
                generate_event(_event_error, "online_files:file_details: invalid response");
            }
        }
        else if (result == _network_http_request_result_failed)
        {
            generate_event(_event_error, "online_files:file_details: failed");
        }
    }
}

void c_online_file_details::get_tag(unsigned int tag_index, s_online_file_tag * out_tag) const
{
#line 178
    assert_tag_debug_untracked_jul_11_2011(178, VALID_INDEX(tag_index, get_tag_count()));
    assert_tag_debug_untracked_jul_11_2011(179, out_tag);
    s_online_file_listing_entry const * entry = reinterpret_cast<s_online_file_listing_entry const *>(m_listing + 1);
    s_online_file_details_tag const * tag = reinterpret_cast<s_online_file_details_tag const *>(reinterpret_cast<char const *>(entry + 1) + entry->screenshot_size) + tag_index;
    csstrnzcpy(out_tag->value, tag->tag_string, sizeof(out_tag->value));
}

unsigned char const * c_online_file_details::get_screenshot(void) const
{
    unsigned char const * result = NULL;
    if (m_listing)
    {
        s_online_file_listing_entry const * entry = reinterpret_cast<s_online_file_listing_entry const *>(m_listing + 1);
        result = reinterpret_cast<unsigned char const *>(entry + 1);
    }
    return result;
}

/* ---------- private code */

bool c_online_file_details::process_response(long response_size)
{
    char const * buffer = m_request.get_response_buffer();
    long buffer_count = response_size;
    bool byte_swapped = false;
    long chunk_size = 0;
    bool valid_response = false;
    if (network_blf_verify_start_of_file(buffer, buffer_count, &byte_swapped, &chunk_size))
    {
        char const * chunk_data = NULL;
        long chunk_data_size = 0;
        bool eof_found = false;
        buffer += chunk_size;
        buffer_count -= chunk_size;
        if (network_blf_read_for_known_chunk(buffer, buffer_count, byte_swapped, 'fitm', 4, &chunk_size, &chunk_data, &chunk_data_size, NULL, &eof_found) && chunk_data)
        {
            s_online_file_listing const * listing = process_fileshare_items(chunk_data, chunk_data_size);
            if (listing)
            {
                buffer += chunk_size;
                buffer_count -= chunk_size;
                if (network_blf_verify_end_of_file(buffer, buffer_count, byte_swapped, buffer, _blf_file_authentication_type_none))
                {
                    m_listing = listing;
                    valid_response = true;
                }
                else
                {
                    generate_event(_event_error, "online_files:file_details: could not verify end of file");
                }
            }
            else
            {
                generate_event(_event_error, "online_files:file_details: failed to process fileshare items chunk");
            }
        }
        else
        {
            generate_event(_event_error, "online_files:file_details: could not find chunk");
        }
    }
    else
    {
        generate_event(_event_error, "online_files:file_details: could not verify start of file");
    }
    return valid_response;
}

s_online_file_listing const * c_online_file_details::process_fileshare_items(char const * chunk_data, long chunk_data_size)
{
    s_online_file_listing const * result = NULL;
    if (chunk_data_size >= sizeof(s_online_file_listing))
    {
        s_online_file_listing const * listing = reinterpret_cast<s_online_file_listing const *>(chunk_data);
        chunk_data_size -= sizeof(s_online_file_listing);
        if (listing->entry_count == 1 && chunk_data_size >= sizeof(s_online_file_summary_listing_entry))
        {
            s_online_file_listing_entry const * entry = reinterpret_cast<s_online_file_listing_entry const *>(listing + 1);
            unsigned long tag_count = entry->metadata.general.tag_count;
            chunk_data_size -= sizeof(s_online_file_summary_listing_entry);
            if (entry->screenshot_size <= k_max_screenshot_size && tag_count <= k_max_tag_count)
            {
                if (chunk_data_size >= entry->screenshot_size + tag_count * sizeof(((s_online_file_details_tag *)0)->tag_string))
                {
                    result = listing;
                }
                else
                {
                    generate_event(_event_error, "online_files:file_details: chunk too small for tags or screenshot");
                }
            }
            else
            {
                generate_event(_event_error, "online_files:file_details: too many tags or screenshot too large");
            }
        }
        else
        {
            generate_event(_event_error, "online_files:file_details: too many entries or chunk too small");
        }
    }
    return result;
}
