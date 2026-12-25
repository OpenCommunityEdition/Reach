#pragma once
#ifndef __TAG_GROUP_FILES_H__
#define __TAG_GROUP_FILES_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "foundation\baselib\memory\allocation_interface.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\tag_files\tag_field_editors\tag_field_editor_defaults.h"
#include "omaha\tag_files\tag_file_interface.h"
#include "omaha\tag_files\tag_field_locator.h"
#include "omaha\tag_files\tag_files.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

struct s_tag_file_shim_backend
{
    void (*open)(void);
    void (*close)(void);
    bool (*get_total_bytes_read)(unsigned __int64 * out_bytes_read);
    void (*dump_allocation_profile)(void);
    bool (*read_only)(unsigned long group_tag, char const * name);
    bool (*get_last_modification_date)(unsigned long group_tag, char const * name, s_file_last_modification_date * out_date);
    bool (*set_writeable)(unsigned long group_tag, char const * name, bool writeable);
    bool (*checksum)(unsigned long group_tag, char const * name, unsigned long * out_checksum);
    bool (*exists)(unsigned long group_tag, char const * name);
    char const * (*get_root_directory_path)(void);
    bool (*get_file_reference)(s_file_reference * out_reference, unsigned long group_tag, char const * name);
    bool (*get_name_and_group_tag_from_path)(char const * path, unsigned long * out_group_tag, char (&out_name)[256]);
    bool (*load_from_backend)(s_tag_block * out_block, s_tag_group const * group, char const * name, c_load_tag_flag flags, e_tag_file_open_result * out_open_result, bool * out_read_only, unsigned long * out_checksum, class c_tag_alternate_stream_consumer * stream_consumer);
    bool (*save_to_backend)(s_tag_group const * group, char const * name, s_tag_block * block, unsigned long * out_checksum, class c_tag_alternate_stream_iterator * stream_iterator);
    bool (*try_to_read)(unsigned long group_tag, char const * name, unsigned long offset, unsigned long size, void * buffer);
    void (*pin_layout_cache)(void);
    void (*unpin_layout_cache)(void);
    bool (*support_async_data)(void);
    bool (*async_data_available)(void);
    s_async_task_id (*async_read)(long priority, unsigned long group_tag, char const * name, unsigned long offset, unsigned long size, void * buffer, c_synchronized_int32 * bytes_read, c_synchronized_int32 * done, long category, long flags);
    bool (*has_async_data)(unsigned long group_tag, char const * name);
    void (*predict_load)(class c_tag_files_prediction_manager * prediction_manager, unsigned long group_tag, char const * name);
    void (*predict_load_from_block)(class c_tag_files_prediction_manager * prediction_manager, s_tag_block const * block);
    void (*predict_load_finished)(void);
    bool (*backend_supports_alternate_streams)(void);
    bool (*can_load_tags)(void);
    void (*sync_initialize)(void);
    void (*sync_dispose)(void);
    void (*sync_idle)(void);
    bool (*sync_tags_changed)(void);
    class c_tag_file_difference_iterator * (*sync_get_difference_iterator)(void);
    void (*sync_dispose_difference_iterator)(class c_tag_file_difference_iterator * iterator);
    void (*sync_reload_begin)(void);
    void (*sync_reload_end)(void);
    void (*set_cache_file_output)(c_allocation_interface * allocator, class c_cache_file_builder_tag_resource_output * resource_output);
    void (*close_cache_file_output)(void);
};

struct s_tag_file_new_globals
{
    s_tag_file_backend * backend;
    c_tag_file_read_interface * opened_tag_file;
};

class c_tag_group_files_allocator : public c_tag_allocator
{
public:
    c_tag_group_files_allocator(s_tag_group const * tag_group, c_allocation_interface * allocation);
    virtual long string_id_new(char const * string);
    virtual char const * string_id_get_string_const(long string_id);
    virtual void string_id_release(long string_id);
    virtual char const * add_tracked_string(char const * string);
    virtual void remove_tracked_string(char const * string);
    virtual void * allocate(long size, long alignment_bits, char const * type, unsigned long flags);
    virtual void deallocate(void * pointer, long alignment_bits, unsigned long flags);
    virtual void * allocate_temporary(long size, long alignment_bits, char const * type);
    virtual void deallocate_temporary(void * pointer, long alignment_bits);

private:
    s_tag_group const * m_tag_group;
    c_allocation_interface * m_allocation;
};

class c_monolithic_tag_group_files_allocator : public c_tag_allocator
{
public:
    virtual long string_id_new(char const * string);
    virtual char const * string_id_get_string_const(long string_id);
    virtual void string_id_release(long string_id);
    virtual char const * add_tracked_string(char const * string);
    virtual void remove_tracked_string(char const * string);
    virtual void * allocate(long size, long alignment_bits, char const * type, unsigned long flags);
    virtual void deallocate(void * pointer, long alignment_bits, unsigned long flags);
    virtual void * allocate_temporary(long size, long alignment_bits, char const * type);
    virtual void deallocate_temporary(void * pointer, long alignment_bits);
};

class c_tag_group_files_allocation : public c_allocation_interface
{
public:
    virtual void * allocate(unsigned int size, char const * file, long line, char const * group, char const * type, char const * name);
    virtual void deallocate(void * pointer, char const * file, long line);
};

class c_tag_group_files_prefetch_tag_read_context : public c_tag_file_prefetch_tag_read_context
{
public:
    c_tag_group_files_prefetch_tag_read_context(c_allocation_interface * allocator);
    virtual bool acquire_tag_read_context(s_tag_group const * group, char const * name, s_tag_read_parameters * out_read_parameters);
    virtual void release_tag_read_context(s_tag_read_parameters * in_out_read_parameters);

private:
    c_allocation_interface * m_allocator;
    c_tag_field_editor_manager_default m_field_editor_manager;
    c_typed_opaque_data<c_tag_group_files_allocator, 12, 4> m_allocator_storage;
};

/* ---------- prototypes */

extern void tag_group_files_dispose_backend(s_tag_file_backend * old_backend);
extern s_tag_file_backend * tag_group_files_setup_backend(s_tag_file_backend * new_backend);
extern void tag_files_new_single_file_open(void);
extern void tag_files_new_single_file_close(void);
extern void tag_files_new_monolithic_open(void);
extern void tag_files_new_monolithic_close(void);
extern void tag_files_new_monolithic_xbox_open(void);
extern void tag_files_new_cache_file_builder_single_open(void);
extern void tag_files_new_cache_file_builder_single_close(void);
extern void tag_files_new_cache_file_builder_shared_open(void);
extern void tag_files_new_cache_file_builder_shared_close(void);
extern void tag_files_new_cache_file_builder_campaign_open(void);
extern void tag_files_new_cache_file_builder_campaign_close(void);
extern void tag_files_new_simple_patched_open(void);
extern void tag_files_new_simple_patched_close(void);
extern void tag_files_new_initialize_resource_reader(void);
extern void tag_files_new_dispose_resource_reader(void);
extern class c_tag_resource_persist_reader * tag_group_files_get_resource_reader(s_tag_group const * group, char const * name);
extern class c_tag_resource_persist_writer * tag_group_files_get_resource_writer(void);
extern void * tag_group_files_build_index(void * old_index, char const * group_filter, char const * name_filter, class c_tag_group_dictionary * dictionary, c_allocation_interface * allocator);
extern void const * tag_group_files_try_to_get_master_tag_file_index_DONT_CACHE_DONT_MODIFY(void);
extern bool tag_files_new_get_total_bytes_read(unsigned __int64 * out_bytes_read);
extern void tag_files_new_dump_allocation_profile(void);
extern bool tag_file_new_read_only(unsigned long group_tag, char const * name);
extern bool tag_file_new_get_last_modification_date(unsigned long group_tag, char const * name, s_file_last_modification_date * out_date);
extern bool tag_file_new_set_writeable(unsigned long group_tag, char const * name, bool writeable);
extern bool tag_file_new_checksum(unsigned long group_tag, char const * name, unsigned long * out_checksum);
extern bool tag_file_new_exists(unsigned long group_tag, char const * name);
extern char const * tag_files_new_get_root_directory_path(void);
extern bool tag_file_new_get_file_reference(s_file_reference * out_reference, unsigned long group_tag, char const * name);
extern bool tag_file_new_get_name_and_group_tag_from_path(char const * path, unsigned long * out_group_tag, char (&out_name)[256]);
extern bool tag_load_from_backend_new(s_tag_block * out_block, s_tag_group const * group, char const * name, c_load_tag_flag flags, e_tag_file_open_result * out_open_result, bool * out_read_only, unsigned long * out_checksum, class c_tag_alternate_stream_consumer * stream_consumer);
extern bool tag_save_to_backend_new(s_tag_group const * group, char const * name, s_tag_block * block, unsigned long * out_checksum, class c_tag_alternate_stream_iterator * stream_iterator);
extern bool tag_file_new_try_to_read(unsigned long group_tag, char const * name, unsigned long offset, unsigned long size, void * buffer);
extern void tag_files_new_pin_layout_cache(void);
extern void tag_files_new_unpin_layout_cache(void);
extern bool tag_files_new_support_async_data_shim(void);
extern bool tag_files_new_async_data_available_shim(void);
extern s_async_task_id tag_file_new_async_read(long priority, unsigned long group_tag, char const * name, unsigned long offset, unsigned long size, void * buffer, c_synchronized_int32 * bytes_read, c_synchronized_int32 * done, long category, long flags);
extern bool tag_file_new_has_async_data(unsigned long group_tag, char const * name);
extern void tag_files_new_predict_load(class c_tag_files_prediction_manager * prediction_manager, unsigned long group_tag, char const * name);
extern void tag_files_new_predict_load_from_block(class c_tag_files_prediction_manager * prediction_manager, s_tag_block const * block);
extern void tag_files_new_predict_load_finished(void);
extern bool tag_files_new_backend_supports_alternate_streams(void);
extern bool tag_files_new_can_load_tags(void);
extern void tag_files_new_sync_initialize(void);
extern void tag_files_new_sync_dispose(void);
extern void tag_files_new_sync_idle(void);
extern bool tag_files_new_sync_tags_changed(void);
extern class c_tag_file_difference_iterator * tag_files_new_sync_get_difference_iterator(void);
extern void tag_files_new_sync_dispose_difference_iterator(class c_tag_file_difference_iterator * iterator);
extern void tag_files_new_sync_reload_begin(void);
extern void tag_files_new_sync_reload_end(void);
extern void tag_files_new_set_cache_file_output(c_allocation_interface * allocator, class c_cache_file_builder_tag_resource_output * resource_output);
extern void tag_files_new_close_cache_file_output(void);

/* ---------- globals */

extern s_tag_file_shim_backend const g_single_file_tag_file_backend;
extern s_tag_file_shim_backend const g_monolithic_tag_file_backend;
extern s_tag_file_shim_backend const g_xbox_monolithic_tag_file_backend;
extern s_tag_file_shim_backend const g_cache_file_builder_tag_file_backend;
extern s_tag_file_shim_backend const g_cache_file_shared_tag_file_backend;
extern s_tag_file_shim_backend const g_cache_file_campaign_tag_file_backend;
extern s_tag_file_shim_backend const g_simple_patched_tag_file_backend;
extern s_tag_file_new_globals g_tag_file_new_globals;
extern c_allocation_interface *g_tag_file_new_allocator;
extern c_tag_group_files_allocation g_backend_tracker_allocator;
extern c_monolithic_tag_group_files_allocator g_monolithic_tag_allocator;

/* ---------- public code */

#endif // __TAG_GROUP_FILES_H__
