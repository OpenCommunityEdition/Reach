/* ---------- headers */

#include "omaha\saved_games\content\content_overlapped_tasks.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\multithreading\synchronization\synchronization_object.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\interface\c_controller.h"
#include "omaha\networking\online\online_error.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games\\content\\content_overlapped_tasks.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

e_content_origin operator++(e_content_origin & origin, int);

/* ---------- globals */

/* ---------- public code */

c_content_overlapped_task::c_content_overlapped_task(void) :
    c_overlapped_task(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 55)
{
    clear();
}

c_content_overlapped_task::c_content_overlapped_task(char const * file, long line) :
    c_overlapped_task(file, line)
{
    clear();
}

void c_content_overlapped_task::clear(void)
{
    m_controller_index = k_no_controller;
    m_callback = NULL;
    m_callback_user_data = NULL;
}

void c_content_overlapped_task::initialize(
    e_controller_index controller_index,
    c_content_overlapped_task_callback_interface * const callback,
    void * const user_data)
{
    assert_tag_debug_untracked_jul_11_2011(80, VALID_CONTROLLER(controller_index));
    m_controller_index = controller_index;
    m_callback = callback;
    m_callback_user_data = user_data;
    m_succeeded = false;
}

void c_content_single_item_overlapped_task::initialize(
    e_controller_index controller_index,
    c_content_overlapped_task_callback_interface * const callback,
    void * const user_data)
{
    c_content_overlapped_task::initialize(controller_index, callback, user_data);
    m_task_type = _single_item_overlapped_task_type_none;
}

void c_content_single_item_overlapped_task::initialize_create(
    XCONTENT_DATA const * const content_data,
    c_flags<e_content_creation_flag, unsigned char, k_content_creation_flag_count> content_creation_flags,
    long maximum_size_bytes,
    s_static_string<256> const * const content_container_path)
{
    memset(&m_task_data.create, 0, sizeof(m_task_data.create));
    m_task_data.create.content_data = *content_data;
    m_task_data.create.content_creation_flags = content_creation_flags;
    m_task_data.create.maximum_size_bytes = maximum_size_bytes;
    m_task_data.create.content_container_path = *content_container_path;
    m_task_data.create.disposition = 0;
    m_task_data.create.is_corrupt = false;
    m_task_type = _single_item_overlapped_task_type_create;
}

void c_content_single_item_overlapped_task::initialize_cross_title_create(
    XCONTENT_CROSS_TITLE_DATA const * const content_data,
    s_static_string<256> const * const content_container_path)
{
    memset(&m_task_data.cross_title_create, 0, sizeof(m_task_data.cross_title_create));
    m_task_data.cross_title_create.content_data = *content_data;
    m_task_data.cross_title_create.content_container_path = *content_container_path;
    m_task_data.cross_title_create.disposition = 0;
    m_task_data.cross_title_create.is_corrupt = false;
    m_task_type = _single_item_overlapped_task_type_cross_title_create;
}

void c_content_single_item_overlapped_task::initialize_delete(
    XCONTENT_DATA const * const content_data)
{
    memset(&m_task_data.delete_item, 0, sizeof(m_task_data.delete_item));
    m_task_data.delete_item.content_data = *content_data;
    m_task_type = _single_item_overlapped_task_type_delete;
}

void c_content_single_item_overlapped_task::initialize_flush(
    s_static_string<256> const * const content_container_path)
{
    memset(&m_task_data.flush, 0, sizeof(m_task_data.flush));
    m_task_data.flush.content_container_path = *content_container_path;
    m_task_type = _single_item_overlapped_task_type_flush;
}

void c_content_single_item_overlapped_task::initialize_close(
    s_static_string<256> const * const content_container_path)
{
    memset(&m_task_data.close, 0, sizeof(m_task_data.close));
    m_task_data.close.content_container_path = *content_container_path;
    m_task_type = _single_item_overlapped_task_type_close;
}

char const * c_content_single_item_overlapped_task::get_context_string(void) const
{
    char const * task_type_strings[k_single_item_overlapped_task_type_count] =
    {
        "XContentCreateEx",
        "XContentCrossTitleCreate",
        "XContentDelete",
        "XContentFlush",
        "XContentClose"
    };

    char const * result;
    if (m_task_type >= 0 && static_cast<unsigned long>(m_task_type) < k_single_item_overlapped_task_type_count)
    {
        result = task_type_strings[m_task_type];
    }
    else
    {
        result = "<unknown content item task type>";
    }

    return result;
}

unsigned long c_content_single_item_overlapped_task::start(void * platform_handle)
{
    unsigned long result = 0xFFFFFFFF;

    switch (m_task_type)
    {
    case _single_item_overlapped_task_type_none:
        assert_tag_debug_untracked_jul_11_2011(202, 0);
        break;
    case _single_item_overlapped_task_type_create:
        result = start_content_create(platform_handle);
        break;
    case _single_item_overlapped_task_type_cross_title_create:
        result = start_content_create_cross_title(platform_handle);
        break;
    case _single_item_overlapped_task_type_delete:
        result = start_content_delete(platform_handle);
        break;
    case _single_item_overlapped_task_type_flush:
        result = start_content_flush(platform_handle);
        break;
    case _single_item_overlapped_task_type_close:
        result = start_content_close(platform_handle);
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(212, "unreachable");
        break;
    }

    return result;
}

void c_content_single_item_overlapped_task::success(unsigned long return_result)
{
    c_overlapped_task::success(return_result);
    m_succeeded = true;
}

void c_content_single_item_overlapped_task::failure(
    unsigned long calling_result,
    unsigned long overlapped_error,
    unsigned long overlapped_extended_error)
{
    c_overlapped_task::failure(calling_result, overlapped_error, overlapped_extended_error);
    m_succeeded = false;
}

void c_content_single_item_overlapped_task::complete(void)
{
    c_overlapped_task::complete();
}

void c_content_single_item_overlapped_task::post_complete(e_overlapped_task_state task_state)
{
    c_overlapped_task::post_complete(task_state);
    m_callback->on_content_overlapped_task_complete(m_succeeded, m_callback_user_data);
}

unsigned long c_content_single_item_overlapped_task::start_content_create(void * platform_handle)
{
    unsigned long return_result = ERROR_SUCCESS;
    assert_tag_debug_untracked_jul_11_2011(263, VALID_HANDLE(platform_handle));
    assert_tag_debug_untracked_jul_11_2011(264, m_task_type==_single_item_overlapped_task_type_create);

    unsigned long content_flags = xcontent_flags_from_content_creation_flags(m_task_data.create.content_creation_flags);
    ULARGE_INTEGER content_size;
    content_size.LowPart = (m_task_data.create.maximum_size_bytes < 0) ? 0 : m_task_data.create.maximum_size_bytes;
    content_size.HighPart = 0;

    assert_tag_debug_untracked_jul_11_2011(272, m_task_data.create.content_container_path.get_string()[0]!='\0');

    if (controller_get(m_controller_index)->is_signed_in_to_machine())
    {
        return_result = XContentCreateEx(
            m_controller_index,
            m_task_data.create.content_container_path.get_string(),
            &m_task_data.create.content_data,
            content_flags,
            NULL,
            &m_task_data.create.disposition,
            0,
            content_size,
            reinterpret_cast<XOVERLAPPED *>(platform_handle));
    }
    else
    {
        return_result = E_FAIL;
    }

    switch (return_result)
    {
    case ERROR_IO_PENDING:
        break;
    case ERROR_ACCESS_DENIED:
        generate_event(_event_error, "content_tasks: XContentCreateEx() returned ERROR_ACCESS_DENIED - user not signed in?");
        break;
    case ERROR_INVALID_NAME:
        generate_event(
            _event_error,
            "content_tasks: XContentCreateEx() returned ERROR_INVALID_NAME - invalid container name '%s'",
            m_task_data.create.content_container_path.get_string());
        break;
    case ERROR_FILE_CORRUPT:
        m_task_data.create.is_corrupt = true;
        generate_event(_event_error, "content_tasks: XContentCreateEx() returned ERROR_FILE_CORRUPT - notify the user!");
        break;
    default:
        generate_event(_event_error, "content_tasks: XContentCreateEx() returned 0x%08lX", return_result);
        break;
    }

    return return_result;
}

unsigned long c_content_single_item_overlapped_task::start_content_create_cross_title(void * platform_handle)
{
    unsigned long return_result = ERROR_SUCCESS;
    assert_tag_debug_untracked_jul_11_2011(327, VALID_HANDLE(platform_handle));
    assert_tag_debug_untracked_jul_11_2011(328, m_task_type==_single_item_overlapped_task_type_cross_title_create);
    assert_tag_debug_untracked_jul_11_2011(330, m_task_data.cross_title_create.content_container_path.get_string()[0]!='\0');

    if (controller_get(m_controller_index)->is_signed_in_to_machine())
    {
        ULARGE_INTEGER content_size;
        content_size.HighPart = 0;
        content_size.LowPart = 0;
        return_result = XContentCrossTitleCreate(
            XUSER_INDEX_ANY,
            m_task_data.cross_title_create.content_container_path.get_string(),
            &m_task_data.cross_title_create.content_data,
            XCONTENTFLAG_OPENEXISTING,
            NULL,
            &m_task_data.cross_title_create.disposition,
            0,
            content_size,
            reinterpret_cast<XOVERLAPPED *>(platform_handle));
    }
    else
    {
        return_result = E_FAIL;
    }

    switch (return_result)
    {
    case ERROR_IO_PENDING:
        break;
    case ERROR_ACCESS_DENIED:
        generate_event(_event_error, "content_tasks: XContentCrossTitleCreate() returned ERROR_ACCESS_DENIED - user not signed in?");
        break;
    case ERROR_INVALID_NAME:
        generate_event(
            _event_error,
            "content_tasks: XContentCrossTitleCreate() returned ERROR_INVALID_NAME - invalid container name '%s'",
            m_task_data.cross_title_create.content_container_path.get_string());
        break;
    case ERROR_FILE_CORRUPT:
        m_task_data.cross_title_create.is_corrupt = true;
        generate_event(_event_error, "content_tasks: XContentCrossTitleCreate() returned ERROR_FILE_CORRUPT - notify the user!");
        break;
    default:
        generate_event(_event_error, "content_tasks: XContentCrossTitleCreate() returned 0x%08lX", return_result);
        break;
    }

    return return_result;
}

unsigned long c_content_single_item_overlapped_task::start_content_delete(void * platform_handle)
{
    unsigned long return_result = ERROR_SUCCESS;
    XCONTENT_DATA const * content_data = &m_task_data.delete_item.content_data;

    assert_tag_debug_untracked_jul_11_2011(391, VALID_HANDLE(platform_handle));
    assert_tag_debug_untracked_jul_11_2011(392, m_task_type==_single_item_overlapped_task_type_delete);

    if (controller_get(m_controller_index)->is_signed_in_to_machine())
    {
        return_result = XContentDelete(
            m_controller_index,
            content_data,
            reinterpret_cast<XOVERLAPPED *>(platform_handle));
    }
    else
    {
        return_result = E_FAIL;
    }

    if (return_result != ERROR_IO_PENDING)
    {
        generate_event(_event_error, "content_tasks: XContentDelete() returned 0x%08lX", return_result);
    }

    return return_result;
}

unsigned long c_content_single_item_overlapped_task::start_content_flush(void * platform_handle)
{
    unsigned long return_result = ERROR_SUCCESS;
    assert_tag_debug_untracked_jul_11_2011(418, VALID_HANDLE(platform_handle));
    assert_tag_debug_untracked_jul_11_2011(419, m_task_type==_single_item_overlapped_task_type_flush);

    if (controller_get(m_controller_index)->is_signed_in_to_machine())
    {
        return_result = XContentFlush(
            m_task_data.flush.content_container_path,
            reinterpret_cast<XOVERLAPPED *>(platform_handle));
    }
    else
    {
        return_result = E_FAIL;
    }

    if (return_result != ERROR_IO_PENDING)
    {
        generate_event(_event_error, "content_tasks: XContentFlush() returned 0x%08lX", return_result);
    }

    return return_result;
}

unsigned long c_content_single_item_overlapped_task::start_content_close(void * platform_handle)
{
    unsigned long return_result = ERROR_SUCCESS;
    assert_tag_debug_untracked_jul_11_2011(445, VALID_HANDLE(platform_handle));
    assert_tag_debug_untracked_jul_11_2011(446, m_task_type==_single_item_overlapped_task_type_close);

    return_result = XContentClose(
        m_task_data.close.content_container_path,
        reinterpret_cast<XOVERLAPPED *>(platform_handle));

    if (return_result != ERROR_IO_PENDING)
    {
        generate_event(_event_error, "content_tasks: XContentClose() returned 0x%08lX", return_result);
    }

    return return_result;
}

void c_content_enumerate_overlapped_task::initialize(
    e_controller_index controller_index,
    c_content_overlapped_task_callback_interface * const callback,
    void * const user_data,
    unsigned long content_types,
    c_flags<e_content_origin, unsigned char, k_content_origin_count> origin_mask,
    c_flags<e_content_item_type, unsigned short, k_content_item_type_count> item_type_mask,
    s_content_enumeration_result * const results_array,
    long results_array_length,
    void * const optional_resume_enumeration_handle,
    e_content_origin optional_resume_enumeration_origin)
{
    c_content_overlapped_task::initialize(controller_index, callback, user_data);

    m_results_array = results_array;
    m_results_array_length = results_array_length;
    m_results_array_valid_length = 0;
    m_dlc_start_index = -1;
    m_dlc_count = -1;
    m_more_items_available = false;

    m_enumeration_handle = INVALID_HANDLE_VALUE;
    if (VALID_HANDLE(optional_resume_enumeration_handle))
    {
        m_enumeration_handle = optional_resume_enumeration_handle;
        assert_tag_debug_untracked_jul_11_2011(571, optional_resume_enumeration_origin!=_content_origin_invalid);
    }

    m_content_origin = _content_origin_dlc;
    if (optional_resume_enumeration_origin != _content_origin_invalid)
    {
        m_content_origin = optional_resume_enumeration_origin;
        assert_tag_debug_untracked_jul_11_2011(578, VALID_HANDLE(optional_resume_enumeration_handle));
    }

    m_content_types = content_types;
    m_origin_mask = origin_mask;
    m_item_type_mask = item_type_mask;
    m_xcontent_array = reinterpret_cast<XCONTENT_DATA *>(results_array);

    assert_tag_debug_untracked_jul_11_2011(589, m_results_array);

    while (m_content_origin < k_content_origin_count && !m_origin_mask.test(m_content_origin))
    {
        m_content_origin++;
    }
}

e_content_origin operator++(e_content_origin & origin, int)
{
    e_content_origin previous_origin = origin;
    origin = static_cast<e_content_origin>(static_cast<long>(origin) + 1);
    return previous_origin;
}

unsigned long c_content_enumerate_overlapped_task::start(void * platform_handle)
{
    unsigned long out_required_buffer_size;
    unsigned long result = ERROR_CANCELLED;
    long available_content_data_slots = m_results_array_length - m_results_array_valid_length;
    unsigned long content_type;

    if (m_content_origin > _content_origin_cross_title)
    {
        generate_event(_event_warning, "content_tasks: Can't start enumeration, out of valid content origins.");
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(617, m_origin_mask.test(m_content_origin));

        if (m_content_origin == _content_origin_dlc)
        {
            m_dlc_start_index = m_results_array_valid_length;
            m_dlc_count = 0;
        }

        switch (m_content_origin)
        {
        case _content_origin_user:
            content_type = XCONTENTTYPE_SAVEDGAME;
            break;
        case _content_origin_dlc:
            content_type = XCONTENTTYPE_MARKETPLACE;
            break;
        default:
            assert_tag_debug_untracked_jul_11_2011(630, !"invalid content type!");
            content_type = XCONTENTTYPE_SAVEDGAME;
            break;
        }

        if (VALID_HANDLE(m_enumeration_handle))
        {
            assert_tag_debug_untracked_jul_11_2011(638, available_content_data_slots==m_results_array_length);
            result = ERROR_SUCCESS;
            out_required_buffer_size = available_content_data_slots * sizeof(XCONTENT_DATA);
        }
        else
        {
            if (controller_get(m_controller_index)->is_signed_in_to_machine())
            {
                result = XContentCreateEnumerator(
                    m_controller_index,
                    (content_type == XCONTENTTYPE_MARKETPLACE) ? XCONTENTDEVICE_ANY : m_content_types,
                    content_type,
                    0,
                    available_content_data_slots,
                    &out_required_buffer_size,
                    &m_enumeration_handle);
            }
            else
            {
                result = E_FAIL;
            }
        }
    }

    if (result == ERROR_SUCCESS)
    {
        unsigned long available_enumeration_buffer_size_bytes = available_content_data_slots * sizeof(XCONTENT_DATA);
        assert_tag_debug_untracked_jul_11_2011(676, available_enumeration_buffer_size_bytes==out_required_buffer_size);

        result = XEnumerate(
            m_enumeration_handle,
            m_xcontent_array + m_results_array_valid_length,
            available_enumeration_buffer_size_bytes,
            NULL,
            reinterpret_cast<XOVERLAPPED *>(platform_handle));
    }
    else
    {
        generate_event(
            _event_error,
            "content_tasks: XContentCreateEnumerator() failed with error 0x%08lX:%s",
            result,
            online_error_get_string(result).get_string());
    }

    return result;
}

void c_content_enumerate_overlapped_task::success(unsigned long return_result)
{
    long newly_enumerated_item_count = static_cast<long>((return_result < 0) ? 0 : return_result);
    bool enumeration_finished = false;
    long potential_maximum_results = m_results_array_length - m_results_array_valid_length;

    c_overlapped_task::success(return_result);

    assert_tag_debug_untracked_jul_11_2011(707, newly_enumerated_item_count<=potential_maximum_results);

    long write_item_index = m_results_array_valid_length;
    for (long read_item_index = m_results_array_valid_length; read_item_index < m_results_array_valid_length + newly_enumerated_item_count; ++read_item_index)
    {
        XCONTENT_DATA * content_data = &m_xcontent_array[read_item_index];
        if (m_content_origin == _content_origin_user)
        {
            s_content_item_mini_metadata mini_metadata;
            if (content_item_build_mini_metadata_from_raw_container_name(&mini_metadata, content_data->szFileName))
            {
                if (m_item_type_mask.test(mini_metadata.type))
                {
                    m_xcontent_array[write_item_index] = *content_data;
                    ++write_item_index;
                }
            }
            else
            {
                generate_event(
                    _event_warning,
                    "content:c_content_enumerate_overlapped_task: failed to decode mini_metadata from container name, it's probably a corrupt item, will not be included in enumeration results.");
            }
        }
        else
        {
            m_xcontent_array[write_item_index] = *content_data;
            ++write_item_index;
        }
    }

    assert_tag_debug_untracked_jul_11_2011(748, write_item_index <= m_results_array_length);

    newly_enumerated_item_count = write_item_index - m_results_array_valid_length;
    m_results_array_valid_length += newly_enumerated_item_count;

    assert_tag_debug_untracked_jul_11_2011(755, m_results_array_valid_length<=m_results_array_length);

    if (m_content_origin == _content_origin_dlc)
    {
        m_dlc_count += newly_enumerated_item_count;
    }

    if (m_results_array_valid_length < m_results_array_length)
    {
        bool restart_enumeration = false;
        if (return_result < static_cast<unsigned long>(m_results_array_length))
        {
            do
            {
                m_content_origin++;
            } while (m_content_origin < k_content_origin_count && !m_origin_mask.test(m_content_origin));

            if (VALID_HANDLE(m_enumeration_handle))
            {
                CloseHandle(m_enumeration_handle);
                m_enumeration_handle = NULL;
            }

            if (m_content_origin < k_content_origin_count)
            {
                restart_enumeration = true;
            }
            else
            {
                enumeration_finished = true;
                m_more_items_available = false;
            }
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(796, (long)return_result == m_results_array_length);
            if (m_results_array_valid_length == 0)
            {
                restart_enumeration = true;
            }
            else
            {
                enumeration_finished = true;
                m_more_items_available = true;
            }
        }

        if (restart_enumeration)
        {
            assert_tag_debug_untracked_jul_11_2011(821, !enumeration_finished);
            reset();
            if (overlapped_task_start_internal(this, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 826))
            {
                task_recycled_during_completion(true);
            }
            else
            {
                generate_event(_event_error, "c_content_enumerate_overlapped_task: failed to recycle enumeration task!");
                enumeration_finished = true;
            }
        }
    }
    else
    {
        enumeration_finished = true;
        m_more_items_available = true;
        assert_tag_debug_untracked_jul_11_2011(850, VALID_HANDLE(m_enumeration_handle));
    }

    if (enumeration_finished)
    {
        for (long index = m_results_array_valid_length - 1; index >= 0; --index)
        {
            s_content_enumeration_result * result = &m_results_array[index];
            bool decoded = false;
            {
                XCONTENT_DATA * content_data = &m_xcontent_array[index];
                assert_tag_debug_untracked_jul_11_2011(870, pointer_distance32(content_data, result)>=0);
                memmove(result->platform_handle.content_data.get(), content_data, sizeof(XCONTENT_DATA));
            }

            if (index >= m_dlc_start_index && index < m_dlc_start_index + m_dlc_count)
            {
                result->mini_metadata.initialize_to_defaults();
                result->mini_metadata.type = _content_item_type_dlc;
            }
            else
            {
                decoded = content_item_build_mini_metadata_from_raw_container_name(
                    &result->mini_metadata,
                    result->platform_handle.content_data.get()->szFileName);
                if (!decoded)
                {
                    assert_tag_debug_untracked_jul_11_2011(895, !"Failed to build mini-metadata - we should have already succeeded during the enumeration.");
                }
            }
        }

        m_succeeded = true;
    }
}

void c_content_enumerate_overlapped_task::failure(
    unsigned long calling_result,
    unsigned long overlapped_error,
    unsigned long overlapped_extended_error)
{
    c_overlapped_task::failure(calling_result, overlapped_error, overlapped_extended_error);
    m_succeeded = false;
}

void c_content_enumerate_overlapped_task::complete(void)
{
    c_overlapped_task::complete();
}

void c_content_enumerate_overlapped_task::post_complete(e_overlapped_task_state task_state)
{
    c_overlapped_task::post_complete(task_state);
    m_callback->on_content_overlapped_task_complete(m_succeeded, m_callback_user_data);
}

bool c_content_enumerate_overlapped_task::is_result_successful(
    unsigned long calling_result,
    unsigned long overlapped_error,
    unsigned long overlapped_extended_error)
{
    return (calling_result == ERROR_SUCCESS || calling_result == ERROR_IO_PENDING) &&
        ((overlapped_error == ERROR_SUCCESS && overlapped_extended_error == ERROR_SUCCESS) ||
         (overlapped_error == ERROR_FUNCTION_FAILED && overlapped_extended_error == 0x80070012UL));
}

void c_content_enumerate_cross_title_overlapped_task::initialize(
    e_controller_index controller_index,
    c_content_overlapped_task_callback_interface * const callback,
    void * const user_data,
    unsigned long content_types,
    c_flags<e_content_origin, unsigned char, k_content_origin_count> origin_mask,
    s_content_cross_title_enumeration_result * const results_array,
    long results_array_length,
    void * const optional_resume_enumeration_handle,
    e_content_origin optional_resume_enumeration_origin)
{
    c_content_overlapped_task::initialize(controller_index, callback, user_data);

    m_results_array = results_array;
    m_results_array_length = results_array_length;
    m_results_array_valid_length = 0;
    m_unused_34 = -1;
    m_more_items_available = false;

    m_enumeration_handle = INVALID_HANDLE_VALUE;
    if (VALID_HANDLE(optional_resume_enumeration_handle))
    {
        m_enumeration_handle = optional_resume_enumeration_handle;
        assert_tag_debug_untracked_jul_11_2011(976, optional_resume_enumeration_origin!=_content_origin_invalid);
    }

    m_content_origin = _content_origin_dlc;
    if (optional_resume_enumeration_origin != _content_origin_invalid)
    {
        m_content_origin = optional_resume_enumeration_origin;
        assert_tag_debug_untracked_jul_11_2011(983, VALID_HANDLE(optional_resume_enumeration_handle));
    }

    m_content_types = content_types;
    m_origin_mask = origin_mask;
    m_xcontent_cross_title_array = reinterpret_cast<XCONTENT_CROSS_TITLE_DATA *>(results_array);

    assert_tag_debug_untracked_jul_11_2011(993, m_xcontent_cross_title_array);

    while (m_content_origin < k_content_origin_count && !m_origin_mask.test(m_content_origin))
    {
        m_content_origin++;
    }
}

unsigned long c_content_enumerate_cross_title_overlapped_task::start(void * platform_handle)
{
    unsigned long result = ERROR_CANCELLED;
    long available_content_data_slots = m_results_array_length - m_results_array_valid_length;
    unsigned long content_type;

    if (m_content_origin > _content_origin_cross_title)
    {
        generate_event(_event_warning, "content_tasks: Can't start enumeration, out of valid content origins.");
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(1020, m_origin_mask.test(m_content_origin));

        switch (m_content_origin)
        {
        case _content_origin_user:
            content_type = XCONTENTTYPE_SAVEDGAME;
            break;
        case _content_origin_dlc:
            content_type = XCONTENTTYPE_MARKETPLACE;
            break;
        case _content_origin_cross_title:
            content_type = 0x7000;
            break;
        default:
            assert_tag_debug_untracked_jul_11_2011(1028, !"invalid content type!");
            content_type = XCONTENTTYPE_SAVEDGAME;
            break;
        }

        if (VALID_HANDLE(m_enumeration_handle))
        {
            assert_tag_debug_untracked_jul_11_2011(1036, available_content_data_slots==m_results_array_length);
            result = ERROR_SUCCESS;
        }
        else
        {
            if (controller_get(m_controller_index)->is_signed_in_to_machine())
            {
                result = XContentCreateCrossTitleEnumerator(
                    (m_content_origin == _content_origin_cross_title) ? XUSER_INDEX_ANY : static_cast<DWORD>(m_controller_index),
                    m_content_types,
                    content_type,
                    0,
                    available_content_data_slots,
                    NULL,
                    &m_enumeration_handle);
            }
            else
            {
                result = E_FAIL;
            }
        }
    }

    if (result == ERROR_SUCCESS)
    {
        unsigned long available_enumeration_buffer_size_bytes = available_content_data_slots * sizeof(XCONTENT_CROSS_TITLE_DATA);
        result = XEnumerateCrossTitle(
            m_enumeration_handle,
            m_xcontent_cross_title_array + m_results_array_valid_length,
            available_enumeration_buffer_size_bytes,
            NULL,
            reinterpret_cast<XOVERLAPPED *>(platform_handle));
    }
    else
    {
        generate_event(
            _event_error,
            "content_tasks: XContentCreateCrossTitleEnumerator() failed with error 0x%08lX:%s",
            result,
            online_error_get_string(result).get_string());
    }

    return result;
}

void c_content_enumerate_cross_title_overlapped_task::success(unsigned long return_result)
{
    long newly_enumerated_item_count = static_cast<long>((return_result < 0) ? 0 : return_result);
    bool enumeration_finished = false;
    long potential_maximum_results = m_results_array_length - m_results_array_valid_length;

    c_overlapped_task::success(return_result);

    assert_tag_debug_untracked_jul_11_2011(1098, newly_enumerated_item_count<=potential_maximum_results);

    long write_item_index = m_results_array_valid_length;
    for (long read_item_index = m_results_array_valid_length; read_item_index < m_results_array_valid_length + newly_enumerated_item_count; ++read_item_index)
    {
        XCONTENT_CROSS_TITLE_DATA * cross_title_data = &m_xcontent_cross_title_array[read_item_index];
        m_xcontent_cross_title_array[write_item_index] = *cross_title_data;
        ++write_item_index;
    }

    assert_tag_debug_untracked_jul_11_2011(1114, write_item_index <= m_results_array_length);

    newly_enumerated_item_count = write_item_index - m_results_array_valid_length;
    m_results_array_valid_length += newly_enumerated_item_count;

    assert_tag_debug_untracked_jul_11_2011(1121, m_results_array_valid_length<=m_results_array_length);

    if (m_results_array_valid_length < m_results_array_length)
    {
        bool restart_enumeration = false;
        if (return_result < static_cast<unsigned long>(m_results_array_length))
        {
            do
            {
                m_content_origin++;
            } while (m_content_origin < k_content_origin_count && !m_origin_mask.test(m_content_origin));

            if (VALID_HANDLE(m_enumeration_handle))
            {
                CloseHandle(m_enumeration_handle);
                m_enumeration_handle = NULL;
            }

            if (m_content_origin < k_content_origin_count)
            {
                restart_enumeration = true;
            }
            else
            {
                enumeration_finished = true;
                m_more_items_available = false;
            }
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(1157, (long)return_result == m_results_array_length);
            if (m_results_array_valid_length == 0)
            {
                restart_enumeration = true;
            }
            else
            {
                enumeration_finished = true;
                m_more_items_available = true;
            }
        }

        if (restart_enumeration)
        {
            assert_tag_debug_untracked_jul_11_2011(1182, !enumeration_finished);
            reset();
            if (overlapped_task_start_internal(this, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1187))
            {
                task_recycled_during_completion(true);
            }
            else
            {
                generate_event(_event_error, "c_content_enumerate_cross_title_overlapped_task: failed to recycle enumeration task!");
                enumeration_finished = true;
            }
        }
    }
    else
    {
        enumeration_finished = true;
        m_more_items_available = true;
        assert_tag_debug_untracked_jul_11_2011(1211, VALID_HANDLE(m_enumeration_handle));
    }

    if (enumeration_finished)
    {
        for (long index = m_results_array_valid_length - 1; index >= 0; --index)
        {
            s_content_cross_title_enumeration_result * result = &m_results_array[index];
            {
                XCONTENT_CROSS_TITLE_DATA * cross_title_data = &m_xcontent_cross_title_array[index];
                assert_tag_debug_untracked_jul_11_2011(1230, pointer_distance32(cross_title_data, result)>=0);
                memmove(result->platform_handle.content_data.get(), cross_title_data, sizeof(XCONTENT_CROSS_TITLE_DATA));
            }
        }

        m_succeeded = true;
    }
}

void c_content_enumerate_cross_title_overlapped_task::failure(
    unsigned long calling_result,
    unsigned long overlapped_error,
    unsigned long overlapped_extended_error)
{
    c_overlapped_task::failure(calling_result, overlapped_error, overlapped_extended_error);
    m_succeeded = false;
}

void c_content_enumerate_cross_title_overlapped_task::complete(void)
{
    c_overlapped_task::complete();
}

void c_content_enumerate_cross_title_overlapped_task::post_complete(e_overlapped_task_state task_state)
{
    c_overlapped_task::post_complete(task_state);
    m_callback->on_content_overlapped_task_complete(m_succeeded, m_callback_user_data);
}

bool c_content_enumerate_cross_title_overlapped_task::is_result_successful(
    unsigned long calling_result,
    unsigned long overlapped_error,
    unsigned long overlapped_extended_error)
{
    return (calling_result == ERROR_SUCCESS || calling_result == ERROR_IO_PENDING) &&
        ((overlapped_error == ERROR_SUCCESS && overlapped_extended_error == ERROR_SUCCESS) ||
         (overlapped_error == ERROR_FUNCTION_FAILED && overlapped_extended_error == 0x80070012UL));
}

// Note: live source/omaha/memory/static_arrays.h (line 1813) copy-initializes
// `mask` and `result` instead of default-declaring then assigning. Both binary
// instantiations (0x827EE5A8 in simulation_priority.cpp and 0x835C78F0 here)
// emit the temporary copies from separate declaration + assignment statements.
template<>
c_flags_no_init<e_content_creation_flag, unsigned char, k_content_creation_flag_count>
c_flags_no_init<e_content_creation_flag, unsigned char, k_content_creation_flag_count>::get_flagged_inside_range(
    e_content_creation_flag first_bit,
    e_content_creation_flag last_bit) const
{
    assert_decomp(
        valid_bit(first_bit) && valid_bit(last_bit) && (first_bit <= last_bit),
        "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\memory\\static_arrays.h",
        1813);
    c_flags_no_init mask;
    mask = make_mask_from_range(first_bit, last_bit);
    c_flags_no_init result;
    result = *this & mask;
    return result;
}

unsigned long xcontent_flags_from_content_creation_flags(
    c_flags<e_content_creation_flag, unsigned char, k_content_creation_flag_count> content_creation_flags)
{
    unsigned long xcontent_flags;

    assert_tag_debug_untracked_jul_11_2011(
        1299,
        content_creation_flags.get_flagged_inside_range( _content_create_always_bit, _content_create_open_existing_bit).count_set() == 1);

    if (content_creation_flags.test(_content_create_always_bit))
    {
        xcontent_flags = XCONTENTFLAG_CREATEALWAYS;
    }
    else if (content_creation_flags.test(_content_create_open_existing_bit))
    {
        xcontent_flags = XCONTENTFLAG_OPENEXISTING;
    }

    xcontent_flags |=
        (content_creation_flags.test(_content_create_no_profile_transfer_bit) ? XCONTENTFLAG_NOPROFILE_TRANSFER : 0) |
        (content_creation_flags.test(_content_create_no_device_transfer_bit) ? XCONTENTFLAG_NODEVICE_TRANSFER : 0) |
        (content_creation_flags.test(_content_create_strong_signed_bit) ? XCONTENTFLAG_STRONG_SIGNED : 0);

    return xcontent_flags;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
