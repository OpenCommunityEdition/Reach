#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\sound\\sound_preferences.cpp"

/* ---------- headers */

#include "omaha\sound\sound_preferences.h"

#include "omaha\math\real_math.h"
#include "omaha\sound\game_sound.h"
#include "omaha\sound\game_sound_definitions.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- private variables */

static float const oo_speed_of_sound = (1.0f / k_speed_of_sound) * 1000.0f;

static s_sound_preferences default_sound_preferences =
{
    { 42, 42, 21, 14, 0 },
    { 36, 36, 18, 12, 0 },
    128,
    k_speed_of_sound,
};

/* ---------- public code */

void read_sound_preferences(s_sound_preferences const ** preferences)
{
    *preferences = &default_sound_preferences;
}

void write_sound_preferences(void)
{
}

/* ---------- private code */
