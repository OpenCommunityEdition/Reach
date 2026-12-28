#ifndef __ASYNC_XOVERLAPPED_H__
#define __ASYNC_XOVERLAPPED_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\cseries\async_xoverlapped_memory.h"
#include "omaha\input\controllers.h"
#include "omaha\memory\static_arrays.h"

#include <stddef.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cseries\\async_xoverlapped.h"

/* ---------- constants */

enum
{
    k_maximum_task_slots = 64,
};

enum e_overlapped_task_state
{
    _overlapped_task_state_none = 0,
    _overlapped_task_state_starting = 1,
    _overlapped_task_state_pending = 2,
    _overlapped_task_state_completing = 3,
    _overlapped_task_state_succeeded = 4,
    _overlapped_task_state_failed = 5,
    k_overlapped_task_state_count = 6
};

/* ---------- definitions */

class c_async_xoverlapped_scope_lock
{
public:
    c_async_xoverlapped_scope_lock(void);
    ~c_async_xoverlapped_scope_lock(void);
};

class c_overlapped_task
{
public:
    enum e_overlapped_task_flags
    {
        _overlapped_task_recycled_during_completion_bit = 1,
        k_overlapped_task_flags_count = 2
    };

    c_overlapped_task(char const * file, long line);
    virtual ~c_overlapped_task(void);
    virtual char const * get_context_string(void) const = 0;
    virtual unsigned long start(void * platform_handle) = 0;
    virtual void update(unsigned long return_result);
    virtual void success(unsigned long return_result);
    virtual void failure(unsigned long calling_result, unsigned long overlapped_error, unsigned long overlapped_extended_error);
    virtual void complete(void);
    virtual void reset(void);
    virtual void post_complete(e_overlapped_task_state task_state);
    virtual bool is_result_successful(unsigned long calling_result, unsigned long overlapped_error, unsigned long overlapped_extended_error);

    void set_task_state_internal(e_overlapped_task_state task_state);
    e_overlapped_task_state get_task_state(void) const;
    bool busy(void) const;
    char const * get_file(void) const;
    long get_line(void) const;
    void set_file(char const * file);
    void set_line(long line);
    unsigned long get_minimum_duration_milliseconds(void);
    void set_minimum_duration_milliseconds(unsigned long minimum_duration_milliseconds);
    void task_recycled_during_completion(bool recycled);
    bool task_was_recycled_during_completion(void) const;

private:
    c_flags<e_overlapped_task_flags, unsigned short, k_overlapped_task_flags_count> m_flags; // 0x4
    c_enum<e_overlapped_task_state, unsigned short, _overlapped_task_state_none, k_overlapped_task_state_count> m_task_state; // 0x6
    char const * m_file; // 0x8
    long m_line; // 0xC
    unsigned long m_minimum_duration_milliseconds; // 0x10
    unsigned long m_start_time; // 0x14
};

struct s_task_slot;
struct s_overlapped_globals;

class c_virtual_keyboard_task : public c_overlapped_task
{
public:
    static c_virtual_keyboard_task * get_instance(
        char const * file,
        long line,
        e_controller_index controller_index,
        wchar_t const * default_text,
        wchar_t const * title_text,
        wchar_t const * description_text,
        unsigned long maximum_character_count,
        unsigned long keyboard_type,
        bool allow_empty_text);
    static void dispose_instance(void);

    void set_controller_index(e_controller_index controller_index);
    e_controller_index get_controller_index(void) const
    {
        return m_controller_index;
    }
    void set_default_text(wchar_t const * default_text);
    void set_title_text(wchar_t const * title_text);
    void set_description_text(wchar_t const * description_text);
    void set_maximum_input_characters(unsigned long maximum_input_characters);
    void set_character_flags(unsigned long character_flags);
    void set_sanitize_result(bool sanitize_result);
    wchar_t const * get_keyboard_results(void) const
    {
        return m_keyboard_results;
    }
    bool get_cancelled(void) const
    {
        return m_cancelled;
    }

private:
    e_controller_index m_controller_index;
    unsigned long m_character_flags;
    wchar_t m_keyboard_results[256];
    wchar_t m_default_text[256];
    wchar_t m_title_text[64];
    wchar_t m_description_text[256];
    unsigned long m_maximum_input_characters;
    bool m_sanitize_result;
    bool m_cancelled;
};

/* ---------- prototypes */

extern void overlapped_initialize(void);
extern void overlapped_dispose(void);
extern void overlapped_update(void);
extern void overlapped_render(void);
extern void overlapped_tasks_log_to_debug_txt(e_event_level event_level);
extern bool overlapped_task_start_internal(c_overlapped_task * task, char const * file, long line);

#define overlapped_task_start(task) overlapped_task_start_internal((task), __FILE__, __LINE__)
extern bool overlapped_task_is_running(c_overlapped_task const * task);
extern void overlapped_task_block_until_finished(c_overlapped_task const * task);
extern void overlapped_task_terminate(c_overlapped_task const * task);
extern void overlapped_task_toggle_debug_rendering(bool enable_debug_rendering);
extern void overlapped_task_wait_for_all_tasks_to_finish(void);
extern void overlapped_task_display_task_descriptions(void);
extern void overlapped_task_inject_error(char const * task_description, bool inject_error);
extern void overlapped_task_pause(char const * task_description, bool pause);

/* ---------- globals */

extern char const * overlapped_task_state_strings[];

/* ---------- public code */

template<typename t_type>
void overlapped_track_delete(t_type * object)
{
    assert_tag_debug_untracked_jul_11_2011(298, object!=NULL);
    object->~t_type();
    overlapped_free(object);
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __ASYNC_XOVERLAPPED_H__

