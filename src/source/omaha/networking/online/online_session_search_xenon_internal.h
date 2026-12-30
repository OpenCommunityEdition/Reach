#pragma once
#ifndef __ONLINE_SESSION_SEARCH_XENON_INTERNAL_H__
#define __ONLINE_SESSION_SEARCH_XENON_INTERNAL_H__

#include "omaha\networking\online\online_session_search_xenon.h"
#include "omaha\cseries\async_xoverlapped.h"
#include <xtl.h>

static e_online_session_search_status const _online_session_search_in_progress = _online_session_search_status_searching;
static e_online_session_search_status const _online_session_search_complete = _online_session_search_status_succeeded;

// The weighted session API is absent from the public 9328 xonline.h.
struct s_online_weighted_live_context
{
    XUSER_CONTEXT context;
    float weight;
};

struct s_online_weighted_live_property
{
    XUSER_PROPERTY property;
    float weight;
};

extern "C" DWORD WINAPI XSessionSearchWeighted(
    DWORD procedure_index, DWORD user_index, DWORD result_count, DWORD user_count,
    WORD weighted_property_count, WORD weighted_context_count,
    s_online_weighted_live_property * weighted_properties, s_online_weighted_live_context * weighted_contexts,
    WORD property_count, WORD context_count, XUSER_PROPERTY * properties, XUSER_CONTEXT * contexts,
    DWORD * results_size, PXSESSION_SEARCHRESULT_HEADER results, PXOVERLAPPED overlapped);

struct s_online_session_search_parameters_internal
{
    DWORD query;
    e_controller_index controller_index;
    long context_count;
    XUSER_CONTEXT contexts[6];
    long property_count;
    XUSER_PROPERTY properties[23];
    long weighted_context_count;
    s_online_weighted_live_context weighted_contexts[6];
    long weighted_property_count;
    s_online_weighted_live_property weighted_properties[23];
};

class c_session_search_overlapped_task : public c_overlapped_task
{
public:
    c_session_search_overlapped_task(char const * file, long line);
    virtual char const * get_context_string(void) const;
    virtual unsigned long start(void * platform_handle);
    void initialize(s_online_session_search_parameters_internal const * parameters);

    unsigned char m_results_buffer[0x11000];
    DWORD m_results_size;
    s_online_session_search_parameters_internal m_parameters;
};

class c_session_search_by_id_overlapped_task : public c_overlapped_task
{
public:
    c_session_search_by_id_overlapped_task(char const * file, long line);
    virtual char const * get_context_string(void) const;
    virtual unsigned long start(void * platform_handle);
    void initialize(long session_id_count, s_transport_secure_identifier const * session_ids, e_controller_index controller_index);

    unsigned char m_results_buffer[0x11000];
    DWORD m_results_size;
    long m_session_id_count;
    s_static_array<s_transport_secure_identifier, 16> m_session_ids;
    e_controller_index m_controller_index;
};

struct s_online_session_search_globals
{
    bool initialized;
    c_session_search_overlapped_task * search_task;
    c_session_search_by_id_overlapped_task * search_by_id_task;
};

#endif // __ONLINE_SESSION_SEARCH_XENON_INTERNAL_H__
