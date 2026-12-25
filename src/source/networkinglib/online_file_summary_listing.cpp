#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\networkinglib\\online_file_summary_listing.cpp"

/* ---------- headers */

#include "omaha\networking\online\files\online_file_summary_listing.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\tools\network_blf.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_online_file_summary_listing::update(void)
{
    if (m_request.is_busy())
    {
        long response_size = 0;
        e_network_http_request_result status = m_request.get_status(&response_size, NULL, NULL);
        if (status == _network_http_request_result_succeeded && response_size != 0)
        {
            if (process_response(response_size))
            {
                generate_event(_event_message, "online_files:file_summary_listing: succeeded");
            }
            else
            {
                generate_event(_event_error, "online_files:file_summary_listing: invalid response");
            }
        }
        else if (status == _network_http_request_result_failed)
        {
            generate_event(_event_error, "online_files:file_summary_listing: failed");
        }
    }
}

/* ---------- private code */

bool c_online_file_summary_listing::process_response(long response_size)
{
    char const * buffer = m_request.get_response_buffer();
    long bytes_remaining = response_size;
    bool must_byte_swap = false;
    long chunk_size = 0;
    bool result = false;
    if (network_blf_verify_start_of_file(buffer, bytes_remaining, &must_byte_swap, &chunk_size))
    {
        char const * chunk_data = NULL;
        long chunk_data_size = 0;
        bool eof_found = false;
        buffer += chunk_size;
        bytes_remaining -= chunk_size;
        if (network_blf_read_for_known_chunk(buffer, bytes_remaining, must_byte_swap, 'finf', 1, &chunk_size, &chunk_data, &chunk_data_size, NULL, &eof_found) && chunk_data)
        {
            s_online_file_summary_listing const * listing = process_fileshare_info(chunk_data, chunk_data_size);
            if (listing)
            {
                buffer += chunk_size;
                bytes_remaining -= chunk_size;
                if (network_blf_verify_end_of_file(buffer, bytes_remaining, must_byte_swap, buffer, _blf_file_authentication_type_none))
                {
                    m_listing = listing;
                    result = true;
                }
                else
                {
                    generate_event(_event_error, "online_files:search_summary: could not verify end of file");
                }
            }
            else
            {
                generate_event(_event_error, "online_files:search_summary: failed to process fileshare info chunk");
            }
        }
        else
        {
            generate_event(_event_error, "online_files:search_summary: could not find chunk");
        }
    }
    else
    {
        generate_event(_event_error, "online_files:search_summary: could not verify start of file");
    }
    return result;
}

s_online_file_summary_listing const * c_online_file_summary_listing::process_fileshare_info(char const * response_buffer, long response_size)
{
    s_online_file_summary_listing const * listing = NULL;
    if (response_size >= sizeof(s_online_file_summary_listing))
    {
        s_online_file_summary_listing const * header = reinterpret_cast<s_online_file_summary_listing const *>(response_buffer);
        if (response_size - sizeof(s_online_file_summary_listing) >= header->entry_count * sizeof(s_online_file_summary_listing_entry))
        {
            listing = header;
        }
        else
        {
            generate_event(_event_error, "online_files:file_summary_listing: chunk too small to contain all entries");
        }
    }
    else
    {
        generate_event(_event_error, "online_files:file_summary_listing: chunk too small to contain valid header");
    }
    return listing;
}
