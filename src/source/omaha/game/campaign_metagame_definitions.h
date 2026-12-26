#pragma once
#ifndef __CAMPAIGN_METAGAME_DEFINITIONS_H__
#define __CAMPAIGN_METAGAME_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_maximum_campaign_metagame_globals_count = 1
};

enum e_campaign_metagame_bucket_type
{
    _campaign_metagame_bucket_type_brute = 0,
    _campaign_metagame_bucket_type_grunt = 1,
    _campaign_metagame_bucket_type_jackal = 2,
    _campaign_metagame_bucket_type_skirmisher = 3,
    _campaign_metagame_bucket_type_marine = 4,
    _campaign_metagame_bucket_type_spartan = 5,
    _campaign_metagame_bucket_type_bugger = 6,
    _campaign_metagame_bucket_type_hunter = 7,
    _campaign_metagame_bucket_type_flood_infection = 8,
    _campaign_metagame_bucket_type_flood_carrier = 9,
    _campaign_metagame_bucket_type_flood_combat = 10,
    _campaign_metagame_bucket_type_flood_pure = 11,
    _campaign_metagame_bucket_type_sentinel = 12,
    _campaign_metagame_bucket_type_elite = 13,
    _campaign_metagame_bucket_type_engineer = 14,
    _campaign_metagame_bucket_type_mule = 15,
    _campaign_metagame_bucket_type_turret = 16,
    _campaign_metagame_bucket_type_mongoose = 17,
    _campaign_metagame_bucket_type_warthog = 18,
    _campaign_metagame_bucket_type_scorpion = 19,
    _campaign_metagame_bucket_type_hornet = 20,
    _campaign_metagame_bucket_type_pelican = 21,
    _campaign_metagame_bucket_type_revenant = 22,
    _campaign_metagame_bucket_type_seraph = 23,
    _campaign_metagame_bucket_type_shade = 24,
    _campaign_metagame_bucket_type_watchtower = 25,
    _campaign_metagame_bucket_type_ghost = 26,
    _campaign_metagame_bucket_type_chopper = 27,
    _campaign_metagame_bucket_type_mauler = 28,
    _campaign_metagame_bucket_type_wraith = 29,
    _campaign_metagame_bucket_type_banshee = 30,
    _campaign_metagame_bucket_type_phantom = 31,
    _campaign_metagame_bucket_type_scarab = 32,
    _campaign_metagame_bucket_type_guntower = 33,
    _campaign_metagame_bucket_type_tuning_fork = 34,
    k_campaign_metagame_bucket_type_count = 35
};

enum e_campaign_metagame_bucket_class
{
    _campaign_metagame_bucket_class_infantry = 0,
    _campaign_metagame_bucket_class_leader = 1,
    _campaign_metagame_bucket_class_hero = 2,
    _campaign_metagame_bucket_class_specialist = 3,
    _campaign_metagame_bucket_class_light_vehicle = 4,
    _campaign_metagame_bucket_class_heavy_vehicle = 5,
    _campaign_metagame_bucket_class_giant_vehicle = 6,
    _campaign_metagame_bucket_class_standard_vehicle = 7,
    k_campaign_metagame_bucket_class_count = 8
};

enum e_campaign_metagame_bucket_flags
{
    _campaign_metagame_bucket_only_counts_with_riders_bit = 0,
    k_campaign_metagame_bucket_flag_count = 1
};

/* ---------- definitions */

struct s_campaign_metagame_bucket
{
    c_flags_no_init<e_campaign_metagame_bucket_flags, unsigned char, k_campaign_metagame_bucket_flag_count> flags; // 0x0
    c_enum_no_init<e_campaign_metagame_bucket_type, char, 0, k_campaign_metagame_bucket_type_count> type; // 0x1
    c_enum_no_init<e_campaign_metagame_bucket_class, char, 0, k_campaign_metagame_bucket_class_count> bucket_class; // 0x2
    unsigned char pad0[0x04 - 0x03];
    short point_count; // 0x4
    unsigned char pad1[0x08 - 0x06];
}; // 0x8

struct s_campaign_metagame_globals
{
    s_tag_block styles;
    s_tag_block difficulty;
    s_tag_block skulls;
    long friendly_death_point_count;
    long player_death_point_count;
    long player_betrayal_point_count;
    float transient_score_time;
    float emp_kill_window;
};

/* ---------- prototypes */

extern char * campaign_metagame_difficulty_format(long tag_index, __int64 field_offset, s_tag_block * block, long element_index, char * buffer, long buffer_size);
extern char * campaign_metagame_skull_format(long tag_index, __int64 field_offset, s_tag_block * block, long element_index, char * buffer, long buffer_size);
extern s_campaign_metagame_globals * campaign_metagame_globals_get(void);

/* ---------- globals */

/* ---------- public code */

#endif // __CAMPAIGN_METAGAME_DEFINITIONS_H__

