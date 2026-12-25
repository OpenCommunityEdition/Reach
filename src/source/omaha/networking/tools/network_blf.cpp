#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\tools\\network_blf.cpp"

/* ---------- headers */

#include "omaha\networking\tools\network_blf.h"

#include <string.h>

#include "core\corelib\config\version.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cache\security_functions.h"
#include "omaha\game\game_globals.h"
#include "omaha\memory\crc.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\content\content_item_metadata.h"

/* ---------- constants */

#define BLF_SWAP_WORD(VALUE) \
    ((static_cast<unsigned short>(VALUE) >> 8) | \
     (static_cast<unsigned short>(VALUE) << 8))

#define BLF_SWAP_LONG(VALUE) \
    ((static_cast<unsigned long>(VALUE) >> 24) | \
     ((static_cast<unsigned long>(VALUE) >> 8) & 0x0000FF00UL) | \
     ((static_cast<unsigned long>(VALUE) << 8) & 0x00FF0000UL) | \
     (static_cast<unsigned long>(VALUE) << 24))

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void s_blf_header::setup(long _chunk_type, long _chunk_size, long _major_version, long _minor_version)
{
    chunk_type = _chunk_type;
    chunk_size = _chunk_size;
    major_version = static_cast<short>(_major_version);
    minor_version = static_cast<short>(_minor_version);
}

s_blf_chunk_start_of_file::s_blf_chunk_start_of_file(void)
{
    initialize();
}

void s_blf_chunk_start_of_file::initialize(void)
{
    header.setup(k_chunk_type, sizeof(s_blf_chunk_start_of_file), k_version_major, k_version_minor);
    byte_order_mark = 0xFFFE;
    memset(file_type, 0, sizeof(file_type));
    memset(alignment_padding_unused, 0, sizeof(alignment_padding_unused));
}

void s_blf_chunk_start_of_file::initialize_BE(void)
{
    unsigned long bom = 0xFFFE;
    header.setup(k_chunk_type, sizeof(s_blf_chunk_start_of_file), k_version_major, k_version_minor);
    byte_order_mark = static_cast<unsigned short>(bom);
    memset(file_type, 0, sizeof(file_type));
    memset(alignment_padding_unused, 0, sizeof(alignment_padding_unused));
}

s_blf_chunk_end_of_file::s_blf_chunk_end_of_file(void)
{
    initialize();
}

void s_blf_chunk_end_of_file::initialize(void)
{
    header.setup(k_chunk_type, sizeof(s_blf_chunk_end_of_file), k_version_major, k_version_minor);
    authentication_data_size = 0;
    authentication_type = _blf_file_authentication_type_none;
}

s_blf_chunk_end_of_file_with_crc::s_blf_chunk_end_of_file_with_crc(void)
{
    initialize();
}

void s_blf_chunk_end_of_file_with_crc::initialize(void)
{
    header.setup(k_chunk_type, sizeof(s_blf_chunk_end_of_file_with_crc), k_version_major, k_version_minor);
    authentication_data_size = 0;
    authentication_type = _blf_file_authentication_type_crc;
    authenticator_crc = 0;
}

s_blf_chunk_end_of_file_with_sha1::s_blf_chunk_end_of_file_with_sha1(void)
{
    initialize();
}

void s_blf_chunk_end_of_file_with_sha1::initialize(void)
{
    header.setup(k_chunk_type, sizeof(s_blf_chunk_end_of_file_with_sha1), k_version_major, k_version_minor);
    authentication_data_size = 0;
    authentication_type = _blf_file_authentication_type_sha1;
    memset(hash, 0, sizeof(hash));
}

s_blf_chunk_end_of_file_with_rsa::s_blf_chunk_end_of_file_with_rsa(void)
{
    initialize();
}

void s_blf_chunk_end_of_file_with_rsa::initialize(void)
{
    header.setup(k_chunk_type, sizeof(s_blf_chunk_end_of_file_with_rsa), k_version_major, k_version_minor);
    authentication_data_size = 0;
    authentication_type = _blf_file_authentication_type_rsa;
    memset(signature, 0, sizeof(signature));
}

s_blf_chunk_parent::s_blf_chunk_parent(void)
{
    initialize();
}

void s_blf_chunk_parent::initialize(void)
{
    header.setup(k_chunk_type, sizeof(s_blf_chunk_parent), k_version_major, k_version_minor);
    number_of_children = 0;
}

void s_blf_chunk_compressed_data::initialize(void)
{
    header.setup(k_chunk_type, sizeof(s_blf_chunk_compressed_data), k_version_major, k_version_minor);
    compression_type = _blf_file_compression_type_lzw;
    uncompressed_size = 0;
}

s_blf_chunk_compressed_data::s_blf_chunk_compressed_data(void)
{
    initialize();
}

void s_blf_chunk_author::initialize(void)
{
    header.setup(k_chunk_type, sizeof(s_blf_chunk_author), k_version_major, k_version_minor);
    memset(build_name, 0, sizeof(build_name));
    build_identifier = 0;
    memset(build_string, 0, sizeof(build_string));
    memset(padding, 0, sizeof(padding));
}

s_blf_chunk_author::s_blf_chunk_author(void)
{
    initialize();
}

void s_blf_chunk_content_header::initialize(void)
{
    header.setup(k_chunk_type, sizeof(s_blf_chunk_content_header), k_version_major, k_version_minor);
    build_major = static_cast<short>(version_get_build_number());
    build_minor = static_cast<short>(get_map_minor_version());
    content_item_metadata_set_defaults(&metadata);
}

s_blf_chunk_content_header::s_blf_chunk_content_header(void)
{
    initialize();
}

bool network_blf_verify_start_of_file(char const * buffer, long buffer_count, bool * out_must_byte_swap, long * out_chunk_size)
{
    bool result = false;
    s_blf_chunk_start_of_file const * start_of_file = reinterpret_cast<s_blf_chunk_start_of_file const *>(buffer);

    if (out_chunk_size != NULL)
    {
        *out_chunk_size = 0;
    }

    if (static_cast<unsigned long>(buffer_count) >= sizeof(s_blf_chunk_start_of_file))
    {
        long chunk_type = -1;
        long chunk_size;
        short version_major;
        short version_minor;

        if (start_of_file->byte_order_mark == 0xFFFE)
        {
            chunk_type = start_of_file->header.chunk_type;
            chunk_size = start_of_file->header.chunk_size;
            version_major = start_of_file->header.major_version;
            version_minor = start_of_file->header.minor_version;
            if (out_must_byte_swap != NULL)
            {
                *out_must_byte_swap = false;
            }
        }
        else if (static_cast<unsigned short>(BLF_SWAP_WORD(start_of_file->byte_order_mark)) == 0xFFFE)
        {
            chunk_type = static_cast<long>(BLF_SWAP_LONG(start_of_file->header.chunk_type));
            chunk_size = static_cast<long>(BLF_SWAP_LONG(start_of_file->header.chunk_size));
            version_major = static_cast<short>(BLF_SWAP_WORD(start_of_file->header.major_version));
            version_minor = static_cast<short>(BLF_SWAP_WORD(start_of_file->header.minor_version));
            if (out_must_byte_swap != NULL)
            {
                *out_must_byte_swap = true;
            }
        }

        if (chunk_type == s_blf_chunk_start_of_file::k_chunk_type &&
            version_major == s_blf_chunk_start_of_file::k_version_major &&
            static_cast<unsigned long>(chunk_size) >= sizeof(s_blf_chunk_start_of_file))
        {
            if (out_chunk_size != NULL)
            {
                *out_chunk_size = chunk_size;
            }
            result = true;
        }
    }

    return result;
}

bool network_blf_read_for_known_chunk(
    char const * buffer,
    long buffer_count,
    bool must_byte_swap,
    long desired_chunk_type,
    short desired_version_major,
    long * out_chunk_size,
    char const ** found_chunk_data,
    long * out_found_chunk_data_size,
    short * out_version_minor,
    bool * out_eof_found)
{
    bool success = false;

    assert_tag_debug_untracked_jul_11_2011(316, out_chunk_size);

    *out_chunk_size = 0;
    if (found_chunk_data != NULL)
    {
        *found_chunk_data = NULL;
    }
    if (out_found_chunk_data_size != NULL)
    {
        *out_found_chunk_data_size = 0;
    }
    if (out_version_minor != NULL)
    {
        *out_version_minor = 0;
    }
    if (out_eof_found != NULL)
    {
        *out_eof_found = false;
    }

    if (static_cast<unsigned long>(buffer_count) >= sizeof(s_blf_header))
    {
        s_blf_header const * header = reinterpret_cast<s_blf_header const *>(buffer);

        long chunk_type = must_byte_swap ? static_cast<long>(BLF_SWAP_LONG(header->chunk_type)) : header->chunk_type;
        long chunk_size = must_byte_swap ? static_cast<long>(BLF_SWAP_LONG(header->chunk_size)) : header->chunk_size;
        short version_major = must_byte_swap ? BLF_SWAP_WORD(header->major_version) : header->major_version;
        short version_minor = must_byte_swap ? BLF_SWAP_WORD(header->minor_version) : header->minor_version;

        if (static_cast<unsigned long>(chunk_size) >= sizeof(s_blf_header) &&
            chunk_size <= buffer_count &&
            version_major >= 0 &&
            version_minor >= 0)
        {
            if (out_chunk_size != NULL)
            {
                *out_chunk_size = chunk_size;
            }

            if (chunk_type == desired_chunk_type && version_major == desired_version_major)
            {
                if (out_version_minor != NULL)
                {
                    *out_version_minor = version_minor;
                }
                if (found_chunk_data != NULL)
                {
                    *found_chunk_data = buffer + sizeof(s_blf_header);
                }
                if (out_found_chunk_data_size != NULL)
                {
                    *out_found_chunk_data_size = chunk_size - sizeof(s_blf_header);
                }
                if (chunk_type == s_blf_chunk_end_of_file::k_chunk_type &&
                    static_cast<unsigned long>(chunk_size) >= sizeof(s_blf_chunk_end_of_file) &&
                    static_cast<unsigned long>(buffer_count) >= sizeof(s_blf_chunk_end_of_file))
                {
                    if (out_eof_found != NULL)
                    {
                        *out_eof_found = true;
                    }
                }
                success = true;
            }
            else if (chunk_type == s_blf_chunk_end_of_file::k_chunk_type)
            {
                if (static_cast<unsigned long>(chunk_size) >= sizeof(s_blf_chunk_end_of_file) &&
                    static_cast<unsigned long>(buffer_count) >= sizeof(s_blf_chunk_end_of_file))
                {
                    if (out_eof_found != NULL)
                    {
                        *out_eof_found = true;
                    }
                    success = true;
                }
            }
            else
            {
                success = true;
            }
        }
    }

    return success;
}

bool network_blf_find_chunk(
    char const * buffer,
    long buffer_count,
    bool must_byte_swap,
    long desired_chunk_type,
    short desired_version_major,
    long * out_chunk_size,
    char const ** found_chunk_data,
    long * out_found_chunk_data_size,
    short * out_version_minor,
    bool * out_eof_found)
{
    bool success = false;
    do
    {
        char const * chunk_data = NULL;
        long chunk_size = 0;
        bool eof_found = false;
        bool found_chunk = network_blf_read_for_known_chunk(
            buffer,
            buffer_count,
            must_byte_swap,
            desired_chunk_type,
            desired_version_major,
            &chunk_size,
            &chunk_data,
            out_found_chunk_data_size,
            out_version_minor,
            &eof_found);

        if (out_chunk_size != NULL)
        {
            *out_chunk_size = chunk_size;
        }
        if (found_chunk_data != NULL)
        {
            *found_chunk_data = chunk_data;
        }
        if (out_eof_found != NULL)
        {
            *out_eof_found = eof_found;
        }

        success = (chunk_data != NULL && chunk_size > 0);
        if (!found_chunk || eof_found || chunk_size <= 0)
        {
            break;
        }

        buffer += chunk_size;
        buffer_count -= chunk_size;
    } while (!success);

    return success;
}

bool network_blf_verify_end_of_file(
    char const * buffer,
    long buffer_count,
    bool must_byte_swap,
    char const * eof_chunk_buffer,
    e_blf_file_authentication_type expected_authentication_type)
{
    bool result = false;
    s_blf_chunk_end_of_file const * eof_chunk = reinterpret_cast<s_blf_chunk_end_of_file const *>(eof_chunk_buffer);
    long chunk_type;
    c_enum<e_blf_file_authentication_type, unsigned char, 0, 4> authentication_type;
    long total_file_size;

    assert_tag_debug_untracked_jul_11_2011(443, buffer);
    assert_tag_debug_untracked_jul_11_2011(444, buffer_count >= sizeof(s_blf_chunk_end_of_file));
    assert_tag_debug_untracked_jul_11_2011(445, eof_chunk_buffer);

    chunk_type = must_byte_swap ? static_cast<long>(BLF_SWAP_LONG(eof_chunk->header.chunk_type)) : eof_chunk->header.chunk_type;
    total_file_size = must_byte_swap ? static_cast<long>(BLF_SWAP_LONG(eof_chunk->authentication_data_size)) : eof_chunk->authentication_data_size;
    authentication_type = eof_chunk->authentication_type;
    assert_tag_debug_untracked_jul_11_2011(451, chunk_type == '_eof');

    if (authentication_type == expected_authentication_type)
    {
        switch (authentication_type)
        {
        case _blf_file_authentication_type_none:
            result = true;
            break;

        case _blf_file_authentication_type_crc:
            if (static_cast<unsigned long>(buffer_count) >= sizeof(s_blf_chunk_end_of_file_with_crc))
            {
                s_blf_chunk_end_of_file_with_crc const * eof_chunk_with_crc = reinterpret_cast<s_blf_chunk_end_of_file_with_crc const *>(eof_chunk);
                if (total_file_size == buffer_count - static_cast<long>(sizeof(s_blf_chunk_end_of_file_with_crc)))
                {
                    long checksum_size = static_cast<long>(eof_chunk_buffer - buffer);
                    if (checksum_size >= 1 && static_cast<unsigned long>(checksum_size) <= static_cast<unsigned long>(buffer_count) - sizeof(s_blf_chunk_end_of_file_with_crc))
                    {
                        unsigned long checksum = crc_checksum_buffer(crc_new(), buffer, checksum_size);
                        unsigned long authenticator_crc = must_byte_swap ? BLF_SWAP_LONG(eof_chunk_with_crc->authenticator_crc) : eof_chunk_with_crc->authenticator_crc;
                        if (authenticator_crc == checksum)
                        {
                            result = true;
                        }
                        else
                        {
                            generate_event(_event_warning, "network:blf: crc authenticated blf buffer had incorrect checksum (#%ld != #%ld)", authenticator_crc, checksum);
                        }
                    }
                    else
                    {
                        generate_event(_event_warning, "network:blf: crc authenticated blf buffer had incorrect or unexpected size to checksum (%ld != %ld)", buffer_count, total_file_size);
                    }
                }
                else
                {
                    generate_event(_event_warning, "network:blf: crc authenticated blf buffer had incorrect or unexpected total_file_size (%ld != %ld)", buffer_count, total_file_size);
                }
            }
            else
            {
                generate_event(_event_warning, "network:blf: crc authenticated blf buffer had incorrect size (was #%ld, expected at least #%ld)", buffer_count, static_cast<long>(sizeof(s_blf_chunk_end_of_file_with_crc)));
            }
            break;

        case _blf_file_authentication_type_sha1:
            if (static_cast<unsigned long>(buffer_count) >= sizeof(s_blf_chunk_end_of_file_with_sha1))
            {
                s_blf_chunk_end_of_file_with_sha1 const * eof_chunk_with_sha1 = reinterpret_cast<s_blf_chunk_end_of_file_with_sha1 const *>(eof_chunk);
                if (total_file_size == buffer_count - static_cast<long>(sizeof(s_blf_chunk_end_of_file_with_sha1)))
                {
                    long data_size = static_cast<long>(eof_chunk_buffer - buffer);
                    if (data_size >= 1 && static_cast<unsigned long>(data_size) <= static_cast<unsigned long>(buffer_count) - sizeof(s_blf_chunk_end_of_file_with_sha1))
                    {
                        s_network_http_request_hash hash;
                        if (security_calculate_hash(buffer, static_cast<unsigned long>(data_size), false, &hash))
                        {
                            if (memcmp(&hash, eof_chunk_with_sha1->hash, sizeof(hash)) == 0)
                            {
                                result = true;
                            }
                            else
                            {
                                generate_event(_event_warning, "network:blf: sha1 authenticated blf buffer had incorrect hash.");
                            }
                        }
                        else
                        {
                            generate_event(_event_warning, "network:blf: sha1 authenticated blf buffer failed to compute hash.");
                        }
                    }
                    else
                    {
                        generate_event(_event_warning, "network:blf: sha1 authenticated blf buffer had incorrect or unexpected size to checksum (%ld != %ld)", buffer_count, total_file_size);
                    }
                }
                else
                {
                    generate_event(_event_warning, "network:blf: sha1 authenticated blf buffer had incorrect or unexpected total_file_size (%ld != %ld)", buffer_count, total_file_size);
                }
            }
            else
            {
                generate_event(_event_warning, "network:blf: sha1 authenticated blf buffer had incorrect size (was #%ld, expected at least #%ld)", buffer_count, static_cast<long>(sizeof(s_blf_chunk_end_of_file_with_sha1)));
            }
            break;

        case _blf_file_authentication_type_rsa:
            if (static_cast<unsigned long>(buffer_count) >= sizeof(s_blf_chunk_end_of_file_with_rsa))
            {
                if (total_file_size == buffer_count - static_cast<long>(sizeof(s_blf_chunk_end_of_file_with_rsa)))
                {
                    long data_size = static_cast<long>(eof_chunk_buffer - buffer);
                    if (data_size >= 1 && static_cast<unsigned long>(data_size) <= static_cast<unsigned long>(buffer_count) - sizeof(s_blf_chunk_end_of_file_with_rsa))
                    {
                        s_network_http_request_hash hash;
                        if (security_calculate_hash(buffer, static_cast<unsigned long>(data_size), false, &hash))
                        {
                            s_blf_chunk_end_of_file_with_rsa const * eof_chunk_with_rsa = reinterpret_cast<s_blf_chunk_end_of_file_with_rsa const *>(eof_chunk);
                            s_rsa_signature signature;
                            memcpy(&signature, eof_chunk_with_rsa->signature, sizeof(signature));
                            if (security_rsa_compute_and_verify_signature(&hash, &signature))
                            {
                                result = true;
                            }
                            else
                            {
                                generate_event(_event_warning, "network:blf: rsa authenticated blf buffer failed to decrypt rsa signature.");
                            }
                        }
                        else
                        {
                            generate_event(_event_warning, "network:blf: rsa authenticated blf buffer failed to compute hash.");
                        }
                    }
                    else
                    {
                        generate_event(_event_warning, "network:blf: rsa authenticated blf buffer had incorrect or unexpected size to checksum (%ld != %ld)", buffer_count, total_file_size);
                    }
                }
                else
                {
                    generate_event(_event_warning, "network:blf: rsa authenticated blf buffer had incorrect or unexpected total_file_size (%ld != %ld)", buffer_count, total_file_size);
                }
            }
            else
            {
                generate_event(_event_warning, "network:blf: rsa authenticated blf buffer had incorrect size (was #%ld, expected at least #%ld)", buffer_count, static_cast<long>(sizeof(s_blf_chunk_end_of_file_with_rsa)));
            }
            break;

        default:
            break;
        }
    }
    else
    {
        generate_event(_event_error, "network:blf: eof chunk authentication type %d doesn't match the supplied one %d", eof_chunk->authentication_type, expected_authentication_type);
    }

    return result;
}

char const * c_network_blf_buffer_reader::find_chunk(
    char const * buffer,
    long buffer_count,
    long desired_chunk_type,
    short desired_version_major,
    e_blf_file_authentication_type authentication_type,
    long * out_data_length)
{
    bool success = false;
    char const * found_chunk = NULL;
    long found_chunk_size = 0;

    if (out_data_length != NULL)
    {
        *out_data_length = 0;
    }

    if (static_cast<unsigned long>(buffer_count) >= sizeof(s_blf_chunk_start_of_file) + sizeof(s_blf_header) + sizeof(s_blf_chunk_end_of_file))
    {
        char const * position = buffer;
        long offset = 0;
        bool must_byte_swap;
        if (network_blf_verify_start_of_file(position, buffer_count, &must_byte_swap, &offset))
        {
            char const * chunk_data = NULL;
            bool eof_found = false;
            position += offset;
            while (network_blf_read_for_known_chunk(
                position,
                buffer_count - static_cast<long>(position - buffer),
                must_byte_swap,
                desired_chunk_type,
                desired_version_major,
                &offset,
                &chunk_data,
                &found_chunk_size,
                NULL,
                &eof_found))
            {
                if (chunk_data != NULL)
                {
                    found_chunk = chunk_data;
                    if (out_data_length != NULL)
                    {
                        *out_data_length = found_chunk_size;
                    }
                }

                if (eof_found)
                {
                    if (network_blf_verify_end_of_file(buffer, buffer_count, must_byte_swap, position, authentication_type))
                    {
                        success = true;
                    }
                    break;
                }

                position += offset;
            }
        }
    }

    return success ? found_chunk : NULL;
}

c_network_blf_writer::c_network_blf_writer(unsigned char * buffer, long buffer_bytes) :
    m_buffer(buffer),
    m_buffer_bytes(buffer_bytes),
    m_current_buffer_byte(0)
{
    assert_tag_debug_untracked_jul_11_2011(681, m_buffer_bytes >= (sizeof(s_blf_chunk_start_of_file) + sizeof(s_blf_chunk_end_of_file)));
}

void c_network_blf_writer::start(void)
{
    assert_tag_debug_untracked_jul_11_2011(687, m_current_buffer_byte == 0);
    s_blf_chunk_start_of_file * start_of_file = add_chunk_internal<s_blf_chunk_start_of_file>();
    assert_tag_debug_untracked_jul_11_2011(691, start_of_file);
}

long c_network_blf_writer::finish(void)
{
    assert_tag_debug_untracked_jul_11_2011(697, m_current_buffer_byte != 0);
    s_blf_chunk_end_of_file * end_of_file = add_chunk_internal<s_blf_chunk_end_of_file>();
    assert_tag_debug_untracked_jul_11_2011(702, end_of_file);
    end_of_file->authentication_data_size = m_current_buffer_byte - sizeof(s_blf_chunk_end_of_file);
    return m_current_buffer_byte;
}

/* ---------- private code */
