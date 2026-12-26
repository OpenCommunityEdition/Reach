/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\user_interface_sound.cpp"

#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\interface\cui\cui_input_event.h"
#include "omaha\interface\user_interface.h"
#include "omaha\interface\user_interface_sound.h"
#include "omaha\interface\user_interface_widget_group.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void user_interface_play_sound(long sound_tag_index)
{
    if (sound_tag_index != NONE)
    {
        unspatialized_untracked_impulse_sound_new(sound_tag_index, 1.0f);
        generate_event(_event_message, "ui:sound: playing sound '%s'", tag_get_name(sound_tag_index));
    }
}

bool user_interface_play_sound(e_user_interface_sound sound, long override_sounds_tag_index)
{
    bool played = false;
    if (VALID_INDEX(sound, k_user_interface_sound_count))
    {
        s_user_interface_sounds const * sounds = 0;
        if (override_sounds_tag_index != NONE)
        {
            sounds = static_cast<s_user_interface_sounds const *>(tag_get(k_user_interface_sounds_definition_tag, override_sounds_tag_index));
        }
        if (sounds == 0)
        {
            s_user_interface_shared_globals const * ui_globals = user_interface_shared_tag_globals_try_and_get();
            if (ui_globals != 0)
            {
                sounds = static_cast<s_user_interface_sounds const *>(tag_get(k_user_interface_sounds_definition_tag, ui_globals->default_sounds.index));
            }
        }
        if (sounds != 0)
        {
            long sound_tag_index = sounds->sounds[sound].index;
            if (sound_tag_index != NONE)
            {
                unspatialized_untracked_impulse_sound_new(sound_tag_index, 1.0f);
                generate_event(_event_message, "ui:sound: playing sound '%s'", tag_get_name(sound_tag_index));
                played = true;
            }
        }
    }
    return played;
}

bool user_interface_play_input_event_sound(s_event_record const * event_record, long override_sounds_tag_index)
{
    assert_tag_debug_untracked_jul_11_2011(72, event_record);
    e_cui_input_event_id input_event_id = cui_input_event_get_id(event_record);
    bool played = false;
    // Only navigation and button events map directly to UI sounds.
    if (VALID_INDEX(input_event_id, _cui_input_event_id_magnitude))
    {
        e_user_interface_sound sound = static_cast<e_user_interface_sound>(input_event_id);
        played = user_interface_play_sound(sound, override_sounds_tag_index);
    }
    return played;
}

bool user_interface_play_input_event_sound(c_cui_input_event const * input_event, long override_sounds_tag_index)
{
    assert_tag_debug_untracked_jul_11_2011(91, input_event);
    return user_interface_play_input_event_sound(input_event->get_event_record(), override_sounds_tag_index);
}

s_event_record const * c_cui_input_event::get_event_record(void) const
{
    return &m_event_record;
}

bool user_interface_play_input_event_sound(e_event_type event_type, e_controller_component component, long override_sounds_tag_index)
{
    s_event_record event_record;
    event_record.type = event_type;
    event_record.controller = k_no_controller;
    event_record.component = component;
    event_record.event_value = 0;
    return user_interface_play_input_event_sound(&event_record, override_sounds_tag_index);
}

long user_interface_play_looping_sound(long sound_tag_index)
{
    long looping_sound_index = unattached_looping_sound_start(sound_tag_index, NONE, 1.0f);
    return looping_sound_index;
}

void user_interface_stop_looping_sound(long looping_sound_index)
{
    unattached_looping_sound_stop(looping_sound_index);
}
