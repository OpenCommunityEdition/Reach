/* ---------- headers */

#include "omaha\networking\online\voice.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_player_voice_settings const k_dummy_player_voice_settings = { 0, 0, 0 };

/* ---------- public code */

s_player_voice_settings const * voice_get_controller_settings(e_controller_index controller_index)
{
    return &k_dummy_player_voice_settings;
}

/* ---------- private code */
