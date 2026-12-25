#ifndef __NETWORK_SESSION_PARAMETERS_CHUNKED_H__
#define __NETWORK_SESSION_PARAMETERS_CHUNKED_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\memory\bitstream.h"
#include "omaha\memory\crc.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\session\network_session_parameters_generic.h"

#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\session\\network_session_parameters_chunked.h"

/* ---------- constants */

enum
{
    k_network_session_parameter_chunked_update_payload_size = 128,
    k_network_session_parameter_chunked_change_request_payload_size = 128,
    k_network_session_parameter_chunked_update_chunk_count_bits = 9,
    k_network_session_parameter_chunked_update_payload_size_bits = 8,
    k_network_session_parameter_chunked_update_encoded_size_bits = 16,
    k_network_session_parameter_chunked_update_encoded_checksum_bits = 32
};

/* ---------- definitions */

struct s_network_session_parameter_chunked_update_chunk
{
    long index;
    bool full_payload;
    unsigned char m_pad_05[3];
    long payload_size;
    unsigned char payload[k_network_session_parameter_chunked_update_payload_size];
    long count;
    long encoded_size;
    unsigned long encoded_checksum;
};

struct s_network_session_parameter_chunked_change_request_chunk
{
    long index;
    bool full_payload;
    unsigned char m_pad_05[3];
    long payload_size;
    unsigned char payload[k_network_session_parameter_chunked_change_request_payload_size];
    long count;
    long encoded_size;
    unsigned long encoded_checksum;
};

template<typename t_type, long k_scratch_data_size>
class c_network_session_parameter_chunked :
    public c_generic_network_session_parameter_data<t_type>
{
public:
    c_network_session_parameter_chunked(void);
    unsigned long get_last_change_request_chunk_receive_time(void) const
    {
        return m_last_change_request_timestamp;
    }
    bool change_incoming(void) const
    {
        bool incoming = false;

        if (m_last_update_index >= 0 &&
            m_update_chunk_count >= 0 &&
            m_last_update_index < m_update_chunk_count - 1)
        {
            incoming = true;
        }
        else if (m_change_request_chunk_index >= 0 &&
            m_change_request_chunk_count >= 0 &&
            m_change_request_chunk_index < m_change_request_chunk_count - 1)
        {
            incoming = true;
        }

        return incoming;
    }

protected:
    virtual void validate_buffer(long size, void const * buffer, void * old_buffer, void * new_buffer);

private:
    virtual bool lossy_compare(t_type * parameter, t_type * compare_to);
    virtual void encode_update(c_bitstream * bitstream, t_type const * update) = 0;
    virtual bool decode_update(c_bitstream * bitstream, t_type * update) = 0;
    virtual void encode_change_request(c_bitstream * bitstream, t_type const * change_request) = 0;
    virtual bool decode_change_request(c_bitstream * bitstream, t_type * change_request) = 0;
    virtual void notify_set_update_required(void);
    virtual void notify_set_change_request(void);
    virtual void notify_update_payload_sent_to_peer(long peer_index);
    virtual void notify_change_request_payload_sent(void);
    virtual bool can_set_peer_no_longer_requires_update(long peer_index);
    virtual bool can_clear_change_request_desired(void);
    virtual bool is_chunked(void) const;
    virtual bool change_request_incoming(void) const;
    virtual void get_update_payload(long peer_index, void * payload_out) const;
    virtual long get_update_payload_size(void) const;
    virtual bool handle_update_payload(void const * payload);
    virtual void get_change_request_payload(long peer_index, long payload_size, void * payload_out) const;
    virtual long get_change_request_payload_size(void) const;
    virtual bool handle_change_request_payload(void const * payload);
    virtual bool parameter_data_ready_for_consumption(void) const;
    virtual void notify_reset_peer_state(long peer_index);
    virtual void notify_clear(void);
    virtual void notify_transition_state_to_become_host(void);
    static unsigned char const * get_chunk_offset_by_chunk_index(unsigned char const * buffer_to_offset, long buffer_to_offset_size, long buffer_size, long chunk_index, long chunk_count, long max_chunk_size, long * chunk_size_out);
    static long get_chunk_count_by_buffer_size(long buffer_size, long chunk_size);
    void clear_internal(void);

    s_static_array<long, 16> m_transmitted_peer_update_chunk_indices;
    long m_change_request_chunk_index;
    long m_last_update_index;
    long m_last_change_request_index;
    unsigned char m_update_scratch_data[k_scratch_data_size];
    long m_update_encoded_size;
    unsigned long m_update_encoded_checksum;
    long m_update_chunk_count;
    unsigned char m_change_request_scratch_data[k_scratch_data_size];
    long m_change_request_encoded_size;
    unsigned long m_change_request_encoded_checksum;
    long m_change_request_chunk_count;
    unsigned long m_last_change_request_timestamp;
    long k_network_session_parameter_chunked_update_max_chunk_count;
};

/* ---------- prototypes */

void network_session_parameters_chunked_update_encode(c_bitstream * bitstream, void const * update, long update_size);
bool network_session_parameters_chunked_update_decode(c_bitstream * bitstream, void * update, long update_size);
void network_session_parameters_chunked_change_request_encode(c_bitstream * bitstream, void const * change_request, long change_request_size);
bool network_session_parameters_chunked_change_request_decode(c_bitstream * bitstream, void * change_request, long change_request_size);

/* ---------- globals */

/* ---------- public code */

#define CHUNKED_TEMPLATE template<typename t_type, long k_scratch_data_size>
#define CHUNKED_CLASS c_network_session_parameter_chunked<t_type, k_scratch_data_size>

CHUNKED_TEMPLATE
void CHUNKED_CLASS::validate_buffer(long size, void const * buffer, void * old_buffer, void * new_buffer)
{
}

CHUNKED_TEMPLATE
CHUNKED_CLASS::c_network_session_parameter_chunked(void) :
    k_network_session_parameter_chunked_update_max_chunk_count(k_scratch_data_size / k_network_session_parameter_chunked_update_payload_size)
{
    do
    {
        assert_tag_debug_untracked_jul_11_2011(140, k_network_session_parameter_chunked_update_max_chunk_count <= (1<<k_network_session_parameter_chunked_update_chunk_count_bits));
        break;
        do { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } } while (0);
    } while (0);
    clear_internal();
}

CHUNKED_TEMPLATE
bool CHUNKED_CLASS::lossy_compare(t_type * parameter, t_type * compare_to)
{
    return true;
}

CHUNKED_TEMPLATE
void CHUNKED_CLASS::notify_set_update_required(void)
{
    c_bitstream bitstream(m_update_scratch_data, sizeof(m_update_scratch_data));
    bitstream.begin_writing(1);
    encode_update(&bitstream, &m_parameter_data);
    bitstream.finish_writing(NULL);
    if (bitstream.error_occurred())
    {
        generate_event(_event_error, "networking:session_parameters:chunked: [%s] parameter type %d failed to encode update on notification");
        get_session_description();
        m_update_encoded_size = NONE;
        m_update_chunk_count = NONE;
        m_update_encoded_checksum = NONE;
    }
    else
    {
        long encoded_size = bitstream.get_space_used_in_bytes();
        if (encoded_size > 0 && bitstream.begin_consistency_check())
        {
            t_type decoded_parameter;
            t_type source_data;
            bool decode_success = false;
            memcpy(&source_data, &m_parameter_data, sizeof(source_data));
            memset(&decoded_parameter, 0, sizeof(decoded_parameter));
            decode_success = decode_update(&bitstream, &decoded_parameter);
            assert_tag_debug_untracked_jul_11_2011(208, decode_success);
            bool lossy_match = lossy_compare(&source_data, &decoded_parameter);
            if (!lossy_match || memcmp(&source_data, &decoded_parameter, sizeof(source_data)) != 0)
            {
                for (long byte_index = 0; byte_index < sizeof(t_type); byte_index++)
                {
                    if (reinterpret_cast<unsigned char *>(&source_data)[byte_index] != reinterpret_cast<unsigned char *>(&decoded_parameter)[byte_index])
                    {
                        c_static_string<256> mismatch_description;
                        mismatch_description.print("chunked parameter %s encoding mismatch [byte index %d]", m_parameter_type_description, byte_index);
                        halt_tag_debug_untracked_jul_11_2011(226, mismatch_description.get_string());
                        break;
                    }
                }
            }
            bitstream.finish_consistency_check();
        }
        m_update_encoded_size = encoded_size;
        m_update_chunk_count = get_chunk_count_by_buffer_size(m_update_encoded_size, k_network_session_parameter_chunked_update_payload_size);
        m_update_encoded_checksum = crc_new();
        m_update_encoded_checksum = crc_checksum_buffer(m_update_encoded_checksum, m_update_scratch_data, m_update_encoded_size);
        assert_tag_debug_untracked_jul_11_2011(242, m_update_chunk_count <= k_network_session_parameter_chunked_update_max_chunk_count);
        m_transmitted_peer_update_chunk_indices.set_all(NONE);
    }
}

CHUNKED_TEMPLATE
void CHUNKED_CLASS::notify_set_change_request(void)
{
    c_bitstream bitstream(m_change_request_scratch_data, sizeof(m_change_request_scratch_data));
    bitstream.begin_writing(1);
    encode_change_request(&bitstream, &m_request_data);
    bitstream.finish_writing(NULL);
    if (bitstream.error_occurred())
    {
        generate_event(_event_error, "networking:session_parameters:chunked: [%s] parameter type %d [%s] failed to encode change request on notification", get_session_description(), m_parameter_type, m_parameter_type_description);
        m_change_request_encoded_size = NONE;
        m_change_request_chunk_count = NONE;
        m_change_request_encoded_checksum = NONE;
    }
    else
    {
        m_change_request_encoded_size = bitstream.get_space_used_in_bytes();
        m_change_request_chunk_count = get_chunk_count_by_buffer_size(m_change_request_encoded_size, k_network_session_parameter_chunked_change_request_payload_size);
        m_change_request_encoded_checksum = crc_new();
        m_change_request_encoded_checksum = crc_checksum_buffer(m_change_request_encoded_checksum, m_change_request_scratch_data, m_change_request_encoded_size);
        assert_tag_debug_untracked_jul_11_2011(279, m_change_request_chunk_count <= k_network_session_parameter_chunked_update_max_chunk_count);
        m_change_request_chunk_index = NONE;
    }
}

CHUNKED_TEMPLATE
void CHUNKED_CLASS::notify_update_payload_sent_to_peer(long peer_index)
{
    assert_tag_debug_untracked_jul_11_2011(292, m_update_chunk_count != NONE);
    m_transmitted_peer_update_chunk_indices[peer_index]++;
    assert_tag_debug_untracked_jul_11_2011(296, m_transmitted_peer_update_chunk_indices[peer_index] >= 0);
    assert_tag_debug_untracked_jul_11_2011(297, m_transmitted_peer_update_chunk_indices[peer_index] <= m_update_chunk_count);
}

CHUNKED_TEMPLATE
void CHUNKED_CLASS::notify_change_request_payload_sent(void)
{
    assert_tag_debug_untracked_jul_11_2011(306, m_change_request_chunk_count != NONE);
    m_change_request_chunk_index++;
    assert_tag_debug_untracked_jul_11_2011(310, m_change_request_chunk_index >= 0);
    assert_tag_debug_untracked_jul_11_2011(311, m_change_request_chunk_index <= m_change_request_chunk_count);
}

CHUNKED_TEMPLATE
bool CHUNKED_CLASS::can_set_peer_no_longer_requires_update(long peer_index)
{
    assert_tag_debug_untracked_jul_11_2011(320, m_update_chunk_count != NONE);
    return m_transmitted_peer_update_chunk_indices[peer_index] == m_update_chunk_count - 1;
}

CHUNKED_TEMPLATE
bool CHUNKED_CLASS::can_clear_change_request_desired(void)
{
    assert_tag_debug_untracked_jul_11_2011(329, m_change_request_chunk_count != NONE);
    return m_change_request_chunk_index == m_change_request_chunk_count - 1;
}

CHUNKED_TEMPLATE
bool CHUNKED_CLASS::is_chunked(void) const
{
    return true;
}

CHUNKED_TEMPLATE
bool CHUNKED_CLASS::change_request_incoming(void) const
{
    return m_change_request_chunk_count != NONE && m_last_change_request_index < m_change_request_chunk_count - 1;
}

CHUNKED_TEMPLATE
void CHUNKED_CLASS::get_update_payload(long peer_index, void * payload_out) const
{
    s_network_session_parameter_chunked_update_chunk * update_chunk = static_cast<s_network_session_parameter_chunked_update_chunk *>(payload_out);
    assert_tag_debug_untracked_jul_11_2011(359, payload_out);
    assert_tag_debug_untracked_jul_11_2011(360, m_update_chunk_count > 0);
    assert_tag_debug_untracked_jul_11_2011(361, m_update_encoded_size > 0);
    memset(update_chunk, 0, sizeof(*update_chunk));
    if (m_update_chunk_count <= 0 || m_update_encoded_size <= 0)
    {
        generate_event(_event_error, "networking:session_parameters:chunked:get_update_payload: [%s] type %d [%s] bad chunk count/encoded size? [0x%8X 0x%8X]", get_session_description(), m_parameter_type, m_parameter_type_description, m_update_chunk_count, m_update_encoded_size);
    }
    else
    {
        update_chunk->index = m_transmitted_peer_update_chunk_indices[peer_index] + 1;
        if (update_chunk->index == 0)
        {
            update_chunk->count = m_update_chunk_count;
            update_chunk->encoded_size = m_update_encoded_size;
            update_chunk->encoded_checksum = m_update_encoded_checksum;
        }
        long chunk_size = 0;
        unsigned char const * chunk_offset = get_chunk_offset_by_chunk_index(m_update_scratch_data, sizeof(m_update_scratch_data), m_update_encoded_size, update_chunk->index, m_update_chunk_count, sizeof(update_chunk->payload), &chunk_size);
        assert_tag_debug_untracked_jul_11_2011(400, chunk_size > 0 && chunk_size <= sizeof(update_chunk->payload));
        if (chunk_size == sizeof(update_chunk->payload))
        {
            update_chunk->full_payload = true;
        }
        else
        {
            update_chunk->full_payload = false;
            update_chunk->payload_size = chunk_size;
        }
        memcpy(update_chunk->payload, chunk_offset, chunk_size);
    }
}

CHUNKED_TEMPLATE
long CHUNKED_CLASS::get_update_payload_size(void) const
{
    return sizeof(s_network_session_parameter_chunked_update_chunk);
}

CHUNKED_TEMPLATE
bool CHUNKED_CLASS::handle_update_payload(void const * payload)
{
    bool success = false;
    bool apply_chunk = false;
    s_network_session_parameter_chunked_update_chunk const * update_chunk = static_cast<s_network_session_parameter_chunked_update_chunk const *>(payload);
    assert_tag_debug_untracked_jul_11_2011(434, payload);
    if (update_chunk->index == 0)
    {
        if (update_chunk->count <= 0 || update_chunk->count > k_network_session_parameter_chunked_update_max_chunk_count)
        {
            generate_event(_event_error, "networking:session_parameters:chunked:handle_update_payload: [%s] type %d [%s]bad chunk count for first chunk %d", get_session_description(), m_parameter_type, m_parameter_type_description, update_chunk->count);
            halt_tag_debug_untracked_jul_11_2011(447, "bad chunk initial count");
        }
        else if (update_chunk->encoded_size <= 0 || update_chunk->encoded_size > sizeof(m_update_scratch_data))
        {
            generate_event(_event_error, "networking:session_parameters:chunked:handle_update_payload: [%s] type %d [%s] bad encoded size for first chunk %d", get_session_description(), m_parameter_type, m_parameter_type_description, update_chunk->encoded_size);
            halt_tag_debug_untracked_jul_11_2011(457, "bad chunk initial size");
        }
        else
        {
            m_update_chunk_count = update_chunk->count;
            m_update_encoded_size = update_chunk->encoded_size;
            m_update_encoded_checksum = update_chunk->encoded_checksum;
            apply_chunk = true;
        }
    }
    else if (update_chunk->index < 0 || update_chunk->index >= m_update_chunk_count)
    {
        generate_event(_event_error, "networking:session_parameters:chunked:handle_update_payload: [%s] type %d [%s] bad chunk index %d out of %d", get_session_description(), m_parameter_type, m_parameter_type_description, update_chunk->index, m_update_chunk_count);
        halt_tag_debug_untracked_jul_11_2011(480, "bad chunk index");
    }
    else if (update_chunk->index != m_last_update_index + 1)
    {
        generate_event(_event_error, "networking:session_parameters:chunked:handle_update_payload: [%s] type %d [%s] unexpected index [received %d != expected %d]", get_session_description(), m_parameter_type, m_parameter_type_description, update_chunk->index, m_last_update_index + 1);
        halt_tag_debug_untracked_jul_11_2011(491, "unexpected chunk index");
    }
    else
    {
        apply_chunk = true;
    }

    if (apply_chunk)
    {
        long chunk_size = 0;
        unsigned char * chunk_offset = const_cast<unsigned char *>(get_chunk_offset_by_chunk_index(m_update_scratch_data, sizeof(m_update_scratch_data), m_update_encoded_size, update_chunk->index, m_update_chunk_count, sizeof(update_chunk->payload), &chunk_size));
        generate_event(_event_status, "networking:session_parameters:chunked:handle_update_payload: [%s] handling update chunk type %d [%s] [%d of %d]", get_session_description(), m_parameter_type, m_parameter_type_description, update_chunk->index, m_update_chunk_count);
        assert_tag_debug_untracked_jul_11_2011(518, chunk_size>0 && chunk_size<=sizeof(update_chunk->payload));
        assert_tag_debug_untracked_jul_11_2011(519, chunk_offset>=m_update_scratch_data && chunk_offset+chunk_size<=m_update_scratch_data+sizeof(m_update_scratch_data));
        memcpy(chunk_offset, update_chunk->payload, chunk_size);
        m_last_update_index = update_chunk->index;
        success = true;
        if (update_chunk->index == m_update_chunk_count - 1)
        {
            unsigned long checksum = crc_new();
            checksum = crc_checksum_buffer(checksum, m_update_scratch_data, m_update_encoded_size);
            if (checksum != m_update_encoded_checksum)
            {
                generate_event(_event_error, "networking:session_parameters:chunked:handle_update_payload: [%s] parameter %d [%s] failed to verify checksum update for apply [%0x%8X != %0x%8X]", get_session_description(), m_parameter_type, m_parameter_type_description, checksum, m_update_encoded_checksum);
                halt_tag_debug_untracked_jul_11_2011(543, "bad chunk checksum");
                success = false;
            }
            else
            {
                c_bitstream bitstream(m_update_scratch_data, m_update_encoded_size);
                t_type update_data;
                memset(&update_data, 0, sizeof(update_data));
                bitstream.begin_reading();
                success = decode_update(&bitstream, &update_data);
                bitstream.finish_reading();
                if (!success)
                {
                    generate_event(_event_error, "networking:session_parameters:chunked:handle_update_payload: [%s] parameter %d [%s] failed to decode update for apply [%d %d]", get_session_description(), m_parameter_type, m_parameter_type_description, update_chunk->index, m_update_chunk_count);
                    halt_tag_debug_untracked_jul_11_2011(566, "chunk decode failed");
                }
                else
                {
                    generate_event(_event_status, "networking:session_parameters:chunked:handle_update_payload: [%s] applying update chunk type %d [%s] [%d of %d]", get_session_description(), m_parameter_type, m_parameter_type_description, update_chunk->index, m_update_chunk_count);
                    m_parameter_data = update_data;
                }
            }
        }
    }
    if (!success)
    {
        m_update_chunk_count = NONE;
        m_update_encoded_size = NONE;
        m_last_update_index = NONE;
        m_update_encoded_checksum = NONE;
    }
    return success;
}

CHUNKED_TEMPLATE
void CHUNKED_CLASS::get_change_request_payload(long peer_index, long payload_size, void * payload_out) const
{
    s_network_session_parameter_chunked_change_request_chunk * change_request_chunk = static_cast<s_network_session_parameter_chunked_change_request_chunk *>(payload_out);
    assert_tag_debug_untracked_jul_11_2011(602, payload_out);
    assert_tag_debug_untracked_jul_11_2011(603, m_change_request_chunk_count > 0);
    assert_tag_debug_untracked_jul_11_2011(604, m_change_request_encoded_size > 0);
    memset(change_request_chunk, 0, sizeof(*change_request_chunk));
    if (m_change_request_chunk_count <= 0 || m_change_request_encoded_size <= 0)
    {
        generate_event(_event_error, "networking:session_parameters:chunked:get_change_request_payload: [%s] type %d [%s] bad chunk count/encoded size? [0x%8X 0x%8X]", get_session_description(), m_parameter_type, m_parameter_type_description, m_change_request_chunk_count, m_change_request_encoded_size);
    }
    else
    {
        change_request_chunk->index = m_change_request_chunk_index + 1;
        if (change_request_chunk->index == 0)
        {
            change_request_chunk->count = m_change_request_chunk_count;
            change_request_chunk->encoded_size = m_change_request_encoded_size;
            change_request_chunk->encoded_checksum = m_change_request_encoded_checksum;
        }
        long chunk_size = 0;
        unsigned char const * chunk_offset = get_chunk_offset_by_chunk_index(m_change_request_scratch_data, sizeof(m_change_request_scratch_data), m_change_request_encoded_size, change_request_chunk->index, m_change_request_chunk_count, sizeof(change_request_chunk->payload), &chunk_size);
        assert_tag_debug_untracked_jul_11_2011(643, chunk_size > 0 && chunk_size <= sizeof(change_request_chunk->payload));
        if (chunk_size == sizeof(change_request_chunk->payload))
        {
            change_request_chunk->full_payload = true;
        }
        else
        {
            change_request_chunk->full_payload = false;
            change_request_chunk->payload_size = chunk_size;
        }
        memcpy(change_request_chunk->payload, chunk_offset, chunk_size);
    }
}

CHUNKED_TEMPLATE
long CHUNKED_CLASS::get_change_request_payload_size(void) const
{
    return sizeof(s_network_session_parameter_chunked_change_request_chunk);
}

CHUNKED_TEMPLATE
bool CHUNKED_CLASS::handle_change_request_payload(void const * payload)
{
    bool success = false;
    bool apply_chunk = false;
    s_network_session_parameter_chunked_change_request_chunk const * change_request_chunk = static_cast<s_network_session_parameter_chunked_change_request_chunk const *>(payload);
    assert_tag_debug_untracked_jul_11_2011(677, payload);
    if (change_request_chunk->index == 0)
    {
        if (change_request_chunk->count <= 0 || change_request_chunk->count > k_network_session_parameter_chunked_update_max_chunk_count)
        {
            generate_event(_event_error, "networking:session_parameters:chunked:handle_change_request_payload: [%s] type %d [%s] bad chunk count for first chunk %d", get_session_description(), m_parameter_type, m_parameter_type_description, change_request_chunk->count);
        }
        else if (change_request_chunk->encoded_size <= 0)
        {
            generate_event(_event_error, "networking:session_parameters:chunked:handle_change_request_payload: [%s] type %d [%s] bad encoded size for first chunk %d", get_session_description(), m_parameter_type, m_parameter_type_description, change_request_chunk->encoded_size);
        }
        else
        {
            m_change_request_chunk_count = change_request_chunk->count;
            m_change_request_encoded_size = change_request_chunk->encoded_size;
            m_change_request_encoded_checksum = change_request_chunk->encoded_checksum;
            apply_chunk = true;
        }
    }
    else if (change_request_chunk->index < 0 || change_request_chunk->index >= m_change_request_chunk_count)
    {
        generate_event(_event_error, "networking:session_parameters:chunked:handle_change_request_payload: [%s] type %d [%s] bad chunk index %d out of %d", get_session_description(), m_parameter_type, m_parameter_type_description, change_request_chunk->index, m_change_request_chunk_count);
    }
    else if (change_request_chunk->index != m_last_change_request_index + 1)
    {
        generate_event(_event_error, "networking:session_parameters:chunked:handle_change_request_payload: [%s] type %d [%s] unexpected index [%d != %d]", get_session_description(), m_parameter_type, m_parameter_type_description, change_request_chunk->index, m_last_change_request_index + 1);
    }
    else
    {
        apply_chunk = true;
    }

    if (apply_chunk)
    {
        long chunk_size = 0;
        unsigned char * chunk_offset = const_cast<unsigned char *>(get_chunk_offset_by_chunk_index(m_change_request_scratch_data, sizeof(m_change_request_scratch_data), m_change_request_encoded_size, change_request_chunk->index, m_change_request_chunk_count, sizeof(change_request_chunk->payload), &chunk_size));
        generate_event(_event_status, "networking:session_parameters:chunked:handle_change_request_payload: [%s] handling chunk type %d [%s] [%d of %d]", get_session_description(), m_parameter_type, m_parameter_type_description, change_request_chunk->index, m_change_request_chunk_count);
        assert_tag_debug_untracked_jul_11_2011(753, chunk_size > 0 && chunk_size <= sizeof(m_change_request_scratch_data));
        assert_tag_debug_untracked_jul_11_2011(754, chunk_size > 0 && chunk_size <= sizeof(change_request_chunk->payload));
        memcpy(chunk_offset, change_request_chunk->payload, chunk_size);
        success = true;
        m_last_change_request_index = change_request_chunk->index;
        m_last_change_request_timestamp = network_time_get();
        if (change_request_chunk->index == m_change_request_chunk_count - 1)
        {
            unsigned long checksum = crc_new();
            checksum = crc_checksum_buffer(checksum, m_change_request_scratch_data, m_change_request_encoded_size);
            if (checksum != m_change_request_encoded_checksum)
            {
                generate_event(_event_error, "networking:session_parameters:chunked:handle_change_request_payload: [%s] parameter %d [%s] checksum mismatch on apply [%0x%8X != %0x%8X]", get_session_description(), m_parameter_type, m_parameter_type_description, checksum, m_change_request_encoded_checksum);
                success = false;
            }
            else
            {
                c_bitstream bitstream(m_change_request_scratch_data, m_change_request_encoded_size);
                t_type change_request_data;
                memset(&change_request_data, 0, sizeof(change_request_data));
                bitstream.begin_reading();
                success = decode_change_request(&bitstream, &change_request_data);
                bitstream.finish_reading();
                if (!success)
                {
                    generate_event(_event_error, "networking:session_parameters:chunked:handle_change_request_payload: [%s] parameter %d [%s] failed to decode on apply [%d %d %d]", get_session_description(), m_parameter_type, m_parameter_type_description, change_request_chunk->index, m_change_request_chunk_count);
                }
                else
                {
                    generate_event(_event_status, "networking:session_parameters:chunked:handle_change_request_payload: [%s] applying change request chunk type %d [%s] [%d of %d]", get_session_description(), m_parameter_type, m_parameter_type_description, change_request_chunk->index, m_change_request_chunk_count);
                    if (memcmp(&m_parameter_data, &change_request_data, sizeof(m_parameter_data)) != 0 || !get_allowed())
                    {
                        m_parameter_data = change_request_data;
                        set_update_required();
                        validate();
                    }
                }
            }
        }
    }
    if (!success)
    {
        m_last_change_request_index = NONE;
        m_change_request_chunk_count = NONE;
        m_change_request_encoded_size = NONE;
        m_change_request_encoded_checksum = NONE;
        m_last_change_request_timestamp = 0;
    }
    return success;
}

CHUNKED_TEMPLATE
bool CHUNKED_CLASS::parameter_data_ready_for_consumption(void) const
{
    bool ready = false;
    if (m_last_update_index != NONE &&
        m_update_chunk_count != NONE &&
        m_update_encoded_size != NONE &&
        m_last_update_index == m_update_chunk_count - 1)
    {
        ready = true;
    }
    return ready;
}

CHUNKED_TEMPLATE
void CHUNKED_CLASS::notify_reset_peer_state(long peer_index)
{
    m_transmitted_peer_update_chunk_indices[peer_index] = NONE;
}

CHUNKED_TEMPLATE
void CHUNKED_CLASS::notify_clear(void)
{
    clear_internal();
    c_generic_network_session_parameter_data<t_type>::notify_clear();
}

CHUNKED_TEMPLATE
void CHUNKED_CLASS::notify_transition_state_to_become_host(void)
{
    clear_internal();
    if (get_allowed())
    {
        notify_set_update_required();
    }
    c_generic_network_session_parameter_data<t_type>::notify_transition_state_to_become_host();
}

CHUNKED_TEMPLATE
unsigned char const * CHUNKED_CLASS::get_chunk_offset_by_chunk_index(unsigned char const * buffer_to_offset, long buffer_to_offset_size, long buffer_size, long chunk_index, long chunk_count, long max_chunk_size, long * chunk_size_out)
{
    unsigned char const * chunk_offset = buffer_to_offset;
    long offset = 0;
    assert_tag_debug_untracked_jul_11_2011(900, buffer_to_offset);
    assert_tag_debug_untracked_jul_11_2011(901, buffer_size > 0);
    assert_tag_debug_untracked_jul_11_2011(902, chunk_index >= 0 && chunk_index < chunk_count);
    assert_tag_debug_untracked_jul_11_2011(903, max_chunk_size > 0);
    assert_tag_debug_untracked_jul_11_2011(904, chunk_size_out);
    offset = chunk_index * max_chunk_size;
    chunk_offset += offset;
    *chunk_size_out = max_chunk_size;
    if (chunk_index == chunk_count - 1)
    {
        *chunk_size_out = buffer_size - chunk_index * max_chunk_size;
        assert_tag_debug_untracked_jul_11_2011(917, *chunk_size_out<=max_chunk_size);
    }
    assert_tag_debug_untracked_jul_11_2011(920, (offset + (*chunk_size_out)) <= buffer_to_offset_size);
    return chunk_offset;
}

CHUNKED_TEMPLATE
long CHUNKED_CLASS::get_chunk_count_by_buffer_size(long buffer_size, long chunk_size)
{
    long count = 0;
    assert_tag_debug_untracked_jul_11_2011(932, buffer_size > 0);
    assert_tag_debug_untracked_jul_11_2011(933, chunk_size > 0);
    count = buffer_size / chunk_size;
    if (buffer_size % chunk_size != 0)
    {
        count++;
    }
    assert_tag_debug_untracked_jul_11_2011(941, count > 0);
    return count;
}

CHUNKED_TEMPLATE
void CHUNKED_CLASS::clear_internal(void)
{
    m_transmitted_peer_update_chunk_indices.set_all(NONE);
    m_change_request_chunk_index = NONE;
    memset(m_update_scratch_data, 0, sizeof(m_update_scratch_data));
    m_update_encoded_size = NONE;
    m_update_chunk_count = NONE;
    m_update_encoded_checksum = NONE;
    memset(m_change_request_scratch_data, 0, sizeof(m_change_request_scratch_data));
    m_change_request_encoded_size = NONE;
    m_change_request_chunk_count = NONE;
    m_change_request_encoded_checksum = NONE;
    m_last_update_index = NONE;
    m_last_change_request_index = NONE;
    m_last_change_request_timestamp = 0;
}

#undef CHUNKED_TEMPLATE
#undef CHUNKED_CLASS

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __NETWORK_SESSION_PARAMETERS_CHUNKED_H__
