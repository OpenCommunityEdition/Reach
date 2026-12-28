#pragma once
#ifndef __MEGALO_GAME_VARIANT_TASKS_H__
#define __MEGALO_GAME_VARIANT_TASKS_H__

/* ---------- headers */

#include "omaha\game\game_engine_variant.h"
#include "omaha\memory\bitstream.h"
#include "omaha\interface\components\shipping_map_variant_tasks.h"

/* ---------- constants */

/* ---------- definitions */

class c_load_game_variant_from_mglo_async
{
public:
    static bool submit(
        c_load_game_variant_from_mglo_async * task,
        s_file_reference * file_reference,
        c_synchronized_int32 * cancel,
        c_async_task<e_async_pending_bool> * out_task);

    c_load_game_variant_from_mglo_async(void);
    ~c_load_game_variant_from_mglo_async(void) { exit_current_state(); }
    e_async_pending_bool update(s_file_reference * file_reference, c_synchronized_int32 * cancel);
    c_game_variant const & get_game_variant(void) const { return m_game_variant; }

private:
    enum e_state
    {
        _state_none = -1,
        _state_stat,
        _state_load,
        _state_decode,
    };

    void switch_state(e_state state);
    void enter_desired_state(void);
    void exit_current_state(void);
    e_async_pending_bool update_stat(s_file_reference * file_reference);
    e_async_pending_bool update_load(s_file_reference * file_reference, c_synchronized_int32 * cancel);
    e_async_pending_bool update_decode(void);

    e_state m_current_state;
    e_state m_desired_state;
    unsigned long m_file_size;
    unsigned char m_buffer[0x5000];
    union
    {
        c_opaque_data<c_saved_game_file_load_buffer_async, 20, 4> m_load_buffer_task;
        __declspec(align(8)) c_opaque_data<c_bitstream, 0x10160, 8> m_bitstream;
    };
    c_game_variant m_game_variant;
};

/* ---------- prototypes */

/* ---------- globals */

extern bool g_mglo_files_enabled;

/* ---------- public code */

#endif // __MEGALO_GAME_VARIANT_TASKS_H__

