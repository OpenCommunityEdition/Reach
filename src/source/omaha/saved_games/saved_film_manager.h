#ifndef __SAVED_FILM_MANAGER_H__
#define __SAVED_FILM_MANAGER_H__
#pragma once

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\input\controllers.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\saved_games\content\content.h"
#include "omaha\saved_games\content\content_item_metadata.h"

#include "omaha\math\real_math.h"

/* ---------- constants */

enum
{
    k_saved_film_display_name_length = 128,
    k_saved_film_reference_storage_size = 512
};

enum e_saved_film_snippet_state
{
    _saved_film_snippet_state_none = 0,
    _saved_film_snippet_state_recording_waiting_for_seek = 1,
    _saved_film_snippet_state_recording = 3,
    _saved_film_snippet_state_previewing_waiting_for_seek = 5,
    _saved_film_snippet_state_previewing = 6
};

enum e_saved_film_revert_type
{
    _saved_film_revert_backwards = 1,
    _saved_film_revert_forwards = 2
};

enum e_simulation_update_camera_type
{
    _simulation_update_camera_none = 0,
    _simulation_update_camera_first_person = 1,
    _simulation_update_camera_third_person_or_flying = 2,
    k_simulation_update_camera_type_count = 3,
};

/* ---------- definitions */

struct s_saved_film_file_reference
{
    char filename[256];
    wchar_t display_name[k_saved_film_display_name_length];
};

struct s_saved_film_content_item_reference
{
    e_controller_index controller_index;
    e_content_item_type content_item_type;
    c_opaque_data<s_content_item_platform_handle, 308, 4> platform_handle;
};

struct s_saved_film_reference
{
    enum e_type
    {
        _type_none = 0,
        _type_file,
        _type_content_item,
        k_type_count
    };

    s_saved_film_reference(void);
    s_saved_film_reference(char const * filename, wchar_t const * display_name);
    s_saved_film_reference(
        e_controller_index controller_index,
        e_content_item_type content_item_type,
        s_content_item_platform_handle const * platform_handle);

    e_type type; // 0x0
    union
    {
        s_saved_film_file_reference file; // 0x4
        s_saved_film_content_item_reference content_item; // 0x4
        unsigned char storage[k_saved_film_reference_storage_size]; // 0x4
    };
};

struct s_saved_film_description
{
    s_saved_film_description(void);

    s_saved_film_reference reference; // 0x0
    long category; // 0x204
    long campaign_id; // 0x208
    long map_id; // 0x20C
    long field_210; // 0x210
    long field_214; // 0x214
    long field_218; // 0x218
    long field_21C; // 0x21C
    long field_220; // 0x220
};

struct s_simulation_camera_update
{
    e_simulation_update_camera_type camera_type;
    long target_absolute_player_index;
    real_point3d position;
    vector3d forward;
    bool zoomed;
};

/* ---------- prototypes */

extern bool saved_film_reference_get_filename(
    s_saved_film_reference const * reference,
    c_static_string<256> * out_filename);
extern wchar_t const * saved_film_reference_get_display_name(
    s_saved_film_reference const * reference);
extern void saved_film_reference_set_display_name(
    s_saved_film_reference * reference,
    wchar_t const * display_name);
extern long saved_film_manager_get_current_tick(void);
extern long saved_film_manager_get_current_tick_estimate(void);
extern float saved_film_manager_get_playback_game_speed(void);
extern bool saved_film_manager_seeking(long * out_seek_time_available);
extern bool saved_film_manager_seek_to_marker_hs(long marker_index);
extern bool saved_film_manager_should_record_film(struct s_game_options const * options);
extern bool saved_film_manager_insert_marker(long tick_offset, c_static_string<256> * marker_name);

unsigned long saved_film_manager_get_simulation_camera_update_mask(void);
bool saved_film_manager_get_simulation_camera_updates(long index, s_simulation_camera_update * camera_update);
extern bool saved_film_manager_film_is_ended(float * out_time_remaining);
extern bool saved_film_manager_set_playback_game_speed(float speed);
extern long saved_film_manager_get_ticks_remaining(void);
extern long saved_film_manager_get_snippet_start_tick(void);
extern void saved_film_manager_request_end_film(void);
extern bool saved_film_manager_has_pending_global_state_change(void);
extern s_content_item_metadata const * saved_film_manager_get_current_metadata(void);

/* ---------- globals */

/* ---------- public code */

inline bool saved_film_manager_snippets_available(void)
{
    return false;
}

inline bool saved_film_manager_is_writing(void)
{
    return false;
}

inline bool saved_film_manager_insert_marker(long tick, c_static_string<256> * marker_name)
{
    return false;
}

inline void saved_film_manager_request_revert(e_saved_film_revert_type revert_type)
{
}

inline e_saved_film_snippet_state saved_film_manager_get_snippet_state(void)
{
    return _saved_film_snippet_state_none;
}

inline bool saved_film_manager_can_revert(e_saved_film_revert_type revert_type)
{
    return false;
}

inline bool saved_film_manager_preparing_film(void)
{
    return false;
}

inline void saved_film_manager_preview_snippet_stop(void)
{
}


inline void saved_film_manager_stop_recording_snippet(void)
{
}


inline void saved_film_manager_replay_film(void)
{
}


inline void saved_film_manager_delete_current_snippet(void)
{
}

#endif // __SAVED_FILM_MANAGER_H__

