#pragma once
#ifndef __TELNET_CONSOLE_H__
#define __TELNET_CONSOLE_H__

/* ---------- headers */

/* ---------- constants */

enum
{
    k_maximum_telnet_clients = 1,
    k_telnet_command_buffer_size = 4096,
    k_telnet_console_port = 23,
};

/* ---------- definitions */

struct transport_endpoint;

struct s_telnet_client
{
    transport_endpoint * endpoint;
    char command_buffer[k_telnet_command_buffer_size];
};

struct s_telnet_console_globals
{
    transport_endpoint * listening_endpoint;
    s_telnet_client clients[k_maximum_telnet_clients];
    bool connected;
    bool initialized;
};

class c_telnet_console_scope_lock
{
public:
    c_telnet_console_scope_lock(void);
    ~c_telnet_console_scope_lock(void);
};

/* ---------- prototypes */

extern void telnet_console_initialize(void);
extern void telnet_console_dispose(void);
extern void telnet_console_update(void);
extern void telnet_console_print(char const * string);
extern void telnet_console_printf(char const * format, ...);
extern void telnet_console_transport_shutdown(void * user_data);
extern bool process_telnet_client_buffer(s_telnet_client * client, char const * buffer, long buffer_length);
extern void try_to_open_for_business(void);

/* ---------- globals */

/* ---------- public code */

#endif // __TELNET_CONSOLE_H__
