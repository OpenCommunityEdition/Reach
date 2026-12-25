#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\files\\online_file_listing.cpp"

/* ---------- headers */

#include "omaha\networking\online\files\online_file_listing.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\tools\network_blf.h"

/* ---------- constants */

enum
{
    k_fileshare_items_chunk_type = 'fitm',
    k_fileshare_items_chunk_major_version = 4,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_online_file_listing::update(void)
{
    if (m_request.is_busy())
    {
        long response_size = 0;
        e_network_http_request_result request_result = m_request.get_status(&response_size, NULL, NULL);
        if (request_result == _network_http_request_result_succeeded && response_size != 0)
        {
            if (process_response(response_size))
            {
                generate_event(_event_message, "online_files:file_listing: succeeded");
            }
            else
            {
                generate_event(_event_error, "online_files:file_listing: invalid response");
            }
        }
        else if (request_result == _network_http_request_result_failed)
        {
            generate_event(_event_error, "online_files:file_listing: failed");
        }
    }
}

bool c_online_file_listing::process_response(long response_size)
{
    char const * buffer = m_request.get_response_buffer();
    long buffer_count = response_size;
    bool must_byte_swap = false;
    long chunk_size = 0;
    bool result = false;
    if (network_blf_verify_start_of_file(buffer, buffer_count, &must_byte_swap, &chunk_size))
    {
        char const * chunk_data = NULL;
        long chunk_data_size = 0;
        bool eof_found = false;
        buffer += chunk_size;
        buffer_count -= chunk_size;
        if (network_blf_read_for_known_chunk(
                buffer,
                buffer_count,
                must_byte_swap,
                k_fileshare_items_chunk_type,
                k_fileshare_items_chunk_major_version,
                &chunk_size,
                &chunk_data,
                &chunk_data_size,
                NULL,
                &eof_found) &&
            chunk_data != NULL)
        {
            s_online_file_listing const * listing = process_fileshare_items(chunk_data, chunk_data_size);
            if (listing != NULL)
            {
                buffer += chunk_size;
                buffer_count -= chunk_size;
                if (network_blf_verify_end_of_file(buffer, buffer_count, must_byte_swap, buffer, _blf_file_authentication_type_none))
                {
                    m_listing = listing;
                    result = true;
                }
                else
                {
                    generate_event(_event_error, "online_files:file_listing: could not verify end of file");
                }
            }
            else
            {
                generate_event(_event_error, "online_files:file_listing: failed to process fileshare items chunk");
            }
        }
        else
        {
            generate_event(_event_error, "online_files:file_listing: could not find chunk");
        }
    }
    else
    {
        generate_event(_event_error, "online_files:file_listing: could not verify start of file");
    }
    return result;
}

s_online_file_listing const * c_online_file_listing::process_fileshare_items(char const * chunk_data, long chunk_data_size)
{
    s_online_file_listing const * result = NULL;
    if (chunk_data_size >= sizeof(s_online_file_listing))
    {
        s_online_file_listing const * listing = reinterpret_cast<s_online_file_listing const *>(chunk_data);
        unsigned long total_size = sizeof(s_online_file_listing) +
            listing->entry_count * sizeof(s_online_file_listing_entry) +
            listing->message_length * sizeof(wchar_t);
        if (chunk_data_size >= total_size)
        {
            bool entries_valid = true;
            for (long entry_index = 0; entry_index < listing->entry_count; entry_index++)
            {
                s_online_file_listing_entry const * entry = &listing->entries[entry_index];
                if (entry->metadata.general.tag_count != 0 || entry->screenshot_size != 0)
                {
                    entries_valid = false;
                    break;
                }
            }
            if (entries_valid)
            {
                result = listing;
            }
            else
            {
                generate_event(_event_error, "online_files:file_listing: entry has unexpected tags and/or screenshot");
            }
        }
        else
        {
            generate_event(_event_error, "online_files:file_listing: chunk too small to contain all entries");
        }
    }
    else
    {
        generate_event(_event_error, "online_files:file_listing: chunk too small to contain valid header");
    }
    return result;
}

bool c_online_file_listing::get_message(c_static_wchar_string<256> * out_message) const
{
    assert_tag_debug_untracked_jul_11_2011(153, out_message);

    bool result = false;
    if (m_listing != NULL && m_listing->message_length != 0)
    {
        out_message->set_bounded(reinterpret_cast<wchar_t const *>(&m_listing->entries[m_listing->entry_count]), m_listing->message_length);
        result = true;
    }
    return result;
}

/* ---------- private code */
