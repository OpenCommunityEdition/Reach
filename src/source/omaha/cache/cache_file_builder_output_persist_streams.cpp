/* ---------- headers */

#include "omaha\cache\cache_file_builder_output_persist_streams.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_wrapped.h"

#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cache\\cache_file_builder_output_persist_streams.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool c_simple_persist_write_only_stream_base::read(void * buffer, unsigned long size)
{
    vassert_tag_debug_untracked_jul_11_2011(18, false, "unreachable");
    return false;
}

bool c_simple_persist_write_only_stream_base::write_extend_to_position(void)
{
    return true;
}

bool c_simple_persist_write_only_stream_base::seek_relative(long offset)
{
    vassert_tag_debug_untracked_jul_11_2011(31, false, "unreachable");
    return false;
}

bool c_simple_persist_write_only_stream_base::seek_absolute(unsigned long position)
{
    vassert_tag_debug_untracked_jul_11_2011(38, false, "unreachable");
    return false;
}

bool c_simple_persist_write_only_stream_base::seek_to_align_absolute_position(long alignment_bits, unsigned long * position)
{
    c_status_value<bool, false> success(true);
    unsigned long current_position;
    success = get_absolute_position(&current_position);
    unsigned long bytes_to_pad = align_up(current_position, alignment_bits) - current_position;

    {
        unsigned long bytes_remaining = bytes_to_pad;
        {
            unsigned char zeros[4096];
            memset(zeros, 0, sizeof(zeros));

            while (bytes_remaining > 0)
            {
                unsigned long chunk_size = CEILING(bytes_remaining, sizeof(zeros));
                write(zeros, chunk_size);
                bytes_remaining -= chunk_size;
            }
        }
    }

    unsigned long final_position;
    success = get_absolute_position(&final_position);
    assert_tag_debug_untracked_jul_11_2011(68, final_position==align_up(current_position, alignment_bits));
    *position = final_position;
    return true;
}

c_write_only_relative_persist_stream::c_write_only_relative_persist_stream(c_persist_stream * parent_stream, unsigned long base_position) :
    m_relative_stream(parent_stream, base_position)
{
}

bool c_write_only_relative_persist_stream::write(void const * buffer, unsigned long size)
{
    return m_relative_stream.write(buffer, size);
}

bool c_write_only_relative_persist_stream::get_absolute_position(unsigned long * out_position)
{
    return m_relative_stream.get_absolute_position(out_position);
}

bool c_write_only_relative_persist_stream::get_total_size(unsigned long * out_total_size)
{
    return m_relative_stream.get_total_size(out_total_size);
}

c_checksum_and_used_size_write_stream::c_checksum_and_used_size_write_stream(void) :
    m_used_size(0),
    m_checksum_finished(false),
    m_checksum_generator()
{
    bool checksum_available = m_checksum_generator.begin();
    assert_tag_debug_untracked_jul_11_2011(109, checksum_available);
}

bool c_checksum_and_used_size_write_stream::write(void const * buffer, unsigned long size)
{
    assert_tag_debug_untracked_jul_11_2011(118, !m_checksum_finished);
    m_checksum_generator.update(buffer, size);
    m_used_size += size;
    return true;
}

void c_checksum_and_used_size_write_stream::finish_writing(void)
{
    assert_tag_debug_untracked_jul_11_2011(131, !m_checksum_finished);
    bool success = m_checksum_generator.finish(&m_checksum);
    vassert_tag_debug_untracked_jul_11_2011(136, success, "checksum failed while writing");
    m_checksum_finished = true;
}

bool c_checksum_and_used_size_write_stream::get_absolute_position(unsigned long * out_position)
{
    assert_tag_debug_untracked_jul_11_2011(146, out_position);
    *out_position = m_used_size;
    return true;
}

bool c_checksum_and_used_size_write_stream::get_total_size(unsigned long * out_total_size)
{
    assert_tag_debug_untracked_jul_11_2011(154, out_total_size);
    *out_total_size = m_used_size;
    return true;
}

unsigned long c_checksum_and_used_size_write_stream::get_used_size(void) const
{
    return m_used_size;
}

void c_checksum_and_used_size_write_stream::get_checksum(s_cache_file_resource_checksum * out_checksum) const
{
    assert_tag_debug_untracked_jul_11_2011(167, out_checksum);
    assert_tag_debug_untracked_jul_11_2011(168, m_checksum_finished);
    *out_checksum = m_checksum;
}

c_cache_file_compress_stream::c_cache_file_compress_stream(c_cache_file_compressor_service * compressor_service, c_persist_stream * output_stream) :
    m_used_size(0),
    m_compressor_service(compressor_service)
{
    m_compressor = m_compressor_service->begin_compression(output_stream);
}

c_cache_file_compress_stream::~c_cache_file_compress_stream(void)
{
    vassert_tag_debug_untracked_jul_11_2011(193, !m_compressor, "did not call finish with compression stream!");
}

bool c_cache_file_compress_stream::write(void const * buffer, unsigned long size)
{
    c_basic_buffer<void const> buffer_to_compress(buffer, size);
    bool must_succeed = m_compressor->compress_buffer(buffer_to_compress);
    assert_tag_debug_untracked_jul_11_2011(203, must_succeed);
    m_used_size += buffer_to_compress.size();
    return true;
}

bool c_cache_file_compress_stream::get_absolute_position(unsigned long * out_position)
{
    assert_tag_debug_untracked_jul_11_2011(212, out_position);
    *out_position = m_used_size;
    return true;
}

bool c_cache_file_compress_stream::get_total_size(unsigned long * out_total_size)
{
    assert_tag_debug_untracked_jul_11_2011(220, out_total_size);
    *out_total_size = m_used_size;
    return true;
}

bool c_cache_file_compress_stream::finish(void)
{
    bool success = m_compressor->finish();
    m_compressor_service->dispose_compressor(m_compressor);
    m_compressor = NULL;
    return success;
}

c_write_only_stream_collection::c_write_only_stream_collection(c_wrapped_array<c_simple_persist_write_only_stream_base *> streams) :
    m_streams(streams)
{
    bool must_succeed = m_streams[0]->get_absolute_position(&m_expected_position);
    assert_tag_debug_untracked_jul_11_2011(242, must_succeed);
    verify_invariants();
}

bool c_write_only_stream_collection::write(void const * buffer, unsigned long size)
{
    c_status_value<bool, false> success(true);
    verify_invariants();
    for (long index = 0; index < m_streams.count(); index++)
    {
        success = m_streams[index]->write(buffer, size);
    }
    m_expected_position += size;
    verify_invariants();
    return true;
}

bool c_write_only_stream_collection::get_absolute_position(unsigned long * out_position)
{
    verify_invariants();
    *out_position = m_expected_position;
    return true;
}

bool c_write_only_stream_collection::get_total_size(unsigned long * out_total_size)
{
    verify_invariants();
    *out_total_size = m_expected_position;
    return true;
}

/* ---------- private code */

void c_write_only_stream_collection::verify_invariants(void) const
{
    c_status_value<bool, false> success(true);
    for (long index = 0; index < m_streams.count(); index++)
    {
        unsigned long stream_position;
        success = m_streams[index]->get_absolute_position(&stream_position);
        assert_tag_debug_untracked_jul_11_2011(291, stream_position==m_expected_position);
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
