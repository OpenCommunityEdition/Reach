/* ---------- headers */

#include "omaha\math\integer_math.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\cache\cache_file_tag_resource_helpers.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_cache_file_zone_resource_collector::c_cache_file_zone_resource_collector(
	c_wrapped_flags active_resources,
	c_wrapped_flags active_resource_owners,
	bool include_optional_resources,
	s_cache_file_loaded_tags_header const * tags_header) :
	m_active_resources(),
	m_active_resource_owners(),
	m_include_optional_resources(include_optional_resources)
{
	cache_file_get_instance_bounds_from_header(tags_header, &m_instance_bounds);

	if (active_resources.bit_count() != 0)
	{
		m_active_resources.construct(active_resources);
		m_active_resources.get()->clear();
	}

	if (active_resource_owners.bit_count() != 0)
	{
		m_active_resource_owners.construct(active_resource_owners);
		bit_vector_set_range_to_false(
			m_active_resource_owners.get()->bit_count(),
			m_active_resource_owners.get()->get_bits_unsafe(),
			m_instance_bounds.first_tag_instance_index,
			m_instance_bounds.tag_instance_count);
	}
}

c_cache_file_zone_resource_collector::c_cache_file_zone_resource_collector(
	c_wrapped_flags active_resources,
	c_wrapped_flags active_resource_owners,
	bool include_optional_resources) :
	m_active_resources(),
	m_active_resource_owners()
{
	m_instance_bounds.first_tag_instance_index = 0;
	m_instance_bounds.tag_instance_count = 20000;

	if (active_resources.bit_count() != 0)
	{
		m_active_resources.construct(active_resources);
		m_active_resources.get()->clear();
	}

	if (active_resource_owners.bit_count() != 0)
	{
		m_active_resource_owners.construct(active_resource_owners);
		bit_vector_set_range_to_false(
			m_active_resource_owners.get()->bit_count(),
			m_active_resource_owners.get()->get_bits_unsafe(),
			m_instance_bounds.first_tag_instance_index,
			m_instance_bounds.tag_instance_count);
	}
}

void c_cache_file_zone_resource_collector::add_zone_mask(
	c_typed_tag_block<s_cache_file_zone_manifest> const * zones,
	unsigned long zone_mask)
{
	for (long zone_index = 0; zone_index < zones->count(); ++zone_index)
	{
		if ((zone_mask & (1UL << zone_index)) != 0)
		{
			s_cache_file_zone_manifest const * zone_manifest = zones->get_element(zone_index);
			add_single_zone(zone_manifest);
		}
	}
}

void c_cache_file_zone_resource_collector::add_all_zones(
	c_typed_tag_block<s_cache_file_zone_manifest> const * zones)
{
	for (long zone_index = 0; zone_index < zones->count(); ++zone_index)
	{
		s_cache_file_zone_manifest const * zone_manifest = zones->get_element(zone_index);
		add_single_zone(zone_manifest);
	}
}

void c_cache_file_zone_resource_collector::add_all_resources(void)
{
	if (m_active_resources.alive())
	{
		m_active_resources.get()->set_all();
	}

	if (m_active_resource_owners.alive())
	{
		bit_vector_set_range_to_true(
			m_active_resource_owners.get()->bit_count(),
			m_active_resource_owners.get()->get_bits_unsafe(),
			m_instance_bounds.first_tag_instance_index,
			m_instance_bounds.tag_instance_count);
	}
}

template<typename t_interface>
void c_bit_vector_operator_interface<t_interface>::set_all(void)
{
	unsigned long * bits = get_bit_storage();
	long bit_size = bit_count();
	memset(bits, -1, ((static_cast<unsigned long>(bit_size) + (k_int32_bits - 1)) >> k_int32_bits_bits) * sizeof(int32));
}

/* ---------- private code */

void c_cache_file_zone_resource_collector::add_single_zone(
	s_cache_file_zone_manifest const * zone_manifest)
{
	assert_decomp(
		m_instance_bounds.first_tag_instance_index==0,
		"C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cache\\cache_file_tag_resource_helpers.cpp",
		97);

	if (m_active_resources.alive())
	{
		bit_vector_or(
			m_active_resources.get()->bit_count(),
			m_active_resources.get()->get_bits(),
			zone_manifest->required_resources.get_bits(),
			m_active_resources.get()->get_bits_unsafe());

		if (m_include_optional_resources)
		{
			bit_vector_or(
				m_active_resources.get()->bit_count(),
				m_active_resources.get()->get_bits(),
				zone_manifest->optional_resources.get_bits(),
				m_active_resources.get()->get_bits_unsafe());
		}
	}

	if (m_active_resource_owners.alive())
	{
		assert_decomp(
			zone_manifest->active_resource_owners.bit_count()<=m_active_resource_owners.get()->bit_count(),
			"C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cache\\cache_file_tag_resource_helpers.cpp",
			111);

		bit_vector_or(
			zone_manifest->active_resource_owners.bit_count(),
			m_active_resource_owners.get()->get_bits(),
			zone_manifest->active_resource_owners.get_bits(),
			m_active_resource_owners.get()->get_bits_unsafe());
	}
}
