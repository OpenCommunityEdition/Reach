#pragma once
#ifndef __GIANT_DEFINITIONS_H__
#define __GIANT_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_giant_definition_tag = 'gint',
    k_giant_buckle_scan_step_max = 8,
    k_giant_buckle_difficulty_count = 4,
};

enum e_giant_buckle_type
{
    _giant_buckle_type_damage,
    _giant_buckle_type_crouch,
    _giant_buckle_type_death,
    k_giant_buckle_total_types,
};

/* ---------- definitions */

struct giant_buckle_parameters
{
    float buckle_lower_time;                                       // 0x00
    unsigned char pad_04[4];
    float buckle_gravity_scale;                                    // 0x08
    unsigned char pad_0C[4];
    float buckle_pause_time[k_giant_buckle_difficulty_count];       // 0x10
    unsigned char pad_20[8];
    float facing_scan_distance;                                    // 0x28
    float side_scan_distance;                                      // 0x2C
    long forward_scan_step;                                        // 0x30
    long side_scan_step;                                           // 0x34
};

struct giant_definition
{
    unsigned char pad_000[0x51C];
    float accel_time;                                              // 0x51C
    float decel_time;                                              // 0x520
    float minimum_accel;                                           // 0x524
    unsigned char pad_528[4];
    float maximum_accel;                                           // 0x52C
    unsigned char pad_530[8];
    float elevation_change_rate;                                   // 0x538
    unsigned char pad_53C[4];
    s_tag_block buckle_settings;                                   // 0x540
};

/* ---------- prototypes */

extern bool post_process_giant_tag(long tag_index, bool for_editor);
extern bool post_process_giant_buckling_parameters(giant_buckle_parameters * buckle_parameters);
extern char * format_buckling_settings(long tag_index, __int64 unused, s_tag_block * block, long element_index, char * buffer, long buffer_size);

/* ---------- globals */

/* ---------- public code */

#endif // __GIANT_DEFINITIONS_H__

