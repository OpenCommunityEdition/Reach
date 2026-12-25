#ifndef __STRUCTURE_SEAMS_H__
#define __STRUCTURE_SEAMS_H__
#pragma once

struct s_cluster_reference;
template<typename t_type, long k_element_count> class s_static_array;

extern long structure_seams_connected_cluster_references_get(s_cluster_reference cluster_reference, long seam_mapping_index, s_static_array<s_cluster_reference, 64> * connected_cluster_references);
extern long structure_seams_connected_structure_bsp_get(long structure_bsp_index, long seam_mapping_index);

/* ---------- prototypes */

extern void structure_seams_load_from_game_state(long game_state_proc_flags);
extern void structure_seams_save_to_game_state(long game_state_proc_flags);

#endif // __STRUCTURE_SEAMS_H__
