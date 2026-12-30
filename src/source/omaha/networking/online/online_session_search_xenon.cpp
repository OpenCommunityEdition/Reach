/* ---------- headers */

#include "omaha\networking\online\online_session_search_xenon_internal.h"
#include "omaha\cseries\cseries.h"
#include "omaha\text\unicode.h"
#include "core\corelib\cseries\cseries_macros.h"
#include <string.h>

/* ---------- prototypes */

bool online_session_search_build_internal_search_parameters(s_online_session_search_parameters const * search_parameters, s_online_session_search_parameters_internal * internal_parameters_out);
bool online_session_build_search_result_from_results_buffer(void const * results_buffer, s_online_session_search_results * results_out);
bool online_session_build_id_search_result_from_results_buffer(void const * results_buffer, s_online_session_search_by_id_results * results_out);

/* ---------- globals */

s_online_session_search_globals online_session_search_globals;
static bool g_use_weighted_session_search = true;

/* ---------- public code */

void online_session_search_initialize(void)
{
    memset(&online_session_search_globals, 0, sizeof(online_session_search_globals));
#line 248 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_session_search_xenon.cpp"
    online_session_search_globals.search_task =
        new(__FILE__, 248, _overlapped_allocation_marker) c_session_search_overlapped_task(__FILE__, 248);
    online_session_search_globals.search_by_id_task =
        new(__FILE__, 250, _overlapped_allocation_marker) c_session_search_by_id_overlapped_task(__FILE__, 250);
    online_session_search_globals.initialized = true;
}

void online_session_search_dispose(void)
{
    overlapped_track_delete(online_session_search_globals.search_task);
    overlapped_track_delete(online_session_search_globals.search_by_id_task);
    memset(&online_session_search_globals, 0, sizeof(online_session_search_globals));
}

c_session_search_overlapped_task::c_session_search_overlapped_task(char const * file, long line) :
    c_overlapped_task(file, line)
{
}

char const * c_session_search_overlapped_task::get_context_string(void) const
{
    if (g_use_weighted_session_search)
        return "session-search-weighted";
    else
        return "session-search";
}

unsigned long c_session_search_overlapped_task::start(void * platform_handle)
{
    m_results_size = sizeof(m_results_buffer);
    unsigned long result = 0;
    if (g_use_weighted_session_search)
    {
        result = XSessionSearchWeighted(
            m_parameters.query, m_parameters.controller_index, 50, 1,
            static_cast<WORD>(m_parameters.weighted_property_count), static_cast<WORD>(m_parameters.weighted_context_count),
            m_parameters.weighted_properties, m_parameters.weighted_contexts,
            static_cast<WORD>(m_parameters.property_count), static_cast<WORD>(m_parameters.context_count),
            m_parameters.properties, m_parameters.contexts, &m_results_size,
            reinterpret_cast<PXSESSION_SEARCHRESULT_HEADER>(m_results_buffer), static_cast<PXOVERLAPPED>(platform_handle));
    }
    else
    {
        result = XSessionSearchEx(
            m_parameters.query, m_parameters.controller_index, 50, 1,
            static_cast<WORD>(m_parameters.property_count), static_cast<WORD>(m_parameters.context_count),
            m_parameters.properties, m_parameters.contexts, &m_results_size,
            reinterpret_cast<PXSESSION_SEARCHRESULT_HEADER>(m_results_buffer), static_cast<PXOVERLAPPED>(platform_handle));
    }
#line 145
    assert(m_results_size <= sizeof(m_results_buffer));
    return result;
}

void c_session_search_overlapped_task::initialize(s_online_session_search_parameters_internal const * parameters)
{
    m_parameters = *parameters;
    m_results_size = 0;
}

c_session_search_by_id_overlapped_task::c_session_search_by_id_overlapped_task(char const * file, long line) :
    c_overlapped_task(file, line)
{
}

char const * c_session_search_by_id_overlapped_task::get_context_string(void) const
{
    return "session-by-id-search";
}

unsigned long c_session_search_by_id_overlapped_task::start(void * platform_handle)
{
    m_results_size = sizeof(m_results_buffer);
    unsigned long result = XSessionSearchByIds(
        m_session_id_count, reinterpret_cast<XNKID *>(m_session_ids.get_elements()), m_controller_index,
        &m_results_size, reinterpret_cast<PXSESSION_SEARCHRESULT_HEADER>(m_results_buffer), static_cast<PXOVERLAPPED>(platform_handle));
#line 191
    assert(m_results_size <= sizeof(m_results_buffer));
    return result;
}

void c_session_search_by_id_overlapped_task::initialize(long session_id_count, s_transport_secure_identifier const * session_ids, e_controller_index controller_index)
{
#line 201
    assert(VALID_COUNT(session_id_count, m_session_ids.get_count()));
    m_session_id_count = session_id_count;
    memcpy(m_session_ids.get_elements(), session_ids, sizeof(*session_ids) * session_id_count);
    m_controller_index = controller_index;
    m_results_size = 0;
}

bool online_session_search_initiate(s_online_session_search_parameters const * search_parameters)
{
    bool result = false;
    s_online_session_search_parameters_internal internal_parameters = { 0 };
#line 272
    assert(online_session_search_get_status() != _online_session_search_in_progress);
    if (!online_session_search_build_internal_search_parameters(search_parameters, &internal_parameters))
    {
        generate_event(_event_error, "networking:online:session_search: failed to build live parameters from search parameters");
    }
    else
    {
        online_session_search_globals.search_task->initialize(&internal_parameters);
#line 282
        result = overlapped_task_start(online_session_search_globals.search_task);
        if (!result)
        {
            generate_event(_event_error, "networking:online:session_search: failed to initiate session search query %d/controller %d",
                search_parameters->query, search_parameters->controller_index);
        }
    }
    return result;
}

bool online_session_search_by_id_initiate(long session_count, s_transport_secure_identifier const * session_ids, e_controller_index controller_index)
{
    bool result = false;
    if (online_session_search_by_id_get_status() == _online_session_search_in_progress)
    {
        generate_event(_event_warning, "networking:online:session_search_by_id: can't initiate session search for session [%s]/controller %d, a task is already running",
            transport_secure_identifier_get_string(session_ids), controller_index);
    }
    else
    {
        online_session_search_globals.search_by_id_task->initialize(session_count, session_ids, controller_index);
#line 362
        result = overlapped_task_start(online_session_search_globals.search_by_id_task);
        if (!result)
        {
            generate_event(_event_error, "networking:online:session_search_by_id: failed to initiate session search for session [%s]/controller %d",
                transport_secure_identifier_get_string(session_ids), controller_index);
        }
    }
    return result;
}

e_online_session_search_status online_session_search_get_status(void)
{
    e_overlapped_task_state task_state = online_session_search_globals.search_task->get_task_state();
    e_online_session_search_status status = _online_session_search_status_none;
    switch (task_state)
    {
    case _overlapped_task_state_starting:
    case _overlapped_task_state_pending:
    case _overlapped_task_state_completing:
        status = _online_session_search_in_progress;
        break;
    case _overlapped_task_state_succeeded:
        status = _online_session_search_complete;
        break;
    case _overlapped_task_state_failed:
        status = _online_session_search_status_failed;
        break;
    case _overlapped_task_state_none:
        status = _online_session_search_status_none;
        break;
    default:
        generate_event(_event_error, "networking:online:session_search: unexpected task state %d for session search", task_state);
        status = _online_session_search_status_none;
    }
    return status;
}

bool online_session_search_get_results(s_online_session_search_results * results_out)
{
    bool result = false;
#line 332
    assert(results_out);
    assert(online_session_search_get_status() == _online_session_search_complete);
    result = online_session_build_search_result_from_results_buffer(online_session_search_globals.search_task->m_results_buffer, results_out);
    return result;
}

e_online_session_search_status online_session_search_by_id_get_status(void)
{
    e_overlapped_task_state task_state = online_session_search_globals.search_by_id_task->get_task_state();
    e_online_session_search_status status = _online_session_search_status_none;
    switch (task_state)
    {
    case _overlapped_task_state_starting:
    case _overlapped_task_state_pending:
    case _overlapped_task_state_completing:
        status = _online_session_search_in_progress;
        break;
    case _overlapped_task_state_succeeded:
        status = _online_session_search_complete;
        break;
    case _overlapped_task_state_failed:
        status = _online_session_search_status_failed;
        break;
    case _overlapped_task_state_none:
        status = _online_session_search_status_none;
        break;
    default:
        generate_event(_event_error, "networking:online:session_search_by_id: unexpected task state %d for session search", task_state);
        status = _online_session_search_status_none;
    }
    return status;
}

bool online_session_search_by_id_get_results(s_online_session_search_by_id_results * results_out)
{
    bool result = false;
#line 415
    assert(results_out);
    assert(online_session_search_by_id_get_status() == _online_session_search_complete);
    result = online_session_build_id_search_result_from_results_buffer(online_session_search_globals.search_by_id_task->m_results_buffer, results_out);
    return result;
}

/* ---------- private code */

bool online_session_search_build_internal_search_parameters(
    s_online_session_search_parameters const * search_parameters,
    s_online_session_search_parameters_internal * internal_parameters_out)
{
    bool result = true;
#line 433
    assert(search_parameters->context_count <= NUMBEROF(internal_parameters_out->contexts));
    assert(search_parameters->property_count <= NUMBEROF(internal_parameters_out->properties));

    internal_parameters_out->query = online_constant_get_session_search_query_id(search_parameters->query);
    internal_parameters_out->controller_index = search_parameters->controller_index;
    internal_parameters_out->context_count = search_parameters->context_count;
    for (long context_index = 0; context_index < search_parameters->context_count; context_index++)
    {
        XUSER_CONTEXT * context = &internal_parameters_out->contexts[context_index];
        context->dwContextId = online_constant_get_context_id(search_parameters->contexts[context_index].id);
        context->dwValue = online_constant_get_context_value(search_parameters->contexts[context_index].value);
        result = result && context->dwContextId != NONE;
        result = result && context->dwValue != NONE;
    }
    internal_parameters_out->property_count = search_parameters->property_count;
    for (long property_index = 0; property_index < search_parameters->property_count; property_index++)
    {
        XUSER_PROPERTY * property = &internal_parameters_out->properties[property_index];
        property->dwPropertyId = online_constant_get_property_id(search_parameters->properties[property_index].id);
        property->value = reinterpret_cast<XUSER_DATA const &>(search_parameters->properties[property_index].value);
        result = result && property->dwPropertyId != NONE;
    }
    if (g_use_weighted_session_search)
    {
        internal_parameters_out->weighted_property_count = search_parameters->weighted_property_count;
        for (long property_index = 0; property_index < search_parameters->weighted_property_count; property_index++)
        {
            s_online_weighted_live_property * property = &internal_parameters_out->weighted_properties[property_index];
            property->property.dwPropertyId = online_constant_get_property_id(search_parameters->weighted_properties[property_index].property.id);
            property->property.value = reinterpret_cast<XUSER_DATA const &>(search_parameters->weighted_properties[property_index].property.value);
            property->weight = search_parameters->weighted_properties[property_index].weight;
            result = result && property->property.dwPropertyId != NONE;
        }
    }
    return result;
}

bool online_session_build_search_result_from_results_buffer(void const * results_buffer, s_online_session_search_results * results_out)
{
    bool result = false;
#line 488
    assert(results_buffer);
    assert(results_out);
    XSESSION_SEARCHRESULT_HEADER const * header = static_cast<XSESSION_SEARCHRESULT_HEADER const *>(results_buffer);
    results_out->result_count = header->dwSearchResults;
    if (results_out->result_count > NUMBEROF(results_out->results))
    {
        generate_event(_event_error, "networking:online:session_search: search results has too many entries for search results [%d > %d]",
            results_out->result_count, NUMBEROF(results_out->results));
    }
    else
    {
        for (long result_index = 0; result_index < header->dwSearchResults; result_index++)
        {
            XSESSION_SEARCHRESULT const * live_result = &header->pResults[result_index];
            s_online_session_search_result * search_result = &results_out->results[result_index];
            search_result->description = reinterpret_cast<s_transport_session_description const &>(live_result->info);
            search_result->open_public_slots = live_result->dwOpenPublicSlots;
            search_result->open_private_slots = live_result->dwOpenPrivateSlots;
            search_result->filled_public_slots = live_result->dwFilledPublicSlots;
            search_result->filled_private_slots = live_result->dwFilledPrivateSlots;

            search_result->context_count = PIN(live_result->cContexts, 0, NUMBEROF(search_result->contexts));
            if (search_result->context_count != static_cast<long>(live_result->cContexts))
            {
                generate_event(_event_error, "networking:online:session_search: search is retuning more contexts than we can handle [%d/%d]",
                    search_result->context_count, live_result->cContexts);
            }
            for (long context_index = 0; context_index < search_result->context_count; context_index++)
            {
                XUSER_CONTEXT const * live_context = &live_result->pContexts[context_index];
                s_online_context * context_result = &search_result->contexts[context_index];
                context_result->id = online_constant_get_context_by_id(live_context->dwContextId);
                context_result->value = online_constant_get_context_value_by_value(live_context->dwValue);
            }
            search_result->property_count = PIN(live_result->cProperties, 0, NUMBEROF(search_result->properties));
            if (search_result->property_count != static_cast<long>(live_result->cProperties))
            {
                generate_event(_event_error, "networking:online:session_search: search is retuning more properties than we can handle [%d/%d]",
                    search_result->property_count, live_result->cProperties);
            }
            for (long property_index = 0; property_index < search_result->property_count; property_index++)
            {
                XUSER_PROPERTY const * property = &live_result->pProperties[property_index];
                s_online_property * property_result = &search_result->properties[property_index];
                property_result->id = online_constant_get_property_by_id(property->dwPropertyId);
                property_result->value = reinterpret_cast<s_online_data const &>(property->value);
                if (property_result->value.type == _online_data_unicode)
                {
#line 561
                    assert(property_result->id == _online_property_id_gamer_hostname);
                }
                if (property_result->id == _online_property_id_gamer_hostname)
                {
                    ustrncpy(search_result->session_name, property_result->value.string.ustring, NUMBEROF(search_result->session_name));
                    property_result->value.string.ustring = search_result->session_name;
                }
            }
        }
        result = true;
    }
    return result;
}

bool online_session_build_id_search_result_from_results_buffer(void const * results_buffer, s_online_session_search_by_id_results * results_out)
{
    bool result = false;
#line 587
    assert(results_buffer);
    assert(results_out);
    memset(results_out, 0, sizeof(*results_out));
    XSESSION_SEARCHRESULT_HEADER const * header = static_cast<XSESSION_SEARCHRESULT_HEADER const *>(results_buffer);
    results_out->result_count = header->dwSearchResults;
    if (results_out->result_count > NUMBEROF(results_out->results))
    {
        generate_event(_event_error, "networking:online:session_search: id search results has too many entries for search results [%d > %d]",
            results_out->result_count, NUMBEROF(results_out->results));
    }
    else
    {
        for (long result_index = 0; result_index < header->dwSearchResults; result_index++)
        {
            XSESSION_SEARCHRESULT const * live_result = &header->pResults[result_index];
            s_online_session_search_by_id_result * search_result = &results_out->results[result_index];
            *search_result = reinterpret_cast<s_online_session_search_by_id_result const &>(live_result->info);
        }
        result = true;
    }
    return result;
}
