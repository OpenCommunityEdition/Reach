#pragma once
#ifndef __NETWORK_MESSAGE_TYPE_COLLECTION_H__
#define __NETWORK_MESSAGE_TYPE_COLLECTION_H__

/* ---------- headers */

#include "omaha\networking\messages\network_message_gateway.h"

/* ---------- constants */

enum e_network_message_type_flags
{
    _network_message_type_variable_length_bit = 0,
    _network_message_type_message_without_body_bit = 1,
    k_network_message_type_flags_count = 2
};

/* ---------- definitions */

class c_bitstream;

struct s_temporary_message_buffers
{
    unsigned char buffer_a[k_network_message_maximum_size];
    unsigned char buffer_b[k_network_message_maximum_size];
};

class c_network_message_type_collection
{
public:
    typedef void (*encode_message_function)(c_bitstream *, long, void const *);
    typedef bool (*decode_message_function)(c_bitstream *, long, void *);
    typedef bool (*compare_message_function)(long, void *, void *);
    typedef void (*dispose_message_function)(long, void *);
public:
    void clear_message_types(void);
    void check_message_types(void) const;
    void register_message_type(
        e_network_message_type message_type,
        char const * message_type_name,
        long message_type_flags,
        long message_size,
        long message_size_maximum,
        encode_message_function encode,
        decode_message_function decode,
        compare_message_function compare,
        dispose_message_function dispose);
    char const * get_message_type_name(e_network_message_type message_type) const;
    void encode_message(c_bitstream * packet, e_network_message_type message_type, long message_storage_size, void const * message_storage) const;
    bool decode_message(c_bitstream * packet, e_network_message_type * out_message_type, long * out_message_storage_size, void * out_message_storage) const;
    void dispose_message(e_network_message_type message_type, long message_storage_size, void * message_storage) const;
    bool compare_messages(e_network_message_type message_type, long message_storage_size, void const * a, void const * b, bool log_differences) const;
    void encode_message_header(c_bitstream * packet, e_network_message_type message_type, long message_storage_size) const;
    bool decode_message_header(c_bitstream * packet, e_network_message_type * out_message_type, long * out_message_storage_size) const;

private:
    struct s_message_type
    {
        bool initialized;
        char const * name;
        long flags;
        long message_size;
        long message_size_maximum;
        encode_message_function encode_function;
        decode_message_function decode_function;
        compare_message_function compare_function;
        dispose_message_function dispose_function;
    };

    static s_temporary_message_buffers * m_temporary_message_buffer;

    s_message_type m_message_types[k_network_message_type_count];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_MESSAGE_TYPE_COLLECTION_H__
