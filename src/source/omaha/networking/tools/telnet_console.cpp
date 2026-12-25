#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\tools\\telnet_console.cpp"

/* ---------- headers */

#include "omaha\networking\tools\telnet_console.h"

#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\hs\hs.h"
#include "omaha\hs\hs_runtime.h"
#include "omaha\multithreading\synchronization_spasm.h"
#include "omaha\networking\transport\transport.h"
#include "omaha\networking\transport\transport_address.h"
#include "omaha\networking\transport\transport_endpoint_winsock.h"
#include "omaha\profiler\profiler.h"
#include "omaha\profiler\profiler_tracedump.h"

#include <ctype.h>
#include <stdarg.h>
#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_telnet_console_globals telnet_console_globals;

/* ---------- public code */

void telnet_console_initialize(void)
{
    memset(&telnet_console_globals, 0, sizeof(telnet_console_globals));
    transport_register_transition_functions(NULL, telnet_console_transport_shutdown, NULL, NULL);
    telnet_console_globals.initialized = true;
    try_to_open_for_business();
}

void telnet_console_dispose(void)
{
    if (telnet_console_globals.initialized)
    {
        telnet_console_transport_shutdown(NULL);
        telnet_console_globals.initialized = false;
    }
    memset(&telnet_console_globals, 0, sizeof(telnet_console_globals));
}

void telnet_console_update(void)
{
    static long profile_index = profiler_add_new_definition("telnet_console_update", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 133);
    c_profile_instance profile(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

    if (telnet_console_globals.initialized)
    {
        if (telnet_console_globals.connected)
        {
            if (transport_endpoint_readable(telnet_console_globals.listening_endpoint))
            {
                transport_endpoint * accepted_endpoint = transport_endpoint_accept_temp_hack(
                    telnet_console_globals.listening_endpoint,
                    _transport_thread_safety_checking_disabled,
                    "telnet_console_client");
                if (accepted_endpoint != NULL)
                {
                    bool accepted = false;
                    for (long client_index = 0; client_index < NUMBEROF(telnet_console_globals.clients); client_index++)
                    {
                        c_telnet_console_scope_lock scope_lock;
                        if (telnet_console_globals.clients[client_index].endpoint == NULL)
                        {
                            char message[] = "Would you like to play a game?\r\n";
                            long message_length = sizeof(message);
                            long bytes_written = transport_endpoint_write(accepted_endpoint, message, message_length);
                            if (bytes_written == message_length)
                            {
                                telnet_console_globals.clients[client_index].endpoint = accepted_endpoint;
                                telnet_console_globals.clients[client_index].command_buffer[0] = '\0';
                                accepted = true;
                            }
                            break;
                        }
                    }
                    if (!accepted)
                    {
                        char message[] = "Sorry - the maximum number of telnet clients are already connected. goodbye!\r\n";
                        long bytes_written = transport_endpoint_write(accepted_endpoint, message, strlen(message));
                        transport_endpoint_delete(accepted_endpoint);
                    }
                }
            }

            for (long client_index = 0; client_index < NUMBEROF(telnet_console_globals.clients); client_index++)
            {
                long bytes_read = 0;
                char client_buffer[k_telnet_command_buffer_size];
                {
                    c_telnet_console_scope_lock scope_lock;
                    if (telnet_console_globals.clients[client_index].endpoint != NULL &&
                        transport_endpoint_readable(telnet_console_globals.clients[client_index].endpoint))
                    {
                        bytes_read = transport_endpoint_read(
                            telnet_console_globals.clients[client_index].endpoint,
                            client_buffer,
                            sizeof(client_buffer));
                        if (bytes_read <= 0)
                        {
                            if (telnet_console_globals.clients[client_index].endpoint != NULL)
                            {
                                transport_endpoint_delete(telnet_console_globals.clients[client_index].endpoint);
                                telnet_console_globals.clients[client_index].endpoint = NULL;
                                generate_event(_event_warning, "telnet: connection lost to telnet client");
                            }
                        }
                    }
                }
                if (bytes_read > 0)
                {
                    if (!process_telnet_client_buffer(&telnet_console_globals.clients[client_index], client_buffer, bytes_read))
                    {
                        c_telnet_console_scope_lock scope_lock;
                        if (telnet_console_globals.clients[client_index].endpoint != NULL)
                        {
                            transport_endpoint_delete(telnet_console_globals.clients[client_index].endpoint);
                            telnet_console_globals.clients[client_index].endpoint = NULL;
                        }
                    }
                }
            }
        }
        else
        {
            try_to_open_for_business();
        }
    }
}

void telnet_console_print(char const * string)
{
    if (telnet_console_globals.initialized && !trace_dump_is_trace_enabled())
    {
        if (string != NULL && string[0] != '\0')
        {
            long string_length = strlen(string);
            for (long client_index = 0; client_index < NUMBEROF(telnet_console_globals.clients); client_index++)
            {
                c_telnet_console_scope_lock scope_lock;
                if (telnet_console_globals.clients[client_index].endpoint != NULL)
                {
                    long bytes_written = transport_endpoint_write(
                        telnet_console_globals.clients[client_index].endpoint,
                        string,
                        string_length);
                    bool newline_written = false;
                    if (bytes_written == string_length)
                    {
                        char newline[] = "\r\n";
                        short const newline_size = sizeof(newline);
                        bytes_written = transport_endpoint_write(
                            telnet_console_globals.clients[client_index].endpoint,
                            newline,
                            newline_size);
                        if (bytes_written == newline_size)
                        {
                            newline_written = true;
                        }
                    }
                    if (!newline_written)
                    {
                        if (telnet_console_globals.clients[client_index].endpoint != NULL)
                        {
                            transport_endpoint_delete(telnet_console_globals.clients[client_index].endpoint);
                            telnet_console_globals.clients[client_index].endpoint = NULL;
                            generate_event(_event_warning, "telnet: connection lost to telnet client");
                        }
                    }
                }
            }
        }
    }
}

void telnet_console_printf(char const * format, ...)
{
    va_list args;
    va_start(args, format);
    char buffer[512];
    cvsnzprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    telnet_console_print(buffer);
}

/* ---------- private code */

void telnet_console_transport_shutdown(void * user_data)
{
    if (telnet_console_globals.initialized && telnet_console_globals.connected)
    {
        if (telnet_console_globals.listening_endpoint != NULL)
        {
            transport_endpoint_delete(telnet_console_globals.listening_endpoint);
            telnet_console_globals.listening_endpoint = NULL;
        }
        for (long client_index = 0; client_index < NUMBEROF(telnet_console_globals.clients); client_index++)
        {
            c_telnet_console_scope_lock scope_lock;
            if (telnet_console_globals.clients[client_index].endpoint != NULL)
            {
                transport_endpoint_delete(telnet_console_globals.clients[client_index].endpoint);
                telnet_console_globals.clients[client_index].endpoint = NULL;
            }
        }
        telnet_console_globals.connected = false;
    }
}

c_telnet_console_scope_lock::c_telnet_console_scope_lock(void)
{
    critical_section_enter_internal(g_omaha_critical_sections[_critical_section_telnet_console], _critical_section_recursive_0);
}

c_telnet_console_scope_lock::~c_telnet_console_scope_lock(void)
{
    critical_section_leave_internal(g_omaha_critical_sections[_critical_section_telnet_console], _critical_section_recursive_0);
}

bool process_telnet_client_buffer(s_telnet_client * client, char const * buffer, long buffer_length)
{
    bool keep_connected = true;
    for (long index = 0; keep_connected && index < buffer_length; index++)
    {
        bool echo_character = false;
        bool append_character = false;
        if (buffer[index] <= 127)
        {
            switch (buffer[index])
            {
            case '\r':
            case '\n':
                if (client->command_buffer[0] != '\0')
                {
                    if (hs_compile_and_evaluate(_event_message, "telnet", client->command_buffer, true))
                    {
                        if (hs_runtime_safe_to_gc())
                        {
                            hs_node_gc();
                        }
                    }
                    client->command_buffer[0] = '\0';
                }
                break;

            case '\b':
                if (client->command_buffer[0] != '\0')
                {
                    long command_length = strlen(client->command_buffer);
                    if (command_length > 0)
                    {
                        client->command_buffer[command_length - 1] = '\0';
                    }
                }
                break;

            case '\x04':
            {
                char const * goodbye = "\r\nGoodbye!\r\n";
                if (client->endpoint != NULL)
                {
                    transport_endpoint_write(client->endpoint, goodbye, strlen(goodbye));
                }
                keep_connected = false;
                break;
            }

            default:
                if (isprint(static_cast<unsigned char>(buffer[index])))
                {
                    append_character = true;
                }
                break;
            }
        }
        append_character &= keep_connected;
        echo_character &= keep_connected;
        if (append_character)
        {
            long new_length = strlen(client->command_buffer) + 1;
            if (new_length < NUMBEROF(client->command_buffer))
            {
                client->command_buffer[new_length - 1] = buffer[index];
                client->command_buffer[new_length] = '\0';
            }
            else
            {
                char overflow_message[] = "\r\nOverflowed client command buffer; resetting command buffer\r\n";
                short const overflow_length = sizeof(overflow_message);
                client->command_buffer[0] = '\0';
                long bytes_written = transport_endpoint_write(client->endpoint, overflow_message, overflow_length);
                if (bytes_written != overflow_length)
                {
                    generate_event(_event_warning, "telnet: failed to write to telnet client");
                    keep_connected = false;
                }
                break;
            }
        }
        if (echo_character)
        {
            long bytes_written = transport_endpoint_write(client->endpoint, &buffer[index], 1);
            if (bytes_written != 1)
            {
                generate_event(_event_warning, "telnet: failed to write to telnet client");
                keep_connected = false;
            }
        }
    }
    return keep_connected;
}

void try_to_open_for_business(void)
{
    if (transport_available())
    {
        telnet_console_globals.listening_endpoint = transport_endpoint_create(_transport_type_tcp, "telnet_listening");
        if (telnet_console_globals.listening_endpoint != NULL)
        {
            transport_address address;
            transport_get_listen_address(&address, k_telnet_console_port);
            if (transport_endpoint_bind(telnet_console_globals.listening_endpoint, &address))
            {
                if (transport_endpoint_listen(telnet_console_globals.listening_endpoint) &&
                    transport_endpoint_set_blocking(telnet_console_globals.listening_endpoint, false))
                {
                    telnet_console_globals.connected = true;
                }
                else
                {
                    transport_endpoint_delete(telnet_console_globals.listening_endpoint);
                    telnet_console_globals.listening_endpoint = NULL;
                    generate_event(_event_warning, "telnet: listen_endpoint() failed on telnet console endpoint");
                }
            }
            else
            {
                transport_endpoint_delete(telnet_console_globals.listening_endpoint);
                telnet_console_globals.listening_endpoint = NULL;
                generate_event(_event_warning, "telnet: transport_endpoint_bind() failed on telnet console endpoint");
            }
        }
        else
        {
            generate_event(_event_warning, "telnet: transport_endpoint_create() failed on telnet console endpoint");
        }
    }
}
