#pragma once
#ifndef __TAG_RESOURCE_MANAGER_SIMPLE_H__
#define __TAG_RESOURCE_MANAGER_SIMPLE_H__

/* ---------- headers */

#include "foundation\threadlib\multithreading\datatypes\reference_count.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\tag_files\tag_file_backend_resource_manager.h"
#include "omaha\tag_files\tag_resource_manager_simple_cache_datum_handler.h"
#include "omaha\tag_files\tag_resource_runtime.h"

/* ---------- constants */

/* ---------- definitions */

class c_tag_file_backend_resource_datum_handler_simple :
	public c_tag_file_backend_resource_datum_handler_base
{
public:
	c_tag_file_backend_resource_datum_handler_simple(
		c_tag_resource_runtime_global_handle_allocator * handle_allocator,
		c_tag_file_backend_resource_manager_interface * resource_manager,
		c_tag_file_backend_resource_io_arena_interface * resource_io_arena);
	virtual void initialize(c_tag_resource_runtime_listener * listener, c_tag_file_backend_resource_datum_reference_tracker * reference_tracker);
	virtual void dispose(void);
	virtual c_tag_resource_runtime_global_handle_allocator * set_handle_allocator(c_tag_resource_runtime_global_handle_allocator * new_handle_allocator);
	virtual c_tag_file_backend_resource_cache_file_datum_handler * get_cache_file_datum_handler(void);
	virtual unsigned long get_maximum_possible_resource_count(void);
	virtual bool resource_is_tracked(long resource_handle);
	virtual bool untracked_resource_available(long resource_handle);
	virtual void * get_untracked_resource_data(long resource_handle);
	virtual unsigned long get_resource_tracked_size(long resource_handle);
	virtual long allocate_uninitialized_resource(s_tag_resource_definition const * definition);
	virtual void free_resource(long resource_handle, s_tag_resource_definition const * definition);
	virtual void commit_resource(long resource_owner, long resource_handle, s_tag_resource_definition const * definition);
	virtual void set_resource_owner(long resource_handle, s_tag_resource_definition const * definition, long resource_owner);
	virtual bool save_tracked_state(c_persist_stream * stream, c_tag_resource_definition_dictionary * definition_dictionary);
	virtual bool restore_tracked_state(c_persist_stream * stream, c_tag_resource_definition_dictionary * definition_dictionary);
	virtual void report_tracked_state(c_formatted_output * output);
	void set_cache_file_output(c_allocation_interface * allocator, c_cache_file_builder_tag_resource_output * cache_file_output);
	void close_cache_file_output(void);

private:
	c_tag_resource_runtime_global_handle_allocator * m_handle_allocator;
	c_reference_count<unsigned long> m_allocated_resource_count;
	c_tag_resource_runtime_listener * m_listener;
	c_tag_file_backend_resource_datum_reference_tracker * m_reference_tracker;
	c_tag_file_backend_resource_io_arena_interface * m_resource_io_arena;
	c_typed_opaque_data<c_tag_file_backend_resource_cache_file_datum_handler_simple, 1060, 4> m_cache_datum_handler;
};

class c_tag_resource_runtime_manager_simple :
	public c_tag_resource_runtime_manager
{
public:
	c_tag_resource_runtime_manager_simple(
		c_tag_resource_runtime_global_handle_allocator * handle_allocator,
		c_tag_file_backend_resource_manager_interface * resource_manager,
		c_tag_file_backend_resource_io_arena_interface * resource_io_arena);
	virtual void initialize(c_tag_resource_runtime_listener * listener, c_tag_resource_prediction_atom_generator * prediction_atom_generator);
	virtual void dispose(void);
	virtual void idle(void);
	virtual void pump_io(void);
	virtual c_tag_resource_runtime_global_handle_allocator * set_handle_allocator(c_tag_resource_runtime_global_handle_allocator * new_handle_allocator);
	virtual void report_memory_usage(c_formatted_output * output);
	virtual void report_memory_brief(c_wrapped_array<char> buffer, c_tag_group_dictionary * group_dictionary);
	virtual void stagnate_deferred_resources(void);
	virtual void refresh_deferred_resources(void);
	virtual void set_runtime_toggle(e_tag_resource_runtime_toggle toggle, bool enabled);
	virtual void fire_signal(e_tag_resource_runtime_signal signal);
	virtual void begin_zone_set_change(void);
	virtual void commit_zone_set_change(void);
	virtual void load_required_data_only_blocking(void);
	virtual void update_required_data_assuming_incremental_changes(void);
	virtual void unload_everything(void);
	virtual void unload_all_tracked_resources(void);
	virtual void prepare_for_tag_reload(void);
	virtual void prepare_for_zone_set_tag_reload(void);
	virtual void try_to_buyback_memory(unsigned long memory_size);
	virtual bool need_to_predict_resources(void);
	virtual void const * lock_for_query(long resource_handle, c_basic_buffer<void> scratch_buffer);
	virtual void unlock_from_query(long resource_handle, void const * query_lock_address);
	virtual bool resource_available(long resource_handle);
	virtual void * get_resource_data(long resource_handle);
	virtual bool resource_has_any_optional_data(long resource_handle);
	virtual bool resource_test_access_state(long resource_handle, e_tag_resource_access_state_bit access_state_bit);
	virtual c_tag_file_backend_resource_cache_file_datum_handler * get_cache_file_datum_handler(void);
	virtual bool resource_is_tracked(long resource_handle);
	virtual bool untracked_resource_available(long resource_handle);
	virtual void * get_untracked_resource_data(long resource_handle);
	virtual unsigned long get_resource_tracked_size(long resource_handle);
	virtual long allocate_uninitialized_resource(s_tag_resource_definition const * definition);
	virtual void free_resource(long resource_handle, s_tag_resource_definition const * definition);
	virtual void commit_resource(long resource_owner, long resource_handle, s_tag_resource_definition const * definition);
	virtual void set_resource_owner(long resource_handle, s_tag_resource_definition const * definition, long resource_owner);
	virtual bool resource_stream_async(long resource_handle, unsigned long offset, unsigned long size, c_basic_buffer<void> buffer, c_asynchronous_io_marker * io_marker);
	virtual void prepare_for_new_map(void);
	virtual void resource_unload(long resource_handle);
	virtual long get_global_prediction_owner(void);
	virtual long allocate_prediction_owner(void);
	virtual void demand_optional_resources(c_tag_resource_demand_callback * demand_callback, bool blocking);
	virtual void lock_for_game(void);
	virtual void unlock_for_game(void);
	virtual bool locked_for_game_UGLY(void);
	virtual void lock_for_render(void);
	virtual s_resource_access_cookie * unlock_for_render_access(void);
	virtual void unlock_for_render_gpu_usage(s_resource_access_cookie * access_cookie);
	virtual bool current_thread_has_access_UGLY(void);
	virtual c_tag_resource_runtime_collector * begin_prediction_collection(void);
	virtual long end_prediction_collection(c_tag_resource_runtime_collector * collector);
	virtual unsigned __int64 get_resource_snapshot(long resource_handle);
	virtual bool all_resource_snapshots_valid(c_wrapped_array<unsigned __int64 const> const snapshots);
	virtual c_basic_buffer<void> try_to_steal_memory(unsigned long memory_size);
	virtual void return_memory(c_basic_buffer<void> buffer);
	virtual bool save_tracked_state(c_persist_stream * stream, c_tag_resource_definition_dictionary * definition_dictionary);
	virtual bool restore_tracked_state(c_persist_stream * stream, c_tag_resource_definition_dictionary * definition_dictionary);
	virtual void report_tracked_state(c_formatted_output * output);
	virtual void demand_resource(long resource_handle);
	void set_cache_file_output(c_allocation_interface * allocator, c_cache_file_builder_tag_resource_output * cache_file_output);
	void close_cache_file_output(void);

private:
	c_tag_file_backend_resource_datum_handler_simple m_resource_datum_handler;
	c_reference_count<unsigned long> m_access_cache_reference_count;
};

class c_tag_resource_persist_manager_simple :
	public c_tag_resource_persist_reader,
	public c_tag_resource_persist_writer
{
public:
	virtual bool resource_is_cached_for_xsync(s_tag_resource const * resource);
	virtual unsigned long get_xsync_state_version(void);
	virtual bool save_xsync_state(c_allocation_interface * allocator, s_tag_resource const * resource, c_persist_stream * stream);
	virtual bool restore_xsync_state_and_register(unsigned long version, s_tag_resource * resource, c_persist_stream * stream);
	virtual bool resource_available(s_tag_resource const * resource);
	virtual void * get_mutable_resource_data(s_tag_resource const * resource);
	virtual bool allocate_resource(s_tag_resource * resource);
	virtual void free_resource(s_tag_resource * resource);
	virtual bool matches_tag_allocator(c_tag_allocator * allocator);
	virtual bool reassign_xsync_state(s_tag_resource * destination_resource, s_tag_resource * source_resource);
	virtual void * get_resource_data(s_tag_resource const * resource);
};

class c_default_tag_resource_simple_runtime_allocator :
	public c_tag_resource_runtime_global_handle_allocator
{
public:
	virtual long allocate_editable_resource_handle(s_tag_resource_definition const * definition);
	virtual void * get_resource_pointer(long resource_handle);
	virtual void free_resource_handle(long resource_handle, s_tag_resource_definition const * definition);
	virtual long allocate_data_array_resource_handle(s_tag_resource_definition const * definition, long element_count);
	virtual void convert_untracked_resource_to_tracked(long resource_handle, s_tag_resource_definition const * definition);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_RESOURCE_MANAGER_SIMPLE_H__

