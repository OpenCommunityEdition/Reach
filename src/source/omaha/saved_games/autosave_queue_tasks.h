#pragma once
#ifndef __AUTOSAVE_QUEUE_TASKS_H__
#define __AUTOSAVE_QUEUE_TASKS_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\interface\async\async_helpers.h"
#include "omaha\saved_games\content\content_item_metadata.h"
#include "omaha\saved_games\saved_game_file_tasks.h"
#include "omaha\tag_files\files.h"

/* ---------- constants */

enum
{
    k_content_item_metadata_display_name_offset = 128,
    k_content_item_metadata_display_name_length = 128,
};

/* ---------- definitions */

class c_synchronized_int32;

struct s_autosave_queue_item
{
    s_file_reference file;
    s_file_last_modification_date modification_date;
    unsigned long file_size;
    s_content_item_metadata metadata;
};

class c_autosave_queue_enumerate_async
{
public:
    typedef e_async_completion t_async_result;

    static unsigned int const k_max_item_count = 75;

    enum e_state
    {
        _state_start_finding_files = 0,
        _state_find_next_file = 1,
        _state_read_metadata = 2,
        _state_finish_finding_files = 3,
        k_state_count = 4,
    };

    static bool submit(c_autosave_queue_enumerate_async * task, c_synchronized_int32 * cancel, c_async_task<e_async_completion> * out_task);
    c_autosave_queue_enumerate_async(e_content_item_type content_type, s_autosave_queue_item * out_items, unsigned int maximum_item_count, unsigned int * out_item_count);
    e_async_completion operator()(c_synchronized_int32 * cancel);

private:
    e_async_completion start_finding_files(c_synchronized_int32 * cancel);
    void switch_state(e_state state);
    e_async_completion find_next_file(c_synchronized_int32 * cancel);
    e_async_completion read_metadata(c_synchronized_int32 * cancel);
    e_async_completion finish_finding_files(c_synchronized_int32 * cancel);

    s_autosave_queue_item * m_out_items;
    unsigned int m_maximum_item_count;
    unsigned int * m_out_item_count;
    e_state m_state;
    s_file_reference m_directory;
    c_static_string<256> m_search_spec;
    s_find_file_data m_find_file_data;
    s_file_reference m_current_file;
    s_file_last_modification_date m_current_file_modification_date;
    s_content_item_metadata m_current_metadata;
    c_saved_game_file_load_metadata_async m_load_metadata_task;
};

/* ---------- prototypes */

extern void autosave_queue_sort_items_by_file_modification_date(s_autosave_queue_item * begin, s_autosave_queue_item * end);
extern void autosave_queue_sort_items_by_metadata_display_name(s_autosave_queue_item * begin, s_autosave_queue_item * end);
extern bool item_compare_sort_by_file_modification_date(void const * element0, void const * element1, void const * data);
extern bool item_compare_sort_by_metadata_display_name(void const * element0, void const * element1, void const * data);

/* ---------- globals */

/* ---------- public code */

#endif // __AUTOSAVE_QUEUE_TASKS_H__

