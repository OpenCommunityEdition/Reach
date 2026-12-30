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
        enum e_target
        {
            _target_first = 0,
        };

        s_parameters(long in_chunk_type, short in_major_version, short in_minor_version, e_target in_target);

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
    static long const k_async_priority = 6;
    static long const k_async_category = 4;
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
    static long const k_async_priority = 6;
    static long const k_async_category = 4;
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
    static long const k_async_priority = 6;
    static long const k_async_category = 4;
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
    static long const k_async_priority = 6;
    static long const k_async_category = 4;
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
    static long const k_async_priority = 6;
    static long const k_async_category = 4;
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

    // Additive const-pointer overload matching save_game_variant_component (no PAV ctor exists in PE!)
    c_content_open_close_item_async(
        e_controller_index controller_index,
        s_content_item_platform_handle const * platform_handle,
        c_flags<e_content_open_close_async_configuration_flag, unsigned char, k_content_open_close_async_configuration_flag_count> flags,
        t_inner_task const * inner_task) :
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
        assert_tag_debug_untracked_jul_11_2011(645, VALID_CONTROLLER(m_controller_index));
        assert_tag_debug_untracked_jul_11_2011(646, m_platform_handle);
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
                    t_inner_task::k_async_priority,
                    t_inner_task::k_async_category,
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
public:
    t_inner_task & get_inner_function(void) { return m_inner_task; }
    t_inner_task const & get_inner_function(void) const { return m_inner_task; }
protected:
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
public:
    t_inner_task & get_inner_function(void) { return m_inner_task; }
protected:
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
    typedef e_async_pending_bool t_async_result;

    enum e_state
    {
        _state_none = 0,
        _state_creating = 1,
        _state_inner = 2,
        _state_closing = 3,
        _state_deleting = 4,
        k_state_count = 5,
    };

    static bool submit(
        c_content_create_close_item_async<t_task> * task,
        c_synchronized_int32 * cancel,
        c_async_task<e_async_pending_bool> * out_task)
    {
        if (cancel != NULL)
        {
            cancel->set(0);
        }
        return async_function_submit(async_function_make(task, cancel), 0, 12, out_task);
    }

    c_content_create_close_item_async(
        e_controller_index controller_index,
        s_content_item_mini_metadata const * mini_metadata,
        c_static_wchar_string<128> const * display_name,
        unsigned int content_size,
        bool delete_on_failure,
        t_task const & task) :
        m_controller_index(controller_index),
        m_mini_metadata(mini_metadata),
        m_display_name(display_name),
        m_content_size(content_size),
        m_delete_on_failure(delete_on_failure),
        m_task(task),
        m_state(_state_none),
        m_opened_content_item(),
        m_succeeded(false)
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games/saved_game_file_tasks.h"
        assert_tag_debug_untracked_jul_11_2011(172, VALID_CONTROLLER(m_controller_index));
        assert_tag_debug_untracked_jul_11_2011(173, m_mini_metadata);
        assert_tag_debug_untracked_jul_11_2011(174, m_display_name);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        switch_state(_state_creating);
    }

    c_content_create_close_item_async(
        e_controller_index controller_index,
        s_content_item_mini_metadata const * mini_metadata,
        c_static_wchar_string<128> const * display_name,
        unsigned int content_size,
        bool delete_on_failure,
        t_task const * task) :
        m_controller_index(controller_index),
        m_mini_metadata(mini_metadata),
        m_display_name(display_name),
        m_content_size(content_size),
        m_delete_on_failure(delete_on_failure),
        m_task(*task),
        m_state(_state_none),
        m_opened_content_item(),
        m_succeeded(false)
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games/saved_game_file_tasks.h"
        assert_tag_debug_untracked_jul_11_2011(196, VALID_CONTROLLER(m_controller_index));
        assert_tag_debug_untracked_jul_11_2011(197, m_mini_metadata);
        assert_tag_debug_untracked_jul_11_2011(198, m_display_name);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        switch_state(_state_creating);
    }

    ~c_content_create_close_item_async(void)
    {
        switch_state(_state_none);
    }

    e_async_pending_bool operator()(c_synchronized_int32 * cancel)
    {
        e_async_pending_bool result = _async_pending_bool_pending;
        switch (m_state)
        {
        case _state_creating:
            result = update_creating(cancel);
            break;
        case _state_inner:
            result = update_inner(cancel);
            break;
        case _state_closing:
            result = update_closing();
            break;
        case _state_deleting:
            result = update_deleting();
            break;
        }
        return result;
    }

    s_content_item_platform_handle const * get_platform_handle(void) const
    {
        return &m_opened_content_item.platform_handle;
    }

private:
    void switch_state(e_state new_state)
    {
        switch (m_state)
        {
        case _state_creating:
            exit_creating();
            break;
        case _state_inner:
            exit_inner();
            break;
        case _state_closing:
            exit_closing();
            break;
        case _state_deleting:
            exit_deleting();
            break;
        }

        m_state = new_state;

        switch (m_state)
        {
        case _state_creating:
            enter_creating();
            break;
        case _state_inner:
            enter_inner();
            break;
        case _state_closing:
            enter_closing();
            break;
        case _state_deleting:
            enter_deleting();
            break;
        }
    }

    void enter_creating(void)
    {
        c_ui_content_create_item_task * task = m_create_task.get();
        new (task) c_ui_content_create_item_task(m_mini_metadata, m_display_name, m_content_size);
    }

    void exit_creating(void)
    {
        c_ui_content_create_item_task * task = m_create_task.get();
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games/saved_game_file_tasks.h"
        assert_tag_debug_untracked_jul_11_2011(248, task->is_complete() || !task->in_progress());
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        task->~c_ui_content_create_item_task();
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
        assert_tag_debug_untracked_jul_11_2011(257, !task->is_valid() || task->is_complete());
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
        assert_tag_debug_untracked_jul_11_2011(266, task->is_complete() || !task->in_progress());
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        task->~c_ui_content_close_item_task();
    }

    void enter_deleting(void)
    {
        c_content_delete_item_task * task = m_delete_task.get();
        new (task) c_content_delete_item_task();
        task->initialize(&m_opened_content_item.platform_handle);
    }

    void exit_deleting(void)
    {
        c_content_delete_item_task * task = m_delete_task.get();
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games/saved_game_file_tasks.h"
        assert_tag_debug_untracked_jul_11_2011(275, task->is_complete() || !task->in_progress());
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        task->~c_content_delete_item_task();
    }

    e_async_pending_bool update_creating(c_synchronized_int32 * cancel)
    {
        c_ui_content_create_item_task * task = m_create_task.get();
        e_async_pending_bool result = _async_pending_bool_pending;
        if (task->is_complete())
        {
            if (task->is_complete_and_succeeded())
            {
                m_opened_content_item = task->get_result()->opened_content_item;
                switch_state(_state_inner);
            }
            else
            {
                result = _async_pending_bool_false;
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
            if ((cancel != NULL && cancel->peek() != 0) ||
                !async_function_submit(
                    async_function_make(m_task.initialize(m_mini_metadata, &m_opened_content_item), cancel),
                    t_task::k_async_priority,
                    t_task::k_async_category,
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
            if (m_succeeded || !m_delete_on_failure)
            {
                result = m_succeeded ? _async_pending_bool_true : _async_pending_bool_false;
            }
            else
            {
                switch_state(_state_deleting);
            }
        }
        else if (!task->in_progress())
        {
            if (!content_submit_task(m_controller_index, task))
            {
                if (m_succeeded || !m_delete_on_failure)
                {
                    result = m_succeeded ? _async_pending_bool_true : _async_pending_bool_false;
                }
                else
                {
                    switch_state(_state_deleting);
                }
            }
        }
        return result;
    }

    e_async_pending_bool update_deleting(void)
    {
        c_content_delete_item_task * task = m_delete_task.get();
        e_async_pending_bool result = _async_pending_bool_pending;
        if (task->in_progress())
        {
        }
        else if (task->is_complete())
        {
            result = _async_pending_bool_false;
        }
        else
        {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games/saved_game_file_tasks.h"
            assert_tag_debug_untracked_jul_11_2011(469, !task->is_complete());
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
            if (!content_submit_task(m_controller_index, task))
            {
                result = _async_pending_bool_false;
            }
        }
        return result;
    }

    e_controller_index m_controller_index; // 0x000
    s_content_item_mini_metadata const * m_mini_metadata; // 0x004
    c_static_wchar_string<128> const * m_display_name; // 0x008
    unsigned int m_content_size; // 0x00C
    bool m_delete_on_failure; // 0x010
public:
    t_task & get_inner_function(void) { return m_task; }
protected:
    t_task m_task; // 0x014
    e_state m_state; // 0x13C
    s_opened_content_item m_opened_content_item; // 0x140
    bool m_succeeded; // 0x52C
    __declspec(align(8)) union
    {
        c_opaque_data<c_ui_content_create_item_task, 3992, 8> m_create_task;
        c_opaque_data<c_async_task<bool>, 16, 4> m_inner_async_task;
        c_opaque_data<c_ui_content_close_item_task, 1004, 4> m_close_task;
        c_opaque_data<c_content_delete_item_task, 980, 4> m_delete_task;
    };
};

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games/saved_game_file_tasks.h"

template<>
class c_content_create_close_item_async<c_saved_game_file_save_buffer_to_content_item_async>
{
public:
    typedef e_async_pending_bool t_async_result;

    enum e_state
    {
        _state_none = 0,
        _state_creating = 1,
        _state_inner = 2,
        _state_closing = 3,
        _state_deleting = 4,
        k_state_count = 5,
    };

    static bool submit(
        c_content_create_close_item_async * task,
        c_synchronized_int32 * cancel,
        c_async_task<e_async_pending_bool> * out_task)
    {
        if (cancel != NULL)
        {
            cancel->set(0);
        }
        return async_function_submit(async_function_make(task, cancel), 0, 12, out_task);
    }

    c_content_create_close_item_async(
        e_controller_index controller_index,
        s_content_item_mini_metadata const * mini_metadata,
        c_static_wchar_string<128> const * display_name,
        unsigned int maximum_size,
        bool delete_on_failure,
        c_saved_game_file_save_buffer_to_content_item_async const & inner_task) :
        m_controller_index(controller_index),
        m_mini_metadata(mini_metadata),
        m_display_name(display_name),
        m_maximum_size(maximum_size),
        m_delete_on_failure(delete_on_failure),
        m_inner_task(inner_task),
        m_state(_state_none),
        m_opened_content_item(),
        m_succeeded(false)
    {
        assert_tag_debug_untracked_jul_11_2011(172, VALID_CONTROLLER(m_controller_index));
        assert_tag_debug_untracked_jul_11_2011(173, m_mini_metadata);
        assert_tag_debug_untracked_jul_11_2011(174, m_display_name);
        switch_state(_state_creating);
    }

    c_content_create_close_item_async(
        e_controller_index controller_index,
        s_content_item_mini_metadata const * mini_metadata,
        c_static_wchar_string<128> const * display_name,
        unsigned int maximum_size,
        bool delete_on_failure,
        c_saved_game_file_save_buffer_to_content_item_async const * inner_task) :
        m_controller_index(controller_index),
        m_mini_metadata(mini_metadata),
        m_display_name(display_name),
        m_maximum_size(maximum_size),
        m_delete_on_failure(delete_on_failure),
        m_inner_task(*inner_task),
        m_state(_state_none),
        m_opened_content_item(),
        m_succeeded(false)
    {
        assert_tag_debug_untracked_jul_11_2011(196, VALID_CONTROLLER(m_controller_index));
        assert_tag_debug_untracked_jul_11_2011(197, m_mini_metadata);
        assert_tag_debug_untracked_jul_11_2011(198, m_display_name);
        switch_state(_state_creating);
    }

    ~c_content_create_close_item_async(void)
    {
        switch_state(_state_none);
    }

    e_async_pending_bool operator()(c_synchronized_int32 * cancel)
    {
        e_async_pending_bool result = _async_pending_bool_pending;
        switch (m_state)
        {
        case _state_creating:
            result = update_creating(cancel);
            break;
        case _state_inner:
            result = update_inner(cancel);
            break;
        case _state_closing:
            result = update_closing();
            break;
        case _state_deleting:
            result = update_deleting();
            break;
        }
        return result;
    }

    s_content_item_platform_handle const * get_platform_handle(void) const
    {
        return &m_opened_content_item.platform_handle;
    }

private:
    void switch_state(e_state new_state)
    {
        switch (m_state)
        {
        case _state_creating:
            exit_creating();
            break;
        case _state_inner:
            exit_inner();
            break;
        case _state_closing:
            exit_closing();
            break;
        case _state_deleting:
            exit_deleting();
            break;
        }

        m_state = new_state;

        switch (m_state)
        {
        case _state_creating:
            enter_creating();
            break;
        case _state_inner:
            enter_inner();
            break;
        case _state_closing:
            enter_closing();
            break;
        case _state_deleting:
            enter_deleting();
            break;
        }
    }

    void enter_creating(void)
    {
        c_ui_content_create_item_task * task = m_create_task.get();
        new (task) c_ui_content_create_item_task(m_mini_metadata, m_display_name, m_maximum_size);
    }

    void exit_creating(void)
    {
        c_ui_content_create_item_task * task = m_create_task.get();
        assert_tag_debug_untracked_jul_11_2011(248, task->is_complete() || !task->in_progress());
        task->~c_ui_content_create_item_task();
    }

    void enter_inner(void)
    {
        c_async_task<bool> * task = m_inner_async_task.get();
        new (task) c_async_task<bool>();
    }

    void exit_inner(void)
    {
        c_async_task<bool> * task = m_inner_async_task.get();
        assert_tag_debug_untracked_jul_11_2011(257, !task->is_valid() || task->is_complete());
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
        assert_tag_debug_untracked_jul_11_2011(266, task->is_complete() || !task->in_progress());
        task->~c_ui_content_close_item_task();
    }

    void enter_deleting(void)
    {
        c_content_delete_item_task * task = m_delete_task.get();
        new (task) c_content_delete_item_task();
        task->initialize(&m_opened_content_item.platform_handle);
    }

    void exit_deleting(void)
    {
        c_content_delete_item_task * task = m_delete_task.get();
        assert_tag_debug_untracked_jul_11_2011(275, task->is_complete() || !task->in_progress());
        task->~c_content_delete_item_task();
    }

    e_async_pending_bool update_creating(c_synchronized_int32 * cancel)
    {
        c_ui_content_create_item_task * task = m_create_task.get();
        e_async_pending_bool result = _async_pending_bool_pending;
        if (task->is_complete())
        {
            if (task->is_complete_and_succeeded())
            {
                m_opened_content_item = task->get_result()->opened_content_item;
                switch_state(_state_inner);
            }
            else
            {
                result = _async_pending_bool_false;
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
            if ((cancel != NULL && cancel->peek() != 0) ||
                !async_function_submit(
                    async_function_make(m_inner_task.initialize(m_mini_metadata, &m_opened_content_item), cancel),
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
            if (m_succeeded || !m_delete_on_failure)
            {
                result = m_succeeded ? _async_pending_bool_true : _async_pending_bool_false;
            }
            else
            {
                switch_state(_state_deleting);
            }
        }
        else if (!task->in_progress())
        {
            if (!content_submit_task(m_controller_index, task))
            {
                if (m_succeeded || !m_delete_on_failure)
                {
                    result = m_succeeded ? _async_pending_bool_true : _async_pending_bool_false;
                }
                else
                {
                    switch_state(_state_deleting);
                }
            }
        }
        return result;
    }

    e_async_pending_bool update_deleting(void)
    {
        c_content_delete_item_task * task = m_delete_task.get();
        e_async_pending_bool result = _async_pending_bool_pending;
        if (task->in_progress())
        {
        }
        else if (task->is_complete())
        {
            result = _async_pending_bool_false;
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(469, !task->is_complete());
            if (!content_submit_task(m_controller_index, task))
            {
                result = _async_pending_bool_false;
            }
        }
        return result;
    }

    e_controller_index m_controller_index;
    s_content_item_mini_metadata const * m_mini_metadata;
    c_static_wchar_string<128> const * m_display_name;
    unsigned int m_maximum_size;
    bool m_delete_on_failure;
    c_saved_game_file_save_buffer_to_content_item_async m_inner_task;
    e_state m_state;
    s_opened_content_item m_opened_content_item;
    bool m_succeeded;
    __declspec(align(8)) union
    {
        c_opaque_data<c_ui_content_create_item_task, 3992, 8> m_create_task;
        c_opaque_data<c_async_task<bool>, 16, 4> m_inner_async_task;
        c_opaque_data<c_ui_content_close_item_task, 1004, 4> m_close_task;
        c_opaque_data<c_content_delete_item_task, 980, 4> m_delete_task;
    };
};

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- globals */

/* ---------- public code */


template<typename t_inner_task>
class c_find_files_async
{
public:
    enum e_state
    {
        _state_none = 0,
        _state_start = 1,
        _state_next = 2,
        _state_inner = 3,
        _state_finish = 4,
        k_state_count = 5,
    };

    static long const k_async_priority = 0;
    static long const k_async_category = 12;
    static long const k_outer_async_priority = 6;
    static long const k_outer_async_category = 4;

    static bool submit(
        c_find_files_async<t_inner_task> * task,
        unsigned long find_flags,
        s_file_reference * directory_reference,
        char const * search_spec,
        c_synchronized_int32 * cancel,
        c_async_task<e_async_completion> * out_task)
    {
        if (cancel != NULL)
        {
            cancel->set(0);
        }
        return async_function_submit(
            async_function_make(&c_find_files_async<t_inner_task>::update, task, find_flags, directory_reference, search_spec, cancel),
            k_async_priority,
            k_async_category,
            out_task);
    }

    c_find_files_async(t_inner_task const * inner_task) :
        m_inner_task(*inner_task),
        m_current_state(_state_none),
        m_desired_state(_state_start)
    {
    }

    ~c_find_files_async(void)
    {
        exit_current_state();
    }

    e_async_completion update(
        unsigned long find_flags,
        s_file_reference * directory_reference,
        char const * search_spec,
        c_synchronized_int32 * cancel)
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games/saved_game_file_tasks.h"
        assert_tag_debug_untracked_jul_11_2011(1956, directory_reference);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

        e_async_completion result = _async_completion_done;
        if (cancel != NULL && cancel->peek() != 0)
        {
            switch (m_current_state)
            {
            case _state_start:
            case _state_next:
            case _state_inner:
                switch_state(_state_finish);
                break;
            }
        }

        if (result == _async_completion_done)
        {
            if (m_desired_state != m_current_state && can_exit_current_state())
            {
                exit_current_state();
                enter_desired_state();
                m_current_state = m_desired_state;
            }

            switch (m_current_state)
            {
            case _state_start:
                result = update_start(find_flags, directory_reference, search_spec);
                break;
            case _state_next:
                update_next();
                break;
            case _state_inner:
                update_inner(cancel);
                break;
            case _state_finish:
                result = update_finish();
                break;
            }
        }

        if (result != _async_completion_done)
        {
            exit_current_state();
        }
        return result;
    }

private:
    void switch_state(e_state state)
    {
        m_desired_state = state;
    }

    bool can_exit_current_state(void) const
    {
        bool can_exit = true;
        switch (m_current_state)
        {
        case _state_start:
            can_exit = m_find_files_start_task.get_const()->is_complete();
            break;
        case _state_next:
            can_exit = m_find_files_next_task.get_const()->is_complete();
            break;
        case _state_inner:
            can_exit = m_inner_task_handle.get_const()->is_complete();
            break;
        case _state_finish:
            can_exit = m_find_files_end_task.get_const()->is_complete();
            break;
        }
        return can_exit;
    }

    void exit_current_state(void)
    {
        switch (m_current_state)
        {
        case _state_start:
            m_find_files_start_task.get()->~c_async_task<void>();
            break;
        case _state_next:
            m_find_files_next_task.get()->~c_async_task<bool>();
            break;
        case _state_inner:
            m_inner_task_handle.get()->~c_async_task<bool>();
            break;
        case _state_finish:
            m_find_files_end_task.get()->~c_async_task<void>();
            break;
        }
    }

    void enter_desired_state(void)
    {
        switch (m_desired_state)
        {
        case _state_start:
            new (m_find_files_start_task.get()) c_async_task<void>();
            break;
        case _state_next:
            new (m_find_files_next_task.get()) c_async_task<bool>();
            break;
        case _state_inner:
            new (m_inner_task_handle.get()) c_async_task<bool>();
            break;
        case _state_finish:
            new (m_find_files_end_task.get()) c_async_task<void>();
            break;
        }
    }

    e_async_completion update_start(unsigned long find_flags, s_file_reference * directory_reference, char const * search_spec)
    {
        c_async_task<void> * task = m_find_files_start_task.get();
        e_async_completion result = _async_completion_done;
        if (!task->is_valid())
        {
            if (!async_function_submit(
                async_function_make(&find_files_start_with_search_spec, &m_find_file_data, find_flags, directory_reference, search_spec),
                k_outer_async_priority,
                k_outer_async_category,
                task))
            {
                result = _async_completion_retry;
            }
        }
        else if (task->is_complete())
        {
            switch_state(_state_next);
        }
        return result;
    }

    void update_next(void)
    {
        c_async_task<bool> * task = m_find_files_next_task.get();
        if (!task->is_valid())
        {
            s_file_last_modification_date * mod_date = NULL;
            if (!async_function_submit(
                async_function_make(&find_files_next, &m_find_file_data, &m_current_file, mod_date),
                k_outer_async_priority,
                k_outer_async_category,
                task))
            {
                switch_state(_state_finish);
            }
        }
        else if (task->is_complete())
        {
            switch_state(task->get_result() ? _state_inner : _state_finish);
        }
    }

    void update_inner(c_synchronized_int32 * cancel)
    {
        c_async_task<bool> * task = m_inner_task_handle.get();
        if (!task->is_valid())
        {
            if (!async_function_submit(
                async_function_make(&t_inner_task::update, &m_inner_task, &m_current_file, cancel),
                t_inner_task::k_async_priority,
                t_inner_task::k_async_category,
                task))
            {
                switch_state(_state_next);
            }
        }
        else if (task->is_complete())
        {
            switch_state(_state_next);
        }
    }

    e_async_completion update_finish(void)
    {
        c_async_task<void> * task = m_find_files_end_task.get();
        e_async_completion result = _async_completion_done;
        if (!task->is_valid())
        {
            async_function_submit(
                async_function_make(&find_files_end, &m_find_file_data),
                k_outer_async_priority,
                k_outer_async_category,
                task);
        }
        else if (task->is_complete())
        {
            result = _async_completion_retry;
        }
        return result;
    }

public:
    t_inner_task & get_inner_function(void) { return m_inner_task; }
protected:
    t_inner_task m_inner_task;
    e_state m_current_state;
    e_state m_desired_state;
    s_find_file_data m_find_file_data;
    s_file_reference m_current_file;
    union
    {
        c_opaque_data<c_async_task<void>, 12, 4> m_find_files_start_task;
        c_opaque_data<c_async_task<bool>, 16, 4> m_find_files_next_task;
        c_opaque_data<c_async_task<bool>, 16, 4> m_inner_task_handle;
        c_opaque_data<c_async_task<void>, 12, 4> m_find_files_end_task;
    };
};

inline c_saved_game_file_seek_blf_chunk_async::s_parameters::s_parameters(
    long in_chunk_type,
    short in_major_version,
    short in_minor_version,
    e_target in_target) :
    chunk_type(in_chunk_type),
    major_version(in_major_version),
    minor_version(in_minor_version),
    chunk_handling(in_target)
{
}

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games/saved_game_file_tasks.h"

template<typename t_inner_task>
class c_content_open_create_close_items_async
{
    static long const k_async_priority = 0;
    static long const k_async_category = 12;
    enum e_state
    {
        _state_none = -1,
        _state_open_first,
        _state_create_second,
        _state_inner,
        _state_close_second,
        _state_delete_second,
        _state_close_first
    };

public:
    static bool submit(c_content_open_create_close_items_async * other, c_synchronized_int32 * cancel,
        c_async_task<e_async_pending_bool> * out_task)
    {
        assert_tag_debug_untracked_jul_11_2011(1021, other);
        assert_tag_debug_untracked_jul_11_2011(1022, out_task);
        if (cancel)
        {
            cancel->set(0);
        }
        return async_function_submit(async_function_make(&c_content_open_create_close_items_async::update, other, cancel),
            k_async_priority, k_async_category, out_task);
    }

    c_content_open_create_close_items_async(
        e_controller_index controller_index,
        s_content_item_platform_handle const * first_platform_handle,
        s_content_item_mini_metadata const * second_mini_metadata,
        c_static_wchar_string<128> const * second_display_name,
        unsigned int content_size,
        bool delete_on_failure,
        t_inner_task const & inner_task) :
        m_controller_index(controller_index),
        m_first_platform_handle(first_platform_handle),
        m_second_mini_metadata(second_mini_metadata),
        m_second_display_name(second_display_name),
        m_content_size(content_size),
        m_delete_on_failure(delete_on_failure),
        m_inner_task(inner_task),
        m_state(_state_none),
        m_succeeded(false)
    {
        assert_tag_debug_untracked_jul_11_2011(1050, VALID_CONTROLLER(m_controller_index));
        assert_tag_debug_untracked_jul_11_2011(1051, m_first_platform_handle);
        assert_tag_debug_untracked_jul_11_2011(1052, m_second_mini_metadata);
        assert_tag_debug_untracked_jul_11_2011(1053, m_second_display_name);
        switch_state(_state_open_first);
    }

    ~c_content_open_create_close_items_async(void)
    {
        switch_state(_state_none);
    }

    s_content_item_platform_handle const & get_second_platform_handle(void) const
    {
        return m_second_item.platform_handle;
    }

    e_async_pending_bool update(c_synchronized_int32 * cancel)
    {
        e_async_pending_bool result = _async_pending_bool_pending;
        switch (m_state)
        {
        case _state_open_first:
            result = update_open_first(cancel);
            break;
        case _state_create_second:
            update_create_second(cancel);
            break;
        case _state_inner:
            update_inner(cancel);
            break;
        case _state_close_second:
            update_close_second();
            break;
        case _state_delete_second:
            update_delete_second();
            break;
        case _state_close_first:
            result = update_close_first();
            break;
        }
        return result;
    }

private:
    void switch_state(e_state state)
    {
        switch (m_state)
        {
        case _state_open_first:
            exit_open_first();
            break;
        case _state_create_second:
            exit_create_second();
            break;
        case _state_inner:
            exit_inner();
            break;
        case _state_close_second:
            exit_close_first();
            break;
        case _state_delete_second:
            exit_delete_second();
            break;
        case _state_close_first:
            exit_close_first();
            break;
        }
        m_state = state;
        switch (m_state)
        {
        case _state_open_first:
            enter_open_first();
            break;
        case _state_create_second:
            enter_create_second();
            break;
        case _state_inner:
            enter_inner();
            break;
        case _state_close_second:
            enter_close_second();
            break;
        case _state_delete_second:
            enter_delete_second();
            break;
        case _state_close_first:
            enter_close_first();
            break;
        }
    }

    void enter_open_first(void)
    {
        c_ui_content_open_item_task * task = m_open_task.get();
        new (task) c_ui_content_open_item_task(m_first_platform_handle, NULL);
    }

    void exit_open_first(void)
    {
        c_ui_content_open_item_task * task = m_open_task.get();
        assert_tag_debug_untracked_jul_11_2011(1137, task->is_complete() || !task->in_progress());
        task->~c_ui_content_open_item_task();
    }

    void enter_create_second(void)
    {
        c_ui_content_create_item_task * task = m_create_task.get();
        new (task) c_ui_content_create_item_task(m_second_mini_metadata, m_second_display_name, m_content_size);
    }

    void exit_create_second(void)
    {
        c_ui_content_create_item_task * task = m_create_task.get();
        assert_tag_debug_untracked_jul_11_2011(1146, task->is_complete() || !task->in_progress());
        task->~c_ui_content_create_item_task();
    }

    void enter_inner(void)
    {
        c_async_task<bool> * task = m_inner_async_task.get();
        new (task) c_async_task<bool>();
    }

    void exit_inner(void)
    {
        c_async_task<bool> * task = m_inner_async_task.get();
        task->~c_async_task<bool>();
    }

    void enter_close_second(void)
    {
        c_ui_content_close_item_task * task = m_close_task.get();
        new (task) c_ui_content_close_item_task(&m_second_item.platform_handle);
    }

    void enter_delete_second(void)
    {
        c_content_delete_item_task * task = m_delete_task.get();
        new (task) c_content_delete_item_task();
        task->initialize(&m_second_item.platform_handle);
    }

    void exit_delete_second(void)
    {
        c_content_delete_item_task * task = m_delete_task.get();
        assert_tag_debug_untracked_jul_11_2011(1172, task->is_complete() || !task->in_progress());
        task->~c_content_delete_item_task();
    }

    void enter_close_first(void)
    {
        c_ui_content_close_item_task * task = m_close_task.get();
        new (task) c_ui_content_close_item_task(&m_first_item.platform_handle);
    }

    void exit_close_first(void)
    {
        c_ui_content_close_item_task * task = m_close_task.get();
        assert_tag_debug_untracked_jul_11_2011(1181, task->is_complete() || !task->in_progress());
        task->~c_ui_content_close_item_task();
    }

    e_async_pending_bool update_open_first(c_synchronized_int32 * cancel)
    {
        c_ui_content_open_item_task * task = m_open_task.get();
        e_async_pending_bool result = _async_pending_bool_pending;
        if (task->is_complete())
        {
            result = _async_pending_bool_false;
            if (task->is_complete_and_succeeded())
            {
                c_content_open_items_task::s_results const * results = task->get_results();
                if (results->results->valid())
                {
                    m_first_item = *results->results;
                    switch_state(_state_create_second);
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

    void update_create_second(c_synchronized_int32 * cancel)
    {
        c_ui_content_create_item_task * task = m_create_task.get();
        if (task->is_complete())
        {
            if (task->is_complete_and_succeeded())
            {
                m_second_item = task->get_result()->opened_content_item;
                switch_state(_state_inner);
            }
            else
            {
                switch_state(_state_close_first);
            }
        }
        else if (!task->in_progress())
        {
            if ((cancel != NULL && cancel->peek() != 0) || !content_submit_task(m_controller_index, task))
            {
                switch_state(_state_close_first);
            }
        }
    }


    void update_inner(c_synchronized_int32 * cancel)
    {
        c_async_task<bool> * task = m_inner_async_task.get();
        if (!task->is_valid())
        {
            s_content_item_mini_metadata mini_metadata;
            bool mini_metadata_valid = false;
            mini_metadata.initialize_to_defaults();
            mini_metadata_valid = content_item_build_mini_metadata_from_raw_container_name(
                &mini_metadata, m_first_item.platform_handle.content_data.get_const()->szFileName);
            if ((cancel && cancel->peek() != 0) || !mini_metadata_valid ||
                !async_function_submit(
                    async_function_make(&t_inner_task::update,
                        m_inner_task.initialize(mini_metadata, m_first_item, *m_second_mini_metadata, m_second_item), cancel),
                    t_inner_task::k_async_priority, t_inner_task::k_async_category, task))
            {
                switch_state(_state_close_second);
            }
        }
        else if (task->is_complete())
        {
            m_succeeded = task->get_result();
            switch_state(_state_close_second);
        }
    }

    void update_close_second(void)
    {
        c_ui_content_close_item_task * task = m_close_task.get();
        if (task->is_complete())
        {
            switch_state(!m_succeeded && m_delete_on_failure ? _state_delete_second : _state_close_first);
        }
        else if (!task->in_progress())
        {
            if (!content_submit_task(m_controller_index, task))
            {
                switch_state(!m_succeeded && m_delete_on_failure ? _state_delete_second : _state_close_first);
            }
        }
    }

    void update_delete_second(void)
    {
        c_content_delete_item_task * task = m_delete_task.get();
        if (task->in_progress())
        {
            // Wait for the delete task before closing the original item.
        }
        else if (task->is_complete())
        {
            switch_state(_state_close_first);
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(1434, !task->is_complete());
            if (!content_submit_task(m_controller_index, task))
            {
                switch_state(_state_close_first);
            }
        }
    }

    e_async_pending_bool update_close_first(void)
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
    s_content_item_platform_handle const * m_first_platform_handle;
    s_content_item_mini_metadata const * m_second_mini_metadata;
    c_static_wchar_string<128> const * m_second_display_name;
    unsigned int m_content_size;
    bool m_delete_on_failure;
    t_inner_task m_inner_task;
    e_state m_state;
    s_opened_content_item m_first_item;
    s_opened_content_item m_second_item;
    bool m_succeeded;
    __declspec(align(8)) union
    {
        c_opaque_data<c_ui_content_open_item_task, 2296, 4> m_open_task;
        c_opaque_data<c_ui_content_create_item_task, 3992, 8> m_create_task;
        c_opaque_data<c_async_task<bool>, 16, 4> m_inner_async_task;
        c_opaque_data<c_ui_content_close_item_task, 1004, 4> m_close_task;
        c_opaque_data<c_content_delete_item_task, 980, 4> m_delete_task;
    };
};

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __SAVED_GAME_FILE_TASKS_H__
