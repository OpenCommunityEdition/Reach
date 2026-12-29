/* ---------- headers */

#include "blamlib\profiler_export.h"

#include "core\corelib\config\version.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\data_mining\data_mine_usability.h"
#include "omaha\game\game_engine_events.h"
#include "omaha\game\player_mapping.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\tools\network_debug_dump.h"
#include "omaha\networking\tools\telnet_console.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void profiler_export_io_initialize(void);
extern void profiler_export_io_update(void);
extern void profiler_export_io_message(char const * format, ...);
extern void rasterizer_export_published_time_stats(void);
extern long saved_film_manager_get_current_tick_estimate(void);
extern bool saved_film_manager_get_current_film_name(c_static_string<256> * out_name);
extern float profiler_get_pulse_rate(e_profiler_pulse_types pulse_type);
extern float profiler_get_average_pulse_rate(e_profiler_pulse_types pulse_type);
extern char const * profiler_get_budget_name(long budget_index);
extern s_profiler_map_data const * profiler_get_map_data(void);
extern char const * get_game_difficulty_name(short difficulty);
extern char const * get_game_engine_name(short game_engine_index);

/* ---------- globals */

/* ---------- public code */

void profiler_export_initialize(void)
{
}

void profiler_export_dispose(void)
{
}

void profiler_export_update(void)
{
    profiler_export_io_update();
}

void profiler_export_dump_recent_history(void)
{
}

void profiler_export_telnet_pulse_stats(void)
{
    char buffer[256];
    csnzprintf(
        buffer,
        sizeof(buffer),
        "PULSE: %s, %2.02fups, %2.02ftps, %2.02frps, %2.02ffps",
        data_mine_usability_get_mission_segment(),
        profiler_get_pulse_rate(k_profiler_pulse_update_thread),
        profiler_get_pulse_rate(k_profiler_pulse_game_update),
        profiler_get_pulse_rate(k_profiler_pulse_render_thread),
        profiler_get_pulse_rate(k_profiler_pulse_game_render));
    telnet_console_print(buffer);
}

void profiler_export_debug_pulse_stats(void)
{
    s_profiler_map_data const * map_data = profiler_get_map_data();
    profiler_export_io_message(
        "plse, %d, %s, %s, %2.02f, %2.02f, %2.02f, %2.02f",
        saved_film_manager_get_current_tick_estimate(),
        map_data->game_info.m_map_name,
        map_data->section_name.get_string(),
        profiler_get_pulse_rate(k_profiler_pulse_update_thread),
        profiler_get_pulse_rate(k_profiler_pulse_game_update),
        profiler_get_pulse_rate(k_profiler_pulse_render_thread),
        profiler_get_pulse_rate(k_profiler_pulse_game_render));
}

void profiler_export_debug_input_lag_stats(void)
{
    rasterizer_export_published_time_stats();
}

void profiler_export_performance_summary_data(s_profiler_performance_summary_data const * data)
{
    char buffer[0x2000];
    buffer[0] = 0;
    data->append(buffer, sizeof(buffer));
    profiler_export_io_message(
        "f10m, %d, %s",
        saved_film_manager_get_current_tick_estimate(),
        buffer);
}

void s_profiler_performance_summary_data::append(char * buffer, long buffer_size) const
{
    objects.append(buffer, buffer_size);
    effects.append(buffer, buffer_size);
    decals.append(buffer, buffer_size);
    ai.append(buffer, buffer_size);
    collision.append(buffer, buffer_size);
    visibility.append(buffer, buffer_size);
    environment_artist.append(buffer, buffer_size);
}

void s_profiler_summary_object_data::append(char * buffer, long buffer_size) const
{
    csnzappendf(
        buffer,
        buffer_size,
        "objects, %f, %f, %d, %d, %f, %d, %d, %f, ",
        field_0,
        field_4,
        field_8,
        field_C,
        field_10,
        field_14,
        field_18,
        field_1C);
    counts_0.append(buffer, buffer_size);
    counts_1.append(buffer, buffer_size);
    counts_2.append(buffer, buffer_size);
    counts_3.append(buffer, buffer_size);
    counts_4.append(buffer, buffer_size);
    havok.append(buffer, buffer_size);
}

void s_profiler_summary_object_data::s_object_counts_per_state::append(char * buffer, long buffer_size) const
{
    csnzappendf(
        buffer,
        buffer_size,
        "%d, %d, %d, %d, ",
        field_0,
        field_4,
        field_8,
        field_C);
}

void s_profiler_summary_object_data::s_havok_data::append(char * buffer, long buffer_size) const
{
    csnzappendf(
        buffer,
        buffer_size,
        "%d, %d, %d, %d, %d, %d, ",
        field_0,
        field_4,
        field_8,
        field_C,
        field_10,
        field_14);
}

void s_profiler_summary_effect_data::append(char * buffer, long buffer_size) const
{
    csnzappendf(buffer, buffer_size, "effects, ");
    effects_information_append(&effects, buffer, buffer_size);
    particle_information_append(&particles, buffer, buffer_size);
    beam_information_append(&beams, buffer, buffer_size);
    contrail_information_append(&contrails, buffer, buffer_size);
    light_volume_information_append(&light_volumes, buffer, buffer_size);
    for (long priority_index = 0; priority_index < 3; priority_index++)
    {
        effects_information_by_priority_append(&effects_by_priority[priority_index], buffer, buffer_size);
        particle_information_by_priority_append(&particles_by_priority[priority_index], buffer, buffer_size);
        beam_information_by_priority_append(&beams_by_priority[priority_index], buffer, buffer_size);
        contrail_information_by_priority_append(&contrails_by_priority[priority_index], buffer, buffer_size);
        light_volume_information_by_priority_append(&light_volumes_by_priority[priority_index], buffer, buffer_size);
    }
}

void s_profiler_summary_effect_data::effects_information_append(effects_information const * info, char * buffer, long buffer_size) const
{
    csnzappendf(
        buffer,
        buffer_size,
        "%d, %d, %d, %d, %d, %d, ",
        info->field_0,
        info->field_2,
        info->field_4,
        info->field_6,
        info->field_8,
        info->field_A);
}

void s_profiler_summary_effect_data::effects_information_by_priority_append(effects_information const * info, char * buffer, long buffer_size) const
{
    csnzappendf(buffer, buffer_size, "%d, %d, ", info->field_0, info->field_4);
}

void s_profiler_summary_effect_data::particle_information_append(s_particle_information const * info, char * buffer, long buffer_size) const
{
    csnzappendf(
        buffer,
        buffer_size,
        "%d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, ",
        info->field_0,
        info->field_4,
        info->field_8,
        info->field_18,
        info->field_1C,
        info->field_20,
        info->field_30,
        info->field_34,
        info->field_38,
        info->field_50,
        info->field_4C,
        info->field_48,
        info->field_54,
        info->field_58,
        info->field_5C,
        info->field_60);
}

void s_profiler_summary_effect_data::particle_information_by_priority_append(s_particle_information_by_priority const * info, char * buffer, long buffer_size) const
{
    csnzappendf(buffer, buffer_size, "%d, %d, %d, ", info->field_0, info->field_4, info->field_8);
}

void s_profiler_summary_effect_data::beam_information_append(s_beam_information const * info, char * buffer, long buffer_size) const
{
    csnzappendf(buffer, buffer_size, "%d, %d, %d, ", info->field_4, info->field_8, info->field_0);
}

void s_profiler_summary_effect_data::beam_information_by_priority_append(s_beam_information_by_priority const * info, char * buffer, long buffer_size) const
{
    csnzappendf(buffer, buffer_size, "%d, ", info->field_0);
}

void s_profiler_summary_effect_data::contrail_information_append(s_contrail_information const * info, char * buffer, long buffer_size) const
{
    csnzappendf(buffer, buffer_size, "%d, %d, %d, ", info->field_4, info->field_8, info->field_0);
}

void s_profiler_summary_effect_data::contrail_information_by_priority_append(s_contrail_information_by_priority const * info, char * buffer, long buffer_size) const
{
    csnzappendf(buffer, buffer_size, "%d, ", info->field_0);
}

void s_profiler_summary_effect_data::light_volume_information_append(s_light_volume_information const * info, char * buffer, long buffer_size) const
{
    csnzappendf(buffer, buffer_size, "%d, %d, %d, ", info->field_4, info->field_8, info->field_0);
}

void s_profiler_summary_effect_data::light_volume_information_by_priority_append(s_light_volume_information_by_priority const * info, char * buffer, long buffer_size) const
{
    csnzappendf(buffer, buffer_size, "%d, ", info->field_0);
}

void s_profiler_summary_decal_data::append(char * buffer, long buffer_size) const
{
    csnzappendf(buffer, buffer_size, "decals, ");
    decal_profile_set_append(&set_a, buffer, buffer_size);
    decal_profile_set_append(&set_b, buffer, buffer_size);
}

void s_profiler_summary_decal_data::decal_profile_set_append(s_decal_profile_set const * set, char * buffer, long buffer_size) const
{
    csnzappendf(
        buffer,
        buffer_size,
        "%d, %d, %d, %d, %d, %d, ",
        set->field_8,
        set->field_4,
        set->field_0,
        set->field_18,
        set->field_C,
        set->field_10);
}

void s_profiler_summary_ai_data::append(char * buffer, long buffer_size) const
{
    csnzappendf(buffer, buffer_size, "ai, ");
    csnzappendf(buffer, buffer_size, "%d, %d, ", field_0, field_4);
}

void s_profiler_summary_collision_data::append(char * buffer, long buffer_size) const
{
    csnzappendf(buffer, buffer_size, "collision, ");
    for (long index = 0; index < 12; index++)
    {
        csnzappendf(buffer, buffer_size, "%d, %f, ", counts[index], times[index]);
    }
}

void s_profiler_summary_visibility_data::append(char * buffer, long buffer_size) const
{
    csnzappendf(buffer, buffer_size, "visibility, ");
    csnzappendf(buffer, buffer_size, "%d, ", field_0);
    for (long i = 0; i < 3; i++)
    {
        for (long j = 0; j < 5; j++)
        {
            csnzappendf(buffer, buffer_size, "%d, ", grid_a[i][j]);
        }
    }
    for (long k = 0; k < 3; k++)
    {
        for (long m = 0; m < 6; m++)
        {
            csnzappendf(buffer, buffer_size, "%d, ", grid_b[k][m]);
        }
    }
    csnzappendf(
        buffer,
        buffer_size,
        "%d, %d, %d, %d, %d, %d, %d, %d, %d, %d, ",
        trailing[0],
        trailing[1],
        trailing[2],
        trailing[3],
        trailing[4],
        trailing[5],
        trailing[6],
        trailing[7],
        trailing[8],
        trailing[9]);
}

void s_profiler_summary_environment_artist_data::append(char * buffer, long buffer_size) const
{
    csnzappendf(buffer, buffer_size, "environment_artist, ");
    csnzappendf(buffer, buffer_size, "%f, ", field_0);
    csnzappendf(buffer, buffer_size, "%d, %d, ", pair_0[0], pair_0[1]);
    csnzappendf(buffer, buffer_size, "%d, %d, ", pair_1[0], pair_1[1]);
    for (long i = 0; i < 4; i++)
    {
        csnzappendf(buffer, buffer_size, "%d, ", array_0[i]);
    }
    csnzappendf(buffer, buffer_size, "%d, %d, ", pair_2[0], pair_2[1]);
    csnzappendf(buffer, buffer_size, "%d, %d, ", pair_3[0], pair_3[1]);
    csnzappendf(buffer, buffer_size, "%d, %d, %d, ", triple_0[0], triple_0[1], triple_0[2]);
    for (long j = 0; j < 4; j++)
    {
        csnzappendf(buffer, buffer_size, "%d, ", array_1[j]);
    }
    csnzappendf(buffer, buffer_size, "%d, ", field_68);
    for (long k = 0; k < 4; k++)
    {
        csnzappendf(buffer, buffer_size, "%d, ", array_2[k]);
    }
    csnzappendf(buffer, buffer_size, "%d, ", field_7C);
    for (long m = 0; m < 4; m++)
    {
        csnzappendf(buffer, buffer_size, "%d, ", array_3[m]);
    }
    csnzappendf(buffer, buffer_size, "%d, ", field_90);
    csnzappendf(buffer, buffer_size, "%d, %d, ", pair_4[0], pair_4[1]);
    csnzappendf(buffer, buffer_size, "%d, %d, ", pair_5[0], pair_5[1]);
    csnzappendf(buffer, buffer_size, "%d, %d, ", pair_6[0], pair_6[1]);
    csnzappendf(buffer, buffer_size, "%d, %d, ", pair_7[0], pair_7[1]);
    csnzappendf(buffer, buffer_size, "%d, %d, ", pair_8[0], pair_8[1]);
    csnzappendf(buffer, buffer_size, "%d, %d, ", pair_9[0], pair_9[1]);
    csnzappendf(buffer, buffer_size, "%d, %d, ", pair_10[0], pair_10[1]);
    csnzappendf(buffer, buffer_size, "%d, %d, ", pair_11[0], pair_11[1]);
    csnzappendf(
        buffer,
        buffer_size,
        "%d, %d, %d, %d, ",
        field_F4,
        field_F8,
        field_FC,
        field_104);
}

void profiler_export_budgets_data(s_profiler_performance_budgets_data const * data)
{
    char buffer[0x2000];
    buffer[0] = 0;
    for (long budget_index = 0; budget_index < k_profiler_export_budget_count; budget_index++)
    {
        s_budget_display_data const & budget = data->budgets[budget_index];
        csnzappendf(
            buffer,
            sizeof(buffer),
            "%s, %fms, %fms, %f%%, ",
            profiler_get_budget_name(budget_index),
            budget.inclusive_ms,
            budget.exclusive_ms,
            budget.percent_of_budget);
    }
    profiler_export_io_message(
        "budgets, %d, %s",
        saved_film_manager_get_current_tick_estimate(),
        buffer);
}

void profiler_export_observers_data(s_profiler_performance_observers_data const * data)
{
    char buffer[0x2000];
    buffer[0] = 0;
    for (e_output_user_index user_index = first_output_user();
         user_index != k_output_user_none;
         user_index = next_output_user(user_index))
    {
        csnzappendf(
            buffer,
            sizeof(buffer),
            "%d, %f, %f, %f, %f, %f, %f, ",
            data->valid[user_index] != 0,
            data->position[user_index].x,
            data->position[user_index].y,
            data->position[user_index].z,
            data->forward[user_index].x,
            data->forward[user_index].y,
            data->forward[user_index].z);
    }
    profiler_export_io_message(
        "observers, %d, %s",
        saved_film_manager_get_current_tick_estimate(),
        buffer);
}

void profiler_export_sampled_performance_data(s_profiler_sampled_performance_data const * data)
{
    if (data != NULL)
    {
        profiler_export_performance_summary_data(&data->summary);
        profiler_export_budgets_data(&data->budgets);
        profiler_export_observers_data(&data->observers);
    }
}

void profiler_export_debug_pulse_summary(unsigned long start_tick, unsigned long end_tick)
{
    start_tick = start_tick > end_tick ? end_tick : start_tick;
    s_profiler_map_data const * map_data = profiler_get_map_data();
    profiler_export_io_message(
        "psum, %d, %s, %s, %s, %s, %d, %d, %2.02f, %2.02f, %2.02f, %2.02f",
        start_tick,
        map_data->game_info.m_map_name,
        map_data->section_name.get_string(),
        get_game_engine_name(map_data->game_engine_index),
        get_game_difficulty_name(static_cast<short>(map_data->campaign_difficulty)),
        end_tick,
        end_tick - start_tick,
        profiler_get_average_pulse_rate(k_profiler_pulse_update_thread),
        profiler_get_average_pulse_rate(k_profiler_pulse_game_update),
        profiler_get_average_pulse_rate(k_profiler_pulse_render_thread),
        profiler_get_average_pulse_rate(k_profiler_pulse_game_render));
}

void profiler_export_current_map_and_section(unsigned long tick)
{
    s_profiler_map_data const * map_data = profiler_get_map_data();
    c_static_string<256> saved_film_name;
    saved_film_name.set("no_film_available");
    saved_film_manager_get_current_film_name(&saved_film_name);
    profiler_export_io_message(
        "sect, %d, %s, %s, %s, %s, %s, %i, %X,%X, %s, %s",
        tick,
        map_data->game_info.m_map_name,
        map_data->section_name.get_string(),
        get_game_engine_name(map_data->game_engine_index),
        get_game_difficulty_name(static_cast<short>(map_data->campaign_difficulty)),
        version_get_build_identifier_string(),
        map_data->map_minor_version,
        (map_data->game_info.m_game_id >> 32) & 0xFFFFFFFF,
        map_data->game_info.m_game_id & 0xFFFFFFFF,
        netdebug_get_sessionid(),
        saved_film_name.get_string());
}
