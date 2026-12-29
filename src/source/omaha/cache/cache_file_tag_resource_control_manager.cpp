/* ---------- headers */

#include "omaha\cache\cache_file_tag_resource_control_manager.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\saved_games\determinism_debug\determinism_debug_log.h"

/* ---------- constants */

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cache\\cache_file_tag_resource_control_manager.cpp"

/* ---------- public code */

void c_cache_file_tag_resource_data_access::initialize(s_cache_file_loaded_tags_header const * cache_file_tags_header)
{
	m_cache_file_tags_header = cache_file_tags_header;
	m_resource_gestalt_tag_index = cache_file_get_global_tag_index_from_header(cache_file_tags_header, 'zone');
}

void c_cache_file_tag_resource_data_access::dispose(s_cache_file_loaded_tags_header const * cache_file_tags_header)
{
	assert_tag_debug_untracked_jul_11_2011(30, m_cache_file_tags_header==cache_file_tags_header);
	m_cache_file_tags_header = NULL;
}

s_cache_file_loaded_tags_header const * c_cache_file_tag_resource_data_access::get_tags_header(void) const
{
	return m_cache_file_tags_header;
}

s_cache_file_resource_gestalt const * c_cache_file_tag_resource_data_access::get_gestalt(void) const
{
	s_cache_file_resource_gestalt const * gestalt = static_cast<s_cache_file_resource_gestalt const *>(
		cache_file_get_tag_from_header(m_cache_file_tags_header, 'zone', m_resource_gestalt_tag_index));
	return gestalt;
}

long c_cache_file_tag_resource_data_access::try_to_get_resource_handle_from_absolute_index(long resource_index) const
{
	long result = NONE;
	s_cache_file_tag_resource_data const * resource_control_data = get_gestalt()->resources.get_element(resource_index);
	if (resource_control_data->resource_handle_salt != NONE)
	{
		result = BUILD_DATUM_INDEX(resource_control_data->resource_handle_salt, resource_index);
	}
	return result;
}

long c_cache_file_tag_resource_data_access::get_resource_count(void) const
{
	return get_gestalt()->resources.count();
}

s_cache_file_tag_resource_data const * c_cache_file_tag_resource_data_access::get_resource_data(long resource_handle) const
{
	s_cache_file_resource_gestalt const * gestalt = get_gestalt();
	c_datum_index resource_index(resource_handle);
	s_cache_file_tag_resource_data const * resource_control_data = gestalt->resources.get_element(resource_index.get_absolute_index());
	assert_tag_debug_untracked_jul_11_2011(78, resource_control_data->resource_handle_salt==resource_index.get_identifier());
	return resource_control_data;
}

s_cache_file_tag_resource_data const * c_cache_file_tag_resource_data_access::try_to_get_resource_data(long resource_handle) const
{
	s_cache_file_resource_gestalt const * gestalt = get_gestalt();
	c_datum_index resource_index(resource_handle);
	s_cache_file_tag_resource_data const * result = NULL;
	s_cache_file_tag_resource_data const * resource_control_data = gestalt->resources.get_element(resource_index.get_absolute_index());
	if (resource_control_data->resource_handle_salt == resource_index.get_identifier())
	{
		result = resource_control_data;
	}
	return result;
}

void c_cache_file_tag_resource_data_combined_access::initialize(
	c_allocation_interface * allocator,
	c_cache_file_tag_resource_handle_remapper const * handle_remapper,
	long maximum_container_count)
{
	m_handle_remapper = handle_remapper;
	m_access_list = allocate_tracked_wrapped_array<c_cache_file_tag_resource_data_access>(
		allocator,
		maximum_container_count,
		"cache file tag resource access list");
}

void c_cache_file_tag_resource_data_combined_access::dispose(c_allocation_interface * allocator)
{
	free_wrapped_array(allocator, &m_access_list);
}

void c_cache_file_tag_resource_data_combined_access::add_cache_file(
	long container_index,
	s_cache_file_loaded_tags_header const * cache_file_tags_header,
	c_output_stream<s_cache_file_fixup_remap<long> > * out_resource_handle_fixups)
{
	c_cache_file_tag_resource_data_access * access = m_access_list.get_element(container_index);
	access->initialize(cache_file_tags_header);

	c_counting_output_stream<s_cache_file_fixup_remap<long> > counting_stream;
	dump_resource_handle_fixups(container_index, NULL, &counting_stream);
	out_resource_handle_fixups->ensure_capacity(counting_stream.get_count());
	dump_resource_handle_fixups(container_index, NULL, out_resource_handle_fixups);
}

void c_cache_file_tag_resource_data_combined_access::dump_resource_handle_fixups(
	long container_index,
	s_cache_file_loaded_tags_header const * cache_file_tags_header,
	c_output_stream<s_cache_file_fixup_remap<long> > * out_resource_handle_fixups) const
{
	c_cache_file_tag_resource_data_access const * access = m_access_list.get_element(container_index);
	for (long resource_index = 0; resource_index < access->get_resource_count(); ++resource_index)
	{
		long local_handle = access->try_to_get_resource_handle_from_absolute_index(resource_index);
		if (local_handle != NONE)
		{
			long global_handle = m_handle_remapper->map_local_handle_to_global_handle(container_index, local_handle);
			if (local_handle != global_handle)
			{
				out_resource_handle_fixups->write(make_cache_file_fixup(local_handle, global_handle));
			}
		}
	}
}

void c_cache_file_tag_resource_data_combined_access::remove_cache_file(
	long container_index,
	s_cache_file_loaded_tags_header const * cache_file_tags_header)
{
	m_access_list.get_element(container_index)->dispose(cache_file_tags_header);
}

s_cache_file_loaded_tags_header const * c_cache_file_tag_resource_data_combined_access::get_tags_header(long container_index) const
{
	return m_access_list.get_element(container_index)->get_tags_header();
}

s_cache_file_tag_resource_data const * c_cache_file_tag_resource_data_combined_access::get_resource_data(long global_handle) const
{
	s_cache_file_tag_resource_data const * resource_data = try_to_get_resource_data(global_handle);
	assert_tag_debug_untracked_jul_11_2011(180, resource_data);
	return resource_data;
}

s_cache_file_tag_resource_data const * c_cache_file_tag_resource_data_combined_access::try_to_get_resource_data(long global_handle) const
{
	long container_index = m_handle_remapper->get_global_handle_container_index(global_handle);
	long local_handle = m_handle_remapper->map_global_handle_to_local_handle(global_handle);
	return m_access_list.get_element(container_index)->try_to_get_resource_data(local_handle);
}

s_cache_file_resource_gestalt const * c_cache_file_tag_resource_data_combined_access::get_gestalt(long container_index) const
{
	return m_access_list[container_index].get_gestalt();
}

long c_cache_file_tag_resource_data_combined_access::get_resource_container_count(void) const
{
	return m_handle_remapper->get_actual_container_count();
}

bool c_cache_file_tag_resource_data_combined_access::verify_resource_and_owner(long global_handle, long owner_tag_index) const
{
	s_cache_file_tag_resource_data const * resource_data = try_to_get_resource_data(global_handle);
	return resource_data != NULL && resource_data->owner_tag.index == owner_tag_index;
}

void c_cache_file_tag_resource_combined_set::initialize(c_cache_file_tag_resource_handle_remapper const * handle_remapper)
{
	m_handle_remapper = handle_remapper;
}

c_wrapped_flags c_cache_file_tag_resource_combined_set::get_local_resource_set_mutable(long container_index)
{
	unsigned long dword_offset = get_local_resource_set_dword_offset(container_index);
	c_wrapped_flags result(
		m_resource_flags.get_elements() + dword_offset,
		m_handle_remapper->get_container_resource_count(container_index));
	return result;
}

bool c_cache_file_tag_resource_combined_set::test_resource(long global_handle) const
{
	long container_index = m_handle_remapper->get_global_handle_container_index(global_handle);
	long volume = m_handle_remapper->map_global_handle_to_local_handle(global_handle);
	unsigned long dword_offset = get_local_resource_set_dword_offset(container_index);
	c_const_wrapped_flags state(
		m_resource_flags.get_elements() + dword_offset,
		m_handle_remapper->get_container_resource_count(container_index));
	c_datum_index candidate(volume);
	bool result = state.test(candidate.get_absolute_index());
	return result;
}

unsigned long c_cache_file_tag_resource_combined_set::get_local_resource_set_dword_offset(long container_index) const
{
	unsigned long dword_offset = 0;
	for (long index = 0; index < container_index; ++index)
	{
		unsigned long resource_count = m_handle_remapper->get_container_resource_count(index);
		dword_offset += align_up(resource_count, 5) >> 5;
	}
	return dword_offset;
}

void c_cache_file_tag_resource_collector::collect_active_resources(
	c_cache_file_tag_resource_data_combined_access const * combined_access,
	s_scenario_zone_state const * zone_state,
	bool include_optional_resources,
	c_cache_file_tag_resource_combined_set * out_active_resources,
	c_wrapped_flags out_active_resource_owners)
{
	for (long container_index = 0; container_index < combined_access->get_resource_container_count(); ++container_index)
	{
		c_cache_file_zone_resource_collector collector(
			out_active_resources->get_local_resource_set_mutable(container_index),
			out_active_resource_owners,
			include_optional_resources,
			combined_access->get_tags_header(container_index));
		s_cache_file_resource_gestalt const * gestalt = combined_access->get_gestalt(container_index);
		if (gestalt->global_zone_manifest.empty())
		{
			collector.add_all_resources();
		}
		else
		{
			collector.add_all_zones(&gestalt->global_zone_manifest);
			collector.add_zone_mask(&gestalt->default_bsp_zone_manifests, zone_state->data[0]);
			collector.add_zone_mask(&gestalt->static_bsp_zone_manifests, zone_state->data[0]);
			collector.add_zone_mask(&gestalt->dynamic_bsp_zone_manifests, zone_state->data[1]);
			collector.add_zone_mask(&gestalt->designer_zone_manifests, zone_state->data[2]);
			collector.add_zone_mask(&gestalt->cinematic_zone_manifests, zone_state->data[3]);
			if (!zone_state->valid)
			{
				collector.add_all_zones(&gestalt->unattached_designer_zone_manifest);
			}
		}
	}
}

void c_cache_file_tag_resource_collector::collect_pending_resources(
	c_cache_file_tag_resource_data_combined_access const * combined_access,
	s_scenario_zone_state const * zone_state,
	bool include_optional_resources,
	c_cache_file_tag_resource_combined_set * out_pending_resources)
{
	for (long container_index = 0; container_index < combined_access->get_resource_container_count(); ++container_index)
	{
		c_cache_file_zone_resource_collector collector(
			out_pending_resources->get_local_resource_set_mutable(container_index),
			c_wrapped_flags(),
			include_optional_resources,
			combined_access->get_tags_header(container_index));
		s_cache_file_resource_gestalt const * gestalt = combined_access->get_gestalt(container_index);
		if (gestalt->global_zone_manifest.empty())
		{
			collector.add_all_resources();
		}
		else
		{
			collector.add_all_zones(&gestalt->global_zone_manifest);
			collector.add_zone_mask(&gestalt->default_bsp_zone_manifests, zone_state->data[4]);
			collector.add_zone_mask(&gestalt->static_bsp_zone_manifests, zone_state->data[4]);
			collector.add_zone_mask(&gestalt->dynamic_bsp_zone_manifests, zone_state->data[4]);
			collector.add_zone_mask(&gestalt->designer_zone_manifests, zone_state->data[5]);
			collector.add_zone_mask(&gestalt->cinematic_zone_manifests, zone_state->data[6]);
		}
	}
}

void c_cache_file_tag_resource_collector::mark_available_tags(
	c_cache_file_tag_resource_data_combined_access const * combined_access,
	bool include_optional_resources,
	unsigned long active_bsp_mask,
	unsigned long touched_bsp_mask,
	unsigned long active_designer_zone_mask,
	unsigned long active_cinematic_zone_mask,
	bool using_designer_zones,
	c_wrapped_flags out_available_tags)
{
	for (long container_index = 0; container_index < combined_access->get_resource_container_count(); ++container_index)
	{
		c_cache_file_zone_resource_collector collector(
			c_wrapped_flags(),
			out_available_tags,
			include_optional_resources,
			combined_access->get_tags_header(container_index));
		s_cache_file_resource_gestalt const * gestalt = combined_access->get_gestalt(container_index);
		if (gestalt->global_zone_manifest.empty())
		{
			collector.add_all_resources();
		}
		else
		{
			collector.add_zone_mask(&gestalt->default_bsp_zone_manifests, active_bsp_mask);
			collector.add_zone_mask(&gestalt->static_bsp_zone_manifests, active_bsp_mask);
			collector.add_zone_mask(&gestalt->dynamic_bsp_zone_manifests, touched_bsp_mask);
			collector.add_zone_mask(&gestalt->designer_zone_manifests, active_designer_zone_mask);
			collector.add_zone_mask(&gestalt->cinematic_zone_manifests, active_cinematic_zone_mask);
			collector.add_all_zones(&gestalt->global_zone_manifest);
			if (!using_designer_zones)
			{
				collector.add_all_zones(&gestalt->unattached_designer_zone_manifest);
			}
		}
	}
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
