#pragma once
#ifndef __TAG_RESOURCE_RUNTIME_H__
#define __TAG_RESOURCE_RUNTIME_H__

/* ---------- headers */

#include "omaha\memory\wrapped_arrays.h"
#include "omaha\tag_files\tag_resource_cache_access_cache.h"

/* ---------- constants */

enum e_tag_resource_runtime_toggle
{
    _tag_resource_runtime_toggle_first = 0,
};

enum e_tag_resource_runtime_signal
{
    _tag_resource_runtime_signal_first = 0,
};

/* ---------- definitions */

struct s_tag_group;
struct s_tag_resource_definition;
struct s_tag_resource_location_handle_struct;

class c_tag_resource_runtime_active_set
{
public:
    virtual bool any_resources_active(void) const = 0;
    virtual bool is_resource_required(long resource_owner, long external_resource_handle) const = 0;
    virtual bool is_resource_deferred(long resource_owner, long external_resource_handle) const = 0;
    virtual bool is_resource_pending(long resource_owner, long external_resource_handle) const = 0;
    virtual bool describe_active_set(c_wrapped_array<char> description) const = 0;
};

class c_tag_resource_runtime_listener
{
public:
    virtual long lookup_resource_owner(s_tag_group const * group, char const * name) = 0;
    virtual bool resource_owner_is_reloading(long resource_owner) = 0;
    virtual bool describe_resource_owner(long resource_owner, s_tag_group const ** out_group, c_wrapped_array<char> out_description) = 0;
    virtual c_tag_resource_runtime_active_set const * get_resource_active_set_dont_cache(void) = 0;
    virtual bool register_resource(long resource_owner, long external_resource_handle, s_tag_resource_definition const * definition, void * root_address) = 0;
    virtual void unregister_resource(long resource_owner, long external_resource_handle, s_tag_resource_definition const * definition, void * root_address) = 0;
};

class c_tag_resource_control_datum_visitor
{
public:
    virtual void visit(s_tag_resource_location_handle_struct * page_handle, unsigned long resource_owner, long external_resource_handle, s_tag_group const * group) = 0;
};

class c_allocation_interface;
class c_asynchronous_io_marker;
class c_formatted_output;
class c_persist_stream;
class c_tag_allocator;
class c_tag_file_backend_resource_cache_file_datum_handler;
class c_tag_group_dictionary;
class c_tag_resource_definition_dictionary;
class c_tag_resource_demand_callback;
class c_tag_resource_prediction_atom_generator;
class c_tag_resource_runtime_collector;
struct s_resource_access_cookie;
struct s_tag_resource;

class c_tag_resource_runtime_global_handle_allocator
{
public:
	virtual long allocate_editable_resource_handle(s_tag_resource_definition const * definition) = 0;
	virtual void * get_resource_pointer(long resource_handle) = 0;
	virtual void free_resource_handle(long resource_handle, s_tag_resource_definition const * definition) = 0;
	virtual long allocate_data_array_resource_handle(s_tag_resource_definition const * definition, long element_count) = 0;
	virtual void convert_untracked_resource_to_tracked(long resource_handle, s_tag_resource_definition const * definition) = 0;
	virtual bool save_tracked_state(c_persist_stream * stream, c_tag_resource_definition_dictionary * definition_dictionary);
	virtual bool load_tracked_state(c_persist_stream * stream, c_tag_resource_definition_dictionary * definition_dictionary);
};

class c_tag_resource_runtime_manager
{
public:
	virtual void initialize(c_tag_resource_runtime_listener * listener, c_tag_resource_prediction_atom_generator * prediction_atom_generator) = 0;
	virtual void dispose(void) = 0;
	virtual void idle(void) = 0;
	virtual void pump_io(void) = 0;
	virtual c_tag_resource_runtime_global_handle_allocator * set_handle_allocator(c_tag_resource_runtime_global_handle_allocator * new_handle_allocator) = 0;
	virtual void report_memory_usage(c_formatted_output * output) = 0;
	virtual void report_memory_brief(c_wrapped_array<char> buffer, c_tag_group_dictionary * group_dictionary) = 0;
	virtual void stagnate_deferred_resources(void) = 0;
	virtual void refresh_deferred_resources(void) = 0;
	virtual void set_runtime_toggle(e_tag_resource_runtime_toggle toggle, bool enabled) = 0;
	virtual void fire_signal(e_tag_resource_runtime_signal signal) = 0;
	virtual void begin_zone_set_change(void) = 0;
	virtual void commit_zone_set_change(void) = 0;
	virtual void load_required_data_only_blocking(void) = 0;
	virtual void update_required_data_assuming_incremental_changes(void) = 0;
	virtual void unload_everything(void) = 0;
	virtual void unload_all_tracked_resources(void) = 0;
	virtual void prepare_for_tag_reload(void) = 0;
	virtual void prepare_for_zone_set_tag_reload(void) = 0;
	virtual void try_to_buyback_memory(unsigned long memory_size) = 0;
	virtual bool need_to_predict_resources(void) = 0;
	virtual void const * lock_for_query(long resource_handle, c_basic_buffer<void> scratch_buffer) = 0;
	virtual void unlock_from_query(long resource_handle, void const * query_lock_address) = 0;
	virtual bool resource_available(long resource_handle) = 0;
	virtual void * get_resource_data(long resource_handle) = 0;
	virtual bool resource_has_any_optional_data(long resource_handle) = 0;
	virtual bool resource_test_access_state(long resource_handle, e_tag_resource_access_state_bit access_state_bit) = 0;
	virtual c_tag_file_backend_resource_cache_file_datum_handler * get_cache_file_datum_handler(void) = 0;
	virtual bool resource_is_tracked(long resource_handle) = 0;
	virtual bool untracked_resource_available(long resource_handle) = 0;
	virtual void * get_untracked_resource_data(long resource_handle) = 0;
	virtual unsigned long get_resource_tracked_size(long resource_handle) = 0;
	virtual long allocate_uninitialized_resource(s_tag_resource_definition const * definition) = 0;
	virtual void free_resource(long resource_handle, s_tag_resource_definition const * definition) = 0;
	virtual void commit_resource(long resource_owner, long resource_handle, s_tag_resource_definition const * definition) = 0;
	virtual void set_resource_owner(long resource_handle, s_tag_resource_definition const * definition, long resource_owner) = 0;
	virtual bool resource_stream_async(long resource_handle, unsigned long offset, unsigned long size, c_basic_buffer<void> buffer, c_asynchronous_io_marker * io_marker) = 0;
	virtual void prepare_for_new_map(void) = 0;
	virtual void resource_unload(long resource_handle) = 0;
	virtual long get_global_prediction_owner(void) = 0;
	virtual long allocate_prediction_owner(void) = 0;
	virtual void demand_optional_resources(c_tag_resource_demand_callback * demand_callback, bool blocking) = 0;
	virtual void lock_for_game(void) = 0;
	virtual void unlock_for_game(void) = 0;
	virtual bool locked_for_game_UGLY(void) = 0;
	virtual void lock_for_render(void) = 0;
	virtual s_resource_access_cookie * unlock_for_render_access(void) = 0;
	virtual void unlock_for_render_gpu_usage(s_resource_access_cookie * access_cookie) = 0;
	virtual bool current_thread_has_access_UGLY(void) = 0;
	virtual c_tag_resource_runtime_collector * begin_prediction_collection(void) = 0;
	virtual long end_prediction_collection(c_tag_resource_runtime_collector * collector) = 0;
	virtual unsigned __int64 get_resource_snapshot(long resource_handle) = 0;
	virtual bool all_resource_snapshots_valid(c_wrapped_array<unsigned __int64 const> const snapshots) = 0;
	virtual c_basic_buffer<void> try_to_steal_memory(unsigned long memory_size) = 0;
	virtual void return_memory(c_basic_buffer<void> buffer) = 0;
	virtual bool save_tracked_state(c_persist_stream * stream, c_tag_resource_definition_dictionary * definition_dictionary) = 0;
	virtual bool restore_tracked_state(c_persist_stream * stream, c_tag_resource_definition_dictionary * definition_dictionary) = 0;
	virtual void report_tracked_state(c_formatted_output * output) = 0;
};

class c_tag_resource_persist_reader
{
public:
	virtual bool restore_xsync_state_and_register(unsigned long version, s_tag_resource * resource, c_persist_stream * stream) = 0;
	virtual bool resource_available(s_tag_resource const * resource) = 0;
	virtual void * get_mutable_resource_data(s_tag_resource const * resource) = 0;
	virtual bool allocate_resource(s_tag_resource * resource) = 0;
	virtual void free_resource(s_tag_resource * resource) = 0;
	virtual bool matches_tag_allocator(c_tag_allocator * allocator) = 0;
	virtual bool reassign_xsync_state(s_tag_resource * destination_resource, s_tag_resource * source_resource) = 0;
};

class c_tag_resource_persist_writer
{
public:
	virtual bool resource_is_cached_for_xsync(s_tag_resource const * resource) = 0;
	virtual unsigned long get_xsync_state_version(void) = 0;
	virtual bool save_xsync_state(c_allocation_interface * allocator, s_tag_resource const * resource, c_persist_stream * stream) = 0;
	virtual bool resource_available(s_tag_resource const * resource) = 0;
	virtual void * get_resource_data(s_tag_resource const * resource) = 0;
};

/* ---------- prototypes */

extern void tag_resource_initialize(s_tag_resource * resource, s_tag_resource_definition const * definition);
extern bool tag_resource_untracked_available(s_tag_resource const * resource);
extern void * tag_resource_get_untracked_data(s_tag_resource const * resource);
extern bool tag_resource_allocate_uninitialized(s_tag_resource * resource);
extern void tag_resource_destroy(s_tag_resource * resource);
extern void tag_resources_try_to_buyback_memory(unsigned long size);
extern void tag_resources_prepare_for_tag_reload(void);
extern void tag_resource_runtime_set_manager(class c_tag_resource_runtime_manager * manager);
extern c_basic_buffer<void> tag_resources_try_to_steal_memory(unsigned long size);
extern void tag_resources_return_memory(c_basic_buffer<void> memory);

extern long tag_resources_lock_game(void);
extern void tag_resources_unlock_game(long & lock);

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_RESOURCE_RUNTIME_H__
