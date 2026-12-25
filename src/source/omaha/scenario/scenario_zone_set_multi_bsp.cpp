#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\scenario\\scenario_zone_set_multi_bsp.cpp"

/* ---------- headers */

#include "omaha\scenario\scenario_zone_set_multi_bsp.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\physics\bsp3d.h"
#include "omaha\physics\collision_bsp_references.h"
#include "omaha\scenario\scenario.h"
#include "omaha\scenario\scenario_sky.h"
#include "omaha\structures\structure_bsp_definitions.h"
#include "omaha\structures\structure_seams.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

static float const k_log_complex_geometry_edge_length_cutoff = log10(0.2f);
static float const k_log_complex_geometry_edge_length_max = log10(0.2f);
static float const k_log_complex_geometry_edge_length_min = log10(0.05f);

enum
{
	SCENARIO_TAG = 'scnr',
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

real_point3d const & c_zone_set_portal::centroid(void) const
{
	return m_centroid;
}

plane3d const & c_zone_set_portal::plane(void) const
{
	return m_plane;
}

float const c_zone_set_portal::bounding_radius(void) const
{
	return m_bounding_radius;
}

c_wrapped_array<real_point3d const> const c_zone_set_portal::vertices(void) const
{
	return make_wrapped_array(static_cast<real_point3d *>(tag_block_get_range_with_size(&m_definition->vertices, 0, m_definition->vertices.count, sizeof(real_point3d))), m_definition->vertices.count);
}

long c_zone_set_portal::get_zone_set_cluster_index_count(void) const
{
	return m_zone_set_cluster_indices.get_count();
}

long c_zone_set_portal::get_zone_set_cluster_index(long index) const
{
	return m_zone_set_cluster_indices[index];
}

s_portal_reference c_zone_set_portal::get_portal_reference(void) const
{
	return m_actual_portal_reference;
}

void c_zone_set_portal::set_game_portal_index(long structure_bsp_index, long game_portal_index)
{
	assert_tag_debug_untracked_jul_11_2011(60, m_actual_portal_reference.bsp_index==structure_bsp_index);
	assert_tag_debug_untracked_jul_11_2011(61, m_game_portal_index==NONE);
	m_game_portal_index = game_portal_index;
}

long c_zone_set_portal::get_game_portal_index(void) const
{
	return m_game_portal_index;
}

bool c_zone_set_portal::is_game_portal(void) const
{
	return m_game_portal_index != NONE;
}

bool cluster_reference_less_than(s_cluster_reference a, s_cluster_reference b)
{
	return a.bsp_index < b.bsp_index || (a.bsp_index == b.bsp_index && a.cluster_index < b.cluster_index);
}

s_portal_reference c_zone_set_multi_bsp::get_portal_reference(long zone_set_portal_index) const
{
	long bsp_index = 0;
	long bsp_portal_index = zone_set_portal_index;
	while (bsp_portal_index >= m_structure_bsp_portal_counts[bsp_index])
	{
		bsp_portal_index -= m_structure_bsp_portal_counts[bsp_index];
		bsp_index++;
	}

	s_portal_reference portal_reference;
	portal_reference_set(&portal_reference, bsp_index, bsp_portal_index);
	return portal_reference;
}

long c_zone_set_multi_bsp::get_zone_set_portal_index(s_portal_reference const & portal_reference) const
{
	assert_tag_debug_untracked_jul_11_2011(136, portal_reference_valid(portal_reference));

	long zone_set_portal_index = 0;
	for (long structure_bsp_index = 0; structure_bsp_index < portal_reference.bsp_index; structure_bsp_index++)
	{
		zone_set_portal_index += m_structure_bsp_portal_counts[structure_bsp_index];
	}
	zone_set_portal_index += portal_reference.portal_index;

	return zone_set_portal_index;
}

long c_zone_set_multi_bsp::get_total_portal_count(void) const
{
	return m_total_portal_count;
}

c_zone_set_cluster const c_zone_set_multi_bsp::get_cluster(long zone_set_cluster_index) const
{
	s_cluster_reference cluster_reference = m_cluster_references[zone_set_cluster_index];
	c_zone_set_cluster zone_set_cluster;
	zone_set_cluster.m_portal_indices = m_zone_set_cluster_portals[zone_set_cluster_index];
	zone_set_cluster.m_scenario_index = m_scenario_index;
	zone_set_cluster.m_cluster_reference = cluster_reference;
	return zone_set_cluster;
}

c_zone_set_cluster::c_zone_set_cluster(void)
{
}

s_cluster_reference c_zone_set_multi_bsp::get_cluster_reference(long zone_set_cluster_index) const
{
	return m_cluster_references[zone_set_cluster_index];
}

long c_zone_set_multi_bsp::get_zone_set_cluster_index(s_cluster_reference const & cluster_reference) const
{
	assert_tag_debug_untracked_jul_11_2011(179, cluster_reference_valid(cluster_reference));
	return m_cluster_to_zone_set_cluster_mapping[cluster_reference.bsp_index][cluster_reference.cluster_index];
}

long c_zone_set_multi_bsp::get_total_cluster_count(void) const
{
	return m_cluster_references.count();
}

c_zone_set_multi_bsp::c_zone_set_multi_bsp(long scenario_index, long zone_set_index) :
	m_scenario_index(scenario_index),
	m_zone_set_index(zone_set_index),
	m_total_portal_count(0)
{
	m_structure_bsp_portal_counts.set_all(0);

	scenario const * scenario = static_cast<struct scenario const *>(tag_get(SCENARIO_TAG, scenario_index));
	s_scenario_zone_set const * zone_set = scenario_get_zone_set(scenario, m_zone_set_index);

	for (long structure_bsp_index = 0; structure_bsp_index < scenario->structure_bsp_references.count; structure_bsp_index++)
	{
		if (TEST_BIT(zone_set->bsp_zone_flags, structure_bsp_index))
		{
			structure_bsp const * structure_bsp = get_structure_bsp(structure_bsp_index);
			m_cluster_to_zone_set_cluster_mapping[structure_bsp_index].resize(structure_bsp->clusters.count);
			m_cluster_to_zone_set_cluster_mapping[structure_bsp_index].set_all(NONE);
			m_structure_bsp_portal_counts[structure_bsp_index] = structure_bsp->cluster_portals.count;
			m_total_portal_count += structure_bsp->cluster_portals.count;

			for (long cluster_index = 0; cluster_index < structure_bsp->clusters.count; cluster_index++)
			{
				bool is_master = true;
				s_cluster_reference cluster_reference;
				cluster_reference_set(&cluster_reference, structure_bsp_index, cluster_index);
				s_cluster_reference master_cluster_reference = cluster_reference;

				c_seam_connected_cluster_references_iterator cluster_iterator(global_structure_bsp_active_mask_get(), structure_seams_connected_cluster_references_get(m_scenario_index, cluster_reference, false));
				long connected_cluster_reference_index = NONE;
				while ((connected_cluster_reference_index = cluster_iterator.next(connected_cluster_reference_index)) != cluster_iterator.get_count())
				{
					s_cluster_reference connected_cluster_reference = cluster_iterator.get(connected_cluster_reference_index);
					is_master = cluster_reference_less_than(cluster_reference, connected_cluster_reference) || cluster_references_equal(cluster_reference, connected_cluster_reference);
					if (!is_master)
					{
						if (!cluster_reference_less_than(master_cluster_reference, connected_cluster_reference))
						{
							master_cluster_reference = connected_cluster_reference;
						}
					}
				}

				if (is_master)
				{
					assert_tag_debug_untracked_jul_11_2011(240, m_cluster_to_zone_set_cluster_mapping[structure_bsp_index][cluster_index]==NONE);
					m_cluster_to_zone_set_cluster_mapping[structure_bsp_index][cluster_index] = static_cast<short>(m_cluster_references.count());
					m_cluster_references.new_element() = cluster_reference;
				}
				else
				{
					assert_tag_debug_untracked_jul_11_2011(246, master_cluster_reference.bsp_index<=structure_bsp_index);
					assert_tag_debug_untracked_jul_11_2011(247, m_cluster_to_zone_set_cluster_mapping[master_cluster_reference.bsp_index][master_cluster_reference.cluster_index]!=NONE);
					m_cluster_to_zone_set_cluster_mapping[cluster_reference.bsp_index][cluster_reference.cluster_index] = m_cluster_to_zone_set_cluster_mapping[master_cluster_reference.bsp_index][master_cluster_reference.cluster_index];
				}
			}
		}
	}

	for (long zone_set_cluster_index = 0; zone_set_cluster_index < m_cluster_references.count(); zone_set_cluster_index++)
	{
		s_cluster_reference cluster_reference = m_cluster_references[zone_set_cluster_index];
		c_seam_connected_cluster_references_iterator cluster_iterator(global_structure_bsp_active_mask_get(), structure_seams_connected_cluster_references_get(m_scenario_index, cluster_reference, true));
		c_fixed_sized_dynamic_array<short> portal_indices(m_zone_set_cluster_portal_indices.get_free_storage(), 0);

		long connected_cluster_reference_index = NONE;
		while ((connected_cluster_reference_index = cluster_iterator.next(connected_cluster_reference_index)) != cluster_iterator.get_count())
		{
			s_cluster_reference connected_cluster_reference = cluster_iterator.get(connected_cluster_reference_index);
			structure_bsp const * structure_bsp = get_structure_bsp(connected_cluster_reference.bsp_index);
			structure_cluster const * cluster = static_cast<structure_cluster const *>(tag_block_get_element_with_size(&structure_bsp->clusters, connected_cluster_reference.cluster_index, sizeof(structure_cluster)));
			for (long cluster_portal_index = 0; cluster_portal_index < cluster->portal_indices.count; cluster_portal_index++)
			{
				long portal_index = *static_cast<short const *>(tag_block_get_element_with_size(&cluster->portal_indices, cluster_portal_index, sizeof(short)));
				s_portal_reference portal_reference;
				portal_reference_set(&portal_reference, connected_cluster_reference.bsp_index, portal_index);
				portal_indices.new_element() = static_cast<short>(get_zone_set_portal_index(portal_reference));
			}
		}

		assert_tag_debug_untracked_jul_11_2011(279, m_zone_set_cluster_portals.count()==zone_set_cluster_index);
		m_zone_set_cluster_portals.new_element() = portal_indices;
		m_zone_set_cluster_portal_indices.resize(m_zone_set_cluster_portal_indices.count() + portal_indices.count());
	}

	m_portals.resize(m_total_portal_count);
	for (long zone_set_portal_index = 0; zone_set_portal_index < m_total_portal_count; zone_set_portal_index++)
	{
		s_portal_reference portal_reference = get_portal_reference(zone_set_portal_index);
		structure_bsp const * structure_bsp = get_structure_bsp(portal_reference.bsp_index);
		cluster_portal const * portal_definition = static_cast<cluster_portal const *>(tag_block_get_element_with_size(&structure_bsp->cluster_portals, portal_reference.portal_index, sizeof(cluster_portal)));
		c_zone_set_portal & portal = m_portals[zone_set_portal_index];

		portal.m_zone_set_cluster_indices[0] = static_cast<short>(get_zone_set_cluster_index(c_cluster_reference(portal_reference.bsp_index, portal_definition->cluster_indices[0])));
		portal.m_zone_set_cluster_indices[1] = static_cast<short>(get_zone_set_cluster_index(c_cluster_reference(portal_reference.bsp_index, portal_definition->cluster_indices[1])));
		portal.m_flags = portal_definition->flags;
		portal.m_plane = *c_collision_bsp_reference(structure_bsp).get_bsp3d_reference().get_plane(portal_definition->plane_index);
		portal.m_centroid = portal_definition->centroid;
		portal.m_bounding_radius = portal_definition->bounding_radius;
		portal.m_definition = portal_definition;
		portal.m_scenario_index = m_scenario_index;
		portal.m_actual_portal_reference = portal_reference;
		portal.m_game_portal_index = NONE;
	}
}

c_cluster_reference::c_cluster_reference(long bsp_index, long cluster_index)
{
	cluster_reference_set(this, bsp_index, cluster_index);
}

/* ---------- private code */

structure_bsp const * c_zone_set_multi_bsp::get_structure_bsp(long bsp_index) const
{
	scenario const * scenario = static_cast<struct scenario const *>(tag_get(SCENARIO_TAG, m_scenario_index));
	assert_tag_debug_untracked_jul_11_2011(311, TEST_BIT(scenario_get_zone_set(scenario, m_zone_set_index)->bsp_zone_flags, bsp_index));
	return scenario_structure_bsp_get(scenario, bsp_index);
}
