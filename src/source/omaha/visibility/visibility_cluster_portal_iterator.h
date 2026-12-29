#ifndef __VISIBILITY_CLUSTER_PORTAL_ITERATOR_H__
#define __VISIBILITY_CLUSTER_PORTAL_ITERATOR_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\scenario\scenario.h"
#include "omaha\structures\cluster_reference_packed.h"
#include "omaha\structures\structure_bsp_definitions.h"
#include "omaha\structures\structure_seams.h"
#include "omaha\structures\structures.h"
#include "omaha\tag_files\tag_groups.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\visibility\\visibility_cluster_portal_iterator.h"

/* ---------- constants */

#ifndef IN_RANGE_INCLUSIVE
#define IN_RANGE_INCLUSIVE(value, min_value, max_value) ((value) >= (min_value) && (value) <= (max_value))
#endif

#ifndef k_short_max
#define k_short_max 32767
#endif

/* ---------- definitions */

class c_cluster_portal_iterator
{
public:
    enum
    {
        k_none = -2,
    };

    c_cluster_portal_iterator(long cluster_reference_packed) :
        m_cluster_iterator(
            global_structure_bsp_active_mask_get(),
            structure_seams_connected_cluster_references_get(global_scenario_index_get(), cluster_reference_packed, true))
    {
    }

    long init(void) const
    {
        long cluster_reference_index = m_cluster_iterator.next(-1);
        long result;
        if (cluster_reference_index != m_cluster_iterator.get_count())
        {
            result = pack_indices(cluster_reference_index, -1);
        }
        else
        {
            result = k_none;
        }
        return result;
    }

    long next(long packed_index) const
    {
        long cluster_reference_index = unpack_cluster_reference_index(packed_index);
        long cluster_portal_index = unpack_cluster_portal_index(packed_index);
        bool done = false;

        while (!done)
        {
            assert_tag_debug_untracked_jul_11_2011(40, cluster_portal_index!=k_none);
            cluster_portal_index++;

            assert_tag_debug_untracked_jul_11_2011(44, cluster_reference_valid(m_cluster_iterator.get(cluster_reference_index)));

            long cluster_ref = *reinterpret_cast<short const *>(&m_cluster_iterator.get(cluster_reference_index));
            long cluster_index = cluster_reference_packed_cluster_index_get(cluster_ref);
            long bsp_index = cluster_reference_packed_bsp_index_get(cluster_ref);

            s_static_array<long, 280> buffer;
            structure_bsp const * structure = structure_context_get(bsp_index, &buffer)->bsp;
            structure_cluster const * cluster = static_cast<structure_cluster const *>(
                tag_block_get_element_with_size(&structure->clusters, cluster_index, sizeof(structure_cluster)));

            assert_tag_debug_untracked_jul_11_2011(53, cluster_index==m_cluster_iterator.get(cluster_reference_index).cluster_index);
            assert_tag_debug_untracked_jul_11_2011(54, bsp_index==m_cluster_iterator.get(cluster_reference_index).bsp_index);
            assert_tag_debug_untracked_jul_11_2011(55, cluster_portal_index>=0);

            if (cluster_portal_index < cluster->portal_indices.count)
            {
                done = true;
            }
            else
            {
                cluster_reference_index = m_cluster_iterator.next(cluster_reference_index);
                if (cluster_reference_index != m_cluster_iterator.get_count())
                {
                    cluster_portal_index = -1;
                }
                else
                {
                    return k_none;
                }
            }
        }

        return pack_indices(cluster_reference_index, cluster_portal_index);
    }

    long get_cluster_reference(long packed_index) const
    {
        long cluster_reference_index = unpack_cluster_reference_index(packed_index);
        return *reinterpret_cast<short const *>(&m_cluster_iterator.get(cluster_reference_index));
    }

    long get_portal_index(long packed_index) const
    {
        long cluster_reference_index = unpack_cluster_reference_index(packed_index);
        long cluster_portal_index = unpack_cluster_portal_index(packed_index);
        long cluster_ref = *reinterpret_cast<short const *>(&m_cluster_iterator.get(cluster_reference_index));
        long bsp_index = cluster_reference_packed_bsp_index_get(cluster_ref);
        long cluster_index = cluster_reference_packed_cluster_index_get(cluster_ref);
        s_static_array<long, 280> buffer;
        structure_bsp const * structure = structure_context_get(bsp_index, &buffer)->bsp;
        structure_cluster const * cluster = static_cast<structure_cluster const *>(
            tag_block_get_element_with_size(&structure->clusters, cluster_index, sizeof(structure_cluster)));
        return *static_cast<short const *>(
            tag_block_get_element_with_size(&cluster->portal_indices, cluster_portal_index, sizeof(short)));
    }

private:
    static long pack_indices(long cluster_reference_index, long cluster_portal_index)
    {
        assert_tag_debug_untracked_jul_11_2011(105, IN_RANGE_INCLUSIVE(cluster_reference_index, 0, k_short_max));
        assert_tag_debug_untracked_jul_11_2011(106, cluster_portal_index==-1 || IN_RANGE_INCLUSIVE(cluster_portal_index, 0, k_short_max));
        long packed_index = cluster_reference_index | (cluster_portal_index << 16);
        assert_tag_debug_untracked_jul_11_2011(110, unpack_cluster_reference_index(packed_index)==cluster_reference_index);
        assert_tag_debug_untracked_jul_11_2011(111, unpack_cluster_portal_index(packed_index)==cluster_portal_index);
        return packed_index;
    }

    static long unpack_cluster_reference_index(long packed_index)
    {
        return packed_index & 0xFFFF;
    }

    static long unpack_cluster_portal_index(long packed_index)
    {
        return packed_index >> 16;
    }

    c_seam_connected_cluster_references_iterator m_cluster_iterator;
};

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __VISIBILITY_CLUSTER_PORTAL_ITERATOR_H__

