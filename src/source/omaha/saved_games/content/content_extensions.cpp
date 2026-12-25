#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games\\content\\content_extensions.cpp"

/* ---------- headers */

#include <xtl.h>

#include "omaha\saved_games\content\content_extensions.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\cui\cui_buffer.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\content\content_item_mini_metadata.h"
#include "omaha\saved_games\saved_game_files.h"
#include "omaha\tag_files\files.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static char const * g_content_rename_item_state_names[s_content_rename_item_private_data::k_state_count] =
{
    "_open_old",
    "_wait_for_open_old",
    "_create_new",
    "_wait_for_create_new",
    "_copy_old_to_new",
    "_patch_new_metadata",
    "_close_new",
    "_wait_for_close_new",
    "_close_old",
    "_wait_for_close_old",
    "_delete_old",
    "_wait_for_delete_old",
};

/* ---------- public code */

void c_content_rename_item_task::initialize(
    long timeout_milliseconds,
    s_content_item_platform_handle const * old_platform_handle,
    c_static_wchar_string<128> const * new_name,
    s_static_string<256> const * filename_strings,
    long filename_strings_count,
    long metadata_filename_index)
{
    content_task_initialize(this, _content_task_rename);
    new (m_rename_item_data.get()) s_content_rename_item_private_data();
    m_rename_item_data.get()->m_timeout_milliseconds = timeout_milliseconds;
    m_rename_item_data.get()->m_old_platform_handle = *old_platform_handle;
    m_rename_item_data.get()->m_new_name = *new_name;
    if (filename_strings_count <= NUMBEROF(m_rename_item_data.get()->m_filename_strings))
    {
        m_rename_item_data.get()->m_filename_strings_count = filename_strings_count;
        for (long filename_index = 0; filename_index < filename_strings_count; filename_index++)
        {
            m_rename_item_data.get()->m_filename_strings[filename_index] = filename_strings[filename_index];
        }
        m_rename_item_data.get()->m_metadata_filename_index = metadata_filename_index;
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(149, !"too many filename strings passed to content item rename task");
    }
}

s_content_rename_item_private_data::s_content_rename_item_private_data(void)
{
}

bool c_content_rename_item_task::submit(e_controller_index controller_index)
{
    bool success = false;
    s_content_rename_item_private_data * task_private_data = m_rename_item_data.get();

    task_private_data->m_stop_watch.reset();
    task_private_data->m_state = s_content_rename_item_private_data::_open_old;
    content_task_pre_submit(this, controller_index);
    success = content_task_async_task_add(this, content_rename_item_task_async_work_callback);
    content_task_post_submit(this, success);
    return success;
}

/* ---------- private code */

e_async_completion content_rename_item_task_async_work_callback(void * context)
{
    c_content_task * task = *static_cast<c_content_task **>(context);
    c_content_rename_item_task * rename_item_task = static_cast<c_content_rename_item_task *>(task);
    s_content_rename_item_private_data * task_private_data = rename_item_task->m_rename_item_data.get();
    bool done = false;
    bool success = false;

    assert_tag_debug_untracked_jul_11_2011(338, content_task_get_type(task) == _content_task_rename);

    switch (task_private_data->m_state)
    {
        case s_content_rename_item_private_data::_open_old:
            task_private_data->m_open_items_input.platform_handle = task_private_data->m_old_platform_handle;
            task_private_data->m_open_items_input.container_path.clear();
            task_private_data->m_open_items_task.initialize(
                &task_private_data->m_open_items_input,
                1,
                task_private_data->m_open_items_buffer,
                sizeof(task_private_data->m_open_items_buffer));
            done = submit_child_task(rename_item_task, &task_private_data->m_open_items_task);
            break;

        case s_content_rename_item_private_data::_wait_for_open_old:
        {
            bool open_succeeded = false;
            bool old_item_valid = false;

            done = poll_child_task(rename_item_task, &task_private_data->m_open_items_task, &open_succeeded);
            if (open_succeeded)
            {
                c_content_open_items_task::s_results const * results = task_private_data->m_open_items_task.get_results();

                assert_tag_debug_untracked_jul_11_2011(370, results->result_count==1);
                if (results->results->valid())
                {
                    old_item_valid = true;
                    generate_event(_event_message, "content:rename: Old item appears to be valid, proceeding.");
                    task_private_data->m_state = s_content_rename_item_private_data::_create_new;
                }
                if (!old_item_valid)
                {
                    check_for_timeout(rename_item_task);
                    task_private_data->m_state = s_content_rename_item_private_data::_open_old;
                }
            }
            break;
        }

        case s_content_rename_item_private_data::_create_new:
        {
            s_content_item_mini_metadata mini_metadata;
            c_content_open_items_task::s_results const * open_results = task_private_data->m_open_items_task.get_results();

            assert_tag_debug_untracked_jul_11_2011(396, open_results->result_count==1);
            content_item_build_mini_metadata_from_raw_container_name(
                &mini_metadata,
                const_cast<s_opened_content_item *>(open_results->results)->platform_handle.content_data.get()->szFileName);
            task_private_data->m_create_item_task.initialize(
                &mini_metadata,
                &task_private_data->m_new_name,
                k_content_rename_item_maximum_size);
            done = submit_child_task(rename_item_task, &task_private_data->m_create_item_task);
            break;
        }

        case s_content_rename_item_private_data::_wait_for_create_new:
            done = poll_child_task(rename_item_task, &task_private_data->m_create_item_task, NULL);
            break;

        case s_content_rename_item_private_data::_copy_old_to_new:
            assert_tag_debug_untracked_jul_11_2011(418, task_private_data->m_create_item_task.is_complete_and_succeeded());
            for (long filename_index = 0; filename_index < task_private_data->m_filename_strings_count; filename_index++)
            {
                s_file_reference old_file_reference;
                s_file_reference new_file_reference;

                content_build_file_reference(
                    task_private_data->m_open_items_task.get_results()->results,
                    &task_private_data->m_filename_strings[filename_index],
                    &old_file_reference);
                content_build_file_reference(
                    &task_private_data->m_create_item_task.get_result()->opened_content_item,
                    &task_private_data->m_filename_strings[filename_index],
                    &new_file_reference);
                bool file_copied = file_copy_to(&old_file_reference, &new_file_reference, true);
                if (!file_copied)
                {
                    generate_event(
                        _event_error,
                        "content:rename: file copy failed for file %s",
                        task_private_data->m_filename_strings[filename_index].get_string());
                    done = true;
                    success = false;
                    handle_early_termination(rename_item_task);
                    break;
                }
            }
            task_private_data->m_state = s_content_rename_item_private_data::_patch_new_metadata;
            break;

        case s_content_rename_item_private_data::_patch_new_metadata:
            if (task_private_data->m_metadata_filename_index != NONE)
            {
                s_file_reference target_file_reference;
                s_content_item_metadata new_metadata;

                assert_tag_debug_untracked_jul_11_2011(470, VALID_INDEX( task_private_data->m_metadata_filename_index, task_private_data->m_filename_strings_count));
                content_build_file_reference(
                    &task_private_data->m_create_item_task.get_result()->opened_content_item,
                    &task_private_data->m_filename_strings[task_private_data->m_metadata_filename_index],
                    &target_file_reference);
                memset(&new_metadata, 0, sizeof(new_metadata));
                if (saved_game_read_metadata_from_file_blocking(&target_file_reference, &new_metadata))
                {
                    bool const update_modification_information = true;

                    memset(new_metadata.display.name, 0, sizeof(new_metadata.display.name));
                    ustrnzcpy(
                        new_metadata.display.name,
                        task_private_data->m_new_name.get_string(),
                        int_min<unsigned int>(NUMBEROF(new_metadata.display.name), task_private_data->m_new_name.max_length()));
                    success = saved_game_write_metadata_to_file_blocking(
                        &target_file_reference,
                        &new_metadata,
                        update_modification_information);
                }
                else
                {
                    generate_event(_event_warning, "content:rename: failed to read metadata from saved game file for updating on rename");
                }
            }
            else
            {
                task_private_data->m_state = s_content_rename_item_private_data::_close_new;
            }
            break;

        case s_content_rename_item_private_data::_close_new:
            task_private_data->m_close_platform_handle = task_private_data->m_create_item_task.get_result()->platform_handle;
            task_private_data->m_close_items_task.initialize(&task_private_data->m_close_platform_handle, 1);
            done = submit_child_task(rename_item_task, &task_private_data->m_close_items_task);
            break;

        case s_content_rename_item_private_data::_wait_for_close_new:
            done = poll_child_task(rename_item_task, &task_private_data->m_close_items_task, NULL);
            break;

        case s_content_rename_item_private_data::_close_old:
            task_private_data->m_close_platform_handle = task_private_data->m_open_items_task.get_results()->results->platform_handle;
            task_private_data->m_close_items_task.initialize(&task_private_data->m_close_platform_handle, 1);
            done = submit_child_task(rename_item_task, &task_private_data->m_close_items_task);
            break;

        case s_content_rename_item_private_data::_wait_for_close_old:
            done = poll_child_task(rename_item_task, &task_private_data->m_close_items_task, NULL);
            break;

        case s_content_rename_item_private_data::_delete_old:
            task_private_data->m_delete_item_task.initialize(&task_private_data->m_close_platform_handle);
            done = submit_child_task(rename_item_task, &task_private_data->m_delete_item_task);
            break;

        case s_content_rename_item_private_data::_wait_for_delete_old:
        {
            bool delete_succeeded = false;

            done = poll_child_task(rename_item_task, &task_private_data->m_delete_item_task, &delete_succeeded);
            if (delete_succeeded)
            {
                done = true;
                success = true;
            }
            break;
        }
    }

    if (done)
    {
        if (!success)
        {
            generate_event(_event_error, "content: Rename task failed.");
        }
        content_task_set_complete(task, success);
    }

    return done ? _async_completion_retry : _async_completion_done;
}

void handle_early_termination(c_content_rename_item_task * const rename_task)
{
    s_content_rename_item_private_data * task_private_data = rename_task->m_rename_item_data.get();
    bool close_old = false;
    bool close_new = false;

    switch (task_private_data->m_state)
    {
        case s_content_rename_item_private_data::_open_old:
        case s_content_rename_item_private_data::_wait_for_open_old:
        case s_content_rename_item_private_data::_create_new:
            close_old = true;
            break;

        case s_content_rename_item_private_data::_wait_for_create_new:
        case s_content_rename_item_private_data::_copy_old_to_new:
        case s_content_rename_item_private_data::_patch_new_metadata:
        case s_content_rename_item_private_data::_close_new:
        case s_content_rename_item_private_data::_wait_for_close_new:
            close_old = true;
            close_new = true;
            break;

        case s_content_rename_item_private_data::_close_old:
        case s_content_rename_item_private_data::_wait_for_close_old:
            close_old = true;
            break;

        case s_content_rename_item_private_data::_delete_old:
        case s_content_rename_item_private_data::_wait_for_delete_old:
            break;

        default:
            halt_tag_debug_untracked_jul_11_2011(200, "unreachable");
            break;
    }

    if (close_old)
    {
        content_close_item(&task_private_data->m_open_items_task.get_results()->results->platform_handle);
    }
    if (close_new)
    {
        content_close_item(&task_private_data->m_create_item_task.get_result()->platform_handle);
    }
}

bool check_for_timeout(c_content_rename_item_task * const rename_task)
{
    bool timed_out = false;
    s_content_rename_item_private_data * task_private_data = rename_task->m_rename_item_data.get();

    if (timeout_has_elapsed(rename_task))
    {
        generate_event(
            _event_error,
            "content:rename: %s failed. Timeout elapsed, so terminating.",
            g_content_rename_item_state_names[task_private_data->m_state]);
        timed_out = true;
        handle_timeout(rename_task);
    }
    else
    {
        generate_event(
            _event_error,
            "content:rename: %s failed.  Retrying %s.",
            g_content_rename_item_state_names[task_private_data->m_state],
            g_content_rename_item_state_names[task_private_data->m_state - 1]);
    }

    return timed_out;
}

void handle_timeout(c_content_rename_item_task * const rename_task)
{
    handle_early_termination(rename_task);
}

bool timeout_has_elapsed(c_content_rename_item_task const * const rename_task)
{
    c_stop_watch const * stopwatch = &rename_task->m_rename_item_data.get_const()->m_stop_watch;
    long timeout_milliseconds = rename_task->m_rename_item_data.get_const()->m_timeout_milliseconds;

    return stopwatch->total_elapsed_time_in_seconds() * 1000.0f >= timeout_milliseconds;
}

bool submit_child_task(c_content_rename_item_task * const rename_task, c_content_task * const child_task)
{
    bool timed_out = false;
    s_content_rename_item_private_data * task_private_data = rename_task->m_rename_item_data.get();
    bool success = content_submit_task(rename_task->get_controller_index(), child_task);

    if (!success)
    {
        timed_out = check_for_timeout(rename_task);
    }
    else
    {
        generate_event(
            _event_message,
            "content:rename: Succeeded at %s, switching to %s.",
            g_content_rename_item_state_names[task_private_data->m_state],
            g_content_rename_item_state_names[task_private_data->m_state + 1]);
        increment_task_state(rename_task);
    }

    return timed_out;
}

bool poll_child_task(c_content_rename_item_task * const rename_task, c_content_task * const child_task, bool * out_succeeded)
{
    bool timed_out = false;

    if (child_task->is_complete())
    {
        if (child_task->is_complete_and_succeeded())
        {
            if (out_succeeded)
            {
                *out_succeeded = true;
            }
            increment_task_state(rename_task);
        }
        else
        {
            timed_out = check_for_timeout(rename_task);
            decrement_task_state(rename_task);
        }
    }

    return timed_out;
}

void increment_task_state(c_content_rename_item_task * const rename_task)
{
    s_content_rename_item_private_data * task_private_data = rename_task->m_rename_item_data.get();

    task_private_data->m_state = static_cast<s_content_rename_item_private_data::e_state>(task_private_data->m_state + 1);
}

void decrement_task_state(c_content_rename_item_task * const rename_task)
{
    s_content_rename_item_private_data * task_private_data = rename_task->m_rename_item_data.get();

    task_private_data->m_state = static_cast<s_content_rename_item_private_data::e_state>(task_private_data->m_state - 1);
}
