#pragma once
#ifndef __SCENARIO_ZONE_SET_MULTI_BSP_H__
#define __SCENARIO_ZONE_SET_MULTI_BSP_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\location.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\wrapped_arrays.h"

/* ---------- constants */

enum
{
	k_maximum_zone_set_structure_bsp_count = 16,
	k_maximum_zone_set_structure_bsp_cluster_count = 255,
	k_maximum_zone_set_cluster_count = 4080,
	k_maximum_zone_set_cluster_portal_list_count = 1020,
	k_maximum_zone_set_cluster_portal_index_count = 8192,
	k_maximum_zone_set_portal_count = 2048,
};

/* ---------- definitions */

struct cluster_portal;
struct structure_bsp;

#define scenario_get_zone_set(scenario, zone_set_index) static_cast<s_scenario_zone_set const *>(tag_block_get_element_with_size(&(scenario)->zone_sets, (zone_set_index), sizeof(s_scenario_zone_set)))

class c_cluster_reference :
	public s_cluster_reference
{
public:
	c_cluster_reference(long bsp_index, long cluster_index);
};

class c_zone_set_portal
{
	friend class c_zone_set_multi_bsp;

public:
	real_point3d const & centroid(void) const;
	plane3d const & plane(void) const;
	float const bounding_radius(void) const;
	c_wrapped_array<real_point3d const> const vertices(void) const;
	long get_zone_set_cluster_index_count(void) const;
	long get_zone_set_cluster_index(long index) const;
	s_portal_reference get_portal_reference(void) const;
	long get_game_portal_index(void) const;
	bool is_game_portal(void) const;

private:
	void set_game_portal_index(long structure_bsp_index, long game_portal_index);

	s_static_array<short, 2> m_zone_set_cluster_indices;
	plane3d m_plane;
	real_point3d m_centroid;
	float m_bounding_radius;
	unsigned long m_flags;
	cluster_portal const * m_definition;
	long m_scenario_index;
	s_portal_reference m_actual_portal_reference;
	long m_game_portal_index;
};

struct c_zone_set_cluster
{
	c_zone_set_cluster(void);

	c_wrapped_array<short> m_portal_indices;
	long m_scenario_index;
	s_cluster_reference m_cluster_reference;
};

class c_zone_set_multi_bsp
{
public:
	c_zone_set_multi_bsp(long scenario_index, long zone_set_index);

	long get_total_portal_count(void) const;
	c_zone_set_cluster const get_cluster(long zone_set_cluster_index) const;
	long get_total_cluster_count(void) const;

protected:
	s_portal_reference get_portal_reference(long zone_set_portal_index) const;
	long get_zone_set_portal_index(s_portal_reference const & portal_reference) const;
	s_cluster_reference get_cluster_reference(long zone_set_cluster_index) const;
	long get_zone_set_cluster_index(s_cluster_reference const & cluster_reference) const;
	structure_bsp const * get_structure_bsp(long bsp_index) const;

	long m_scenario_index;
	long m_zone_set_index;
	long m_total_portal_count;
	s_static_array<c_static_sized_dynamic_array<short, k_maximum_zone_set_structure_bsp_cluster_count>, k_maximum_zone_set_structure_bsp_count> m_cluster_to_zone_set_cluster_mapping;
	c_static_sized_dynamic_array<s_cluster_reference, k_maximum_zone_set_cluster_count> m_cluster_references;
	c_static_sized_dynamic_array<c_wrapped_array<short>, k_maximum_zone_set_cluster_portal_list_count> m_zone_set_cluster_portals;
	c_static_sized_dynamic_array<short, k_maximum_zone_set_cluster_portal_index_count> m_zone_set_cluster_portal_indices;
	c_static_sized_dynamic_array<c_zone_set_portal, k_maximum_zone_set_portal_count> m_portals;
	s_static_array<long, k_maximum_zone_set_structure_bsp_count> m_structure_bsp_portal_counts;
};

/* ---------- prototypes */

extern bool cluster_reference_less_than(s_cluster_reference a, s_cluster_reference b);

/* ---------- globals */

/* ---------- public code */

#endif // __SCENARIO_ZONE_SET_MULTI_BSP_H__
