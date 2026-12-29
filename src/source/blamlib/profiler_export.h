#pragma once
#ifndef __PROFILER_EXPORT_H__
#define __PROFILER_EXPORT_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cseries\cseries_strings.h"

/* ---------- constants */

enum e_profiler_pulse_types
{
    k_profiler_pulse_update_thread = 0,
    k_profiler_pulse_game_update = 1,
    k_profiler_pulse_render_thread = 2,
    k_profiler_pulse_game_render = 3,
    k_profiler_pulse_type_count = 4,
};

enum
{
    k_profiler_export_budget_count = 12,
};

/* ---------- definitions */

struct effects_information
{
    short field_0;
    short field_2;
    short field_4;
    short field_6;
    short field_8;
    short field_A;
};

struct s_particle_information
{
    long field_0;
    long field_4;
    long field_8;
    long field_C;
    long field_10;
    long field_14;
    long field_18;
    long field_1C;
    long field_20;
    long field_24;
    long field_28;
    long field_2C;
    long field_30;
    long field_34;
    long field_38;
    long field_3C;
    long field_40;
    long field_44;
    long field_48;
    long field_4C;
    long field_50;
    long field_54;
    long field_58;
    long field_5C;
    long field_60;
};

struct s_particle_information_by_priority
{
    long field_0;
    long field_4;
    long field_8;
};

struct s_beam_information
{
    long field_0;
    long field_4;
    long field_8;
};

struct s_beam_information_by_priority
{
    long field_0;
};

struct s_contrail_information
{
    long field_0;
    long field_4;
    long field_8;
};

struct s_contrail_information_by_priority
{
    long field_0;
};

struct s_light_volume_information
{
    long field_0;
    long field_4;
    long field_8;
};

struct s_light_volume_information_by_priority
{
    long field_0;
};

struct s_decal_profile_set
{
    long field_0;
    long field_4;
    long field_8;
    long field_C;
    long field_10;
    long field_14;
    long field_18;
};

struct s_profiler_summary_object_data
{
    struct s_object_counts_per_state
    {
        void append(char * buffer, long buffer_size) const;

        long field_0;
        long field_4;
        long field_8;
        long field_C;
    };

    struct s_havok_data
    {
        void append(char * buffer, long buffer_size) const;

        long field_0;
        long field_4;
        long field_8;
        long field_C;
        long field_10;
        long field_14;
    };

    void append(char * buffer, long buffer_size) const;

    float field_0;
    float field_4;
    long field_8;
    long field_C;
    float field_10;
    long field_14;
    long field_18;
    float field_1C;
    s_object_counts_per_state counts_0;
    s_object_counts_per_state counts_1;
    s_object_counts_per_state counts_2;
    s_object_counts_per_state counts_3;
    s_object_counts_per_state counts_4;
    unsigned char reserved_70[0x20];
    s_havok_data havok;
    unsigned char reserved_A8[0x160];
};

struct s_profiler_summary_effect_data
{
    void append(char * buffer, long buffer_size) const;

private:
    void effects_information_append(effects_information const * info, char * buffer, long buffer_size) const;
    void effects_information_by_priority_append(effects_information const * info, char * buffer, long buffer_size) const;
    void particle_information_append(s_particle_information const * info, char * buffer, long buffer_size) const;
    void particle_information_by_priority_append(s_particle_information_by_priority const * info, char * buffer, long buffer_size) const;
    void beam_information_append(s_beam_information const * info, char * buffer, long buffer_size) const;
    void beam_information_by_priority_append(s_beam_information_by_priority const * info, char * buffer, long buffer_size) const;
    void contrail_information_append(s_contrail_information const * info, char * buffer, long buffer_size) const;
    void contrail_information_by_priority_append(s_contrail_information_by_priority const * info, char * buffer, long buffer_size) const;
    void light_volume_information_append(s_light_volume_information const * info, char * buffer, long buffer_size) const;
    void light_volume_information_by_priority_append(s_light_volume_information_by_priority const * info, char * buffer, long buffer_size) const;

public:
    effects_information effects;
    effects_information effects_by_priority[3];
    s_particle_information particles;
    s_particle_information_by_priority particles_by_priority[3];
    s_beam_information beams;
    s_beam_information_by_priority beams_by_priority[3];
    s_contrail_information contrails;
    s_contrail_information_by_priority contrails_by_priority[3];
    s_light_volume_information light_volumes;
    s_light_volume_information_by_priority light_volumes_by_priority[3];
};

struct s_profiler_summary_decal_data
{
    void append(char * buffer, long buffer_size) const;

private:
    void decal_profile_set_append(s_decal_profile_set const * set, char * buffer, long buffer_size) const;

public:
    s_decal_profile_set set_a;
    s_decal_profile_set set_b;
};

struct s_profiler_summary_ai_data
{
    void append(char * buffer, long buffer_size) const;

    long field_0;
    long field_4;
};

struct s_profiler_summary_collision_data
{
    void append(char * buffer, long buffer_size) const;

    long counts[12];
    float times[12];
};

struct s_profiler_summary_visibility_data
{
    void append(char * buffer, long buffer_size) const;

    long field_0;
    long grid_a[3][5];
    long grid_b[3][6];
    long trailing[10];
};

struct s_profiler_summary_environment_artist_data
{
    void append(char * buffer, long buffer_size) const;

    float field_0;
    long pair_0[2];
    long pair_1[2];
    long array_0[4];
    long pair_2[2];
    long pair_3[2];
    unsigned char reserved_34[0x18];
    long triple_0[3];
    long array_1[4];
    long field_68;
    long array_2[4];
    long field_7C;
    long array_3[4];
    long field_90;
    long pair_4[2];
    long pair_5[2];
    long pair_6[2];
    long pair_7[2];
    unsigned char reserved_B4[0x20];
    long pair_8[2];
    long pair_9[2];
    long pair_10[2];
    long pair_11[2];
    long field_F4;
    long field_F8;
    long field_FC;
    long field_100;
    long field_104;
    unsigned char reserved_108[0x0C];
};

struct s_profiler_performance_summary_data
{
    void append(char * buffer, long buffer_size) const;

    s_profiler_summary_object_data objects;                       // 0x000
    s_profiler_summary_effect_data effects;                       // 0x208
    s_profiler_summary_decal_data decals;                         // 0x308
    s_profiler_summary_ai_data ai;                                // 0x340
    s_profiler_summary_collision_data collision;                  // 0x348
    s_profiler_summary_visibility_data visibility;                // 0x3A8
    s_profiler_summary_environment_artist_data environment_artist;// 0x458
};

struct s_budget_display_data
{
    float inclusive_ms;
    float exclusive_ms;
    float percent_of_budget;
};

struct s_profiler_performance_budgets_data
{
    s_static_array<s_budget_display_data, k_profiler_export_budget_count> budgets;
};

struct s_observer_vector3d
{
    float x;
    float y;
    float z;
};

struct s_profiler_performance_observers_data
{
    bool valid[4];
    s_observer_vector3d position[4];
    s_observer_vector3d forward[4];
};

struct s_profiler_sampled_performance_data
{
    s_profiler_performance_summary_data summary;     // 0x000
    s_profiler_performance_budgets_data budgets;     // 0x56C
    s_profiler_performance_observers_data observers; // 0x5FC
};

#pragma pack(push, 4)
class c_datamine_game_info
{
public:
    unsigned __int64 m_game_id;
    char m_map_name[260];
};
#pragma pack(pop)

struct s_profiler_map_data
{
    c_datamine_game_info game_info;
    c_static_string<32> section_name;
    unsigned long timestamp;
    long campaign_difficulty;
    short game_engine_index;
    short map_padding;
    long map_minor_version;
};

/* ---------- prototypes */

void profiler_export_initialize(void);
void profiler_export_dispose(void);
void profiler_export_update(void);
void profiler_export_dump_recent_history(void);
void profiler_export_telnet_pulse_stats(void);
void profiler_export_debug_pulse_stats(void);
void profiler_export_debug_input_lag_stats(void);
void profiler_export_performance_summary_data(s_profiler_performance_summary_data const * data);
void profiler_export_budgets_data(s_profiler_performance_budgets_data const * data);
void profiler_export_observers_data(s_profiler_performance_observers_data const * data);
void profiler_export_sampled_performance_data(s_profiler_sampled_performance_data const * data);
void profiler_export_debug_pulse_summary(unsigned long start_tick, unsigned long end_tick);
void profiler_export_current_map_and_section(unsigned long tick);

/* ---------- globals */

/* ---------- public code */

#endif // __PROFILER_EXPORT_H__

