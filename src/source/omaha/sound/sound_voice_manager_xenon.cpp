/* ---------- headers */

#include "omaha\sound\sound_voice_manager_xenon.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "omaha\math\real_math.h"
#include "omaha\sound\game_sound.h"
#include "omaha\sound\game_sound_definitions.h"
#include "omaha\sound\sound_manager.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\sound\\sound_voice_manager_xenon.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- private variables */

static float const oo_speed_of_sound = (1.0f / k_speed_of_sound) * 1000.0f;

/* ---------- public code */

bool sound_voice_manager_initialize(s_sound_preferences const * preferences)
{
    bool success = true;
    return success;
}

void sound_voice_manager_initialize_for_new_structure_bsp(void)
{
}

void sound_voice_manager_dispose_from_old_map(void)
{
}

void sound_voice_manager_dispose(void)
{
}

long sound_voice_manager_find_or_create_voice(sound_datum const * sound, short hardware_voice_index)
{
    bool voice_allocated = sound_manager_allocate_hardware_voice_explicit(hardware_voice_index);
    assert_tag_debug_untracked_jul_11_2011(42, voice_allocated);
    return hardware_voice_index;
}

short sound_voice_manager_get_hardware_voice(long voice_index)
{
    return static_cast<short>(voice_index);
}

short sound_voice_manager_get_player_spatial_voice(long player_index)
{
    return static_cast<short>(player_index + k_first_player_spatial_hardware_voice_index);
}

bool sound_voice_manager_update_voice(long voice_index, sound_datum const * sound, bool * out_first_time)
{
    assert_tag_debug_untracked_jul_11_2011(65, out_first_time);
    bool success = true;
    *out_first_time = true;
    return success;
}

void sound_voice_manager_release_voice(long voice_index)
{
    if (voice_index != NONE)
    {
        sound_manager_free_hardware_voice(static_cast<short>(voice_index));
    }
}

long sound_voice_manager_get_actual_count(void)
{
    return NONE;
}

/* ---------- private code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
