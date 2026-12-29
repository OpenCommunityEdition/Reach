#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_lsp_xenon.cpp"
#line 1 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_lsp_xenon.cpp"

/* ---------- headers */

#include "omaha\networking\online\online_lsp_xenon.h"
#include "omaha\networking\online\online_lsp_xenon_internal.h"

#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\async_xoverlapped_memory.h"
#include "omaha\math\random_math.h"
#include "omaha\networking\online\online_error.h"
#include "omaha\networking\online\online_xenon.h"
#include "omaha\networking\tools\http_client.h"
#include "omaha\networking\transport\transport.h"

/* ---------- constants */

#ifndef VALID_HANDLE
#define VALID_HANDLE(handle) ((handle) != NULL && (handle) != INVALID_HANDLE_VALUE)
#endif

enum
{
    k_lsp_service_id = 0xBADDF00D,
};

/* ---------- definitions */

/* ---------- prototypes */

static void reset_immediate(void);
static void shuffle_query_results(XTITLE_SERVER_INFO * server_list, unsigned long server_count);
static bool register_server(XTITLE_SERVER_INFO const * server_info, long * out_ip_address);
static void unregister_all_servers(void);
static void unregister_server(long server_index);

/* ---------- globals */

static s_online_lsp_globals g_online_lsp_globals;

/* ---------- public code */

void online_lsp_initialize(void)
{
    memset(&g_online_lsp_globals, 0, sizeof(g_online_lsp_globals));
    g_online_lsp_globals.search_task = new(__FILE__, 243, _overlapped_allocation_marker) c_lsp_search_task(__FILE__, 243);
    for (long server_index = 0; server_index < k_maximum_lsp_servers; ++server_index)
    {
        g_online_lsp_globals.servers[server_index].active = false;
        g_online_lsp_globals.servers[server_index].ip_address.s_addr = 0;
    }
}

void online_lsp_dispose(void)
{
    g_online_lsp_globals.desired_state = _online_lsp_state_none;
    online_lsp_reset();
    overlapped_task_block_until_finished(g_online_lsp_globals.search_task);
    reset_immediate();
    overlapped_track_delete(g_online_lsp_globals.search_task);
    g_online_lsp_globals.search_task = NULL;
}

void online_lsp_update(void)
{
    if (!online_lsp_service_available())
    {
        g_online_lsp_globals.desired_state = _online_lsp_state_none;
    }

    if (g_online_lsp_globals.current_state == _online_lsp_state_none)
    {
        if (g_online_lsp_globals.desired_state == _online_lsp_state_searching &&
            !g_online_lsp_globals.search_task->busy())
        {
            unregister_all_servers();
            g_online_lsp_globals.search_task->reset();
            if (overlapped_task_start_internal(g_online_lsp_globals.search_task, __FILE__, 286))
            {
                g_online_lsp_globals.current_state = _online_lsp_state_searching;
            }
        }
    }
    else if (online_lsp_service_available())
    {
        assert_tag_debug_untracked_jul_11_2011(
            295,
            g_online_lsp_globals.current_state == _online_lsp_state_searching ||
            g_online_lsp_globals.current_state == _online_lsp_state_search_succeeded ||
            g_online_lsp_globals.current_state == _online_lsp_state_search_failed);

        if (g_online_lsp_globals.desired_state == _online_lsp_state_none)
        {
            if (!g_online_lsp_globals.search_task->busy())
            {
                if (g_online_lsp_globals.current_state == _online_lsp_state_searching)
                {
                    g_online_lsp_globals.current_state = _online_lsp_state_none;
                }
                reset_immediate();
            }
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(
                312,
                g_online_lsp_globals.desired_state == _online_lsp_state_searching ||
                g_online_lsp_globals.desired_state == _online_lsp_state_search_succeeded ||
                g_online_lsp_globals.desired_state == _online_lsp_state_search_failed);

            switch (g_online_lsp_globals.search_task->get_task_state())
            {
            case _overlapped_task_state_none:
                halt_tag_debug_untracked_jul_11_2011(317, "lsp search got reset while searching");
                break;

            case _overlapped_task_state_starting:
            case _overlapped_task_state_pending:
            case _overlapped_task_state_completing:
                g_online_lsp_globals.current_state = _online_lsp_state_searching;
                g_online_lsp_globals.desired_state = _online_lsp_state_searching;
                break;

            case _overlapped_task_state_failed:
                g_online_lsp_globals.current_state = _online_lsp_state_search_failed;
                g_online_lsp_globals.desired_state = _online_lsp_state_search_failed;
                break;

            case _overlapped_task_state_succeeded:
                if (g_online_lsp_globals.search_task->get_found_server_count() == 0)
                {
                    g_online_lsp_globals.current_state = _online_lsp_state_search_failed;
                    g_online_lsp_globals.desired_state = _online_lsp_state_search_failed;
                }
                else
                {
                    g_online_lsp_globals.current_state = _online_lsp_state_search_succeeded;
                    g_online_lsp_globals.desired_state = _online_lsp_state_search_succeeded;
                }
                break;

            default:
                halt_tag_debug_untracked_jul_11_2011(342, "unreachable");
                break;
            }
        }
    }
}

bool online_lsp_service_available(void)
{
    bool available = online_is_connected_to_live();
    return available;
}

e_online_lsp_state online_lsp_get_state(void)
{
    return g_online_lsp_globals.desired_state;
}

bool online_lsp_begin_search(void)
{
    g_online_lsp_globals.desired_state = _online_lsp_state_searching;
    return true;
}

void online_lsp_reset(void)
{
    g_online_lsp_globals.desired_state = _online_lsp_state_none;
    if (g_online_lsp_globals.current_state == _online_lsp_state_search_succeeded ||
        g_online_lsp_globals.current_state == _online_lsp_state_search_failed)
    {
        reset_immediate();
    }
}

void online_lsp_deactivate_server(long server_index)
{
    assert_tag_debug_untracked_jul_11_2011(391, g_online_lsp_globals.current_state == _online_lsp_state_search_succeeded);
    unregister_server(server_index);
}

unsigned long online_lsp_get_server_count(void)
{
    assert_tag_debug_untracked_jul_11_2011(401, g_online_lsp_globals.search_task->get_task_state() == _overlapped_task_state_succeeded);
    return g_online_lsp_globals.search_task->get_found_server_count();
}

bool online_lsp_get_server_description(long server_index, c_static_string<200> * description)
{
    bool result = false;
    XTITLE_SERVER_INFO const * server_info = g_online_lsp_globals.search_task->get_found_server(server_index);
    if (server_info != NULL)
    {
        description->set(server_info->szServerInfo);
        result = true;
    }
    return result;
}

bool online_lsp_activate_and_retrieve_server(int server_index, long * ip_address)
{
    assert_tag_debug_untracked_jul_11_2011(426, VALID_INDEX(server_index, g_online_lsp_globals.search_task->get_found_server_count()));
    assert_tag_debug_untracked_jul_11_2011(427, g_online_lsp_globals.search_task->get_task_state() == _overlapped_task_state_succeeded);

    bool result = false;
    XTITLE_SERVER_INFO const * server_info = g_online_lsp_globals.search_task->get_found_server(server_index);
    if (g_online_lsp_globals.servers[server_index].active)
    {
        *ip_address = g_online_lsp_globals.servers[server_index].ip_address.s_addr;
        result = true;

        c_static_string<16> server_ip_string;
        c_static_string<16> local_ip_string;
        c_http_client::get_ip_address_string(server_info->inaServer.s_addr, &server_ip_string);
        c_http_client::get_ip_address_string(*ip_address, &local_ip_string);
        generate_event(
            _event_message,
            "networking:online:lsp: using activated server %d %s as %s",
            server_index,
            server_ip_string.get_string(),
            local_ip_string.get_string());
    }
    else if (register_server(server_info, ip_address))
    {
        g_online_lsp_globals.servers[server_index].active = true;
        g_online_lsp_globals.servers[server_index].ip_address.s_addr = *ip_address;
        result = true;

        c_static_string<16> server_ip_string;
        c_static_string<16> local_ip_string;
        c_http_client::get_ip_address_string(server_info->inaServer.s_addr, &server_ip_string);
        c_http_client::get_ip_address_string(*ip_address, &local_ip_string);
        generate_event(
            _event_message,
            "networking:online:lsp: activated new server %d %s as %s",
            server_index,
            server_ip_string.get_string(),
            local_ip_string.get_string());
    }

    return result;
}

bool online_lsp_get_server_ip(long server_index, long * ip_address)
{
    bool result = false;
    XTITLE_SERVER_INFO const * server_info = g_online_lsp_globals.search_task->get_found_server(server_index);
    if (server_info != NULL)
    {
        *ip_address = server_info->inaServer.s_addr;
        result = true;
    }
    return result;
}

/* ---------- c_lsp_search_task */

c_lsp_search_task::c_lsp_search_task(char const * file, long line) :
    c_overlapped_task(file, line),
    m_enumeration_handle(INVALID_HANDLE_VALUE),
    m_overlapped_results_buffer(NULL),
    m_server_address_count(0)
{
}

char const * c_lsp_search_task::get_context_string(void) const
{
    return "lsp search";
}

unsigned long c_lsp_search_task::start(void * platform_handle)
{
    assert_tag_debug_untracked_jul_11_2011(71, m_enumeration_handle == INVALID_HANDLE_VALUE);
    assert_tag_debug_untracked_jul_11_2011(72, m_overlapped_results_buffer == NULL);
    assert_tag_debug_untracked_jul_11_2011(73, m_server_address_count == 0);

    DWORD buffer_size = 0;
    {
        DWORD error_status = XTitleServerCreateEnumerator(NULL, NUMBEROF(m_server_address), &buffer_size, &m_enumeration_handle);
        assert_tag_debug_untracked_jul_11_2011(83, error_status != ERROR_IO_PENDING);

        if (error_status == ERROR_SUCCESS)
        {
            assert_tag_debug_untracked_jul_11_2011(87, VALID_HANDLE(m_enumeration_handle));
            m_overlapped_results_buffer = static_cast<XTITLE_SERVER_INFO *>(overlapped_malloc_tracked(buffer_size, __FILE__, 89));
            if (m_overlapped_results_buffer != NULL)
            {
                error_status = XEnumerate(
                    m_enumeration_handle,
                    m_overlapped_results_buffer,
                    buffer_size,
                    NULL,
                    static_cast<XOVERLAPPED *>(platform_handle));
            }
            else
            {
                error_status = ERROR_CANCELLED;
            }
        }

        return error_status;
    }
}

bool c_lsp_search_task::is_result_successful(
    unsigned long calling_result,
    unsigned long overlapped_error,
    unsigned long overlapped_extended_error)
{
    return (calling_result == ERROR_SUCCESS || calling_result == ERROR_IO_PENDING) &&
        ((overlapped_error == ERROR_SUCCESS && overlapped_extended_error == ERROR_SUCCESS) ||
         (overlapped_error == ERROR_FUNCTION_FAILED && overlapped_extended_error == 0x80070012UL));
}

void c_lsp_search_task::success(unsigned long return_result)
{
    m_server_address_count = return_result;
    if (m_server_address_count > 0)
    {
        assert_tag_debug_untracked_jul_11_2011(129, m_server_address_count < NUMBEROF(m_server_address));
        memcpy(m_server_address, m_overlapped_results_buffer, sizeof(XTITLE_SERVER_INFO) * m_server_address_count);

        for (unsigned long server_index = 0; server_index < static_cast<unsigned long>(m_server_address_count); ++server_index)
        {
            c_static_string<200> server_info(m_server_address[server_index].szServerInfo);
            generate_event(
                _event_status,
                "networking:online:lsp: query server ip 0x%08lX, flags 0x%08lX, server info '%s'",
                m_server_address[server_index].inaServer.s_addr,
                m_server_address[server_index].dwFlags,
                server_info.get_string());
        }

        shuffle_query_results(m_server_address, m_server_address_count);
    }
}

void c_lsp_search_task::complete(void)
{
    if (VALID_HANDLE(m_enumeration_handle))
    {
        CloseHandle(m_enumeration_handle);
        m_enumeration_handle = INVALID_HANDLE_VALUE;
    }

    if (m_overlapped_results_buffer != NULL)
    {
        overlapped_free(m_overlapped_results_buffer);
        m_overlapped_results_buffer = NULL;
    }
}

void c_lsp_search_task::reset(void)
{
    c_overlapped_task::reset();
    assert_tag_debug_untracked_jul_11_2011(169, m_enumeration_handle == INVALID_HANDLE_VALUE);
    assert_tag_debug_untracked_jul_11_2011(170, m_overlapped_results_buffer == NULL);
    m_server_address_count = 0;
}

long c_lsp_search_task::get_found_server_count(void) const
{
    return m_server_address_count;
}

XTITLE_SERVER_INFO const * c_lsp_search_task::get_found_server(long server_index)
{
    vassert_tag_debug_untracked_jul_11_2011(
        184,
        server_index >= 0 && static_cast<unsigned long>(server_index) < m_server_address_count,
        "server_index >= 0 && server_index < m_server_address_count");
    return &m_server_address[server_index];
}

/* ---------- private code */

static void reset_immediate(void)
{
    assert_tag_debug_untracked_jul_11_2011(
        496,
        g_online_lsp_globals.current_state == _online_lsp_state_none ||
        g_online_lsp_globals.current_state == _online_lsp_state_search_succeeded ||
        g_online_lsp_globals.current_state == _online_lsp_state_search_failed);

    generate_event(_event_message, "networking:online:lsp: calling reset_immediate()");
    unregister_all_servers();
    if (g_online_lsp_globals.search_task->busy())
    {
        overlapped_task_terminate(g_online_lsp_globals.search_task);
    }
    g_online_lsp_globals.current_state = _online_lsp_state_none;
}

static void shuffle_query_results(XTITLE_SERVER_INFO * server_list, unsigned long server_count)
{
    for (long server_index = 0; static_cast<unsigned long>(server_index) < server_count - 1; ++server_index)
    {
        long swap_index = _random_range(
            get_local_random_seed_address(),
            NULL,
            __FILE__,
            521,
            static_cast<short>(server_index),
            static_cast<short>(server_count));

        XTITLE_SERVER_INFO temp = server_list[server_index];
        server_list[server_index] = server_list[swap_index];
        server_list[swap_index] = temp;
    }
}

static bool register_server(XTITLE_SERVER_INFO const * server_info, long * out_ip_address)
{
    bool result = false;
    IN_ADDR secure_address;
    INT error = 0;
    if (online_is_connected_to_live())
    {
        error = XNetServerToInAddr(server_info->inaServer, k_lsp_service_id, &secure_address);
        if (error == 0)
        {
            *out_ip_address = secure_address.s_addr;
            result = true;
        }
        else
        {
            generate_event(
                _event_warning,
                "networking:online:lsp: XNetServerToInAddr failed with result code %s.",
                online_error_get_string(error).get_string());
        }
    }
    else
    {
        generate_event(
            _event_warning,
            "networking:online:lsp: not connected to live, can't call XNetServerToInAddr!");
    }

    return result;
}

static void unregister_all_servers(void)
{
    for (long server_index = 0; server_index < k_maximum_lsp_servers; ++server_index)
    {
        unregister_server(server_index);
    }
}

static void unregister_server(long server_index)
{
    if (g_online_lsp_globals.servers[server_index].active)
    {
        IN_ADDR ip_address = g_online_lsp_globals.servers[server_index].ip_address;
        assert_tag_debug_untracked_jul_11_2011(580, ip_address.s_addr);

        if (transport_available())
        {
            DWORD error = XNetUnregisterInAddr(g_online_lsp_globals.servers[server_index].ip_address);
            if (error != 0)
            {
                c_static_string<16> ip_string;
                c_http_client::get_ip_address_string(ip_address.s_addr, &ip_string);
                generate_event(
                    _event_warning,
                    "networking:online:lsp: XNetUnregisterInAddr() failed with error code %s on ip address %s.",
                    online_error_get_string(error).get_string(),
                    ip_string.get_string());
            }
        }
        else
        {
            generate_event(
                _event_message,
                "networking:online:lsp: Not trying to unregister server address because transport is unavailable.");
        }

        g_online_lsp_globals.servers[server_index].active = false;
        g_online_lsp_globals.servers[server_index].ip_address.s_addr = 0;
    }
}
