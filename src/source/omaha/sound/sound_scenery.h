#pragma once
#ifndef __SOUND_SCENERY_H__
#define __SOUND_SCENERY_H__

/* ---------- headers */

#include "omaha\sound\game_sound_definitions.h"

/* ---------- constants */

enum
{
    SOUND_SCENERY_DEFINITION_TAG = 'ssce',
};

/* ---------- definitions */

struct s_game_cluster_bit_vectors;
struct s_object_placement_data;

struct s_scenario_sound_scenery
{
    unsigned char pad_00[0x58];
    e_sound_volume_type volume_type;
    float height;
    float override_inner_cone_angle;
    float override_outer_cone_angle;
    real_decibel override_outer_cone_gain_db;
    s_sound_distance_parameters override_distance_parameters;
};

struct s_sound_scenery_datum
{
    long definition_index;
    unsigned char pad_004[0x7C];
    float scale;
    unsigned char pad_084[0x124];
    e_sound_volume_type volume_type;
    float height;
    s_sound_distance_parameters override_distance_parameters;
    float override_inner_cone_angle;
    float override_outer_cone_angle;
    real_decibel override_outer_cone_gain_db;
};

struct s_sound_scenery_definition
{
    unsigned char pad_000[0x178];
    float runtime_minimum_distance;
    float runtime_maximum_distance;
    float runtime_inner_cone_angle;
    float runtime_outer_cone_angle;
};

/* ---------- prototypes */

extern bool sound_scenery_new(long object_index, s_object_placement_data * data, bool * out_of_memory);
extern void sound_scenery_place(long object_index, s_scenario_sound_scenery const * scenario_sound_scenery);
extern void sound_scenery_render_debug(long sound_scenery_index);
extern void sound_scenery_render_debug_direct(long sound_scenery_index);
extern float sound_scenery_compute_bounding_sphere_radius(long sound_scenery_index);
extern bool sound_scenery_compute_activation(long sound_scenery_index, s_game_cluster_bit_vectors const * cluster_activation, bool * out_active);

/* ---------- globals */

/* ---------- public code */

#endif // __SOUND_SCENERY_H__

