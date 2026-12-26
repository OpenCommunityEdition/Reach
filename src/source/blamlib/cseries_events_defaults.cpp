/* ---------- headers */

#include "blamlib\cseries_events_defaults.h"

#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\math\integer_math.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\transport\transport_security.h"

#include <stddef.h>

/* ---------- constants */

static e_event_level const k_default_event_level = _event_warning;

/* ---------- definitions */

template<typename T>
T int_max(T const & a, T const & b)
{
    return a > b ? a : b;
}

/* ---------- globals */

s_event_category_default_configuration const k_event_category_default_configurations[] =
{
    { "lifecycle:", k_event_level_none, { 1.0f, 1.0f, 1.0f }, _event_message, NULL, NULL, _event_message },
    { "crash:", _event_message, { 1.0f, 0.1f, 0.1f }, _event_message, NULL, NULL, _event_message },
    { "animation:", k_event_level_none, { 1.0f, 1.0f, 0.0f }, k_event_level_none, "animation_debug.txt", NULL, k_event_level_none },
    { "ai:", k_event_level_none, { 1.0f, 0.63f, 0.48f }, k_event_level_none, "ai_debug.txt", NULL, k_event_level_none },
    { "shaders:", k_event_level_none, { 0.0f, 0.0f, 1.0f }, k_event_level_none, "shaders_debug.txt", NULL, int_max(_event_critical, k_default_event_level) },
    { "render:", k_event_level_none, { 0.0f, 0.0f, 1.0f }, k_event_level_none, "shaders_debug.txt", NULL, k_event_level_none },
    { "geometry:", k_event_level_none, { 0.0f, 0.0f, 0.8f }, k_event_level_none, "geometry_debug.txt", NULL, k_event_level_none },
    { "environment:", k_event_level_none, { 0.0f, 0.0f, 0.6f }, k_event_level_none, "environment_debug.txt", NULL, k_event_level_none },
    { "objects:", k_event_level_none, { 0.4f, 0.1f, 0.4f }, k_event_level_none, "objects_debug.txt", NULL, k_event_level_none },
    { "networking:", k_event_level_none, { 1.0f, 0.4f, 0.7f }, _event_message, "networking_debug.txt", reinterpret_cast<unsigned long>(build_networking_buffer_for_log), _event_message },
    { "xoverlapped:", k_event_level_none, { 1.0f, 0.4f, 0.7f }, _event_message, NULL, NULL, _event_message },
    { "networking:leaderboards:", k_event_level_none, { 1.0f, 0.4f, 0.7f }, _event_message, "leaderboard_debug.txt", NULL, _event_message },
    { "networking:stream_manager:", k_event_level_none, { 1.0f, 0.4f, 0.7f }, _event_message, "stream_manager_debug.txt", NULL, _event_message },
    { "networking:spawning:", k_event_level_none, { 1.0f, 0.4f, 0.7f }, _event_message, NULL, reinterpret_cast<unsigned long>(build_networking_buffer_for_log), k_event_level_none },
    { "networking:camera:", k_event_level_none, { 1.0f, 0.4f, 0.7f }, _event_message, NULL, reinterpret_cast<unsigned long>(build_networking_buffer_for_log), k_event_level_none },
    { "networking:bandwidth:", k_event_level_none, { 1.0f, 0.4f, 0.7f }, _event_message, "bandwidth_debug.txt", NULL, _event_message },
    { "datamine:", _event_warning, { 1.0f, 0.4f, 0.7f }, _event_message, NULL, reinterpret_cast<unsigned long>(build_networking_buffer_for_log), _event_message },
    { "switching:", _event_warning, { 1.0f, 0.7f, 0.4f }, _event_message, NULL, NULL, _event_message },
    { "tags:", _event_error, { 1.0f, 0.0f, 1.0f }, _event_warning, "tag_debug.txt", NULL, k_event_level_none },
    { "ui:", k_event_level_none, { 1.0f, 0.5f, 0.0f }, k_event_level_none, "ui_debug.txt", NULL, k_event_level_none },
    { "ui:window_manager:", k_event_level_none, { 1.0f, 0.5f, 0.0f }, _event_message, NULL, NULL, _event_message },
    { "ui:memory_peak:", k_event_level_none, { 1.0f, 0.5f, 0.0f }, _event_message, NULL, NULL, _event_message },
    { "ui:alert:", k_event_level_none, { 1.0f, 0.5f, 0.0f }, _event_message, NULL, NULL, _event_message },
    { "ui:dialog:", k_event_level_none, { 1.0f, 0.5f, 0.0f }, _event_message, NULL, NULL, _event_message },
    { "ui:custom_bitmaps:", k_event_level_none, { 1.0f, 0.5f, 0.0f }, _event_message, NULL, NULL, _event_message },
    { "ui:profile:campaign:", k_event_level_none, { 1.0f, 0.5f, 0.0f }, _event_message, NULL, NULL, _event_message },
    { "campaign:", k_event_level_none, { 1.0f, 0.5f, 0.0f }, _event_message, NULL, NULL, _event_message },
    { "sound:", k_event_level_none, { 0.7f, 0.7f, 0.7f }, _event_warning, "sound_debug.txt", NULL, k_event_level_none },
    { "multiplayer:", k_event_level_none, { 0.8f, 0.1f, 0.6f }, k_event_level_none, "multiplayer_debug.txt", NULL, k_event_level_none },
    { "effects:", _event_warning, { 0.0f, 0.0f, 0.8f }, k_event_level_none, "effects_debug.txt", NULL, _event_error },
    { "animation_audio_content:", k_event_level_none, { 0.7f, 0.7f, 0.5f }, k_event_level_none, "animation_audio_content_debug.txt", NULL, k_event_level_none },
    { "environment_materials:", k_event_level_none, { 0.0f, 0.0f, 0.6f }, k_event_level_none, "environment_materials_debug.txt", NULL, k_event_level_none },
    { "object_materials:", k_event_level_none, { 0.4f, 0.1f, 0.4f }, k_event_level_none, "object_materials_debug.txt", NULL, k_event_level_none },
    { "design:", k_event_level_none, { 1.0f, 0.63f, 0.48f }, k_event_level_none, "design_debug.txt", NULL, k_event_level_none },
    { "localization:", k_event_level_none, { 0.0f, 0.0f, 0.0f }, k_event_level_none, "localization_debug.txt", NULL, k_event_level_none },
    { "hs:", _event_warning, { 0.5f, 0.8f, 0.3f }, _event_message, "hs_log.txt", NULL, k_event_level_none },
    { "tags:xsync:", k_event_level_none, { 1.0f, 1.0f, 0.0f }, _event_message, NULL, NULL, k_event_level_none },
    { "tags:cache_builder:", k_event_level_none, { 1.0f, 0.4f, 0.7f }, _event_message, NULL, NULL, k_event_level_none },
    { "system:", _event_warning, { 1.0f, 1.0f, 1.0f }, _event_message, "system_log.txt", NULL, k_event_level_none },
    { "memory:", _event_warning, { 1.0f, 1.0f, 1.0f }, k_event_level_none, "system_log.txt", NULL, _event_warning },
    { "cache:", k_event_level_none, { 1.0f, 0.4f, 0.7f }, _event_message, NULL, NULL, k_event_level_none },
    { "debugger:", k_event_level_none, { 1.0f, 1.0f, 1.0f }, _event_message, NULL, NULL, k_event_level_none },
    { "player_rewards:", _event_error, { 1.0f, 1.0f, 1.0f }, _event_message, "player_rewards_debug.txt", NULL, k_event_level_none },
    { "player_rewards:incident:", _event_error, { 1.0f, 1.0f, 1.0f }, _event_message, "incident_debug.txt", NULL, k_event_level_none },
    { "lightmapper:", _event_message, { 1.0f, 1.0f, 1.0f }, _event_message, NULL, NULL, k_event_level_none },
    { "tool:", _event_message, { 1.0f, 1.0f, 1.0f }, _event_message, NULL, NULL, k_event_level_none },
    { "inspection:", _event_message, { 1.0f, 1.0f, 1.0f }, _event_message, NULL, NULL, k_event_level_none },
    { "cheats:", _event_warning, { 1.0f, 1.0f, 1.0f }, _event_message, NULL, NULL, k_event_level_none },
    { "automation:", _event_message, { 1.0f, 1.0f, 1.0f }, k_event_level_none, NULL, NULL, k_event_level_none },
    { "challenges:", _event_error, { 1.0f, 1.0f, 1.0f }, _event_message, "challenges_debug.txt", NULL, k_event_level_none },
    { "content:", _event_error, { 1.0f, 1.0f, 1.0f }, _event_message, NULL, NULL, _event_warning },
    { "game:grief:", _event_error, { 1.0f, 1.0f, 1.0f }, _event_message, "griefing_debug.txt", NULL, k_event_level_none },
    { "render:command_buffer:", _event_message, { 1.0f, 1.0f, 1.0f }, _event_message, "command_buffer_debug.txt", NULL, _event_message },
    { "animation:import:frame_event:", _event_message, { 1.0f, 1.0f, 1.0f }, _event_message, "frame_event_debug.txt", NULL, _event_message },
    { "render:shield_instrumentation:", _event_message, { 1.0f, 1.0f, 1.0f }, _event_message, "render_shield_debug.txt", NULL, _event_message },
    { "log_and_datamine:", _event_critical, { 1.0f, 1.0f, 1.0f }, _event_message, NULL, NULL, _event_message },
};

long const k_event_category_default_configuration_count = NUMBEROF(k_event_category_default_configurations);

/* ---------- public code */

void build_networking_buffer_for_log(char * buffer, long buffer_size)
{
    csnzprintf(buffer, buffer_size, "networking info");
    for (long session_index = 0; session_index < 4; session_index++)
    {
        s_transport_secure_identifier session_id;
        char time_buffer[256];
        unsigned long session_time = 0;
        if (network_session_time_get_id_and_time(session_index, &session_id, &session_time))
        {
            long milliseconds = session_time;
            long session_seconds = milliseconds / 1000;
            long minutes = session_seconds / 60;
            long elapsed_hours = minutes / 60;
            milliseconds %= 1000;
            session_seconds %= 60;
            minutes %= 60;
            csnzprintf(time_buffer, sizeof(time_buffer), "%02d:%02d:%02d.%03d%s", elapsed_hours, minutes, session_seconds, milliseconds, session_index == 3 ? "" : " ");
        }
        else
        {
            csnzprintf(time_buffer, sizeof(time_buffer), "            %s", session_index == 3 ? "" : " ");
        }
        csstrnzcat(buffer, time_buffer, buffer_size);
    }
}
