#pragma once
#ifndef __AUTOSAVE_QUEUE_H__
#define __AUTOSAVE_QUEUE_H__

/* ---------- headers */

#include "omaha\interface\async\async_helpers.h"
#include "omaha\saved_games\content\content_item_metadata.h"

/* ---------- constants */

enum
{
    k_maximum_autosave_queue_items_per_type = 25,
};

enum e_autosave_queue_type
{
    k_autosave_queue_type_none = -1,
    _autosave_queue_type_game_variant = 0,
    _autosave_queue_type_map_variant = 1,
    _autosave_queue_type_film = 2,
    k_autosave_queue_type_count = 3,
};

/* ---------- definitions */

struct s_autosave_queue_item;

template<long k_maximum_count>
class c_static_string;

class c_recycle_async
{
public:
    static bool submit(c_recycle_async * task, c_async_task<e_async_completion> * out_task);
    c_recycle_async(e_content_item_type type, s_autosave_queue_item * items, unsigned int item_count);
    e_async_completion operator()(void);

private:
    unsigned long m_max_file_size; // 0x0
    unsigned long m_max_queue_size; // 0x4
    s_autosave_queue_item * m_items; // 0x8
    unsigned int m_item_count; // 0xC
    unsigned long m_total_queue_size; // 0x10
}; // 0x14

/* ---------- prototypes */

extern void autosave_queue_initialize(void);
extern void autosave_queue_dispose(void);
extern void autosave_queue_initialize_for_new_map(void);
extern void autosave_queue_dispose_from_old_map(void);
extern void autosave_queue_free_up_space(void);
extern char const * autosave_queue_get_directory_path(void);
extern char const * autosave_queue_get_filename_prefix(void);
extern void save_current_map_variant(void);
extern void autosave_queue_generate_new_filename(e_content_item_type type, c_static_string<256> * out_filename);
extern void save_current_game_variant(void);
extern unsigned long get_max_file_size(e_content_item_type type);
extern unsigned long get_max_queue_size(e_content_item_type type);
extern e_autosave_queue_type get_queue_type(e_content_item_type type);
extern void delete_temp_files_async_blocking(void);
extern void delete_temp_files(void);
extern void enumerate_async_blocking(e_content_item_type type, s_autosave_queue_item * out_items, unsigned int max_item_count, unsigned int * out_item_count);
extern void make_free_space(e_content_item_type type);
extern void recycle_async_blocking(e_content_item_type type, s_autosave_queue_item * items, unsigned int item_count);

/* ---------- globals */

extern unsigned long g_max_queue_sizes[k_autosave_queue_type_count];

/* ---------- public code */

#endif // __AUTOSAVE_QUEUE_H__

