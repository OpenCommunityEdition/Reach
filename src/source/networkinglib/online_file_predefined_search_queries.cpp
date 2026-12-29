/* ---------- headers */

#include "networkinglib\online_file_predefined_search_queries.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\networking\online\online_url.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\tools\network_blf.h"
#include "omaha\shell\shell_xenon.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_online_files_predefined_search_queries::c_online_files_predefined_search_queries(void) :
    m_downloader(),
    m_queries(NULL)
{
}

void c_online_files_predefined_search_queries::update(void)
{
    e_download_status status = m_downloader.get_download_status();
    if (!shell_has_utility_drive())
    {
        status = _http_download_status_failed;
    }
    else if (status == _http_download_status_none)
    {
        c_downloader_url url;
        online_url_make_predefined_queries_file(&url);
        m_downloader.set_url(&url);
        m_downloader.update();
        status = m_downloader.get_download_status();
    }
    else if (status == _http_download_status_pending)
    {
        m_downloader.update();
        status = m_downloader.get_download_status();
    }

    if (status == _http_download_status_succeeded && m_queries == NULL)
    {
        char const * buffer = NULL;
        long buffer_length = 0;
        m_downloader.get_data(&buffer, &buffer_length);
        if (process_response(buffer, buffer_length))
        {
            generate_event(_event_message, "online_files:predefined_search_queries: successfully downloaded file");
        }
        else
        {
            generate_event(_event_error, "online_files:predefined_search_queries: failed to process file");
        }
    }
}

/* ---------- private code */

bool c_online_files_predefined_search_queries::process_response(char const * buffer, long buffer_length)
{
    bool must_byte_swap = false;
    long chunk_length = 0;
    bool result = false;

    if (network_blf_verify_start_of_file(buffer, buffer_length, &must_byte_swap, &chunk_length))
    {
        char const * chunk_data = NULL;
        long chunk_data_length = 0;
        buffer += chunk_length;
        buffer_length -= chunk_length;

        if (network_blf_read_for_known_chunk(
                buffer,
                buffer_length,
                must_byte_swap,
                s_online_file_predefined_search_queries_chunk::k_chunk_type,
                s_online_file_predefined_search_queries_chunk::k_chunk_major_version,
                &chunk_length,
                &chunk_data,
                &chunk_data_length,
                NULL,
                NULL)
            && chunk_data != NULL
            && chunk_data_length >= sizeof(unsigned long))
        {
            s_online_file_predefined_search_queries_chunk const * queries =
                reinterpret_cast<s_online_file_predefined_search_queries_chunk const *>(chunk_data);
            if (queries->count <= k_online_file_predefined_search_query_maximum_count)
            {
                long expected_size = static_cast<long>(queries->count * sizeof(s_online_file_predefined_search_query_entry) + sizeof(unsigned long));
                if (expected_size <= chunk_data_length)
                {
                    buffer += chunk_length;
                    buffer_length -= chunk_length;
                    if (network_blf_verify_end_of_file(buffer, buffer_length, must_byte_swap, buffer, _blf_file_authentication_type_none))
                    {
                        m_queries = queries;
                        result = true;
                    }
                    else
                    {
                        generate_event(_event_error, "online_files:predefined_search_queries: could not verify end of file");
                    }
                }
                else
                {
                    generate_event(_event_error, "online_files:predefined_search_queries: chunk header mismatch");
                }
            }
            else
            {
                generate_event(_event_error, "online_files:predefined_search_queries: invalid count");
            }
        }
        else
        {
            generate_event(_event_error, "online_files:predefined_search_queries: could not find chunk");
        }
    }
    else
    {
        generate_event(_event_error, "online_files:predefined_search_queries: could not verify start of file");
    }

    return result;
}
