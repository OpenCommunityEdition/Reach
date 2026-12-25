#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\sound\\game_sound_dispatch.cpp"

/* ---------- headers */

#include "omaha\sound\game_sound_dispatch.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\math\random_math.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\sound\game_sound.h"
#include "omaha\sound\sound_combiner_definition.h"
#include "omaha\sound\sound_effect_manager.h"
#include "omaha\sound\sound_manager.h"
#include "omaha\sound\sound_tracker_manager.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_maximum_sound_impulse_events = 128,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

t_event_queue<s_sound_impulse_event, k_maximum_sound_impulse_events> g_sound_impulse_queue;

/* ---------- public code */

bool game_sound_dispatch_try_to_create_tracker(long definition_index, s_sound_impulse_definition const * definition, long * out_deterministic_tracker_index)
{
    assert_tag_debug_untracked_jul_11_2011(27, out_deterministic_tracker_index);

    bool success = false;
    bool has_tracking = TEST_BIT(definition->valid_flags, _sound_impulse_tracking_valid_bit) != 0;
    bool use_playback_designator = TEST_BIT(definition->valid_flags, _sound_impulse_playback_designator_valid_bit) != 0;
    bool tracker_forced = TEST_BIT(definition->valid_flags, _sound_impulse_force_tracker_bit) != 0;
    bool tracking_needed = has_tracking || use_playback_designator || tracker_forced;

    if (tracking_needed)
    {
        bool use_source_identifier = TEST_BIT(definition->valid_flags, _sound_impulse_identifier_valid_bit) != 0;

        *out_deterministic_tracker_index = sound_tracker_new(
            definition_index,
            use_source_identifier ? definition->source_identifier : NONE,
            has_tracking ? definition->sound_tracker : NULL,
            has_tracking ? c_basic_buffer<void const>(definition->track_data, definition->track_data_size) : c_basic_buffer<void const>());
        success = *out_deterministic_tracker_index != NONE;
    }
    else
    {
        *out_deterministic_tracker_index = NONE;
        success = true;
    }

    return success;
}

bool game_sound_dispatch_start_sound_combiner(long definition_index, long tracker_index, s_sound_impulse_definition * definition)
{
    bool sound_was_started = false;

    if (definition_index != NONE)
    {
        s_sound_combiner_definition const * combiner = sound_combiner_definition_get(definition_index);

        for (long entry_index = 0; entry_index < combiner->entries.count; entry_index++)
        {
            s_sound_combiner_definition_entry const * definition_entry = sound_combiner_definition_get_entry(combiner, entry_index);

            if (definition_entry->sound.index != NONE)
            {
                definition->delay_seconds = _real_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 91, definition_entry->delay_lower_bound, definition_entry->delay_upper_bound);
                SET_FLAG(definition->valid_flags, _sound_impulse_delay_valid_bit, true);

                long new_impulse_index = sound_impulse_new(definition_entry->sound.index, tracker_index, definition, NULL);
                if (new_impulse_index != NONE)
                {
                    sound_was_started = true;
                }
            }
        }
    }

    return sound_was_started;
}

s_sound_combiner_definition_entry const * sound_combiner_definition_get_entry(s_sound_combiner_definition const * definition, long entry_index)
{
    return static_cast<s_sound_combiner_definition_entry const *>(tag_block_get_element_with_size(&definition->entries, entry_index, sizeof(s_sound_combiner_definition_entry)));
}

long game_sound_dispatch_create_impulse_internal(long definition_index, long tracker_index, s_sound_impulse_definition const * definition)
{
    return NONE;
}

long game_sound_dispatch_create_impulse(s_sound_impulse_event * impulse_event)
{
    assert_tag_debug_untracked_jul_11_2011(173, impulse_event);

    long deterministic_tracker_index = NONE;
    if (game_sound_dispatch_try_to_create_tracker(impulse_event->definition_index, &impulse_event->definition, &deterministic_tracker_index))
    {
        impulse_event->deterministic_tracker_index = deterministic_tracker_index;
        g_sound_impulse_queue.queue_event(impulse_event);
    }
    else
    {
        g_sound_impulse_queue.release_chain_top_event(impulse_event);
    }

    return deterministic_tracker_index;
}

void game_sound_dispatch_initialize_impulse_events(void)
{
    g_sound_impulse_queue.initialize();
}

void game_sound_dispatch_reset_impulse_events(void)
{
    g_sound_impulse_queue.reset();
}

s_sound_impulse_event * game_sound_dispatch_allocate_impulse_event(void)
{
    return g_sound_impulse_queue.try_to_allocate_event();
}

void game_sound_dispatch_queued_impulses(void)
{
    s_sound_impulse_event * impulse_event = g_sound_impulse_queue.acquire_event_chain(_event_queue_chain_order_lifo);

    while (impulse_event != NULL)
    {
        long playback_designator = TEST_BIT(impulse_event->definition.valid_flags, _sound_impulse_playback_designator_valid_bit) ? impulse_event->definition.playback_designator : NONE;
        bool impulse_started;

        if (playback_designator != NONE && impulse_event->deterministic_tracker_index != NONE)
        {
            impulse_event->sound_effect_index = sound_effect_manager_create_from_tracker(impulse_event->definition_index, impulse_event->deterministic_tracker_index, playback_designator, &impulse_event->definition);
        }
        else
        {
            impulse_event->sound_effect_index = NONE;
        }

        if (tag_get_group_tag(impulse_event->definition_index) == SOUND_COMBINER_GROUP_TAG)
        {
            impulse_started = game_sound_dispatch_start_sound_combiner(impulse_event->definition_index, impulse_event->deterministic_tracker_index, &impulse_event->definition);
        }
        else
        {
            impulse_started = NONE != sound_impulse_new(impulse_event->definition_index, impulse_event->deterministic_tracker_index, &impulse_event->definition, NULL);
        }

        if (!impulse_started && impulse_event->sound_effect_index != NONE)
        {
            sound_effect_delete_on_dispatch_failure(impulse_event->sound_effect_index);
        }

        impulse_event = g_sound_impulse_queue.release_chain_top_event(impulse_event);
    }
}

long game_sound_dispatch_get_definition_index(long tracker_index)
{
    return sound_tracker_get_definition_index(tracker_index);
}

void game_sound_dispatch_stop_impulse(long tracker_index)
{
    if (tracker_index != NONE)
    {
        sound_tracker_stop(tracker_index);
    }
}

/* ---------- private code */
