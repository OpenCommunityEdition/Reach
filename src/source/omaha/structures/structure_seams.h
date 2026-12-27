#ifndef __STRUCTURE_SEAMS_H__
#define __STRUCTURE_SEAMS_H__
#pragma once

struct s_cluster_reference;
template<typename t_type, long k_element_count> class s_static_array;

extern long structure_seams_connected_cluster_references_get(s_cluster_reference cluster_reference, long seam_mapping_index, s_static_array<s_cluster_reference, 64> * connected_cluster_references);
extern long structure_seams_connected_structure_bsp_get(long structure_bsp_index, long seam_mapping_index);

class c_seam_connected_cluster_references
{
public:
    c_seam_connected_cluster_references(c_seam_connected_cluster_references const & other);

private:
    unsigned char unknown_00[0x8];
};

class c_seam_connected_cluster_references_iterator
{
public:
    c_seam_connected_cluster_references_iterator(unsigned long active_structure_bsp_mask, c_seam_connected_cluster_references connected_cluster_references);

    long next(long index) const;
    long get_count(void) const;
    s_cluster_reference get(long index) const;

private:
    unsigned char unknown_00[0xC];
};

extern c_seam_connected_cluster_references structure_seams_connected_cluster_references_get(long scenario_index, s_cluster_reference cluster_reference, bool include_inactive);

/* ---------- prototypes */

extern c_seam_connected_cluster_references structure_seams_connected_cluster_references_get(long scenario_index, long packed_cluster_reference, bool include_inactive);

extern void structure_seams_load_from_game_state(long game_state_proc_flags);
extern void structure_seams_save_to_game_state(long game_state_proc_flags);
extern struct s_structure_seams const * global_structure_seams_get(void);
extern void structure_seams_runtime_render_debug(long debug_structure_bsp_index, bool draw_seams, bool draw_triangles, bool draw_triangle_status, long seam_index);
extern void structure_seams_duplicate_instances_render_debug(void);
extern bool structure_seams_have_errors(void);

/* ---------- globals */

extern bool debug_structure_seams;
extern long debug_structure_seam_index;
extern bool debug_structure_seam_triangles;
extern bool debug_structure_seam_triangles_status;
extern bool debug_structure_seam_identical_instances;

#endif // __STRUCTURE_SEAMS_H__
