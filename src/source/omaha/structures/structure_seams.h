#ifndef __STRUCTURE_SEAMS_H__
#define __STRUCTURE_SEAMS_H__
#pragma once

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "omaha\structures\cluster_reference_packed.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\structures\\structure_seams.h"

#ifndef VALID_INDEX
#define VALID_INDEX(index, count) ((index) >= 0 && (index) < (count))
#endif

struct s_cluster_reference;
template<typename t_type, long k_element_count> class s_static_array;

extern long structure_seams_connected_cluster_references_get(s_cluster_reference cluster_reference, long seam_mapping_index, s_static_array<s_cluster_reference, 64> * connected_cluster_references);
extern long structure_seams_connected_structure_bsp_get(long structure_bsp_index, long seam_mapping_index);

class c_seam_connected_cluster_references_iterator;

class c_seam_connected_cluster_references
{
    friend class c_seam_connected_cluster_references_iterator;

public:
    c_seam_connected_cluster_references(c_seam_connected_cluster_references const & other) :
        m_cluster_references(other.m_cluster_references),
        m_count(other.m_count)
    {
    }

private:
    long count(void) const
    {
        return m_count;
    }

    s_cluster_reference const get(long index) const
    {
        assert_tag_debug_untracked_jul_11_2011(40, m_cluster_references!=NULL);
        assert_tag_debug_untracked_jul_11_2011(40, VALID_INDEX(index, count()));
        return m_cluster_references[index];
    }

    s_cluster_reference const * m_cluster_references;
    long m_count;
};

class c_seam_connected_cluster_references_iterator
{
public:
    c_seam_connected_cluster_references_iterator(unsigned long active_structure_bsp_mask, c_seam_connected_cluster_references connected_cluster_references) :
        m_references(connected_cluster_references),
        m_active_bsp_mask(active_structure_bsp_mask)
    {
    }

    long next(long references_index) const
    {
        bool found = false;
        references_index++;
        while (references_index < m_references.count())
        {
            assert_tag_debug_untracked_jul_11_2011(158, m_references.get(references_index).bsp_index!=NONE);
            if ((m_active_bsp_mask & (1UL << m_references.get(references_index).bsp_index)) != 0)
            {
                found = true;
                break;
            }
            references_index++;
        }
        return references_index;
    }

    long get_count(void) const
    {
        return m_references.count();
    }

    s_cluster_reference get(long index) const
    {
        return m_references.get(index);
    }

private:
    c_seam_connected_cluster_references m_references;
    unsigned long m_active_bsp_mask;
};

extern c_seam_connected_cluster_references structure_seams_connected_cluster_references_get(long scenario_index, s_cluster_reference cluster_reference, bool include_inactive);

/* ---------- prototypes */

extern c_seam_connected_cluster_references structure_seams_connected_cluster_references_get(long scenario_index, long packed_cluster_reference, bool include_inactive);
extern bool structure_seams_is_root_cluster_reference(long scenario_index, unsigned long active_bsp_mask, s_cluster_reference cluster_reference);
extern s_cluster_reference structure_seams_root_cluster_reference_get(long scenario_index, unsigned long active_bsp_mask, long pvs_index, long bsp_index, long cluster_index);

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

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __STRUCTURE_SEAMS_H__
