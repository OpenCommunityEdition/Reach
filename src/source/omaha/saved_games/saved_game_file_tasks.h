#ifndef __SAVED_GAME_FILE_TASKS_H__
#define __SAVED_GAME_FILE_TASKS_H__
#pragma once

/* ---------- headers */

#include "omaha\interface\async\async_helpers.h"
#include "omaha\tag_files\files.h"
#include "omaha\tag_files\files_windows.h"
#include "omaha\saved_games\content\content.h"
#include "omaha\text\static_wchar_string.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\content\user_interface_content_tasks.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\saved_games\content\content.h"
#include "omaha\saved_games\content\content_item_mini_metadata.h"
#include "omaha\saved_games\content\content_task.h"

/* ---------- constants */

enum e_async_pending_bool
{
    _async_pending_bool_false = 0,
    _async_pending_bool_true = 1,
    _async_pending_bool_pending = 2,
};

/* ---------- definitions */

template<>
struct s_async_result_traits<e_async_pending_bool>
{
    static e_async_completion get_completion(e_async_pending_bool result)
    {
        return result == _async_pending_bool_pending ? _async_completion_done : _async_completion_retry;
    }
};

class c_synchronized_int32;
struct s_content_item_metadata;
struct s_content_item_mini_metadata;
struct s_opened_content_item;

class c_saved_game_file_create_or_open_async
{
public:
    enum e_state
    {
        _state_stat = 0,
        _state_create = 1,
        _state_open = 2,
        k_state_count = 3,
    };

    c_saved_game_file_create_or_open_async(bool create_new);
    e_async_pending_bool operator()(s_file_reference * file_reference, unsigned long open_flags, unsigned long * out_error_code, c_synchronized_int32 * cancel);

private:
    e_async_pending_bool stat(s_file_reference * file_reference, c_synchronized_int32 * cancel);
    void switch_state(e_state state);
    e_async_pending_bool create(s_file_reference * file_reference, c_synchronized_int32 * cancel);
    e_async_pending_bool open(s_file_reference * file_reference, unsigned long open_flags, unsigned long * out_error_code, c_synchronized_int32 * cancel);

    e_state m_state;
};

class c_saved_game_file_read_buffer_async
{
public:
    c_saved_game_file_read_buffer_async(void * buffer, unsigned int buffer_size, unsigned int block_size);
    e_async_pending_bool operator()(s_file_reference * file_reference, c_synchronized_int32 * cancel);

private:
    void * m_buffer;
    unsigned int m_buffer_size;
    unsigned int m_block_size;
    unsigned char * m_current_position;
};

class c_saved_game_file_load_buffer_async : public c_saved_game_file_read_buffer_async
{
public:
    enum e_state
    {
        _state_open = 0,
        _state_read = 1,
        _state_close_failure = 2,
        _state_close_success = 3,
        k_state_count = 4,
    };

    static bool submit(c_saved_game_file_load_buffer_async * task, s_file_reference * file_reference, c_synchronized_int32 * cancel, c_async_task<e_async_pending_bool> * out_task);
    c_saved_game_file_load_buffer_async(void * buffer, unsigned int buffer_size, unsigned int block_size);
    e_async_pending_bool operator()(s_file_reference * file_reference, c_synchronized_int32 * cancel);

private:
    e_async_pending_bool open(s_file_reference * file_reference, c_synchronized_int32 * cancel);
    void switch_state(e_state state);
    e_async_pending_bool read(s_file_reference * file_reference, c_synchronized_int32 * cancel);
    e_async_pending_bool close(s_file_reference * file_reference);

    e_state m_state;
};

class c_saved_game_file_write_buffer_async
{
public:
    c_saved_game_file_write_buffer_async(void const * buffer, unsigned int buffer_size, unsigned int block_size);
    e_async_pending_bool operator()(s_file_reference * file_reference, c_synchronized_int32 * cancel);

private:
    void const * m_buffer;
    unsigned int m_buffer_size;
    unsigned int m_block_size;
    unsigned char const * m_current_position;
};

class c_saved_game_file_save_buffer_async : public c_saved_game_file_create_or_open_async
{
public:
    enum e_state
    {
        _state_open = 0,
        _state_write = 1,
        _state_close_failure = 2,
        _state_close_success = 3,
        k_state_count = 4,
    };

    c_saved_game_file_save_buffer_async(void const * buffer, unsigned int buffer_size, unsigned int block_size);
    e_async_pending_bool operator()(s_file_reference * file_reference, c_synchronized_int32 * cancel);

private:
    e_async_pending_bool open(s_file_reference * file_reference, c_synchronized_int32 * cancel);
    void switch_state(e_state state);
    e_async_pending_bool write(s_file_reference * file_reference, c_synchronized_int32 * cancel);
    e_async_pending_bool close(s_file_reference * file_reference);

    c_saved_game_file_write_buffer_async m_writer;
    e_state m_state;
};

class c_saved_game_file_seek_blf_chunk_async
{
public:
    enum e_state
    {
        _state_verify_start = 0,
        _state_seek = 1,
        k_state_count = 2,
    };

    struct s_parameters
    {
        long chunk_type;
        short major_version;
        short minor_version;
        long chunk_handling;
    };

    c_saved_game_file_seek_blf_chunk_async(bool seek_after_start);
    e_async_pending_bool operator()(s_file_reference * file_reference, s_parameters const & parameters, c_synchronized_int32 * cancel);

private:
    e_async_pending_bool verify_start(s_file_reference * file_reference, s_parameters const & parameters);
    void switch_state(e_state state);
    e_async_pending_bool seek(s_file_reference * file_reference, s_parameters const & parameters);

    e_state m_state;
};

class c_saved_game_file_write_utility_drive_buffer_async
{
public:
    c_saved_game_file_write_utility_drive_buffer_async(void const * buffer, unsigned int buffer_size);
    e_async_pending_bool operator()(c_aligned_stored_buffered_file_writer<4096> * writer, c_synchronized_int32 * cancel);

private:
    void const * m_buffer;
    unsigned int m_buffer_size;
    unsigned char const * m_current_position;
};

class c_saved_game_file_save_utility_drive_buffer_async : public c_saved_game_file_create_or_open_async
{
public:
    enum e_state
    {
        _state_open = 0,
        _state_write = 1,
        _state_close_failure = 2,
        _state_close_success = 3,
        k_state_count = 4,
    };

    static bool submit(c_saved_game_file_save_utility_drive_buffer_async * task, s_file_reference * file_reference, c_synchronized_int32 * cancel, c_async_task<e_async_pending_bool> * out_task);
    c_saved_game_file_save_utility_drive_buffer_async(void const * buffer, unsigned int buffer_size);
    e_async_pending_bool operator()(s_file_reference * file_reference, c_synchronized_int32 * cancel);

private:
    e_async_pending_bool open(s_file_reference * file_reference, c_synchronized_int32 * cancel);
    void switch_state(e_state state);
    e_async_pending_bool write(c_synchronized_int32 * cancel);
    e_async_pending_bool close(s_file_reference * file_reference);

    c_saved_game_file_write_utility_drive_buffer_async m_writer;
    e_state m_state;
    c_aligned_stored_buffered_file_writer<4096> m_file_writer;
};

class c_saved_game_file_copy_async : public c_saved_game_file_create_or_open_async
{
public:
    enum e_state
    {
        _state_open_target = 0,
        _state_open_source = 1,
        _state_stat_source = 2,
        _state_read_source_block = 3,
        _state_write_target_block = 4,
        _state_close_source_failure = 5,
        _state_close_source_success = 6,
        _state_close_target_failure = 7,
        _state_close_target_success = 8,
        k_state_count = 9,
    };

    c_saved_game_file_copy_async(void * block_buffer, unsigned int block_buffer_size);
    e_async_pending_bool operator()(s_file_reference * source_file_reference, s_file_reference * target_file_reference, c_synchronized_int32 * cancel);

private:
    e_async_pending_bool open_target(s_file_reference * file_reference, c_synchronized_int32 * cancel);
    void switch_state(e_state state);
    e_async_pending_bool open_source(s_file_reference * file_reference, c_synchronized_int32 * cancel);
    e_async_pending_bool stat_source(s_file_reference * file_reference, c_synchronized_int32 * cancel);
    e_async_pending_bool read_source_block(s_file_reference * file_reference, c_synchronized_int32 * cancel);
    e_async_pending_bool write_target_block(s_file_reference * file_reference, c_synchronized_int32 * cancel);
    e_async_pending_bool close_source(s_file_reference * file_reference);
    e_async_pending_bool close_target(s_file_reference * file_reference);

    void * m_block_buffer;
    unsigned int m_block_buffer_size;
    e_state m_state;
    unsigned int m_remaining_bytes;
};

class c_saved_game_file_copy_to_utility_drive_async : public c_saved_game_file_create_or_open_async
{
public:
    enum e_state
    {
        _state_open_target = 0,
        _state_open_source = 1,
        _state_stat_source = 2,
        _state_read_source_block = 3,
        _state_write_target_block = 4,
        _state_close_source_failure = 5,
        _state_close_source_success = 6,
        _state_close_target_failure = 7,
        _state_close_target_success = 8,
        k_state_count = 9,
    };

    c_saved_game_file_copy_to_utility_drive_async(void);
    e_async_pending_bool operator()(s_file_reference * source_file_reference, s_file_reference * target_file_reference, c_synchronized_int32 * cancel);

private:
    e_async_pending_bool open_target(s_file_reference * file_reference, c_synchronized_int32 * cancel);
    void switch_state(e_state state);
    e_async_pending_bool open_source(s_file_reference * file_reference, c_synchronized_int32 * cancel);
    e_async_pending_bool stat_source(s_file_reference * file_reference, c_synchronized_int32 * cancel);
    e_async_pending_bool read_source_block(s_file_reference * file_reference, c_synchronized_int32 * cancel);
    e_async_pending_bool write_target_block(c_synchronized_int32 * cancel);
    e_async_pending_bool close_source(s_file_reference * file_reference);
    e_async_pending_bool close_target(s_file_reference * file_reference);

    e_state m_state;
    unsigned int m_remaining_bytes;
    unsigned char m_block_buffer[4096];
    c_aligned_stored_buffered_file_writer<4096> m_file_writer;
};

class c_saved_game_file_load_metadata_async
{
public:
    enum e_state
    {
        _state_open = 0,
        _state_read = 1,
        _state_close_failure = 2,
        _state_close_success = 3,
        k_state_count = 4,
    };

    c_saved_game_file_load_metadata_async(void);
    void reset(void)
    {
        m_state = _state_open;
    }
    e_async_pending_bool operator()(s_file_reference * file_reference, s_content_item_metadata * out_metadata, c_synchronized_int32 * cancel);

private:
    e_async_pending_bool open(s_file_reference * file_reference, c_synchronized_int32 * cancel);
    void switch_state(e_state state);
    e_async_pending_bool read(s_file_reference * file_reference, s_content_item_metadata * out_metadata, c_synchronized_int32 * cancel);
    e_async_pending_bool close(s_file_reference * file_reference);

    e_state m_state;
};

class c_saved_game_file_update_metadata_async
{
public:
    enum e_state
    {
        _state_open = 0,
        _state_read = 1,
        _state_seek = 2,
        _state_write = 3,
        _state_close_failure = 4,
        _state_close_success = 5,
        k_state_count = 6,
    };

    c_saved_game_file_update_metadata_async(void);
    e_async_pending_bool operator()(s_file_reference * file_reference, s_content_item_metadata const * metadata, c_synchronized_int32 * cancel);

private:
    e_async_pending_bool open(s_file_reference * file_reference, c_synchronized_int32 * cancel);
    void switch_state(e_state state);
    e_async_pending_bool read(s_file_reference * file_reference, c_synchronized_int32 * cancel);
    e_async_pending_bool seek(s_file_reference * file_reference, c_synchronized_int32 * cancel);
    e_async_pending_bool write(s_file_reference * file_reference, s_content_item_metadata const * metadata, c_synchronized_int32 * cancel);
    e_async_pending_bool close(s_file_reference * file_reference);

    e_state m_state;
    long m_metadata_offset;
};

class c_saved_game_file_save_buffer_to_content_item_async : public c_saved_game_file_save_buffer_async
{
public:
    typedef e_async_pending_bool t_async_result;

    c_saved_game_file_save_buffer_to_content_item_async(void * buffer, unsigned int buffer_size, unsigned int block_size);
    e_async_pending_bool operator()(c_synchronized_int32 * cancel)
    {
        return c_saved_game_file_save_buffer_async::operator()(&m_file_reference, cancel);
    }
    c_saved_game_file_save_buffer_to_content_item_async * initialize(s_content_item_mini_metadata const * mini_metadata, s_opened_content_item * opened_content_item);

private:
    s_file_reference m_file_reference;
};

class c_saved_game_file_load_buffer_from_content_item_async : public c_saved_game_file_load_buffer_async
{
public:
    typedef e_async_pending_bool t_async_result;

    c_saved_game_file_load_buffer_from_content_item_async(void * buffer, unsigned int buffer_size, unsigned int block_size);
    e_async_pending_bool operator()(c_synchronized_int32 * cancel)
    {
        return c_saved_game_file_load_buffer_async::operator()(&m_file_reference, cancel);
    }
    c_saved_game_file_load_buffer_from_content_item_async * initialize(s_content_item_mini_metadata const * mini_metadata, s_opened_content_item * opened_content_item);

private:
    s_file_reference m_file_reference;
};

class c_saved_game_file_load_metadata_from_content_item_async : public c_saved_game_file_load_metadata_async
{
public:
    typedef e_async_pending_bool t_async_result;

    c_saved_game_file_load_metadata_from_content_item_async(s_content_item_metadata * metadata);
    e_async_pending_bool operator()(c_synchronized_int32 * cancel)
    {
        return c_saved_game_file_load_metadata_async::operator()(&m_file_reference, m_metadata, cancel);
    }
    c_saved_game_file_load_metadata_from_content_item_async * initialize(s_content_item_mini_metadata const * mini_metadata, s_opened_content_item * opened_content_item);

private:
    s_content_item_metadata * m_metadata;
    s_file_reference m_file_reference;
};

class c_saved_game_file_update_metadata_in_content_item_async : public c_saved_game_file_update_metadata_async
{
public:
    typedef e_async_pending_bool t_async_result;

    c_saved_game_file_update_metadata_in_content_item_async(s_content_item_metadata const * metadata);
    e_async_pending_bool operator()(c_synchronized_int32 * cancel)
    {
        return c_saved_game_file_update_metadata_async::operator()(&m_file_reference, m_metadata, cancel);
    }
    c_saved_game_file_update_metadata_in_content_item_async * initialize(s_content_item_mini_metadata const * mini_metadata, s_opened_content_item * opened_content_item);

private:
    s_content_item_metadata const * m_metadata;
    s_file_reference m_file_reference;
};

class c_saved_game_file_copy_to_content_item_async : public c_saved_game_file_copy_async
{
public:
    typedef e_async_pending_bool t_async_result;

    c_saved_game_file_copy_to_content_item_async(void * block_buffer, unsigned int block_buffer_size, s_file_reference * source_file_reference);
    e_async_pending_bool operator()(c_synchronized_int32 * cancel)
    {
        return c_saved_game_file_copy_async::operator()(m_source_file_reference, &m_target_file_reference, cancel);
    }
    c_saved_game_file_copy_to_content_item_async * initialize(s_content_item_mini_metadata const * mini_metadata, s_opened_content_item * opened_content_item);

private:
    s_file_reference * m_source_file_reference;
    s_file_reference m_target_file_reference;
};

template<typename t_inner_task>
class c_content_open_close_item_async
{
public:
    typedef e_async_pending_bool t_async_result;

    enum e_state
    {
        _state_none = 0,
        _state_opening = 1,
        _state_inner = 2,
        _state_closing = 3,
        k_state_count = 4,
    };

    static bool submit(
        c_content_open_close_item_async * task,
        c_synchronized_int32 * cancel,
        c_async_task<e_async_pending_bool> * out_task)
    {
        if (cancel != NULL)
        {
            cancel->set(0);
        }
        return async_function_submit(async_function_make(task, cancel), 0, 12, out_task);
    }

    c_content_open_close_item_async(
        e_controller_index controller_index,
        s_content_item_platform_handle const * platform_handle,
        c_flags<e_content_open_close_async_configuration_flag, unsigned char, k_content_open_close_async_configuration_flag_count> flags,
        t_inner_task const & inner_task) :
        m_controller_index(controller_index),
        m_platform_handle(platform_handle),
        m_flags(flags),
        m_inner_task(inner_task),
        m_state(_state_none),
        m_opened_content_item(),
        m_succeeded(false)
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games/saved_game_file_tasks.h"
        assert_tag_debug_untracked_jul_11_2011(626, VALID_CONTROLLER(m_controller_index));
        assert_tag_debug_untracked_jul_11_2011(627, m_platform_handle);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        switch_state(_state_opening);
    }

    c_content_open_close_item_async(
        e_controller_index controller_index,
        s_content_item_platform_handle const * platform_handle,
        c_flags<e_content_open_close_async_configuration_flag, unsigned char, k_content_open_close_async_configuration_flag_count> flags,
        t_inner_task * inner_task) :
        m_controller_index(controller_index),
        m_platform_handle(platform_handle),
        m_flags(flags),
        m_inner_task(*inner_task),
        m_state(_state_none),
        m_opened_content_item(),
        m_succeeded(false)
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games/saved_game_file_tasks.h"
        assert_tag_debug_untracked_jul_11_2011(626, VALID_CONTROLLER(m_controller_index));
        assert_tag_debug_untracked_jul_11_2011(627, m_platform_handle);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        switch_state(_state_opening);
    }

    ~c_content_open_close_item_async(void)
    {
        switch_state(_state_none);
    }

    e_async_pending_bool operator()(c_synchronized_int32 * cancel)
    {
        e_async_pending_bool result = _async_pending_bool_pending;
        switch (m_state)
        {
        case _state_opening:
            result = update_opening(cancel);
            break;
        case _state_inner:
            result = update_inner(cancel);
            break;
        case _state_closing:
            result = update_closing();
            break;
        }
        return result;
    }

private:
    void switch_state(e_state new_state)
    {
        switch (m_state)
        {
        case _state_opening:
            exit_opening();
            break;
        case _state_inner:
            exit_inner();
            break;
        case _state_closing:
            exit_closing();
            break;
        }

        m_state = new_state;

        switch (m_state)
        {
        case _state_opening:
            enter_opening();
            break;
        case _state_inner:
            enter_inner();
            break;
        case _state_closing:
            enter_closing();
            break;
        }
    }

    void enter_opening(void)
    {
        c_ui_content_open_item_task * task = m_open_task.get();
        new (task) c_ui_content_open_item_task(m_platform_handle, NULL);
    }

    void exit_opening(void)
    {
        c_ui_content_open_item_task * task = m_open_task.get();
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games/saved_game_file_tasks.h"
        assert_tag_debug_untracked_jul_11_2011(691, task->is_complete() || !task->in_progress());
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        task->~c_ui_content_open_item_task();
    }

    void enter_inner(void)
    {
        c_async_task<bool> * task = m_inner_async_task.get();
        new (task) c_async_task<bool>();
    }

    void exit_inner(void)
    {
        c_async_task<bool> * task = m_inner_async_task.get();
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games/saved_game_file_tasks.h"
        assert_tag_debug_untracked_jul_11_2011(700, !task->is_valid() || task->is_complete());
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        task->~c_async_task<bool>();
    }

    void enter_closing(void)
    {
        c_ui_content_close_item_task * task = m_close_task.get();
        new (task) c_ui_content_close_item_task(&m_opened_content_item.platform_handle);
    }

    void exit_closing(void)
    {
        c_ui_content_close_item_task * task = m_close_task.get();
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games/saved_game_file_tasks.h"
        assert_tag_debug_untracked_jul_11_2011(709, task->is_complete() || !task->in_progress());
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        task->~c_ui_content_close_item_task();
    }

    e_async_pending_bool update_opening(c_synchronized_int32 * cancel)
    {
        c_ui_content_open_item_task * task = m_open_task.get();
        e_async_pending_bool result = _async_pending_bool_pending;
        if (task->is_complete())
        {
            result = _async_pending_bool_false;
            if (task->is_complete_and_succeeded())
            {
                c_content_open_items_task::s_results const * results = task->get_results();
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games/saved_game_file_tasks.h"
                assert_tag_debug_untracked_jul_11_2011(785, results->result_count);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
                if (results->results->valid())
                {
                    m_opened_content_item = *results->results;
                    switch_state(_state_inner);
                    result = _async_pending_bool_pending;
                }
            }
        }
        else if (!task->in_progress())
        {
            if ((cancel != NULL && cancel->peek() != 0) || !content_submit_task(m_controller_index, task))
            {
                result = _async_pending_bool_false;
            }
        }
        return result;
    }

    e_async_pending_bool update_inner(c_synchronized_int32 * cancel)
    {
        c_async_task<bool> * task = m_inner_async_task.get();
        e_async_pending_bool result = _async_pending_bool_pending;
        if (!task->is_valid())
        {
            s_content_item_mini_metadata mini_metadata;
            bool mini_metadata_valid = false;
            bool should_parse_container_name = true;
            mini_metadata.initialize_to_defaults();
            if (m_flags.test(_content_open_close_async_configuration_flag_dlc))
            {
                should_parse_container_name = false;
                mini_metadata.type = _content_item_type_dlc;
            }
            if (should_parse_container_name)
            {
                mini_metadata_valid = content_item_build_mini_metadata_from_raw_container_name(
                    &mini_metadata,
                    m_opened_content_item.platform_handle.content_data.get_const()->szFileName);
            }
            if (!((!should_parse_container_name || mini_metadata_valid) &&
                (cancel == NULL || cancel->peek() == 0) &&
                async_function_submit(
                    async_function_make(m_inner_task.initialize(&mini_metadata, &m_opened_content_item), cancel),
                    6,
                    4,
                    task)))
            {
                m_succeeded = false;
                switch_state(_state_closing);
            }
        }
        else if (task->is_complete())
        {
            m_succeeded = task->get_result();
            switch_state(_state_closing);
        }
        return result;
    }

    e_async_pending_bool update_closing(void)
    {
        c_ui_content_close_item_task * task = m_close_task.get();
        e_async_pending_bool result = _async_pending_bool_pending;
        if (task->is_complete())
        {
            result = m_succeeded ? _async_pending_bool_true : _async_pending_bool_false;
        }
        else if (!task->in_progress())
        {
            if (!content_submit_task(m_controller_index, task))
            {
                result = m_succeeded ? _async_pending_bool_true : _async_pending_bool_false;
            }
        }
        return result;
    }

    e_controller_index m_controller_index;
    s_content_item_platform_handle const * m_platform_handle;
    c_flags<e_content_open_close_async_configuration_flag, unsigned char, k_content_open_close_async_configuration_flag_count> m_flags;
    t_inner_task m_inner_task;
    e_state m_state;
    s_opened_content_item m_opened_content_item;
    bool m_succeeded;
    __declspec(align(4)) union
    {
        c_opaque_data<c_ui_content_open_item_task, 2296, 4> m_open_task;
        c_opaque_data<c_async_task<bool>, 16, 4> m_inner_async_task;
        c_opaque_data<c_ui_content_close_item_task, 1004, 4> m_close_task;
    };
};

template<typename t_inner_task>
class c_content_open_close_cross_title_item_async
{
public:
    typedef e_async_pending_bool t_async_result;

    enum e_state
    {
        _state_none = 0,
        _state_opening = 1,
        _state_inner = 2,
        _state_closing = 3,
        k_state_count = 4,
    };

    static bool submit(
        c_content_open_close_cross_title_item_async * task,
        c_synchronized_int32 * cancel,
        c_async_task<e_async_pending_bool> * out_task)
    {
        if (cancel != NULL)
        {
            cancel->set(0);
        }
        return async_function_submit(async_function_make(task, cancel), 0, 12, out_task);
    }

    c_content_open_close_cross_title_item_async(
        e_controller_index controller_index,
        s_content_cross_title_enumeration_result const * enumeration_result,
        t_inner_task const & inner_task) :
        m_controller_index(controller_index),
        m_enumeration_result(enumeration_result),
        m_inner_task(inner_task),
        m_state(_state_none),
        m_opened_content_item(),
        m_succeeded(false)
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games/saved_game_file_tasks.h"
        assert_tag_debug_untracked_jul_11_2011(1597, VALID_CONTROLLER(m_controller_index));
        assert_tag_debug_untracked_jul_11_2011(1598, m_enumeration_result);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        switch_state(_state_opening);
    }

    ~c_content_open_close_cross_title_item_async(void)
    {
        switch_state(_state_none);
    }

    e_async_pending_bool operator()(c_synchronized_int32 * cancel)
    {
        e_async_pending_bool result = _async_pending_bool_pending;
        switch (m_state)
        {
        case _state_opening:
            result = update_opening(cancel);
            break;
        case _state_inner:
            result = update_inner(cancel);
            break;
        case _state_closing:
            result = update_closing();
            break;
        }
        return result;
    }

private:
    void switch_state(e_state new_state)
    {
        switch (m_state)
        {
        case _state_opening:
            exit_opening();
            break;
        case _state_inner:
            exit_inner();
            break;
        case _state_closing:
            exit_closing();
            break;
        }

        m_state = new_state;

        switch (m_state)
        {
        case _state_opening:
            enter_opening();
            break;
        case _state_inner:
            enter_inner();
            break;
        case _state_closing:
            enter_closing();
            break;
        }
    }

    void enter_opening(void)
    {
        c_ui_content_open_cross_title_item_task * task = m_open_task.get();
        new (task) c_ui_content_open_cross_title_item_task(m_enumeration_result);
    }

    void exit_opening(void)
    {
        c_ui_content_open_cross_title_item_task * task = m_open_task.get();
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games/saved_game_file_tasks.h"
        assert_tag_debug_untracked_jul_11_2011(1659, task->is_complete() || !task->in_progress());
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        task->~c_ui_content_open_cross_title_item_task();
    }

    void enter_inner(void)
    {
        c_async_task<bool> * task = m_inner_async_task.get();
        new (task) c_async_task<bool>();
    }

    void exit_inner(void)
    {
        c_async_task<bool> * task = m_inner_async_task.get();
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games/saved_game_file_tasks.h"
        assert_tag_debug_untracked_jul_11_2011(1668, !task->is_valid() || task->is_complete());
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        task->~c_async_task<bool>();
    }

    void enter_closing(void)
    {
        c_ui_content_close_item_task * task = m_close_task.get();
        new (task) c_ui_content_close_item_task(&m_opened_content_item.platform_handle);
    }

    void exit_closing(void)
    {
        c_ui_content_close_item_task * task = m_close_task.get();
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games/saved_game_file_tasks.h"
        assert_tag_debug_untracked_jul_11_2011(1677, task->is_complete() || !task->in_progress());
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        task->~c_ui_content_close_item_task();
    }

    e_async_pending_bool update_opening(c_synchronized_int32 * cancel)
    {
        c_ui_content_open_cross_title_item_task * task = m_open_task.get();
        e_async_pending_bool result = _async_pending_bool_pending;
        if (task->is_complete())
        {
            result = _async_pending_bool_false;
            if (task->is_complete_and_succeeded())
            {
                c_content_open_cross_title_items_task::s_results const * results = task->get_results();
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games/saved_game_file_tasks.h"
                assert_tag_debug_untracked_jul_11_2011(1753, results->result_count);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
                if (results->results->valid())
                {
                    m_opened_content_item = *results->results;
                    switch_state(_state_inner);
                    result = _async_pending_bool_pending;
                }
            }
        }
        else if (!task->in_progress())
        {
            if ((cancel != NULL && cancel->peek() != 0) || !content_submit_task(m_controller_index, task))
            {
                result = _async_pending_bool_false;
            }
        }
        return result;
    }

    e_async_pending_bool update_inner(c_synchronized_int32 * cancel)
    {
        c_async_task<bool> * task = m_inner_async_task.get();
        e_async_pending_bool result = _async_pending_bool_pending;
        if (!task->is_valid())
        {
            s_content_item_mini_metadata mini_metadata;
            mini_metadata.initialize_to_defaults();
            if ((cancel != NULL && cancel->peek() != 0) ||
                !async_function_submit(
                    async_function_make(m_inner_task.initialize(&mini_metadata, &m_opened_content_item), cancel),
                    6,
                    4,
                    task))
            {
                m_succeeded = false;
                switch_state(_state_closing);
            }
        }
        else if (task->is_complete())
        {
            m_succeeded = task->get_result();
            switch_state(_state_closing);
        }
        return result;
    }

    e_async_pending_bool update_closing(void)
    {
        c_ui_content_close_item_task * task = m_close_task.get();
        e_async_pending_bool result = _async_pending_bool_pending;
        if (task->is_complete())
        {
            result = m_succeeded ? _async_pending_bool_true : _async_pending_bool_false;
        }
        else if (!task->in_progress())
        {
            if (!content_submit_task(m_controller_index, task))
            {
                result = m_succeeded ? _async_pending_bool_true : _async_pending_bool_false;
            }
        }
        return result;
    }

    e_controller_index m_controller_index;
    s_content_cross_title_enumeration_result const * m_enumeration_result;
    t_inner_task m_inner_task;
    e_state m_state;
    s_opened_content_item m_opened_content_item;
    bool m_succeeded;
    __declspec(align(4)) union
    {
        c_opaque_data<c_ui_content_open_cross_title_item_task, 2040, 4> m_open_task;
        c_opaque_data<c_async_task<bool>, 16, 4> m_inner_async_task;
        c_opaque_data<c_ui_content_close_item_task, 1004, 4> m_close_task;
    };
};

/* ---------- prototypes */

template<typename t_task>
class c_content_create_close_item_async
{
public:
    enum e_state
    {
        _state_none = 0,
        _state_create = 1,
        k_state_count = 2,
    };

    c_content_create_close_item_async(
        e_controller_index controller_index,
        s_content_item_mini_metadata const * mini_metadata,
        c_static_wchar_string<128> const * display_name,
        unsigned int content_size,
        bool overwrite,
        t_task const * task) :
        m_controller_index(controller_index),
        m_mini_metadata(mini_metadata),
        m_display_name(display_name),
        m_content_size(content_size),
        m_overwrite(overwrite),
        m_task(*task),
        m_state(_state_none),
        m_created(false)
    {
        assert_decomp(VALID_CONTROLLER(m_controller_index), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games/saved_game_file_tasks.h", 196);
        assert_decomp(m_mini_metadata, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games/saved_game_file_tasks.h", 197);
        assert_decomp(m_display_name, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games/saved_game_file_tasks.h", 198);
        switch_state(_state_create);
    }

    static bool submit(
        c_content_create_close_item_async<t_task> * task,
        c_synchronized_int32 * cancel,
        c_async_task<e_async_pending_bool> * out_task);

    s_content_item_platform_handle const * get_platform_handle(void) const;

private:
    void switch_state(e_state state);

    e_controller_index m_controller_index; // 0x000
    s_content_item_mini_metadata const * m_mini_metadata; // 0x004
    c_static_wchar_string<128> const * m_display_name; // 0x008
    unsigned int m_content_size; // 0x00C
    bool m_overwrite; // 0x010
    t_task m_task; // 0x014 (0x128 bytes for save_buffer_to_content_item)
    e_state m_state; // 0x13C
    s_opened_content_item m_opened_content_item; // 0x140 (0x3EC bytes)
    bool m_created; // 0x52C
    unsigned char m_create_item_task_storage[0x14C8 - 0x52D]; // 0x52D
};

/* ---------- globals */

/* ---------- public code */

#endif // __SAVED_GAME_FILE_TASKS_H__
