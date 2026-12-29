/* ---------- headers */

#include "networkinglib\online_file_megalo_categories.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\networking\online\online_url.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\tools\network_blf.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_online_file_megalo_categories::c_online_file_megalo_categories(void) :
    m_downloader(),
    m_categories(0)
{
}

void c_online_file_megalo_categories::update(void)
{
    e_download_status status = m_downloader.get_download_status();
    if (status == _http_download_status_none)
    {
        c_downloader_url url;
        online_url_make_megalo_categories_file(&url);
        m_downloader.set_url(&url);
        m_downloader.update();
        status = m_downloader.get_download_status();
    }
    else if (status == _http_download_status_pending)
    {
        m_downloader.update();
        status = m_downloader.get_download_status();
    }

    if (status == _http_download_status_succeeded && m_categories == 0)
    {
        char const * buffer = 0;
        long buffer_length = 0;
        m_downloader.get_data(&buffer, &buffer_length);
        if (process_response(buffer, buffer_length))
        {
            generate_event(_event_message, "online_files:megalo_categories: successfully downloaded file");
        }
        else
        {
            generate_event(_event_error, "online_files:megalo_categories: failed to process file");
        }
    }
}

/* ---------- private code */

bool c_online_file_megalo_categories::process_response(char const * buffer, long buffer_length)
{
    bool byte_swapped = false;
    long file_offset = 0;
    bool success = false;

    if (network_blf_verify_start_of_file(buffer, buffer_length, &byte_swapped, &file_offset))
    {
        char const * chunk_data = 0;
        long chunk_data_size = 0;
        buffer += file_offset;
        buffer_length -= file_offset;
        if (network_blf_read_for_known_chunk(
                buffer,
                buffer_length,
                byte_swapped,
                s_online_file_megalo_categories_chunk::k_chunk_type,
                s_online_file_megalo_categories_chunk::k_chunk_major_version,
                &file_offset,
                &chunk_data,
                &chunk_data_size,
                0,
                0) &&
            chunk_data != 0 &&
            chunk_data_size >= sizeof(long))
        {
            s_online_file_megalo_categories_chunk const * categories =
                reinterpret_cast<s_online_file_megalo_categories_chunk const *>(chunk_data);
            if (static_cast<unsigned long>(categories->count) <= k_online_file_megalo_categories_maximum_count)
            {
                long expected_size = static_cast<long>(sizeof(long) + categories->count * sizeof(s_online_file_megalo_category));
                if (expected_size <= chunk_data_size)
                {
                    buffer += file_offset;
                    buffer_length -= file_offset;
                    if (network_blf_verify_end_of_file(
                            buffer,
                            buffer_length,
                            byte_swapped,
                            buffer,
                            _blf_file_authentication_type_none))
                    {
                        m_categories = categories;
                        success = true;
                    }
                    else
                    {
                        generate_event(_event_error, "online_files:megalo_categories: could not verify end of file");
                    }
                }
                else
                {
                    generate_event(_event_error, "online_files:megalo_categories: chunk header mismatch");
                }
            }
            else
            {
                generate_event(_event_error, "online_files:megalo_categories: invalid count");
            }
        }
        else
        {
            generate_event(_event_error, "online_files:megalo_categories: could not find chunk");
        }
    }
    else
    {
        generate_event(_event_error, "online_files:megalo_categories: could not verify start of file");
    }

    return success;
}
