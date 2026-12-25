#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\tag_files\\tag_resource_manager_simple.cpp"

/* ---------- headers */

#include "omaha\tag_files\tag_resource_manager_simple.h"

#include <limits.h>
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "omaha\tag_files\tag_api_interop.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_tag_resource_runtime_manager_simple::c_tag_resource_runtime_manager_simple(
	c_tag_resource_runtime_global_handle_allocator * handle_allocator,
	c_tag_file_backend_resource_manager_interface * resource_manager,
	c_tag_file_backend_resource_io_arena_interface * resource_io_arena) :
	m_resource_datum_handler(handle_allocator, resource_manager, resource_io_arena)
{
}

void c_tag_resource_runtime_manager_simple::initialize(c_tag_resource_runtime_listener * listener, c_tag_resource_prediction_atom_generator * prediction_atom_generator)
{
	assert_tag_debug_untracked_jul_11_2011(40, m_access_cache_reference_count.unlocked());
	m_resource_datum_handler.initialize(listener, NULL);
}

void c_tag_resource_runtime_manager_simple::dispose(void)
{
	assert_tag_debug_untracked_jul_11_2011(49, m_access_cache_reference_count.unlocked());
	m_resource_datum_handler.dispose();
}

void c_tag_resource_runtime_manager_simple::idle(void)
{
}

void c_tag_resource_runtime_manager_simple::pump_io(void)
{
}

c_tag_resource_runtime_global_handle_allocator * c_tag_resource_runtime_manager_simple::set_handle_allocator(c_tag_resource_runtime_global_handle_allocator * new_handle_allocator)
{
	return m_resource_datum_handler.set_handle_allocator(new_handle_allocator);
}

void c_tag_resource_runtime_manager_simple::report_memory_usage(c_formatted_output * output)
{
}

void c_tag_resource_runtime_manager_simple::report_memory_brief(c_wrapped_array<char> buffer, c_tag_group_dictionary * group_dictionary)
{
}

void c_tag_resource_runtime_manager_simple::stagnate_deferred_resources(void)
{
}

void c_tag_resource_runtime_manager_simple::refresh_deferred_resources(void)
{
}

void c_tag_resource_runtime_manager_simple::set_runtime_toggle(e_tag_resource_runtime_toggle toggle, bool enabled)
{
}

void c_tag_resource_runtime_manager_simple::fire_signal(e_tag_resource_runtime_signal signal)
{
}

void c_tag_resource_runtime_manager_simple::begin_zone_set_change(void)
{
}

void c_tag_resource_runtime_manager_simple::commit_zone_set_change(void)
{
}

void c_tag_resource_runtime_manager_simple::load_required_data_only_blocking(void)
{
}

void c_tag_resource_runtime_manager_simple::update_required_data_assuming_incremental_changes(void)
{
}

void c_tag_resource_runtime_manager_simple::unload_everything(void)
{
}

void c_tag_resource_runtime_manager_simple::unload_all_tracked_resources(void)
{
}

void c_tag_resource_runtime_manager_simple::prepare_for_tag_reload(void)
{
}

void c_tag_resource_runtime_manager_simple::prepare_for_zone_set_tag_reload(void)
{
}

void c_tag_resource_runtime_manager_simple::try_to_buyback_memory(unsigned long memory_size)
{
}

bool c_tag_resource_runtime_manager_simple::need_to_predict_resources(void)
{
	return false;
}

void const * c_tag_resource_runtime_manager_simple::lock_for_query(long resource_handle, c_basic_buffer<void> scratch_buffer)
{
	return m_resource_datum_handler.get_untracked_resource_data(resource_handle);
}

void c_tag_resource_runtime_manager_simple::unlock_from_query(long resource_handle, void const * query_lock_address)
{
	assert_tag_debug_untracked_jul_11_2011(206, query_lock_address==m_resource_datum_handler.get_untracked_resource_data(resource_handle));
}

bool c_tag_resource_runtime_manager_simple::resource_available(long resource_handle)
{
	return m_resource_datum_handler.untracked_resource_available(resource_handle);
}

void * c_tag_resource_runtime_manager_simple::get_resource_data(long resource_handle)
{
	return m_resource_datum_handler.get_untracked_resource_data(resource_handle);
}

bool c_tag_resource_runtime_manager_simple::resource_has_any_optional_data(long resource_handle)
{
	return false;
}

bool c_tag_resource_runtime_manager_simple::resource_test_access_state(long resource_handle, e_tag_resource_access_state_bit access_state_bit)
{
	return false;
}

c_tag_file_backend_resource_cache_file_datum_handler * c_tag_resource_runtime_manager_simple::get_cache_file_datum_handler(void)
{
	return m_resource_datum_handler.get_cache_file_datum_handler();
}

bool c_tag_resource_runtime_manager_simple::resource_is_tracked(long resource_handle)
{
	return m_resource_datum_handler.resource_is_tracked(resource_handle);
}

bool c_tag_resource_runtime_manager_simple::untracked_resource_available(long resource_handle)
{
	return m_resource_datum_handler.untracked_resource_available(resource_handle);
}

void * c_tag_resource_runtime_manager_simple::get_untracked_resource_data(long resource_handle)
{
	return m_resource_datum_handler.get_untracked_resource_data(resource_handle);
}

unsigned long c_tag_resource_runtime_manager_simple::get_resource_tracked_size(long resource_handle)
{
	return m_resource_datum_handler.get_resource_tracked_size(resource_handle);
}

long c_tag_resource_runtime_manager_simple::allocate_uninitialized_resource(s_tag_resource_definition const * definition)
{
	return m_resource_datum_handler.allocate_uninitialized_resource(definition);
}

void c_tag_resource_runtime_manager_simple::free_resource(long resource_handle, s_tag_resource_definition const * definition)
{
	m_resource_datum_handler.free_resource(resource_handle, definition);
}

void c_tag_resource_runtime_manager_simple::commit_resource(long resource_owner, long resource_handle, s_tag_resource_definition const * definition)
{
	m_resource_datum_handler.commit_resource(resource_owner, resource_handle, definition);
}

void c_tag_resource_runtime_manager_simple::set_resource_owner(long resource_handle, s_tag_resource_definition const * definition, long resource_owner)
{
}

bool c_tag_resource_runtime_manager_simple::resource_stream_async(long resource_handle, unsigned long offset, unsigned long size, c_basic_buffer<void> buffer, c_asynchronous_io_marker * io_marker)
{
	return false;
}

void c_tag_resource_runtime_manager_simple::prepare_for_new_map(void)
{
}

void c_tag_resource_runtime_manager_simple::resource_unload(long resource_handle)
{
	halt_tag_debug_untracked_jul_11_2011(305, "unreachable");
}

long c_tag_resource_runtime_manager_simple::get_global_prediction_owner(void)
{
	return NONE;
}

long c_tag_resource_runtime_manager_simple::allocate_prediction_owner(void)
{
	return NONE;
}

void c_tag_resource_runtime_manager_simple::demand_optional_resources(c_tag_resource_demand_callback * demand_callback, bool blocking)
{
}

void c_tag_resource_runtime_manager_simple::lock_for_game(void)
{
}

void c_tag_resource_runtime_manager_simple::unlock_for_game(void)
{
}

bool c_tag_resource_runtime_manager_simple::locked_for_game_UGLY(void)
{
	return false;
}

void c_tag_resource_runtime_manager_simple::lock_for_render(void)
{
}

s_resource_access_cookie * c_tag_resource_runtime_manager_simple::unlock_for_render_access(void)
{
	return NULL;
}

void c_tag_resource_runtime_manager_simple::unlock_for_render_gpu_usage(s_resource_access_cookie * access_cookie)
{
}

bool c_tag_resource_runtime_manager_simple::current_thread_has_access_UGLY(void)
{
	return true;
}

c_tag_resource_runtime_collector * c_tag_resource_runtime_manager_simple::begin_prediction_collection(void)
{
	return NULL;
}

long c_tag_resource_runtime_manager_simple::end_prediction_collection(c_tag_resource_runtime_collector * collector)
{
	return NONE;
}

unsigned __int64 c_tag_resource_runtime_manager_simple::get_resource_snapshot(long resource_handle)
{
	return 0;
}

bool c_tag_resource_runtime_manager_simple::all_resource_snapshots_valid(c_wrapped_array<unsigned __int64 const> const snapshots)
{
	bool all_valid = true;

	for (long snapshot_index = 0, snapshot_count = snapshots.count(); snapshot_index < snapshot_count; snapshot_index++)
	{
		all_valid = snapshots[snapshot_index] == 0;
		if (!all_valid)
		{
			break;
		}
	}

	return all_valid;
}

c_basic_buffer<void> c_tag_resource_runtime_manager_simple::try_to_steal_memory(unsigned long memory_size)
{
	return c_basic_buffer<void>();
}

void c_tag_resource_runtime_manager_simple::return_memory(c_basic_buffer<void> buffer)
{
	assert_tag_debug_untracked_jul_11_2011(414, buffer.empty());
}

bool c_tag_resource_runtime_manager_simple::save_tracked_state(c_persist_stream * stream, c_tag_resource_definition_dictionary * definition_dictionary)
{
	return m_resource_datum_handler.save_tracked_state(stream, definition_dictionary);
}

bool c_tag_resource_runtime_manager_simple::restore_tracked_state(c_persist_stream * stream, c_tag_resource_definition_dictionary * definition_dictionary)
{
	return m_resource_datum_handler.restore_tracked_state(stream, definition_dictionary);
}

void c_tag_resource_runtime_manager_simple::report_tracked_state(c_formatted_output * output)
{
	m_resource_datum_handler.report_tracked_state(output);
}

void c_tag_resource_runtime_manager_simple::demand_resource(long resource_handle)
{
}

void c_tag_resource_runtime_manager_simple::set_cache_file_output(c_allocation_interface * allocator, c_cache_file_builder_tag_resource_output * cache_file_output)
{
	m_resource_datum_handler.set_cache_file_output(allocator, cache_file_output);
}

void c_tag_resource_runtime_manager_simple::close_cache_file_output(void)
{
	m_resource_datum_handler.close_cache_file_output();
}

c_tag_file_backend_resource_datum_handler_simple::c_tag_file_backend_resource_datum_handler_simple(
	c_tag_resource_runtime_global_handle_allocator * handle_allocator,
	c_tag_file_backend_resource_manager_interface * resource_manager,
	c_tag_file_backend_resource_io_arena_interface * resource_io_arena) :
	m_handle_allocator(handle_allocator),
	m_resource_io_arena(resource_io_arena)
{
	assert_tag_debug_untracked_jul_11_2011(465, m_handle_allocator);

	if (resource_manager)
	{
		resource_manager->set_datum_handler(this);
	}
}

void c_tag_file_backend_resource_datum_handler_simple::initialize(c_tag_resource_runtime_listener * listener, c_tag_file_backend_resource_datum_reference_tracker * reference_tracker)
{
	m_listener = listener;
	m_reference_tracker = reference_tracker;
}

void c_tag_file_backend_resource_datum_handler_simple::dispose(void)
{
	if (m_cache_datum_handler.alive())
	{
		m_cache_datum_handler.get()->dispose(m_reference_tracker);
	}

	m_reference_tracker = NULL;
	m_listener = NULL;
}

c_tag_resource_runtime_global_handle_allocator * c_tag_file_backend_resource_datum_handler_simple::set_handle_allocator(c_tag_resource_runtime_global_handle_allocator * new_handle_allocator)
{
	assert_tag_debug_untracked_jul_11_2011(501, new_handle_allocator);
	assert_tag_debug_untracked_jul_11_2011(502, m_allocated_resource_count.unlocked());

	c_tag_resource_runtime_global_handle_allocator * old_handle_allocator = m_handle_allocator;
	m_handle_allocator = new_handle_allocator;

	return old_handle_allocator;
}

c_tag_file_backend_resource_cache_file_datum_handler * c_tag_file_backend_resource_datum_handler_simple::get_cache_file_datum_handler(void)
{
	return m_cache_datum_handler.try_and_get();
}

unsigned long c_tag_file_backend_resource_datum_handler_simple::get_maximum_possible_resource_count(void)
{
	return SHRT_MAX;
}

bool c_tag_file_backend_resource_datum_handler_simple::resource_is_tracked(long resource_handle)
{
	return m_cache_datum_handler.alive() ? m_cache_datum_handler.get()->resource_is_tracked(resource_handle) : false;
}

bool c_tag_file_backend_resource_datum_handler_simple::untracked_resource_available(long resource_handle)
{
	return resource_handle != NONE;
}

void * c_tag_file_backend_resource_datum_handler_simple::get_untracked_resource_data(long resource_handle)
{
	return m_handle_allocator->get_resource_pointer(resource_handle);
}

unsigned long c_tag_file_backend_resource_datum_handler_simple::get_resource_tracked_size(long resource_handle)
{
	return m_cache_datum_handler.get()->get_pageable_memory_size(resource_handle) + m_cache_datum_handler.get()->get_optional_memory_size(resource_handle);
}

long c_tag_file_backend_resource_datum_handler_simple::allocate_uninitialized_resource(s_tag_resource_definition const * definition)
{
	long resource_handle = m_handle_allocator->allocate_editable_resource_handle(definition);

	if (resource_handle != NONE && m_reference_tracker)
	{
		m_reference_tracker->begin_tracking_resource(resource_handle, true);
	}

	return resource_handle;
}

void c_tag_file_backend_resource_datum_handler_simple::free_resource(long resource_handle, s_tag_resource_definition const * definition)
{
	if (resource_handle != NONE)
	{
		if (m_reference_tracker && !resource_is_tracked(resource_handle))
		{
			m_reference_tracker->unload_resource(resource_handle);
			m_reference_tracker->end_tracking_resource(resource_handle);
		}
		else if (m_cache_datum_handler.alive())
		{
			assert_tag_debug_untracked_jul_11_2011(576, m_reference_tracker);
			m_cache_datum_handler.get()->resource_dispose(m_reference_tracker, resource_handle);
		}

		m_handle_allocator->free_resource_handle(resource_handle, definition);
	}
}

void c_tag_file_backend_resource_datum_handler_simple::commit_resource(long resource_owner, long resource_handle, s_tag_resource_definition const * definition)
{
	if (m_cache_datum_handler.alive())
	{
		assert_tag_debug_untracked_jul_11_2011(593, m_reference_tracker);
		assert_tag_debug_untracked_jul_11_2011(594, !resource_is_tracked(resource_handle));

		m_reference_tracker->end_tracking_resource(resource_handle);

		void const * resource_data = get_untracked_resource_data(resource_handle);
		bool success = m_cache_datum_handler.get()->commit_resource_datum(resource_owner, resource_handle, resource_data, definition);

		if (success)
		{
			m_handle_allocator->convert_untracked_resource_to_tracked(resource_handle, definition);

			if (!definition->streamed())
			{
				m_reference_tracker->begin_tracking_resource(resource_handle, false);
				m_reference_tracker->set_resource_needs_byteswapping(resource_handle, m_cache_datum_handler.get()->resource_needs_byteswapping(resource_handle));
			}

			assert_tag_debug_untracked_jul_11_2011(612, resource_is_tracked(resource_handle));
		}
		else
		{
			m_reference_tracker->begin_tracking_resource(resource_handle, true);
			assert_tag_debug_untracked_jul_11_2011(617, !resource_is_tracked(resource_handle));
		}
	}
}

void c_tag_file_backend_resource_datum_handler_simple::set_resource_owner(long resource_handle, s_tag_resource_definition const * definition, long resource_owner)
{
}

bool c_tag_file_backend_resource_datum_handler_simple::save_tracked_state(c_persist_stream * stream, c_tag_resource_definition_dictionary * definition_dictionary)
{
	return m_cache_datum_handler.alive() ? m_cache_datum_handler.get()->save_tracked_state(stream, definition_dictionary) : false;
}

bool c_tag_file_backend_resource_datum_handler_simple::restore_tracked_state(c_persist_stream * stream, c_tag_resource_definition_dictionary * definition_dictionary)
{
	return m_cache_datum_handler.alive() ? m_cache_datum_handler.get()->restore_tracked_state(m_reference_tracker, stream, definition_dictionary) : false;
}

void c_tag_file_backend_resource_datum_handler_simple::report_tracked_state(c_formatted_output * output)
{
	if (m_cache_datum_handler.alive())
	{
		m_cache_datum_handler.get()->report_tracked_state(output);
	}
}

void c_tag_file_backend_resource_datum_handler_simple::set_cache_file_output(c_allocation_interface * allocator, c_cache_file_builder_tag_resource_output * cache_file_output)
{
	assert_tag_debug_untracked_jul_11_2011(636, !m_cache_datum_handler.alive());
	assert_tag_debug_untracked_jul_11_2011(637, m_resource_io_arena);

	m_cache_datum_handler.construct(allocator, m_listener, cache_file_output, m_resource_io_arena);
}

void c_tag_file_backend_resource_datum_handler_simple::close_cache_file_output(void)
{
	assert_tag_debug_untracked_jul_11_2011(646, m_cache_datum_handler.alive());

	m_cache_datum_handler.get()->close();
}

bool c_tag_resource_persist_manager_simple::resource_is_cached_for_xsync(s_tag_resource const * resource)
{
	return false;
}

unsigned long c_tag_resource_persist_manager_simple::get_xsync_state_version(void)
{
	return static_cast<unsigned long>(NONE);
}

bool c_tag_resource_persist_manager_simple::save_xsync_state(c_allocation_interface * allocator, s_tag_resource const * resource, c_persist_stream * stream)
{
	return false;
}

bool c_tag_resource_persist_manager_simple::restore_xsync_state_and_register(unsigned long version, s_tag_resource * resource, c_persist_stream * stream)
{
	return false;
}

bool c_tag_resource_persist_manager_simple::resource_available(s_tag_resource const * resource)
{
	return tag_resource_untracked_available(resource);
}

void * c_tag_resource_persist_manager_simple::get_mutable_resource_data(s_tag_resource const * resource)
{
	return tag_resource_untracked_available(resource) ? tag_resource_get_untracked_data(resource) : NULL;
}

bool c_tag_resource_persist_manager_simple::allocate_resource(s_tag_resource * resource)
{
	return tag_resource_allocate_uninitialized(resource);
}

void c_tag_resource_persist_manager_simple::free_resource(s_tag_resource * resource)
{
	tag_resource_destroy(resource);
}

bool c_tag_resource_persist_manager_simple::matches_tag_allocator(c_tag_allocator * allocator)
{
	return true;
}

bool c_tag_resource_persist_manager_simple::reassign_xsync_state(s_tag_resource * destination_resource, s_tag_resource * source_resource)
{
	return false;
}

void * c_tag_resource_persist_manager_simple::get_resource_data(s_tag_resource const * resource)
{
	return tag_resource_untracked_available(resource) ? tag_resource_get_untracked_data(resource) : NULL;
}

long c_default_tag_resource_simple_runtime_allocator::allocate_editable_resource_handle(s_tag_resource_definition const * definition)
{
	void * address = tag_memory_realloc(NULL, definition->get_resource_size(), definition->get_alignment_bits(), NULL, NULL, 0);

	return ~reinterpret_cast<long>(address);
}

void * c_default_tag_resource_simple_runtime_allocator::get_resource_pointer(long resource_handle)
{
	return reinterpret_cast<void *>(~resource_handle);
}

void c_default_tag_resource_simple_runtime_allocator::free_resource_handle(long resource_handle, s_tag_resource_definition const * definition)
{
	void * address = get_resource_pointer(resource_handle);

	tag_memory_free(address, definition->get_alignment_bits());
}

long c_default_tag_resource_simple_runtime_allocator::allocate_data_array_resource_handle(s_tag_resource_definition const * definition, long element_count)
{
	halt_tag_debug_untracked_jul_11_2011(762, "unsupported!");

	return NONE;
}

void c_default_tag_resource_simple_runtime_allocator::convert_untracked_resource_to_tracked(long resource_handle, s_tag_resource_definition const * definition)
{
	halt_tag_debug_untracked_jul_11_2011(786, "unsupported");
}

/* ---------- private code */
