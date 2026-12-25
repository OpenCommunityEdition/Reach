#pragma once
#ifndef __TRANSPORT_ENDPOINT_WINSOCK_H__
#define __TRANSPORT_ENDPOINT_WINSOCK_H__

/* ---------- headers */

#include "omaha\networking\transport\transport.h"
#include "omaha\networking\transport\transport_address.h"

/* ---------- constants */

enum e_transport_endpoint_option
{
    _transport_endpoint_option_broadcast = 2,
};

enum e_transport_thread_safety_checking
{
    _transport_thread_safety_checking_enabled = 0,
    _transport_thread_safety_checking_disabled = 1,
};

/* ---------- definitions */

struct transport_endpoint
{
    unsigned char storage[52];
};

/* ---------- prototypes */

extern transport_endpoint * transport_endpoint_create(e_transport_type type, char const * name);
extern void transport_endpoint_setup(transport_endpoint * endpoint, e_transport_type type, char const * name);
extern void transport_endpoint_delete(transport_endpoint * endpoint);
extern bool transport_endpoint_bind(transport_endpoint * endpoint, transport_address const * address);
extern bool transport_endpoint_listen(transport_endpoint * endpoint);
extern transport_endpoint * transport_endpoint_accept(transport_endpoint * endpoint, char const * name);
extern transport_endpoint * transport_endpoint_accept_temp_hack(transport_endpoint * endpoint, e_transport_thread_safety_checking thread_safety_checking, char const * name);
extern bool transport_endpoint_set_blocking(transport_endpoint * endpoint, bool blocking);
extern bool transport_endpoint_set_option_value(transport_endpoint * endpoint, e_transport_endpoint_option option, long value);
extern bool transport_endpoint_enable_multithreaded_receive(transport_endpoint * endpoint);
extern long transport_endpoint_read_from(transport_endpoint * endpoint, void * buffer, long length, transport_address * address, unsigned long * out_time);
extern long transport_endpoint_write_to(transport_endpoint * endpoint, void const * buffer, long length, transport_address const * address);
extern void transport_endpoint_set_is_alpha(transport_endpoint * endpoint, bool is_alpha);
extern void transport_endpoint_disconnect(transport_endpoint * endpoint);
extern bool transport_endpoint_async_connect(transport_endpoint * endpoint, transport_address const * address);
extern bool transport_endpoint_async_is_connected(transport_endpoint * endpoint, bool * out_connected);
extern bool transport_endpoint_connected(transport_endpoint * endpoint);
extern bool transport_endpoint_readable(transport_endpoint * endpoint);
extern bool transport_endpoint_writeable(transport_endpoint * endpoint);
extern long transport_endpoint_write(transport_endpoint * endpoint, void const * buffer, long length);
extern long transport_endpoint_read(transport_endpoint * endpoint, void * buffer, long length);

/* ---------- globals */

/* ---------- public code */

#endif // __TRANSPORT_ENDPOINT_WINSOCK_H__
