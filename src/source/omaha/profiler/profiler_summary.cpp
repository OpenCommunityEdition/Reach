/* ---------- headers */

#include "omaha\profiler\profiler_summary.h"
#include "foundation\baselib\errors\output\output_globals.h"

/* ---------- globals */

char const * const profile_dump_directory = "profiling";
char const * k_profile_summary_names[k_profile_summary_mode_count] =
{
    "all",
    "objects",
    "object memory",
    "graphics",
    "occlusion",
    "effects",
    "ai",
    "game-state",
    "environment artist"
};

e_profile_summary_objects_mode profile_summary_objects_profile_mode = _profile_summary_objects_all;
bool profile_summary_effects_enabled = true;
bool profile_summary_ai_enabled = true;
bool profile_summary_enabled;
bool profile_summary_graphics_enabled;
bool profile_summary_occlusion_enabled;
bool profile_summary_environment_artist_enabled;
e_profile_summary_modes g_profile_summary_mode;

/* ---------- public code */

void profile_summary_cycle(void)
{
    if (!profile_summary_enabled)
    {
        profile_summary_enabled = true;
        g_profile_summary_mode = _profile_summary_all;
    }
    else
    {
        g_profile_summary_mode = static_cast<e_profile_summary_modes>(g_profile_summary_mode + 1);
    }

    switch (g_profile_summary_mode)
    {
    case _profile_summary_all:
        profile_summary_environment_artist_enabled = false;
        profile_summary_objects_profile_mode = _profile_summary_objects_all;
        profile_summary_graphics_enabled = true;
        profile_summary_occlusion_enabled = true;
        profile_summary_effects_enabled = true;
        profile_summary_ai_enabled = true;
        break;

    case _profile_summary_objects:
        profile_summary_environment_artist_enabled = false;
        profile_summary_objects_profile_mode = _profile_summary_objects_all;
        profile_summary_graphics_enabled = false;
        profile_summary_occlusion_enabled = false;
        profile_summary_effects_enabled = false;
        profile_summary_ai_enabled = false;
        break;

    case _profile_summary_object_memory:
        profile_summary_environment_artist_enabled = false;
        profile_summary_objects_profile_mode = _profile_summary_objects_memory;
        profile_summary_graphics_enabled = false;
        profile_summary_occlusion_enabled = false;
        profile_summary_effects_enabled = false;
        profile_summary_ai_enabled = false;
        break;

    case _profile_summary_graphics:
        profile_summary_environment_artist_enabled = false;
        profile_summary_objects_profile_mode = _profile_summary_objects_disabled;
        profile_summary_graphics_enabled = true;
        profile_summary_occlusion_enabled = false;
        profile_summary_effects_enabled = false;
        profile_summary_ai_enabled = false;
        break;

    case _profile_summary_occlusion:
        profile_summary_environment_artist_enabled = false;
        profile_summary_objects_profile_mode = _profile_summary_objects_disabled;
        profile_summary_graphics_enabled = false;
        profile_summary_occlusion_enabled = true;
        profile_summary_effects_enabled = false;
        profile_summary_ai_enabled = false;
        break;

    case _profile_summary_effects:
        profile_summary_environment_artist_enabled = false;
        profile_summary_objects_profile_mode = _profile_summary_objects_memory;
        profile_summary_graphics_enabled = false;
        profile_summary_occlusion_enabled = false;
        profile_summary_effects_enabled = true;
        profile_summary_ai_enabled = false;
        break;

    case _profile_summary_ai:
        profile_summary_environment_artist_enabled = false;
        profile_summary_objects_profile_mode = _profile_summary_objects_memory;
        profile_summary_graphics_enabled = false;
        profile_summary_occlusion_enabled = false;
        profile_summary_effects_enabled = false;
        profile_summary_ai_enabled = true;
        break;

    case _profile_summary_game_state:
        profile_summary_environment_artist_enabled = false;
        profile_summary_objects_profile_mode = _profile_summary_objects_memory;
        profile_summary_graphics_enabled = false;
        profile_summary_occlusion_enabled = false;
        profile_summary_effects_enabled = false;
        profile_summary_ai_enabled = true;
        break;

    case _profile_summary_environment_artist:
        profile_summary_environment_artist_enabled = true;
        profile_summary_objects_profile_mode = _profile_summary_objects_memory;
        profile_summary_graphics_enabled = false;
        profile_summary_occlusion_enabled = false;
        profile_summary_effects_enabled = false;
        profile_summary_ai_enabled = false;
        break;

    default:
        profile_summary_enabled = false;
        break;
    }

    output_message("summary: %s", profile_summary_enabled ? k_profile_summary_names[g_profile_summary_mode] : "disabled");
}
