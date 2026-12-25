#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\sound\\sound_dsound_pc.cpp"

/* ---------- headers */

#include "omaha\sound\sound_dsound_pc.h"

#include "omaha\sound\game_sound.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool platform_sound_valid_sound_definition_pc(sound_definition const * definition)
{
    return definition->get_compression() == _sound_compression_none_be ||
        definition->get_compression() == _sound_compression_xbox_adpcm;
}

bool platform_sound_should_reimport_sound_definition_pc(sound_definition const * definition)
{
    return false;
}

/* ---------- private code */
