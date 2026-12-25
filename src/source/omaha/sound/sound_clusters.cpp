#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\sound\\sound_clusters.cpp"

/* ---------- headers */

#include "omaha\sound\sound_clusters.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_stack.h"
#include "omaha\cseries\cseries.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\structures\structure_bsp_definitions.h"
#include "omaha\tag_files\tag_group_definitions.h"

#include <algorithm>
#include <math.h>

/* ---------- constants */

static float const k_log_complex_geometry_edge_length_cutoff = log10(0.2f);
static float const k_log_complex_geometry_edge_length_max = log10(0.2f);
static float const k_log_complex_geometry_edge_length_min = log10(0.05f);

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable structure_sound_cluster_portal_designators_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition structure_sound_cluster_portal_designators_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim structure_sound_cluster_portal_designators_struct_definition_vtable_shim(&structure_sound_cluster_portal_designators_struct_definition_legacy_vtable, &structure_sound_cluster_portal_designators_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable structure_sound_cluster_interior_cluster_indices_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition structure_sound_cluster_interior_cluster_indices_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim structure_sound_cluster_interior_cluster_indices_struct_definition_vtable_shim(&structure_sound_cluster_interior_cluster_indices_struct_definition_legacy_vtable, &structure_sound_cluster_interior_cluster_indices_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable structure_bsp_sound_cluster_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition structure_bsp_sound_cluster_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim structure_bsp_sound_cluster_block_struct_definition_vtable_shim(&structure_bsp_sound_cluster_block_struct_definition_legacy_vtable, &structure_bsp_sound_cluster_block_struct_definition_manual_fixup);

/* ---------- public code */

void build_structure_bsp_sound_clusters(
    long structure_bsp_index,
    short const structure_cluster::* palette_index_offset,
    short structure_cluster::* sound_cluster_index_offset,
    s_tag_block * out_structure_sound_clusters)
{
    assert_tag_debug_untracked_jul_11_2011(21, palette_index_offset!=NULL);
    assert_tag_debug_untracked_jul_11_2011(22, sound_cluster_index_offset!=NULL);
    assert_tag_debug_untracked_jul_11_2011(23, out_structure_sound_clusters);
    assert_tag_debug_untracked_jul_11_2011(24, out_structure_sound_clusters->definition==&structure_bsp_sound_cluster_block);
    assert_tag_debug_untracked_jul_11_2011(25, out_structure_sound_clusters->count==0);

    structure_bsp * structure = static_cast<structure_bsp *>(tag_get('sbsp', structure_bsp_index));
    c_big_flags<255> visited_clusters;

    for (long cluster_index = 0; cluster_index < structure->clusters.count; cluster_index++)
    {
        static_cast<structure_cluster *>(tag_block_get_element_with_size(&structure->clusters, cluster_index, sizeof(structure_cluster)))->*sound_cluster_index_offset = NONE;
    }

    for (long cluster_index = 0; cluster_index < structure->clusters.count; cluster_index++)
    {
        if (!visited_clusters.test(cluster_index))
        {
            long sound_cluster_index = tag_block_add_element(out_structure_sound_clusters);
            if (sound_cluster_index == NONE)
            {
                generate_event(_event_error, "ran out of memory creating sound clusters");
                goto finish;
            }

            long palette_index = static_cast<structure_cluster *>(tag_block_get_element_with_size(&structure->clusters, cluster_index, sizeof(structure_cluster)))->*palette_index_offset;
            c_big_flags<1024> traversed_portals;
            c_static_stack<short, 1024> sound_portal_designators;
            c_static_stack<short, 255> interior_cluster_list;
            c_static_stack<long, 255> cluster_stack;

            cluster_stack.push_back(cluster_index);
            while (!cluster_stack.empty())
            {
                long current_cluster_index = *cluster_stack.get(cluster_stack.top());
                cluster_stack.pop();
                if (!visited_clusters.test(current_cluster_index))
                {
                    visited_clusters.set(current_cluster_index, true);
                    interior_cluster_list.push_back(static_cast<short>(current_cluster_index));

                    structure_cluster * cluster = static_cast<structure_cluster *>(tag_block_get_element_with_size(&structure->clusters, current_cluster_index, sizeof(structure_cluster)));
                    assert_tag_debug_untracked_jul_11_2011(69, cluster->*sound_cluster_index_offset==NONE);
                    cluster->*sound_cluster_index_offset = static_cast<short>(sound_cluster_index);

                    for (long cluster_portal_index = 0; cluster_portal_index < cluster->portal_indices.count; cluster_portal_index++)
                    {
                        long portal_index = *static_cast<short *>(tag_block_get_element_with_size(&cluster->portal_indices, cluster_portal_index, sizeof(short)));
                        cluster_portal const * current_portal = static_cast<cluster_portal const *>(tag_block_get_element_with_size(&structure->cluster_portals, portal_index, sizeof(cluster_portal)));
                        bool below_portal = current_portal->cluster_indices[0] == current_cluster_index;
                        long adjacent_cluster_index = current_portal->cluster_indices[below_portal];
                        structure_cluster * adjacent_cluster = static_cast<structure_cluster *>(tag_block_get_element_with_size(&structure->clusters, adjacent_cluster_index, sizeof(structure_cluster)));

                        if (!visited_clusters.test(adjacent_cluster_index) && adjacent_cluster->*palette_index_offset == palette_index)
                        {
                            bool already_pending = false;
                            for (long stack_index = 0; !already_pending && stack_index < cluster_stack.count(); stack_index++)
                            {
                                already_pending |= cluster_stack[stack_index] == adjacent_cluster_index;
                            }
                            if (!already_pending)
                            {
                                cluster_stack.push_back(adjacent_cluster_index);
                            }
                        }
                        else if (!traversed_portals.test(portal_index))
                        {
                            traversed_portals.set(portal_index, true);
                            sound_portal_designators.push_back(static_cast<short>(
                                (portal_index & k_sound_cluster_portal_designator_index_mask) |
                                (below_portal ? FLAG(_sound_cluster_portal_designator_below_portal_bit) : 0)));
                        }
                    }
                }
            }

            {
                structure_bsp_sound_cluster * sound_cluster = static_cast<structure_bsp_sound_cluster *>(tag_block_get_element_with_size(out_structure_sound_clusters, sound_cluster_index, sizeof(structure_bsp_sound_cluster)));
                sound_cluster->palette_index = static_cast<short>(palette_index);

                if (tag_block_resize(&sound_cluster->portal_designators, sound_portal_designators.count()))
                {
                    if (sound_cluster->portal_designators.count > 0)
                    {
                        short * portal_designators = static_cast<short *>(tag_block_get_range_with_size(&sound_cluster->portal_designators, 0, sound_cluster->portal_designators.count, sizeof(short)));
                        std::copy(sound_portal_designators.get_elements(), sound_portal_designators.get_elements() + sound_portal_designators.count(), portal_designators);
                    }
                }
                else
                {
                    generate_event(_event_error, "ran out of memory adding portal designators to sound cluster");
                    goto finish;
                }

                if (tag_block_resize(&sound_cluster->interior_cluster_indices, interior_cluster_list.count()))
                {
                    if (sound_cluster->portal_designators.count > 0)
                    {
                        short * interior_cluster_indices = static_cast<short *>(tag_block_get_range_with_size(&sound_cluster->interior_cluster_indices, 0, sound_cluster->interior_cluster_indices.count, sizeof(short)));
                        std::copy(interior_cluster_list.get_elements(), interior_cluster_list.get_elements() + interior_cluster_list.count(), interior_cluster_indices);
                    }
                }
                else
                {
                    generate_event(_event_error, "ran out of memory adding interior cluster indices to sound cluster");
                    goto finish;
                }
            }
        }
    }

finish:
    return;
}

/* ---------- private code */
