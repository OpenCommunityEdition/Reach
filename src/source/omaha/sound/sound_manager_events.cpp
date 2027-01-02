/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\sound\\sound_manager_events.cpp"

#include "omaha\sound\sound_manager_events.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries_windows_debug.h"
#include "omaha\sound\game_sound.h"
#include "omaha\sound\sound_definitions.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum sound_manager_event_type
{
    _sound_manager_event_stopped = 0,
    _sound_manager_event_started = 1,
    _sound_manager_event_suppressed = 2,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

char const * k_suppressed_sound_reasons[] =
{
    "no_failure",
    "skipped",
    "promotion_suppressed",
    "datum_new_failed",
    "silent",
    "spatialization_suppressed",
    "unknown",
};

char const * k_started_sound_reasons[] =
{
    "nothing_special",
    "promoted",
    "delayed_for_cache",
    "new_loop",
};

char const * k_stopped_sound_reasons[] =
{
    "unknown",
    "scripting",
    "ended",
    "refresh_stopped",
    "fade_out",
    "too_many_same_attached_to_object",
    "too_many_same_class_attached_to_object",
    "too_many_same_class_attached_to_object_and_too_many_same_playing",
    "too_many_same_playing",
    "too_many_same_class_playing",
    "no_free_channel",
    "killed_by_loop",
    "preempted_less_important",
    "all",
    "dialogue_game_over",
    "dialogue_game_over_to_player",
    "preempted_speech",
    "preempted_speech_and_too_many_same_playing",
    "not_cached",
    "promotion",
    "not_valid_for_platform",
    "wrong_format_for_loop",
    "not_playable_anymore",
    "io_failure",
    "cinematic_skipped",
};

/* ---------- public code */

void sound_manager_event_fire(
    long definition_index,
    struct s_sound_permutation const * permutation,
    short,
    enum sound_manager_event_type event_type,
    long event_reason)
{
    switch (event_type)
    {
    case _sound_manager_event_stopped:
        if (event_reason != 2 && event_reason != 13)
        {
            assert_tag_debug_untracked_jul_11_2011(76, VALID_INDEX(event_reason, NUMBEROF(k_stopped_sound_reasons)));
            generate_event(
                _event_message,
                "sound:event:stop:[%08x] %s '%s:%s'",
                system_milliseconds(),
                k_stopped_sound_reasons[event_reason],
                tag_get_name(definition_index),
                string_id_get_string_const(sound_permutation_get_name(
                    (sound_definition const *)tag_get(SOUND_DEFINITION_TAG, definition_index),
                    permutation)));
        }
        break;
    case _sound_manager_event_started:
        assert_tag_debug_untracked_jul_11_2011(82, VALID_INDEX(event_reason, NUMBEROF(k_started_sound_reasons)));
        generate_event(
            _event_message,
            "sound:event:started:[%08x] %s '%s:%s'",
            system_milliseconds(),
            k_started_sound_reasons[event_reason],
            tag_get_name(definition_index),
            string_id_get_string_const(sound_permutation_get_name(
                (sound_definition const *)tag_get(SOUND_DEFINITION_TAG, definition_index),
                permutation)));
        break;
    case _sound_manager_event_suppressed:
        assert_tag_debug_untracked_jul_11_2011(87, VALID_INDEX(event_reason, NUMBEROF(k_suppressed_sound_reasons)));
        generate_event(
            _event_message,
            "sound:event:suppressed:[%08x] %s '%s'",
            system_milliseconds(),
            k_suppressed_sound_reasons[event_reason],
            tag_get_name(definition_index));
        break;
    }
}

/* ---------- private code */
