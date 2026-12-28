#pragma once
#ifndef __SHIPPING_MAP_VARIANT_TASKS_H__
#define __SHIPPING_MAP_VARIANT_TASKS_H__

/* ---------- headers */

#include "omaha\interface\async\async_helpers.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\saved_games\saved_game_file_tasks.h"
#include "omaha\scenario\scenario_map_variant.h"
#include "omaha\scenario\scenario_map_variant_blf.h"

/* ---------- constants */

/* ---------- definitions */

class c_synchronized_int32;
struct s_file_reference;

class c_load_map_variant_from_mvar_async
{
public:
    enum e_state
    {
        _state_none = -1,
        _state_stat = 0,
        _state_load = 1,
        _state_decode = 2,
        k_state_count = 3,
    };

    static bool submit(
        c_load_map_variant_from_mvar_async * task,
        s_file_reference * file_reference,
        c_synchronized_int32 * cancel,
        c_async_task<e_async_pending_bool> * out_task);

    c_load_map_variant_from_mvar_async(void);
    ~c_load_map_variant_from_mvar_async(void) { exit_current_state(); }

    e_async_pending_bool update(s_file_reference * file_reference, c_synchronized_int32 * cancel);
    c_map_variant const & get_map_variant(void) const { return m_map_variant; }

private:
    void switch_state(e_state state);
    void enter_desired_state(void);
    void exit_current_state(void);
    e_async_pending_bool update_stat(s_file_reference * file_reference);
    e_async_pending_bool update_load(s_file_reference * file_reference, c_synchronized_int32 * cancel);
    e_async_pending_bool update_decode(void);

    e_state m_current_state;
    e_state m_desired_state;
    unsigned long m_file_size;
    unsigned char m_buffer[sizeof(s_blffile_hopper_map_variant)];
    s_blffile_hopper_map_variant m_blf_file;
    c_opaque_data<c_saved_game_file_load_buffer_async, 20, 4> m_load_buffer_task;
    c_map_variant m_map_variant;
};

/* ---------- prototypes */

/* ---------- globals */

extern bool g_mvar_files_enabled;

/* ---------- public code */

#endif // __SHIPPING_MAP_VARIANT_TASKS_H__
