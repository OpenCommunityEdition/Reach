/* ---------- headers */

#include "omaha\cache\cache_file_tag_resource_checksum.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cache\security_functions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\main\main_security_functions.h"
#include "omaha\memory\crc.h"

#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cache\\cache_file_tag_resource_checksum.cpp"

/* ---------- constants */

static long const k_cache_file_resource_hash_chunk_size = 1024;
static char const k_no_displayed_bytes_elision[] = "";

/* ---------- definitions */

/* ---------- prototypes */

static bool cache_file_resource_checksum_compute_internal(void const * buffer, unsigned long buffer_size, bool chunk_hash_only, s_cache_file_resource_checksum * checksum);

/* ---------- globals */

/* ---------- public code */

bool c_cache_file_resource_checksum_incremental::begin(void)
{
    bool success = true;

    assert_tag_debug_untracked_jul_11_2011(22, !m_active);

    m_bytes_processed = 0;
    m_crc_value = crc_new();

    success &= security_incremental_hash_begin(m_hash_working_memory, k_working_memory_size, true, NULL, 0);
    if (success)
    {
        m_active = true;
    }

    return success;
}

void c_cache_file_resource_checksum_incremental::update(void const * buffer, unsigned long buffer_size)
{
    assert_tag_debug_untracked_jul_11_2011(39, m_active);

    m_crc_value = crc_checksum_buffer(m_crc_value, buffer, static_cast<long>(buffer_size));
    security_incremental_hash_update(m_hash_working_memory, k_working_memory_size, buffer, buffer_size);

    if (m_bytes_processed < k_cache_file_resource_hash_chunk_size && buffer_size > 0)
    {
        long bytes_remaining_in_chunk = static_cast<long>(k_cache_file_resource_hash_chunk_size - m_bytes_processed);
        long bytes_to_copy = static_cast<long>(CEILING(static_cast<unsigned long>(bytes_remaining_in_chunk), buffer_size));

        assert_tag_debug_untracked_jul_11_2011(54, bytes_to_copy>0 && bytes_to_copy<=buffer_size);
        assert_tag_debug_untracked_jul_11_2011(55, m_bytes_processed>=0 && m_bytes_processed+bytes_to_copy<=k_cache_file_resource_hash_chunk_size);

        memcpy(&m_head_chunk[m_bytes_processed], buffer, static_cast<size_t>(bytes_to_copy));
    }

    if (buffer_size > 0)
    {
        long bytes_in_buffer = static_cast<long>(CEILING(m_bytes_processed, k_cache_file_resource_hash_chunk_size));
        long bytes_to_add = static_cast<long>(CEILING(buffer_size, k_cache_file_resource_hash_chunk_size));
        long source_offset = static_cast<long>(buffer_size) - bytes_to_add;

        if (bytes_in_buffer + bytes_to_add > k_cache_file_resource_hash_chunk_size)
        {
            if (bytes_to_add == k_cache_file_resource_hash_chunk_size)
            {
                bytes_in_buffer = 0;
            }
            else
            {
                long bytes_to_remove = bytes_in_buffer + bytes_to_add - k_cache_file_resource_hash_chunk_size;
                long bytes_remaining = bytes_in_buffer - bytes_to_remove;

                assert_tag_debug_untracked_jul_11_2011(79, bytes_to_remove>0 && bytes_to_remove<=bytes_to_add && bytes_to_remove<k_cache_file_resource_hash_chunk_size);
                assert_tag_debug_untracked_jul_11_2011(80, bytes_remaining>0 && bytes_remaining<k_cache_file_resource_hash_chunk_size);
                assert_tag_debug_untracked_jul_11_2011(81, bytes_to_remove+bytes_remaining==bytes_in_buffer);

                memmove(m_tail_chunk, &m_tail_chunk[bytes_to_remove], static_cast<size_t>(bytes_remaining));

                bytes_in_buffer -= bytes_to_remove;
            }
        }

        assert_tag_debug_untracked_jul_11_2011(93, bytes_in_buffer>=0 && bytes_in_buffer<=k_cache_file_resource_hash_chunk_size);
        assert_tag_debug_untracked_jul_11_2011(94, bytes_to_add>=0 && bytes_to_add<=buffer_size);
        assert_tag_debug_untracked_jul_11_2011(95, source_offset>=0 && source_offset+bytes_to_add==(long)buffer_size);

        if (m_bytes_processed + buffer_size >= k_cache_file_resource_hash_chunk_size)
        {
            assert_tag_debug_untracked_jul_11_2011(99, bytes_in_buffer+bytes_to_add==k_cache_file_resource_hash_chunk_size);
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(104, bytes_in_buffer+bytes_to_add<k_cache_file_resource_hash_chunk_size);
        }

        memcpy(&m_tail_chunk[bytes_in_buffer], offset_pointer(buffer, source_offset), static_cast<size_t>(bytes_to_add));
    }

    m_bytes_processed += buffer_size;
}

bool c_cache_file_resource_checksum_incremental::finish(s_cache_file_resource_checksum * checksum)
{
    bool success = true;

    assert_tag_debug_untracked_jul_11_2011(119, checksum);
    assert_tag_debug_untracked_jul_11_2011(120, m_active);

    checksum->crc = m_crc_value;
    security_incremental_hash_finish(m_hash_working_memory, k_working_memory_size, &checksum->hashes[_cache_file_resource_hash_entire]);

    {
        long chunk_size = static_cast<long>(CEILING(m_bytes_processed, k_cache_file_resource_hash_chunk_size));

        success &= security_calculate_hash(m_head_chunk, static_cast<unsigned long>(chunk_size), true, &checksum->hashes[_cache_file_resource_hash_head_chunk]);
        success &= security_calculate_hash(m_tail_chunk, static_cast<unsigned long>(chunk_size), true, &checksum->hashes[_cache_file_resource_hash_tail_chunk]);
    }

    return success;
}

bool cache_file_resource_checksum_compute(void const * buffer, unsigned long buffer_size, s_cache_file_resource_checksum * checksum)
{
    return cache_file_resource_checksum_compute_internal(buffer, buffer_size, false, checksum);
}

bool cache_file_resource_checksum_validate(void const * buffer, unsigned long buffer_size, s_cache_file_resource_checksum const * input_checksum)
{
    bool success = false;
    s_cache_file_resource_checksum actual_checksum;

    if (cache_file_resource_checksum_compute(buffer, buffer_size, &actual_checksum))
    {
        if (memcmp(input_checksum, &actual_checksum, sizeof(s_cache_file_resource_checksum)) == 0)
        {
            success = true;
        }
        else
        {
            char hashbuf[2][256];
            long const k_max_displayed_bytes = 32;
            char contentsbuf[256];
            long checksum_index;

            csstrnzcpy(contentsbuf, "", sizeof(contentsbuf));
            for (long byte_index = 0; static_cast<unsigned long>(byte_index) < CEILING(buffer_size, k_max_displayed_bytes); byte_index++)
            {
                csnzappendf(contentsbuf, sizeof(contentsbuf), "%02X:", static_cast<unsigned char const *>(buffer)[byte_index]);
            }

            for (checksum_index = 0; checksum_index < static_cast<long>(NUMBEROF(hashbuf)); checksum_index++)
            {
                long hash_index;
                s_cache_file_resource_checksum const * checksum = checksum_index == 0 ? input_checksum : &actual_checksum;

                csstrnzcpy(hashbuf[checksum_index], "", sizeof(hashbuf[checksum_index]));

                for (hash_index = 0; static_cast<size_t>(hash_index) < NUMBEROF(checksum->hashes); hash_index++)
                {
                    char hash[256];

                    security_print_hash(&checksum->hashes[hash_index], hash, NUMBEROF(hash));
                    csnzappendf(hashbuf[checksum_index], sizeof(hashbuf[checksum_index]), "%s", hash);
                    if (static_cast<size_t>(hash_index) < NUMBEROF(checksum->hashes) - 1)
                    {
                        csnzappendf(hashbuf[checksum_index], sizeof(hashbuf[checksum_index]), " ");
                    }
                }
            }

            generate_event(_event_error, "cache_files: checksum failed, buffer %d@%p crc 0x%08X/0x%08X, hashes [%s]/[%s], contents [%s]",
                buffer_size, buffer, input_checksum->crc, actual_checksum.crc, hashbuf[0], hashbuf[1], contentsbuf,
                buffer_size > k_max_displayed_bytes ? "..." : k_no_displayed_bytes_elision);
        }
    }
    else
    {
        generate_event(_event_error, "cache_files: cache_file_resource_checksum_compute failed, unable to validate hash (security system is offline?)");
    }

    return success;
}

bool cache_file_resource_checksum_validate_fast(void const * buffer, unsigned long buffer_size, s_cache_file_resource_checksum const * input_checksum)
{
    bool success = false;
    s_cache_file_resource_checksum actual_checksum;

    if (cache_file_resource_checksum_compute_internal(buffer, buffer_size, true, &actual_checksum))
    {
        if (memcmp(&input_checksum->hashes[_cache_file_resource_hash_head_chunk], &actual_checksum.hashes[_cache_file_resource_hash_head_chunk], sizeof(s_network_http_request_hash)) == 0 &&
            memcmp(&input_checksum->hashes[_cache_file_resource_hash_tail_chunk], &actual_checksum.hashes[_cache_file_resource_hash_tail_chunk], sizeof(s_network_http_request_hash)) == 0)
        {
            success = true;
        }
        else
        {
            generate_event(_event_error, "cache_files: checksum-fast failed, buffer %d@%p, performing full validation for debug", buffer_size, buffer);

            bool full_validation = cache_file_resource_checksum_validate(buffer, buffer_size, input_checksum);
            assert_tag_debug_untracked_jul_11_2011(240, !full_validation);
        }
    }
    else
    {
        generate_event(_event_error, "cache_files: cache_file_resource_checksum_compute failed, unable to validate-fast hash (security system is offline?)");
    }

    return success;
}

/* ---------- private code */

static bool cache_file_resource_checksum_compute_internal(void const * buffer, unsigned long buffer_size, bool chunk_hash_only, s_cache_file_resource_checksum * checksum)
{
    bool success = true;

    assert_tag_debug_untracked_jul_11_2011(262, checksum);

    if (chunk_hash_only)
    {
        checksum->crc = NONE;
        memset(&checksum->hashes[_cache_file_resource_hash_entire], 0, sizeof(checksum->hashes[_cache_file_resource_hash_entire]));
    }
    else
    {
        checksum->crc = crc_checksum_buffer(crc_new(), buffer, static_cast<long>(buffer_size));
        if (!security_calculate_hash_and_pump_main_loop_pregame(buffer, buffer_size, true, &checksum->hashes[_cache_file_resource_hash_entire]))
        {
            generate_event(_event_error, "cache_files: cache_file_resource_checksum_compute: security_calculate_hash failed for entire-buffer hash %d@%p", buffer_size, buffer);
            success = false;
        }
    }

    {
        long chunk_size = static_cast<long>(CEILING(buffer_size, k_cache_file_resource_hash_chunk_size));
        void const * first_chunk = buffer;
        void const * last_chunk = offset_pointer(buffer, static_cast<long>(buffer_size - static_cast<unsigned long>(chunk_size)));

        if (!security_calculate_hash(first_chunk, static_cast<unsigned long>(chunk_size), true, &checksum->hashes[_cache_file_resource_hash_head_chunk]))
        {
            generate_event(_event_error, "cache_files: cache_file_resource_checksum_compute: security_calculate_hash failed for first-chunk hash %d@%p", chunk_size, first_chunk);
            success = false;
        }

        if (!security_calculate_hash(last_chunk, static_cast<unsigned long>(chunk_size), true, &checksum->hashes[_cache_file_resource_hash_tail_chunk]))
        {
            generate_event(_event_error, "cache_files: cache_file_resource_checksum_compute: security_calculate_hash failed for last-chunk hash %d@%p", chunk_size, last_chunk);
            success = false;
        }
    }

    if (!success)
    {
        generate_event(_event_error, "cache_files: cache_file_resource_checksum_compute: can't compute hash - security system is offline?");
    }

    return success;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
