#pragma once
#ifndef __NETWORK_SESSION_PARAMETER_TYPE_COLLECTION_H__
#define __NETWORK_SESSION_PARAMETER_TYPE_COLLECTION_H__

/* ---------- headers */

#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

long const k_network_session_parameters_update_payload_size = 6144;
long const k_network_session_parameters_request_payload_size = 6144;

/* ---------- definitions */

class c_bitstream;

class c_network_session_parameter_type_collection
{
public:
    void clear_session_parameter_types(void);
    void check_session_parameter_types(void) const;
    void register_session_parameter_type(
        e_network_session_parameter_type session_parameter_type,
        char const * session_parameter_name,
        void (*update_encode)(c_bitstream *, void const *, long),
        bool (*update_decode)(c_bitstream *, void *, long),
        bool (*update_compare)(void *, void *, long),
        long update_size,
        void (*change_request_encode)(c_bitstream *, void const *, long),
        bool (*change_request_decode)(c_bitstream *, void *, long),
        bool (*change_request_compare)(void *, void *, long),
        long change_request_size);
    void encode_update(
        e_network_session_parameter_type session_parameter_type,
        c_bitstream * bitstream,
        void const * update_message,
        long update_size);
    bool decode_update(
        e_network_session_parameter_type session_parameter_type,
        c_bitstream * bitstream,
        void * update_message,
        long update_size);
    bool compare_update(
        e_network_session_parameter_type session_parameter_type,
        void * update_a,
        void * update_b,
        long update_size);
    void encode_change_request(
        e_network_session_parameter_type session_parameter_type,
        c_bitstream * bitstream,
        void const * change_request_message,
        long change_request_size);
    bool decode_change_request(
        e_network_session_parameter_type session_parameter_type,
        c_bitstream * bitstream,
        void * change_request_message,
        long change_request_size);
    bool compare_change_request(
        e_network_session_parameter_type session_parameter_type,
        void * change_request_a,
        void * change_request_b,
        long change_request_size);
    long get_update_size(e_network_session_parameter_type session_parameter_type);
    long get_change_request_size(e_network_session_parameter_type session_parameter_type);
    char const * get_name(e_network_session_parameter_type session_parameter_type);

    struct s_parameter_type
    {
        bool initialized;
        char const * name;
        void (*update_encode)(c_bitstream *, void const *, long);
        bool (*update_decode)(c_bitstream *, void *, long);
        bool (*update_compare)(void *, void *, long);
        long update_size;
        void (*change_request_encode)(c_bitstream *, void const *, long);
        bool (*change_request_decode)(c_bitstream *, void *, long);
        bool (*change_request_compare)(void *, void *, long);
        long change_request_size;
    };

private:
    s_parameter_type m_session_parameter_types[k_network_session_parameter_type_count];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_SESSION_PARAMETER_TYPE_COLLECTION_H__
