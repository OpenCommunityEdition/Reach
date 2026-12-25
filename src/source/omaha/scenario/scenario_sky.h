#pragma once
#ifndef __SCENARIO_SKY_H__
#define __SCENARIO_SKY_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "foundation\baselib\datatypes\static_array.h"

/* ---------- constants */

enum
{
    k_maximum_cluster_bit_vector_structure_bsps = 16,
    k_maximum_structure_bsp_cluster_count = 255,
};

/* ---------- definitions */

struct scenario;

struct s_game_cluster_bit_vectors
{
    s_static_array<c_big_flags_typed_no_init<long, k_maximum_structure_bsp_cluster_count>, k_maximum_cluster_bit_vector_structure_bsps> cluster_bitvectors;
};

class c_scenerio_sky_objects_helper
{
public:
    static void create_sky_objects(scenario const * scenario);
    static long create_sky_object(long sky_index);
    static s_game_cluster_bit_vectors const * calculate_sky_object_cluster_visibility(long object_index, s_game_cluster_bit_vectors * cluster_visibility);
};

/* ---------- prototypes */

extern void scenario_sky_objects_initialize(void);
extern void scenario_sky_objects_dispose(void);
extern void scenario_sky_objects_initialize_for_new_map(void);
extern void scenario_sky_objects_dispose_from_old_map(void);
extern long scenario_cluster_get_attached_sky_reference_index(long scenario_index, long structure_bsp_index, long cluster_index);

extern long scenario_zone_set_index_get(void);
extern struct structure_bsp const * scenario_structure_bsp_get(scenario const * scenario, long structure_bsp_index);
extern long scenario_zone_set_structure_bsp_cluster_attached_sky_index_get(scenario const * scenario, long zone_set_index, long structure_bsp_index, long cluster_index);

/* ---------- globals */

/* ---------- public code */

#endif // __SCENARIO_SKY_H__