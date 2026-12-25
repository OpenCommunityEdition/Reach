#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\sound\\sound_tracker_manager.cpp"

/* ---------- headers */

#include "omaha\sound\sound_tracker_manager.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\threadlib\multithreading\datatypes\lockfree_event_queue.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\runtime_state.h"
#include "omaha\data_mining\data_mining.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\main\main_predict.h"
#include "omaha\math\integer_math.h"
#include "omaha\memory\data_debug.h"
#include "omaha\multithreading\threads.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\game_state.h"
#include "omaha\sound\game_sound.h"
#include "omaha\sound\sound_definitions.h"
#include "omaha\tag_files\tag_field_locator.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\tag_files\tag_resource_threading.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

typedef t_event_queue<s_sound_tracker_event, k_maximum_number_of_sound_tracker_events> t_sound_tracker_event_queue;

/* ---------- prototypes */

/* ---------- globals */

static s_sound_tracker_globals g_sound_tracker_globals;
static t_sound_tracker_event_queue g_sound_queue_audio_to_main;

/* ---------- public code */

bool sound_trackers_initialize(void)
{
    vassert_tag_debug_untracked_jul_11_2011(146, get_current_thread_index() == _registered_thread_main, "You can only call this from the main thread.");

    g_sound_tracker_globals.sound_tracker_data = data_new("  sound tracker data", k_maximum_number_of_sound_trackers, sizeof(s_sound_tracker_datum), 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 148, g_runtime_state_allocation);
    g_sound_tracker_globals.status_line_tracker.initialize("sound_tracker_data", &g_sound_tracker_globals.sound_tracker_data.get_restricted_data_array_address());
    g_sound_queue_audio_to_main.initialize();
    data_make_valid(g_sound_tracker_globals.sound_tracker_data);
    g_sound_tracker_globals.initialized = true;

    return true;
}

void sound_trackers_dispose(void)
{
    vassert_tag_debug_untracked_jul_11_2011(162, get_current_thread_index() == _registered_thread_main, "You can only call this from the main thread.");

    g_sound_tracker_globals.initialized = false;
    if (g_sound_tracker_globals.sound_tracker_data != NULL)
    {
        data_make_invalid(g_sound_tracker_globals.sound_tracker_data);
        data_dispose(g_sound_tracker_globals.sound_tracker_data, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 168);
        g_sound_tracker_globals.sound_tracker_data = NULL;
    }
}

void sound_trackers_initialize_for_new_map(void)
{
    vassert_tag_debug_untracked_jul_11_2011(178, get_current_thread_index() == _registered_thread_main, "You can only call this from the main thread.");

    g_sound_tracker_globals.queue_high_water_mark = 0;
}

void sound_trackers_dispose_from_old_map(void)
{
    vassert_tag_debug_untracked_jul_11_2011(186, get_current_thread_index() == _registered_thread_main, "You can only call this from the main thread.");

    if (g_sound_tracker_globals.initialized)
    {
        if (!data_is_empty(g_sound_tracker_globals.sound_tracker_data))
        {
            generate_event(_event_error, "sound:trackers: still have %d active trackers when disposing from old map.", data_get_count(g_sound_tracker_globals.sound_tracker_data));
            data_delete_all(g_sound_tracker_globals.sound_tracker_data);
        }

        if (g_sound_tracker_globals.queue_high_water_mark != 0)
        {
            c_datamine datamine(0, "sound_queue_audio_to_main_high_water_mark", 2, "sound", "high_water_marks");
            datamine.add_long("high_water_mark", g_sound_tracker_globals.queue_high_water_mark);
        }
    }
}

void sound_trackers_demand_facial_animation_resources(c_tag_resource_collector * collector)
{
    c_data_iterator<s_sound_tracker_datum> iterator;
    iterator.begin(g_sound_tracker_globals.sound_tracker_data);
    while (iterator.next())
    {
        s_sound_tracker_datum const * sound_tracker = iterator.get_datum();
        assert_tag_debug_untracked_jul_11_2011(214, sound_tracker->sound_definition_index!=NONE);

        if (tag_get_group_tag(sound_tracker->sound_definition_index) == SOUND_DEFINITION_TAG)
        {
            sound_definition * tracker_sound = static_cast<sound_definition *>(tag_get(SOUND_DEFINITION_TAG, sound_tracker->sound_definition_index));
            s_tag_resource * sound_facial_animation_resource = sound_definition_try_and_get_facial_animation_tag_resource(tracker_sound);

            if (sound_facial_animation_resource != NULL &&
                sound_facial_animation_resource->resource_handle != NONE &&
                sound_tracker->tracker != NULL &&
                sound_tracker->tracker->can_play_facial_animation_proc != NULL &&
                sound_tracker->tracker->can_play_facial_animation_proc(sound_tracker->identifier))
            {
                collector->add_resource(sound_facial_animation_resource);
            }
        }
    }
}

s_sound_tracker_datum * sound_tracker_get_mutable(long sound_tracker_index)
{
    assert_tag_debug_untracked_jul_11_2011(240, g_sound_tracker_globals.initialized);
    return DATUM_GET(g_sound_tracker_globals.sound_tracker_data, s_sound_tracker_datum, sound_tracker_index);
}

s_sound_tracker_datum * sound_tracker_try_to_get_mutable(long sound_tracker_index)
{
    assert_tag_debug_untracked_jul_11_2011(247, g_sound_tracker_globals.initialized);
    return static_cast<s_sound_tracker_datum *>(datum_try_and_get(g_sound_tracker_globals.sound_tracker_data, sound_tracker_index));
}

s_sound_tracker_datum const * sound_tracker_get(long sound_tracker_index)
{
    return DATUM_GET(g_sound_tracker_globals.sound_tracker_data, s_sound_tracker_datum const, sound_tracker_index);
}

s_sound_tracker_datum const * sound_tracker_try_to_get(long sound_tracker_index)
{
    assert_tag_debug_untracked_jul_11_2011(260, g_sound_tracker_globals.initialized);
    return static_cast<s_sound_tracker_datum const *>(datum_try_and_get(g_sound_tracker_globals.sound_tracker_data, sound_tracker_index));
}

bool sound_trackers_can_update(void)
{
    return g_sound_tracker_globals.initialized && !game_state_is_locked();
}

bool sound_tracker_track_sound(long sound_tracker_index, long sound_index, s_sound_source * source)
{
    bool still_tracking = true;
    s_sound_tracker_datum const * sound_tracker = sound_tracker_try_to_get(sound_tracker_index);

    if (sound_tracker != NULL && sound_tracker->tracker != NULL && sound_trackers_can_update())
    {
        still_tracking = sound_tracker->tracker->track_proc(sound_tracker->identifier, sound_index, sound_tracker->track_data, source);
    }

    return still_tracking;
}

bool sound_tracker_update_output(long sound_tracker_index, long sound_index, s_sound_output_parameters * output)
{
    bool updated = false;
    s_sound_tracker_datum const * sound_tracker = sound_tracker_try_to_get(sound_tracker_index);

    if (sound_tracker != NULL && sound_tracker->tracker != NULL && sound_tracker->tracker->update_output_proc != NULL)
    {
        updated = sound_tracker->tracker->update_output_proc(sound_tracker->identifier, sound_index, sound_tracker->track_data, output);
    }

    return updated;
}

void sound_tracker_notify_while_playing(long sound_tracker_index, long sound_index, long channel_index)
{
    s_sound_tracker_datum const * sound_tracker = sound_tracker_try_to_get(sound_tracker_index);

    if (sound_tracker != NULL && sound_tracker->tracker != NULL && sound_tracker->tracker->notify_channel_proc != NULL)
    {
        sound_tracker->tracker->notify_channel_proc(sound_tracker->identifier, sound_index, channel_index, sound_tracker->track_data);
    }
}

void sound_tracker_notify_playback_position(long sound_tracker_index, long sound_index, long sound_definition_index, s_sound_permutation const * permutation, float playback_position)
{
    vassert_tag_debug_untracked_jul_11_2011(376, get_current_thread_index() == _registered_thread_main, "You can only call this from the main thread.");

    if (sound_trackers_can_update())
    {
        s_sound_tracker_datum const * sound_tracker = sound_tracker_try_to_get(sound_tracker_index);

        if (sound_tracker != NULL && sound_tracker->tracker != NULL && sound_tracker->tracker->notify_proc != NULL)
        {
            sound_tracker->tracker->notify_proc(sound_tracker->identifier, sound_tracker->track_data, sound_index, sound_definition_index, permutation, playback_position);
        }
    }
}

void sound_tracker_notify_playback_position_queue(long sound_tracker_index, long sound_index, long sound_definition_index, s_sound_permutation const * permutation, float playback_position)
{
    s_sound_tracker_event * event = g_sound_queue_audio_to_main.try_to_allocate_event();
    if (event != NULL)
    {
        event->type = _sound_tracker_event_playback_position;
        event->sound_tracker_index = sound_tracker_index;
        event->playback.sound_index = sound_index;
        event->playback.sound_definition_index = sound_definition_index;
        event->playback.permutation = permutation;
        event->playback.position = playback_position;
        g_sound_queue_audio_to_main.queue_event(event);
    }
    else
    {
        halt_tag_debug_untracked_jul_11_2011(422, "sound: tracker message queue overflow!");
    }
}

void sound_tracker_notify_on_stop(long sound_tracker_index, e_sound_event_stop_reason reason)
{
    vassert_tag_debug_untracked_jul_11_2011(432, get_current_thread_index() == _registered_thread_main, "You can only call this from the main thread.");
    assert_tag_debug_untracked_jul_11_2011(434, sound_trackers_can_update());

    s_sound_tracker_datum * sound_tracker = sound_tracker_try_to_get_mutable(sound_tracker_index);
    if (sound_tracker != NULL)
    {
        sound_tracker->stop_reason = reason;
    }
}

void sound_tracker_notify_on_stop_queue(long sound_tracker_index, e_sound_event_stop_reason reason)
{
    if (get_current_thread_index() == _registered_thread_main)
    {
        sound_tracker_notify_on_stop(sound_tracker_index, reason);
    }
    else
    {
        s_sound_tracker_event * event = g_sound_queue_audio_to_main.try_to_allocate_event();
        if (event != NULL)
        {
            event->type = _sound_tracker_event_stop;
            event->sound_tracker_index = sound_tracker_index;
            event->stop_reason = reason;
            g_sound_queue_audio_to_main.queue_event(event);
        }
        else
        {
            halt_tag_debug_untracked_jul_11_2011(470, "sound: tracker message queue overflow!");
        }
    }
}

bool sound_tracker_was_stopped(long sound_tracker_index)
{
    s_sound_tracker_datum const * sound_tracker = sound_tracker_try_to_get(sound_tracker_index);
    return sound_tracker == NULL || sound_tracker->flags.test(_sound_tracker_explicitly_stopped_bit);
}

bool sound_tracker_was_explicitly_stopped(long sound_tracker_index)
{
    s_sound_tracker_datum const * sound_tracker = sound_tracker_try_to_get(sound_tracker_index);
    return sound_tracker != NULL && sound_tracker->flags.test(_sound_tracker_explicitly_stopped_bit);
}

long sound_tracker_new(long sound_definition_index, long identifier, s_sound_tracker const * tracker, c_basic_buffer<void const> tracker_data)
{
    assert_tag_debug_untracked_jul_11_2011(507, g_sound_tracker_globals.initialized);
    assert_tag_debug_untracked_jul_11_2011(508, tracker_data.size()<=MAXIMUM_SOUND_CALLBACK_DATA);
    vassert_tag_debug_untracked_jul_11_2011(510, get_current_thread_index() == _registered_thread_main, "You can only call this from the main thread.");

    long index = datum_new(g_sound_tracker_globals.sound_tracker_data);
    if (index != NONE)
    {
        s_sound_tracker_datum * sound_tracker = sound_tracker_get_mutable(index);
        sound_tracker->sound_definition_index = sound_definition_index;
        sound_tracker->identifier = identifier;
        sound_tracker->tracker = tracker;
        sound_tracker->flip_flop = g_sound_tracker_globals.flip_flop;
        sound_tracker->stop_reason = _sound_stopped_unknown;
        memcpy(sound_tracker->track_data, tracker_data.begin(), MIN(tracker_data.size(), MAXIMUM_SOUND_CALLBACK_DATA));

        s_sound_tracker_event * tracker_event = g_sound_queue_audio_to_main.try_to_allocate_event();
        if (tracker_event != NULL)
        {
            tracker_event->type = _sound_tracker_event_new;
            tracker_event->sound_tracker_index = index;
            g_sound_queue_audio_to_main.queue_event(tracker_event);
        }
        else
        {
            halt_tag_debug_untracked_jul_11_2011(538, "sound: tracker message queue overflow!");
            datum_delete(g_sound_tracker_globals.sound_tracker_data, index);
            index = NONE;
        }
    }

    return index;
}

void sound_tracker_stop(long sound_tracker_index)
{
    s_sound_tracker_datum * sound_tracker = sound_tracker_try_to_get_mutable(sound_tracker_index);
    assert_tag_debug_untracked_jul_11_2011(554, sound_trackers_can_update());

    if (sound_tracker != NULL)
    {
        if (sound_tracker->tracker != NULL && sound_tracker->tracker->on_scripted_stop_proc != NULL)
        {
            sound_tracker->tracker->on_scripted_stop_proc(sound_tracker->identifier, sound_tracker_index, NONE);
        }
        sound_tracker->flags.set(_sound_tracker_explicitly_stopped_bit, true);
    }
}

long sound_tracker_get_definition_index(long sound_tracker_index)
{
    vassert_tag_debug_untracked_jul_11_2011(573, get_current_thread_index() == _registered_thread_main, "You can only call this from the main thread.");

    s_sound_tracker_datum const * sound_tracker = sound_tracker_get(sound_tracker_index);
    return sound_tracker->sound_definition_index;
}

void sound_trackers_refresh_begin(void)
{
    vassert_tag_debug_untracked_jul_11_2011(583, get_current_thread_index() == _registered_thread_main, "You can only call this from the main thread.");

    if (g_sound_tracker_globals.initialized)
    {
        assert_tag_debug_untracked_jul_11_2011(587, !g_sound_tracker_globals.inside_update);
        g_sound_tracker_globals.inside_update = true;
        g_sound_tracker_globals.flip_flop = sound_manager_get_flip_flop();
        g_sound_tracker_globals.status_line_tracker.update();
    }
}

void sound_trackers_refresh_end(void)
{
    vassert_tag_debug_untracked_jul_11_2011(602, get_current_thread_index() == _registered_thread_main, "You can only call this from the main thread.");

    if (g_sound_tracker_globals.initialized)
    {
        assert_tag_debug_untracked_jul_11_2011(608, g_sound_tracker_globals.inside_update);
        g_sound_tracker_globals.inside_update = false;

        c_data_iterator<s_sound_tracker_datum> iterator;
        iterator.begin(g_sound_tracker_globals.sound_tracker_data);
        while (iterator.next())
        {
            s_sound_tracker_datum const * sound_tracker = iterator.get_datum();
            if (sound_tracker->flip_flop != g_sound_tracker_globals.flip_flop)
            {
                if (sound_tracker->tracker != NULL && sound_tracker->tracker->on_stop_proc != NULL)
                {
                    sound_tracker->tracker->on_stop_proc(sound_tracker->identifier, iterator.get_index(), NONE, sound_tracker->stop_reason);
                }
                datum_delete(g_sound_tracker_globals.sound_tracker_data, iterator.get_index());
            }
        }
    }
}

void sound_tracker_touch(long sound_tracker_index)
{
    vassert_tag_debug_untracked_jul_11_2011(645, get_current_thread_index() == _registered_thread_main, "You can only call this from the main thread.");
    assert_tag_debug_untracked_jul_11_2011(646, sound_trackers_can_update());
    assert_tag_debug_untracked_jul_11_2011(647, g_sound_tracker_globals.inside_update);

    s_sound_tracker_datum * sound_tracker = sound_tracker_get_mutable(sound_tracker_index);
    if (sound_tracker != NULL)
    {
        sound_tracker->flip_flop = g_sound_tracker_globals.flip_flop;
    }
}

void sound_tracker_touch_queue(long sound_tracker_index)
{
    s_sound_tracker_event * event = g_sound_queue_audio_to_main.try_to_allocate_event();
    if (event != NULL)
    {
        event->type = _sound_tracker_event_touch;
        event->sound_tracker_index = sound_tracker_index;
        g_sound_queue_audio_to_main.queue_event(event);
    }
    else
    {
        halt_tag_debug_untracked_jul_11_2011(677, "sound: tracker message queue overflow!");
    }
}

void sound_manager_dispatch_audio_to_main(void)
{
    s_sound_tracker_event * event = g_sound_queue_audio_to_main.acquire_event_chain(_event_queue_chain_order_lifo);
    long event_count = 0;

    while (event != NULL)
    {
        switch (event->type)
        {
        case _sound_tracker_event_new:
        case _sound_tracker_event_touch:
            sound_tracker_touch(event->sound_tracker_index);
            break;
        case _sound_tracker_event_stop:
            sound_tracker_notify_on_stop(event->sound_tracker_index, event->stop_reason);
            break;
        case _sound_tracker_event_playback_position:
            sound_tracker_notify_playback_position(event->sound_tracker_index, event->playback.sound_index, event->playback.sound_definition_index, event->playback.permutation, event->playback.position);
            break;
        default:
            halt_tag_debug_untracked_jul_11_2011(712, "sound: Invalid message type");
            break;
        }

        event = g_sound_queue_audio_to_main.release_chain_top_event(event);
        event_count++;
    }

    g_sound_tracker_globals.queue_high_water_mark = int_max<long>(event_count, g_sound_tracker_globals.queue_high_water_mark);
}

/* ---------- private code */
