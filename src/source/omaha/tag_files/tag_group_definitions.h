#pragma once
#ifndef __TAG_GROUP_DEFINITIONS_H__
#define __TAG_GROUP_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\memory\byte_swapping.h"
#include "omaha/memory/static_arrays.h"
#include "omaha\tag_files\tag_group_series.h"

/* ---------- constants */

enum e_tag_memory_allocation_type
{
    _tag_memory_unknown = 0,
    _tag_memory_node
};

enum e_tag_memory_usage_bit
{
    _tag_memory_unknown0_bit,
    _tag_memory_unknown1_bit,
    _tag_memory_writeable_bit,
    _tag_memory_unknown3_bit,
    _tag_memory_unknown4_bit,
    _tag_memory_unknown5_bit,
    k_num_tag_memory_usage_bits
};

enum e_runtime_platform_type;
enum e_tag_reload_stage;

/* ---------- definitions */

struct s_tag_struct_definition;
struct s_tag_block;
struct s_cache_file_builder_stream_context;
struct s_tag_group_stream_list;
struct s_tag_field;
struct s_tag_resource_estimated_size;

class c_cache_file_scratch_allocator;
class c_cache_file_resource_library;
class c_cache_file_tracer;
class c_cache_file_global_tag_registry;
class c_tag_group_reporter;
class c_tag_resource_predictor;
class c_tag_resource_prediction_collector;
class c_tag_allocator;
class c_cache_file_space_marker;

template<typename t_type> class c_basic_buffer;

class c_tag_memory_attributes
{
private:
    e_tag_memory_allocation_type m_allocation_type;
    c_flags_no_init<e_tag_memory_usage_bit, unsigned long, k_num_tag_memory_usage_bits, s_default_enum_string_resolver> m_usage;
public:
    e_tag_memory_allocation_type get_memory_type(void) const;
    unsigned long get_usage_flags(void)const;
    void set_attributes(e_tag_memory_allocation_type allocation_type, unsigned long usage_flags);
    bool operator==(c_tag_memory_attributes const &) const;
    bool operator!=(c_tag_memory_attributes const &) const;
};

struct s_tag_data_definition
{
    char const *name;
    unsigned long flags;
    long alignment_bits;
    long maximum_size;
    char const *maximum_size_string;
    void const *format_proc;
    void (*byte_swap_proc)(void *, void *, long, bool);
    void (*copy_proc)(void *, void *, long, bool);
    c_tag_memory_attributes memory_attributes;

    c_tag_memory_attributes get_memory_attributes(void) const;
};

struct s_block_index_custom_search_definition
{
    char const *name;
    long (*get_block_index_proc)(long, s_tag_field const *, void const *);
    bool (*is_source_valid_proc)(long, s_tag_block const *);
};

class c_tag_struct_vtable_interface;

typedef bool (*t_legacy_field_set_upgrade_proc)(
    unsigned long struct_tag,
    s_tag_field const * old_fields,
    long old_element_count,
    long old_element_size,
    void * old_elements,
    s_tag_field const * new_fields,
    long new_element_count,
    long new_element_size,
    void * new_elements);

extern s_tag_struct_definition declare_legacy_field_set(
    s_tag_field const * fields,
    char const * name,
    long struct_size,
    long alignment_bits,
    long unknown34,
    t_legacy_field_set_upgrade_proc legacy_upgrade_proc);

struct s_tag_struct_runtime_definition
{
    __int64 exploded_struct_size;
    c_tag_memory_attributes memory_attributes;
    s_tag_field const *original_fields;
    byte_swap_definition byte_swap;
    long original_struct_size;
    unsigned long flags;
    s_tag_field const *combined_fields;
    long cache_file_struct_size;
    long unknown40;
    long field_count;
    unsigned long unknown48;
    long unique_index;
    c_big_flags_typed_no_init<long, k_tag_field_count> inlined_field_types;
    c_big_flags_typed_no_init<long, k_tag_field_count> recursive_field_types;
    s_tag_struct_definition *descendent_definition;
    unsigned long unknown64;
};

struct s_tag_struct_definition
{
    char const *pretty_name;
    char const *name;
    char const *file;
    long line;
    s_tag_persistent_identifier persistent_identifier;
    s_tag_field const *fields;
    long struct_size;
    char const *size_string;
    long alignment_bits;
    unsigned long legacy_struct_tag;
    long unknown34;
    t_legacy_field_set_upgrade_proc legacy_upgrade_proc;
    long legacy_version;
    s_tag_struct_definition *legacy_field_sets;
    long legacy_field_set_count;
    s_tag_struct_definition *legacy_ancestor_field_set;
    bool is_legacy_field_set;
    c_tag_struct_vtable_interface const *struct_vtable;
    s_tag_struct_runtime_definition runtime;

    s_tag_field const *get_fields(void) const;
    long get_struct_size(void) const;
    byte_swap_definition *get_byte_swap_definition(void) const;
    __int64 get_exploded_struct_size(void) const;
    long get_alignment_bits(void) const;
    c_tag_struct_vtable_interface const *get_struct_vtable(void) const;
    s_tag_struct_definition const *get_ancestor_definition(void) const;
    s_tag_struct_definition const *get_descendent_definition(void) const;
    char const *get_name(void) const;
    s_tag_persistent_identifier const &get_persistent_identifier(void) const;
    void const *get_type_key(void) const;
};

struct s_tag_interop;

class c_tag_interop_vtable_interface
{
public:
    virtual bool has_write_interop_to_cache_file_proc(void) const;
    virtual bool write_interop_to_cache_file_thunk(long, s_tag_interop const *, s_tag_interop *, s_cache_file_builder_stream_context const *) const;
    virtual bool has_get_unused_cache_file_space_proc(void) const;
    virtual void get_unused_cache_file_space_thunk(long, s_tag_interop const *, c_cache_file_space_marker *) const;
};

template<typename t_type>
struct s_tag_vtable_default_entry
{
    static t_type call(void);
};

struct s_tag_struct_legacy_vtable
{
    void (*byte_swap_proc)(void *);
    bool (*postprocess_proc)(long, void *, bool);
    bool (*new_proc)(void *);
    void (*delete_proc)(void *);
    bool (*copy_proc)(void const *, void *);
    char* (*format_proc)(long, __int64, s_tag_block *, long, char *, long);
    void (*write_to_cache_file_block)(long, s_tag_block *, s_cache_file_builder_stream_context const *, void **, void **);
};

struct s_tag_struct_manual_fixup_definition
{
    s_tag_struct_definition * from_struct_definition;
    bool (*fixup_proc)(c_basic_buffer<void> &, s_tag_struct_definition const *, c_basic_buffer<void> &, s_tag_struct_definition const *, c_tag_allocator *, bool);
};

class c_tag_struct_vtable_interface
{
public:
    c_tag_struct_vtable_interface(void);

    virtual bool has_byte_swap_proc(void)const;
    virtual void byte_swap_block_proc(void *)const;
    virtual bool has_postprocess_proc(void)const;
    virtual bool postprocess_thunk(long,void *,bool)const;
    virtual bool has_format_proc(void)const;
    virtual char * format_thunk(long,__int64,s_tag_block *,long,char *,long)const ;
    virtual bool has_on_delete_proc(void)const;
    virtual void on_delete_thunk(void *)const;
    virtual bool has_on_new_proc(void)const;
    virtual bool on_new_thunk(void *)const;
    virtual bool has_on_copy_proc(void)const;
    virtual bool on_copy_thunk(void const *,void *)const;
    virtual bool has_write_to_cache_file_proc(void)const;
    virtual void write_to_cache_file_thunk(long,s_tag_block *,s_cache_file_builder_stream_context const *,void * *,void * *)const;
    virtual bool has_block_does_not_exist_in_cache_file_proc(void)const;
    virtual bool block_does_not_exist_in_cache_file_thunk(void)const ;
    virtual bool has_fixup_old_struct_definition(void)const;
    virtual s_tag_struct_definition * get_fixup_source_definition_thunk(void)const;
    virtual bool has_fixup_old_struct_proc(void)const;
    virtual bool fixup_old_struct_thunk(c_basic_buffer<void> &,s_tag_struct_definition const *,c_basic_buffer<void> &,s_tag_struct_definition const *,c_tag_allocator *,bool)const;
    virtual bool has_fixup_old_struct_from_disk_proc(void)const;
    virtual bool fixup_old_struct_from_disk_thunk(s_tag_struct_definition const *,c_basic_buffer<void> &,s_tag_struct_definition const *,c_basic_buffer<void> &,s_tag_struct_definition const *,c_tag_allocator *,bool)const;
};

class c_legacy_tag_struct_vtable_shim :
    public c_tag_struct_vtable_interface
{
public:
    c_legacy_tag_struct_vtable_shim(
        s_tag_struct_legacy_vtable const * struct_vtable,
        s_tag_struct_manual_fixup_definition const * manual_fixup);

    virtual bool has_byte_swap_proc(void)const;
    virtual void byte_swap_block_proc(void *)const;
    virtual bool has_postprocess_proc(void)const;
    virtual bool postprocess_thunk(long,void *,bool)const;
    virtual bool has_format_proc(void)const;
    virtual char * format_thunk(long,__int64,s_tag_block *,long,char *,long)const ;
    virtual bool has_on_delete_proc(void)const;
    virtual void on_delete_thunk(void *)const;
    virtual bool has_on_new_proc(void)const;
    virtual bool on_new_thunk(void *)const;
    virtual bool has_on_copy_proc(void)const;
    virtual bool on_copy_thunk(void const *,void *)const;
    virtual bool has_write_to_cache_file_proc(void)const;
    virtual void write_to_cache_file_thunk(long,s_tag_block *,s_cache_file_builder_stream_context const *,void * *,void * *)const;
    virtual bool has_block_does_not_exist_in_cache_file_proc(void)const;
    virtual bool block_does_not_exist_in_cache_file_thunk(void)const ;
    virtual bool has_fixup_old_struct_definition(void)const;
    virtual s_tag_struct_definition * get_fixup_source_definition_thunk(void)const;
    virtual bool has_fixup_old_struct_proc(void)const;
    virtual bool fixup_old_struct_thunk(c_basic_buffer<void> &,s_tag_struct_definition const *,c_basic_buffer<void> &,s_tag_struct_definition const *,c_tag_allocator *,bool)const;
    virtual bool has_fixup_old_struct_from_disk_proc(void)const;
    virtual bool fixup_old_struct_from_disk_thunk(s_tag_struct_definition const *,c_basic_buffer<void> &,s_tag_struct_definition const *,c_basic_buffer<void> &,s_tag_struct_definition const *,c_tag_allocator *,bool)const;

    s_tag_struct_legacy_vtable const * m_struct_vtable;
    s_tag_struct_manual_fixup_definition const * m_manual_fixup;
};

class c_null_tag_vtable
{
};

class c_tag_group_vtable_interface
{
public:
    virtual bool has_custom_postprocess_proc(void)const;
    virtual bool postprocess_tag_thunk(long,bool)const;
    virtual bool has_custom_missing_tag_proc(void)const;
    virtual void handle_missing_tag_thunk(unsigned long,char const *,unsigned long,unsigned long,char const *,long *)const;
    virtual bool has_on_save_tag_proc(void)const;
    virtual void on_save_tag_thunk(long)const;
    virtual bool has_write_to_cache_file_proc(void)const;
    virtual void write_tag_to_cache_file_thunk(long,unsigned long,c_cache_file_scratch_allocator *,c_cache_file_resource_library *,c_cache_file_tracer *,void * *,void * *)const;
    virtual bool has_valid_alternate_streams(void)const;
    virtual s_tag_group_stream_list * get_alterante_streams_thunk(void)const;
    virtual bool has_should_load_tag_stream_proc(void)const;
    virtual bool should_load_tag_stream_thunk(unsigned long,bool)const;
    virtual bool has_custom_xsync_runtime_platforms(void)const;
    virtual unsigned long get_xsync_runtime_platforms_thunk(void)const;
    virtual bool has_get_current_xsync_version_proc(void)const;
    virtual unsigned long get_current_xsync_version_thunk(void)const;
    virtual bool has_get_xsync_version_flags_proc(void)const;
    virtual unsigned long get_xsync_version_flags_thunk(unsigned long)const;
    virtual bool has_postprocess_on_sync_proc(void)const;
    virtual bool postprocess_on_sync_thunk(long,e_runtime_platform_type,c_cache_file_global_tag_registry *,bool)const;
    virtual bool has_generate_tag_report_proc(void)const;
    virtual void generate_tag_report_thunk(long,c_tag_group_reporter *)const;
    virtual bool has_build_tag_resource_prediction_proc(void)const;
    virtual void build_predicted_tag_resources_thunk(long,c_tag_resource_predictor *)const;
    virtual bool has_collect_tag_resource_prediction_proc(void)const;
    virtual void collect_predicted_tag_resources_thunk(long,c_tag_resource_prediction_collector *)const;
    virtual bool has_can_group_ever_load_in_game_proc(void)const;
    virtual bool can_group_ever_load_in_game_thunk(void)const;
    virtual bool has_optimize_for_cache_file_proc(void)const;
    virtual void optimize_for_cache_file_thunk(long,e_runtime_platform_type,c_cache_file_global_tag_registry *,bool)const;
    virtual bool has_on_edit_field_proc(void)const;
    virtual unsigned long on_edit_field_thunk(long,__int64,s_tag_field const *)const;
    virtual bool has_estimate_final_resource_size_proc(void)const;
    virtual bool estimate_final_resource_size_thunk(long,s_tag_resource_estimated_size *)const;
    virtual bool has_valid_for_reload_stage_proc(void)const;
    virtual bool valid_for_reload_stage_thunk(e_tag_reload_stage)const;
};

class c_tag_struct_vtable_defaults
{
public:
    static void byte_swap_proc(void * address);
    static bool postprocess_proc(long tag_index, void * address, bool new_tag);
    static char * format_proc(long tag_index, __int64 locator, s_tag_block * block, long element_index, char * buffer, long buffer_size);
    static void on_delete_proc(void * address);
    static bool on_new_proc(void * address);
    static bool on_copy_proc(void const * source, void * destination);
    static void write_to_cache_file_proc(long tag_index, s_tag_block * block, s_cache_file_builder_stream_context const * context, void ** cursor, void ** end);
    static bool block_does_not_exist_in_cache_file(void);
    static s_tag_struct_definition * get_fixup_source_definition_proc(void);
    static bool fixup_old_struct_proc(c_basic_buffer<void> & source_struct, s_tag_struct_definition const * source_struct_definition, c_basic_buffer<void> & dest_struct, s_tag_struct_definition const * dest_struct_definition, c_tag_allocator * allocator, bool source_from_disk);
    static bool fixup_old_struct_from_disk_proc(s_tag_struct_definition const * root_struct_definition, c_basic_buffer<void> & source_struct, s_tag_struct_definition const * source_struct_definition, c_basic_buffer<void> & dest_struct, s_tag_struct_definition const * dest_struct_definition, c_tag_allocator * allocator, bool source_from_disk);
};

class c_tag_group_vtable_defaults
{
public:
    static bool postprocess_tag(long tag_index, bool new_tag);
    static void handle_missing_tag(unsigned long group_tag, char const * name, unsigned long parent_group_tag, unsigned long stream_name, char const * parent_name, long * tag_index);
    static void on_save_tag(long tag_index);
    static void write_tag_to_cache_file(long tag_index, unsigned long group_tag, c_cache_file_scratch_allocator * scratch_allocator, c_cache_file_resource_library * resource_library, c_cache_file_tracer * tracer, void ** cursor, void ** end);
    static s_tag_group_stream_list * get_alternate_streams(void);
    static bool should_load_tag_stream(unsigned long stream_name, bool default_result);
    static unsigned long get_xsync_runtime_platforms(void);
    static unsigned long get_current_xsync_version(void);
    static unsigned long get_xsync_version_flags(unsigned long version);
    static bool postprocess_tag_on_sync(long tag_index, e_runtime_platform_type platform, c_cache_file_global_tag_registry * tag_registry, bool new_tag);
    static void generate_tag_report(long tag_index, c_tag_group_reporter * reporter);
    static void build_predicted_tag_resources(long tag_index, c_tag_resource_predictor * predictor);
    static void collect_predicted_tag_resources(long tag_index, c_tag_resource_prediction_collector * collector);
    static bool can_group_ever_load_in_game(void);
    static void optimize_tag_for_cache_file(long tag_index, e_runtime_platform_type platform, c_cache_file_global_tag_registry * tag_registry, bool new_tag);
    static unsigned long on_edit_field(long tag_index, __int64 locator, s_tag_field const * field);
    static bool estimate_final_resource_size(long tag_index, s_tag_resource_estimated_size * estimated_size);
    static bool valid_for_reload_stage(e_tag_reload_stage reload_stage);
};

typedef char s_tag_vtable_proc_missing;
struct s_tag_vtable_proc_present
{
    s_tag_vtable_proc_missing unused[2];
};

template<bool k_has_proc, typename t_vtable, typename t_defaults>
struct s_tag_vtable_proc_owner
{
    typedef t_vtable t_owner;
};

template<typename t_vtable, typename t_defaults>
struct s_tag_vtable_proc_owner<false, t_vtable, t_defaults>
{
    typedef t_defaults t_owner;
};

// selects t_vtable::proc_name when the vtable class declares it, and the default otherwise
#define DECLARE_TAG_VTABLE_PROC(proc_name, t_defaults, t_result, parameters, arguments) \
template<typename t_vtable> \
struct s_tag_vtable_has_##proc_name \
{ \
    template<t_result (*k_proc)parameters> struct s_proc_signature; \
    template<typename t_type> static s_tag_vtable_proc_present test(s_proc_signature<&t_type::proc_name> *); \
    template<typename t_type> static s_tag_vtable_proc_missing test(...); \
    static bool const k_value = sizeof(test<t_vtable>(0)) == sizeof(s_tag_vtable_proc_present); \
    static t_result call parameters \
    { \
        return s_tag_vtable_proc_owner<k_value, t_vtable, t_defaults>::t_owner::proc_name arguments; \
    } \
};

DECLARE_TAG_VTABLE_PROC(byte_swap_proc, c_tag_struct_vtable_defaults, void, (void * address), (address))
DECLARE_TAG_VTABLE_PROC(postprocess_proc, c_tag_struct_vtable_defaults, bool, (long tag_index, void * address, bool new_tag), (tag_index, address, new_tag))
DECLARE_TAG_VTABLE_PROC(format_proc, c_tag_struct_vtable_defaults, char *, (long tag_index, __int64 locator, s_tag_block * block, long element_index, char * buffer, long buffer_size), (tag_index, locator, block, element_index, buffer, buffer_size))
DECLARE_TAG_VTABLE_PROC(on_delete_proc, c_tag_struct_vtable_defaults, void, (void * address), (address))
DECLARE_TAG_VTABLE_PROC(on_new_proc, c_tag_struct_vtable_defaults, bool, (void * address), (address))
DECLARE_TAG_VTABLE_PROC(on_copy_proc, c_tag_struct_vtable_defaults, bool, (void const * source, void * destination), (source, destination))
DECLARE_TAG_VTABLE_PROC(write_to_cache_file_proc, c_tag_struct_vtable_defaults, void, (long tag_index, s_tag_block * block, s_cache_file_builder_stream_context const * context, void ** cursor, void ** end), (tag_index, block, context, cursor, end))
DECLARE_TAG_VTABLE_PROC(block_does_not_exist_in_cache_file, c_tag_struct_vtable_defaults, bool, (void), ())
DECLARE_TAG_VTABLE_PROC(get_fixup_source_definition_proc, c_tag_struct_vtable_defaults, s_tag_struct_definition *, (void), ())
DECLARE_TAG_VTABLE_PROC(fixup_old_struct_proc, c_tag_struct_vtable_defaults, bool, (c_basic_buffer<void> & source_struct, s_tag_struct_definition const * source_struct_definition, c_basic_buffer<void> & dest_struct, s_tag_struct_definition const * dest_struct_definition, c_tag_allocator * allocator, bool source_from_disk), (source_struct, source_struct_definition, dest_struct, dest_struct_definition, allocator, source_from_disk))
DECLARE_TAG_VTABLE_PROC(fixup_old_struct_from_disk_proc, c_tag_struct_vtable_defaults, bool, (s_tag_struct_definition const * root_struct_definition, c_basic_buffer<void> & source_struct, s_tag_struct_definition const * source_struct_definition, c_basic_buffer<void> & dest_struct, s_tag_struct_definition const * dest_struct_definition, c_tag_allocator * allocator, bool source_from_disk), (root_struct_definition, source_struct, source_struct_definition, dest_struct, dest_struct_definition, allocator, source_from_disk))

DECLARE_TAG_VTABLE_PROC(postprocess_tag, c_tag_group_vtable_defaults, bool, (long tag_index, bool new_tag), (tag_index, new_tag))
DECLARE_TAG_VTABLE_PROC(handle_missing_tag, c_tag_group_vtable_defaults, void, (unsigned long group_tag, char const * name, unsigned long parent_group_tag, unsigned long stream_name, char const * parent_name, long * tag_index), (group_tag, name, parent_group_tag, stream_name, parent_name, tag_index))
DECLARE_TAG_VTABLE_PROC(on_save_tag, c_tag_group_vtable_defaults, void, (long tag_index), (tag_index))
DECLARE_TAG_VTABLE_PROC(write_tag_to_cache_file, c_tag_group_vtable_defaults, void, (long tag_index, unsigned long group_tag, c_cache_file_scratch_allocator * scratch_allocator, c_cache_file_resource_library * resource_library, c_cache_file_tracer * tracer, void ** cursor, void ** end), (tag_index, group_tag, scratch_allocator, resource_library, tracer, cursor, end))
DECLARE_TAG_VTABLE_PROC(get_alternate_streams, c_tag_group_vtable_defaults, s_tag_group_stream_list *, (void), ())
DECLARE_TAG_VTABLE_PROC(should_load_tag_stream, c_tag_group_vtable_defaults, bool, (unsigned long stream_name, bool default_result), (stream_name, default_result))
DECLARE_TAG_VTABLE_PROC(get_xsync_runtime_platforms, c_tag_group_vtable_defaults, unsigned long, (void), ())
DECLARE_TAG_VTABLE_PROC(get_current_xsync_version, c_tag_group_vtable_defaults, unsigned long, (void), ())
DECLARE_TAG_VTABLE_PROC(get_xsync_version_flags, c_tag_group_vtable_defaults, unsigned long, (unsigned long version), (version))
DECLARE_TAG_VTABLE_PROC(postprocess_tag_on_sync, c_tag_group_vtable_defaults, bool, (long tag_index, e_runtime_platform_type platform, c_cache_file_global_tag_registry * tag_registry, bool new_tag), (tag_index, platform, tag_registry, new_tag))
DECLARE_TAG_VTABLE_PROC(generate_tag_report, c_tag_group_vtable_defaults, void, (long tag_index, c_tag_group_reporter * reporter), (tag_index, reporter))
DECLARE_TAG_VTABLE_PROC(build_predicted_tag_resources, c_tag_group_vtable_defaults, void, (long tag_index, c_tag_resource_predictor * predictor), (tag_index, predictor))
DECLARE_TAG_VTABLE_PROC(collect_predicted_tag_resources, c_tag_group_vtable_defaults, void, (long tag_index, c_tag_resource_prediction_collector * collector), (tag_index, collector))
DECLARE_TAG_VTABLE_PROC(can_group_ever_load_in_game, c_tag_group_vtable_defaults, bool, (void), ())
DECLARE_TAG_VTABLE_PROC(optimize_tag_for_cache_file, c_tag_group_vtable_defaults, void, (long tag_index, e_runtime_platform_type platform, c_cache_file_global_tag_registry * tag_registry, bool new_tag), (tag_index, platform, tag_registry, new_tag))
DECLARE_TAG_VTABLE_PROC(on_edit_field, c_tag_group_vtable_defaults, unsigned long, (long tag_index, __int64 locator, s_tag_field const * field), (tag_index, locator, field))
DECLARE_TAG_VTABLE_PROC(estimate_final_resource_size, c_tag_group_vtable_defaults, bool, (long tag_index, s_tag_resource_estimated_size * estimated_size), (tag_index, estimated_size))
DECLARE_TAG_VTABLE_PROC(valid_for_reload_stage, c_tag_group_vtable_defaults, bool, (e_tag_reload_stage reload_stage), (reload_stage))

template<typename t_vtable>
class c_tag_struct_vtable :
    public c_tag_struct_vtable_interface
{
public:
    virtual bool has_byte_swap_proc(void) const
    {
        return s_tag_vtable_has_byte_swap_proc<t_vtable>::k_value;
    }

    virtual void byte_swap_block_proc(void * address) const
    {
        return s_tag_vtable_has_byte_swap_proc<t_vtable>::call(address);
    }

    virtual bool has_postprocess_proc(void) const
    {
        return s_tag_vtable_has_postprocess_proc<t_vtable>::k_value;
    }

    virtual bool postprocess_thunk(long tag_index, void * address, bool new_tag) const
    {
        return s_tag_vtable_has_postprocess_proc<t_vtable>::call(tag_index, address, new_tag);
    }

    virtual bool has_format_proc(void) const
    {
        return s_tag_vtable_has_format_proc<t_vtable>::k_value;
    }

    virtual char * format_thunk(long tag_index, __int64 locator, s_tag_block * block, long element_index, char * buffer, long buffer_size) const
    {
        return s_tag_vtable_has_format_proc<t_vtable>::call(tag_index, locator, block, element_index, buffer, buffer_size);
    }

    virtual bool has_on_delete_proc(void) const
    {
        return s_tag_vtable_has_on_delete_proc<t_vtable>::k_value;
    }

    virtual void on_delete_thunk(void * address) const
    {
        return s_tag_vtable_has_on_delete_proc<t_vtable>::call(address);
    }

    virtual bool has_on_new_proc(void) const
    {
        return s_tag_vtable_has_on_new_proc<t_vtable>::k_value;
    }

    virtual bool on_new_thunk(void * address) const
    {
        return s_tag_vtable_has_on_new_proc<t_vtable>::call(address);
    }

    virtual bool has_on_copy_proc(void) const
    {
        return s_tag_vtable_has_on_copy_proc<t_vtable>::k_value;
    }

    virtual bool on_copy_thunk(void const * source, void * destination) const
    {
        return s_tag_vtable_has_on_copy_proc<t_vtable>::call(source, destination);
    }

    virtual bool has_write_to_cache_file_proc(void) const
    {
        return s_tag_vtable_has_write_to_cache_file_proc<t_vtable>::k_value;
    }

    virtual void write_to_cache_file_thunk(long tag_index, s_tag_block * block, s_cache_file_builder_stream_context const * context, void ** cursor, void ** end) const
    {
        return s_tag_vtable_has_write_to_cache_file_proc<t_vtable>::call(tag_index, block, context, cursor, end);
    }

    virtual bool has_block_does_not_exist_in_cache_file_proc(void) const
    {
        return s_tag_vtable_has_block_does_not_exist_in_cache_file<t_vtable>::k_value;
    }

    virtual bool block_does_not_exist_in_cache_file_thunk(void) const
    {
        return s_tag_vtable_has_block_does_not_exist_in_cache_file<t_vtable>::call();
    }

    virtual bool has_fixup_old_struct_definition(void) const
    {
        return s_tag_vtable_has_get_fixup_source_definition_proc<t_vtable>::k_value;
    }

    virtual s_tag_struct_definition * get_fixup_source_definition_thunk(void) const
    {
        return s_tag_vtable_has_get_fixup_source_definition_proc<t_vtable>::call();
    }

    virtual bool has_fixup_old_struct_proc(void) const
    {
        return s_tag_vtable_has_fixup_old_struct_proc<t_vtable>::k_value;
    }

    virtual bool fixup_old_struct_thunk(c_basic_buffer<void> & source_struct, s_tag_struct_definition const * source_struct_definition, c_basic_buffer<void> & dest_struct, s_tag_struct_definition const * dest_struct_definition, c_tag_allocator * allocator, bool source_from_disk) const
    {
        return s_tag_vtable_has_fixup_old_struct_proc<t_vtable>::call(source_struct, source_struct_definition, dest_struct, dest_struct_definition, allocator, source_from_disk);
    }

    virtual bool has_fixup_old_struct_from_disk_proc(void) const
    {
        return s_tag_vtable_has_fixup_old_struct_from_disk_proc<t_vtable>::k_value;
    }

    virtual bool fixup_old_struct_from_disk_thunk(s_tag_struct_definition const * root_struct_definition, c_basic_buffer<void> & source_struct, s_tag_struct_definition const * source_struct_definition, c_basic_buffer<void> & dest_struct, s_tag_struct_definition const * dest_struct_definition, c_tag_allocator * allocator, bool source_from_disk) const
    {
        return s_tag_vtable_has_fixup_old_struct_from_disk_proc<t_vtable>::call(root_struct_definition, source_struct, source_struct_definition, dest_struct, dest_struct_definition, allocator, source_from_disk);
    }
};

template<typename t_vtable>
class c_tag_group_vtable :
    public c_tag_group_vtable_interface
{
public:
    virtual bool has_custom_postprocess_proc(void) const
    {
        return s_tag_vtable_has_postprocess_tag<t_vtable>::k_value;
    }

    virtual bool postprocess_tag_thunk(long tag_index, bool new_tag) const
    {
        return s_tag_vtable_has_postprocess_tag<t_vtable>::call(tag_index, new_tag);
    }

    virtual bool has_custom_missing_tag_proc(void) const
    {
        return s_tag_vtable_has_handle_missing_tag<t_vtable>::k_value;
    }

    virtual void handle_missing_tag_thunk(unsigned long group_tag, char const * name, unsigned long parent_group_tag, unsigned long stream_name, char const * parent_name, long * tag_index) const
    {
        return s_tag_vtable_has_handle_missing_tag<t_vtable>::call(group_tag, name, parent_group_tag, stream_name, parent_name, tag_index);
    }

    virtual bool has_on_save_tag_proc(void) const
    {
        return s_tag_vtable_has_on_save_tag<t_vtable>::k_value;
    }

    virtual void on_save_tag_thunk(long tag_index) const
    {
        return s_tag_vtable_has_on_save_tag<t_vtable>::call(tag_index);
    }

    virtual bool has_write_to_cache_file_proc(void) const
    {
        return s_tag_vtable_has_write_tag_to_cache_file<t_vtable>::k_value;
    }

    virtual void write_tag_to_cache_file_thunk(long tag_index, unsigned long group_tag, c_cache_file_scratch_allocator * scratch_allocator, c_cache_file_resource_library * resource_library, c_cache_file_tracer * tracer, void ** cursor, void ** end) const
    {
        return s_tag_vtable_has_write_tag_to_cache_file<t_vtable>::call(tag_index, group_tag, scratch_allocator, resource_library, tracer, cursor, end);
    }

    virtual bool has_valid_alternate_streams(void) const
    {
        return s_tag_vtable_has_get_alternate_streams<t_vtable>::k_value;
    }

    virtual s_tag_group_stream_list * get_alterante_streams_thunk(void) const
    {
        return s_tag_vtable_has_get_alternate_streams<t_vtable>::call();
    }

    virtual bool has_should_load_tag_stream_proc(void) const
    {
        return s_tag_vtable_has_should_load_tag_stream<t_vtable>::k_value;
    }

    virtual bool should_load_tag_stream_thunk(unsigned long stream_name, bool default_result) const
    {
        return s_tag_vtable_has_should_load_tag_stream<t_vtable>::call(stream_name, default_result);
    }

    virtual bool has_custom_xsync_runtime_platforms(void) const
    {
        return s_tag_vtable_has_get_xsync_runtime_platforms<t_vtable>::k_value;
    }

    virtual unsigned long get_xsync_runtime_platforms_thunk(void) const
    {
        return s_tag_vtable_has_get_xsync_runtime_platforms<t_vtable>::call();
    }

    virtual bool has_get_current_xsync_version_proc(void) const
    {
        return s_tag_vtable_has_get_current_xsync_version<t_vtable>::k_value;
    }

    virtual unsigned long get_current_xsync_version_thunk(void) const
    {
        return s_tag_vtable_has_get_current_xsync_version<t_vtable>::call();
    }

    virtual bool has_get_xsync_version_flags_proc(void) const
    {
        return s_tag_vtable_has_get_xsync_version_flags<t_vtable>::k_value;
    }

    virtual unsigned long get_xsync_version_flags_thunk(unsigned long version) const
    {
        return s_tag_vtable_has_get_xsync_version_flags<t_vtable>::call(version);
    }

    virtual bool has_postprocess_on_sync_proc(void) const
    {
        return s_tag_vtable_has_postprocess_tag_on_sync<t_vtable>::k_value;
    }

    virtual bool postprocess_on_sync_thunk(long tag_index, e_runtime_platform_type platform, c_cache_file_global_tag_registry * tag_registry, bool new_tag) const
    {
        return s_tag_vtable_has_postprocess_tag_on_sync<t_vtable>::call(tag_index, platform, tag_registry, new_tag);
    }

    virtual bool has_generate_tag_report_proc(void) const
    {
        return s_tag_vtable_has_generate_tag_report<t_vtable>::k_value;
    }

    virtual void generate_tag_report_thunk(long tag_index, c_tag_group_reporter * reporter) const
    {
        return s_tag_vtable_has_generate_tag_report<t_vtable>::call(tag_index, reporter);
    }

    virtual bool has_build_tag_resource_prediction_proc(void) const
    {
        return s_tag_vtable_has_build_predicted_tag_resources<t_vtable>::k_value;
    }

    virtual void build_predicted_tag_resources_thunk(long tag_index, c_tag_resource_predictor * predictor) const
    {
        return s_tag_vtable_has_build_predicted_tag_resources<t_vtable>::call(tag_index, predictor);
    }

    virtual bool has_collect_tag_resource_prediction_proc(void) const
    {
        return s_tag_vtable_has_collect_predicted_tag_resources<t_vtable>::k_value;
    }

    virtual void collect_predicted_tag_resources_thunk(long tag_index, c_tag_resource_prediction_collector * collector) const
    {
        return s_tag_vtable_has_collect_predicted_tag_resources<t_vtable>::call(tag_index, collector);
    }

    virtual bool has_can_group_ever_load_in_game_proc(void) const
    {
        return s_tag_vtable_has_can_group_ever_load_in_game<t_vtable>::k_value;
    }

    virtual bool can_group_ever_load_in_game_thunk(void) const
    {
        return s_tag_vtable_has_can_group_ever_load_in_game<t_vtable>::call();
    }

    virtual bool has_optimize_for_cache_file_proc(void) const
    {
        return s_tag_vtable_has_optimize_tag_for_cache_file<t_vtable>::k_value;
    }

    virtual void optimize_for_cache_file_thunk(long tag_index, e_runtime_platform_type platform, c_cache_file_global_tag_registry * tag_registry, bool new_tag) const
    {
        return s_tag_vtable_has_optimize_tag_for_cache_file<t_vtable>::call(tag_index, platform, tag_registry, new_tag);
    }

    virtual bool has_on_edit_field_proc(void) const
    {
        return s_tag_vtable_has_on_edit_field<t_vtable>::k_value;
    }

    virtual unsigned long on_edit_field_thunk(long tag_index, __int64 locator, s_tag_field const * field) const
    {
        return s_tag_vtable_has_on_edit_field<t_vtable>::call(tag_index, locator, field);
    }

    virtual bool has_estimate_final_resource_size_proc(void) const
    {
        return s_tag_vtable_has_estimate_final_resource_size<t_vtable>::k_value;
    }

    virtual bool estimate_final_resource_size_thunk(long tag_index, s_tag_resource_estimated_size * estimated_size) const
    {
        return s_tag_vtable_has_estimate_final_resource_size<t_vtable>::call(tag_index, estimated_size);
    }

    virtual bool has_valid_for_reload_stage_proc(void) const
    {
        return s_tag_vtable_has_valid_for_reload_stage<t_vtable>::k_value;
    }

    virtual bool valid_for_reload_stage_thunk(e_tag_reload_stage reload_stage) const
    {
        return s_tag_vtable_has_valid_for_reload_stage<t_vtable>::call(reload_stage);
    }
};

struct s_string_list_definition;
struct s_tag_resource_streaming_sublocation;
class c_tag_resource_reporter;
template<typename t_type> class c_output_stream;

class c_tag_resource_vtable_interface
{
public:
    c_tag_resource_vtable_interface(void);

    virtual bool has_on_load_resource_proc(void)const;
    virtual bool on_load_resource_thunk(long,void *)const;
    virtual bool has_on_dispose_resource_proc(void)const;
    virtual void on_dispose_resource_thunk(long,void *)const;
    virtual bool has_resource_is_locked_proc(void)const;
    virtual bool resource_is_locked_thunk(void *)const;
    virtual bool has_write_resource_to_cache_file_proc(void)const;
    virtual bool write_resource_to_cache_file_thunk(long,void *,e_runtime_platform_type,c_cache_file_scratch_allocator *)const;
    virtual bool has_get_xsync_version_proc(void)const;
    virtual unsigned long get_xsync_version_thunk(void)const;
    virtual bool has_resource_report_categories_proc(void)const;
    virtual s_string_list_definition const * get_resource_report_categories_thunk(void)const;
    virtual bool has_resource_report_proc(void)const;
    virtual void resource_report_thunk(long,long,void const *,c_tag_resource_reporter *)const;
    virtual bool has_get_resource_streaming_sublocations_proc(void)const;
    virtual void get_resource_streaming_sublocations_thunk(long,long,c_output_stream<s_tag_resource_streaming_sublocation> *,c_output_stream<s_tag_resource_streaming_sublocation> *)const;
};

class c_tag_resource_vtable_defaults
{
public:
    static bool on_load_resource(long tag_index, void * resource);
    static void on_dispose_resource(long tag_index, void * resource);
    static bool resource_is_locked(void * resource);
    static bool write_resource_to_cache_file(long tag_index, void * resource, e_runtime_platform_type platform, c_cache_file_scratch_allocator * scratch_allocator);
    static unsigned long get_xsync_version(void);

    static s_string_list_definition const * get_resource_report_categories_proc(void)
    {
        return s_tag_vtable_default_entry<s_string_list_definition const *>::call();
    }

    static void resource_report_proc(long tag_index, long category_index, void const * resource, c_tag_resource_reporter * reporter)
    {
        s_tag_vtable_default_entry<void>::call();
    }

    static void get_resource_streaming_sublocations(long tag_index, long resource_index, c_output_stream<s_tag_resource_streaming_sublocation> * required_sublocations, c_output_stream<s_tag_resource_streaming_sublocation> * optional_sublocations);
};

DECLARE_TAG_VTABLE_PROC(on_load_resource, c_tag_resource_vtable_defaults, bool, (long tag_index, void * resource), (tag_index, resource))
DECLARE_TAG_VTABLE_PROC(on_dispose_resource, c_tag_resource_vtable_defaults, void, (long tag_index, void * resource), (tag_index, resource))
DECLARE_TAG_VTABLE_PROC(resource_is_locked, c_tag_resource_vtable_defaults, bool, (void * resource), (resource))
DECLARE_TAG_VTABLE_PROC(write_resource_to_cache_file, c_tag_resource_vtable_defaults, bool, (long tag_index, void * resource, e_runtime_platform_type platform, c_cache_file_scratch_allocator * scratch_allocator), (tag_index, resource, platform, scratch_allocator))
DECLARE_TAG_VTABLE_PROC(get_xsync_version, c_tag_resource_vtable_defaults, unsigned long, (void), ())
DECLARE_TAG_VTABLE_PROC(get_resource_report_categories_proc, c_tag_resource_vtable_defaults, s_string_list_definition const *, (void), ())
DECLARE_TAG_VTABLE_PROC(resource_report_proc, c_tag_resource_vtable_defaults, void, (long tag_index, long category_index, void const * resource, c_tag_resource_reporter * reporter), (tag_index, category_index, resource, reporter))
DECLARE_TAG_VTABLE_PROC(get_resource_streaming_sublocations, c_tag_resource_vtable_defaults, void, (long tag_index, long resource_index, c_output_stream<s_tag_resource_streaming_sublocation> * required_sublocations, c_output_stream<s_tag_resource_streaming_sublocation> * optional_sublocations), (tag_index, resource_index, required_sublocations, optional_sublocations))

template<typename t_vtable>
class c_tag_resource_vtable :
    public c_tag_resource_vtable_interface
{
public:
    virtual bool has_on_load_resource_proc(void) const
    {
        return s_tag_vtable_has_on_load_resource<t_vtable>::k_value;
    }

    virtual bool on_load_resource_thunk(long tag_index, void * resource) const
    {
        return s_tag_vtable_has_on_load_resource<t_vtable>::call(tag_index, resource);
    }

    virtual bool has_on_dispose_resource_proc(void) const
    {
        return s_tag_vtable_has_on_dispose_resource<t_vtable>::k_value;
    }

    virtual void on_dispose_resource_thunk(long tag_index, void * resource) const
    {
        return s_tag_vtable_has_on_dispose_resource<t_vtable>::call(tag_index, resource);
    }

    virtual bool has_resource_is_locked_proc(void) const
    {
        return s_tag_vtable_has_resource_is_locked<t_vtable>::k_value;
    }

    virtual bool resource_is_locked_thunk(void * resource) const
    {
        return s_tag_vtable_has_resource_is_locked<t_vtable>::call(resource);
    }

    virtual bool has_write_resource_to_cache_file_proc(void) const
    {
        return s_tag_vtable_has_write_resource_to_cache_file<t_vtable>::k_value;
    }

    virtual bool write_resource_to_cache_file_thunk(long tag_index, void * resource, e_runtime_platform_type platform, c_cache_file_scratch_allocator * scratch_allocator) const
    {
        return s_tag_vtable_has_write_resource_to_cache_file<t_vtable>::call(tag_index, resource, platform, scratch_allocator);
    }

    virtual bool has_get_xsync_version_proc(void) const
    {
        return s_tag_vtable_has_get_xsync_version<t_vtable>::k_value;
    }

    virtual unsigned long get_xsync_version_thunk(void) const
    {
        return s_tag_vtable_has_get_xsync_version<t_vtable>::call();
    }

    virtual bool has_resource_report_categories_proc(void) const
    {
        return s_tag_vtable_has_get_resource_report_categories_proc<t_vtable>::k_value;
    }

    virtual s_string_list_definition const * get_resource_report_categories_thunk(void) const
    {
        return s_tag_vtable_has_get_resource_report_categories_proc<t_vtable>::call();
    }

    virtual bool has_resource_report_proc(void) const
    {
        return s_tag_vtable_has_resource_report_proc<t_vtable>::k_value;
    }

    virtual void resource_report_thunk(long tag_index, long category_index, void const * resource, c_tag_resource_reporter * reporter) const
    {
        return s_tag_vtable_has_resource_report_proc<t_vtable>::call(tag_index, category_index, resource, reporter);
    }

    virtual bool has_get_resource_streaming_sublocations_proc(void) const
    {
        return s_tag_vtable_has_get_resource_streaming_sublocations<t_vtable>::k_value;
    }

    virtual void get_resource_streaming_sublocations_thunk(long tag_index, long resource_index, c_output_stream<s_tag_resource_streaming_sublocation> * required_sublocations, c_output_stream<s_tag_resource_streaming_sublocation> * optional_sublocations) const
    {
        return s_tag_vtable_has_get_resource_streaming_sublocations<t_vtable>::call(tag_index, resource_index, required_sublocations, optional_sublocations);
    }
};

struct s_tag_group_legacy_vtable
{
    bool (*postprocess_tag)(long, bool);
    void (*missing_proc)(unsigned long, char const *, unsigned long, unsigned long, char const *, long *);
    void (*on_save_tag)(long);
    void (*write_tag_to_cache_file)(long,unsigned long,c_cache_file_scratch_allocator *,c_cache_file_resource_library *,c_cache_file_tracer *,void * *,void * *);
};

struct s_tag_group_stream_definition
{
    s_tag_group_stream_list * stream_list;
    bool (*should_load_tag_stream)(unsigned long, bool);
};

struct s_tag_group_sync_definition
{
    unsigned long unknown0;
    unsigned long xsync_runtime_platforms;
    bool (*postprocess_on_sync)(int, e_runtime_platform_type, c_cache_file_global_tag_registry *, bool);
};

class c_legacy_tag_group_vtable_shim :
    public c_tag_group_vtable_interface
{
public:
    c_legacy_tag_group_vtable_shim(
        s_tag_group_legacy_vtable const * legacy_vtable,
        s_tag_group_stream_definition const * legacy_stream,
        s_tag_group_sync_definition const * legacy_xsync_declaration);

    virtual bool has_custom_postprocess_proc(void)const ;
    virtual bool postprocess_tag_thunk(long,bool)const ;
    virtual bool has_custom_missing_tag_proc(void)const ;
    virtual void handle_missing_tag_thunk(unsigned long,char const *,unsigned long,unsigned long,char const *,long *)const ;
    virtual bool has_on_save_tag_proc(void)const ;
    virtual void on_save_tag_thunk(long)const ;
    virtual bool has_write_to_cache_file_proc(void)const ;
    virtual void write_tag_to_cache_file_thunk(long,unsigned long,c_cache_file_scratch_allocator *,c_cache_file_resource_library *,c_cache_file_tracer *,void * *,void * *)const ;
    virtual bool has_valid_alternate_streams(void)const ;
    virtual s_tag_group_stream_list * get_alterante_streams_thunk(void)const ;
    virtual bool has_should_load_tag_stream_proc(void)const ;
    virtual bool should_load_tag_stream_thunk(unsigned long,bool)const ;
    virtual bool has_custom_xsync_runtime_platforms(void)const ;
    virtual unsigned long get_xsync_runtime_platforms_thunk(void)const ;
    virtual bool has_postprocess_on_sync_proc(void)const ;
    virtual bool postprocess_on_sync_thunk(long,e_runtime_platform_type,c_cache_file_global_tag_registry *,bool)const ;

private:
    s_tag_group_legacy_vtable const *m_legacy_vtable;
    s_tag_group_stream_definition const *m_legacy_stream;
    s_tag_group_sync_definition const * m_legacy_xsync_declaration;
};

/* ---------- prototypes */

/* ---------- globals */

extern s_tag_reference_definition g_non_traversed_reference_definition;
extern s_block_index_custom_search_definition g_null_custom_search_block_reference;
extern c_legacy_tag_struct_vtable_shim g_empty_tag_struct_legacy_vtable_shim;

/* ---------- public code */

bool c_tag_struct_vtable_interface::has_byte_swap_proc(void)const
{
    return false;
}

void c_tag_struct_vtable_interface::byte_swap_block_proc(void *)const
{
    s_tag_vtable_default_entry<void>::call();
}

bool c_tag_struct_vtable_interface::has_postprocess_proc(void)const
{
    return false;
}

bool c_tag_struct_vtable_interface::postprocess_thunk(long,void *,bool)const
{
    return s_tag_vtable_default_entry<bool>::call();
}

bool c_tag_struct_vtable_interface::has_format_proc(void)const
{
    return false;
}

char * c_tag_struct_vtable_interface::format_thunk(long,__int64,s_tag_block *,long,char *,long)const 
{
    return s_tag_vtable_default_entry<char *>::call();
}

bool c_tag_struct_vtable_interface::has_on_delete_proc(void)const
{
    return false;
}

void c_tag_struct_vtable_interface::on_delete_thunk(void *)const
{
    return s_tag_vtable_default_entry<void>::call();
}

bool c_tag_struct_vtable_interface::has_on_new_proc(void)const
{
    return false;
}

bool c_tag_struct_vtable_interface::on_new_thunk(void *)const
{
    return s_tag_vtable_default_entry<bool>::call();
}

bool c_tag_struct_vtable_interface::has_on_copy_proc(void)const
{
    return false;
}

bool c_tag_struct_vtable_interface::on_copy_thunk(void const *,void *)const
{
    return s_tag_vtable_default_entry<bool>::call();
}

bool c_tag_struct_vtable_interface::has_write_to_cache_file_proc(void)const
{
    return false;
}

void c_tag_struct_vtable_interface::write_to_cache_file_thunk(long,s_tag_block *,s_cache_file_builder_stream_context const *,void * *,void * *)const
{
    return s_tag_vtable_default_entry<void>::call();
}

bool c_tag_struct_vtable_interface::has_block_does_not_exist_in_cache_file_proc(void)const
{
    return false;
}

bool c_tag_struct_vtable_interface::block_does_not_exist_in_cache_file_thunk(void)const 
{
    return s_tag_vtable_default_entry<bool>::call();
}

bool c_tag_struct_vtable_interface::has_fixup_old_struct_definition(void)const
{
    return false;
}

s_tag_struct_definition * c_tag_struct_vtable_interface::get_fixup_source_definition_thunk(void)const
{
    return s_tag_vtable_default_entry<s_tag_struct_definition *>::call();
}

bool c_tag_struct_vtable_interface::has_fixup_old_struct_proc(void)const
{
    return false;
}

bool c_tag_struct_vtable_interface::fixup_old_struct_thunk(c_basic_buffer<void> &,s_tag_struct_definition const *,c_basic_buffer<void> &,s_tag_struct_definition const *,c_tag_allocator *,bool)const
{
    return s_tag_vtable_default_entry<bool>::call();
}

bool c_tag_struct_vtable_interface::has_fixup_old_struct_from_disk_proc(void)const
{
    return false;
}

bool c_tag_struct_vtable_interface::fixup_old_struct_from_disk_thunk(s_tag_struct_definition const *,c_basic_buffer<void> &,s_tag_struct_definition const *,c_basic_buffer<void> &,s_tag_struct_definition const *,c_tag_allocator *,bool)const
{
    return s_tag_vtable_default_entry<bool>::call();
};

bool c_tag_group_vtable_interface::has_custom_postprocess_proc(void)const
{
    return false;
}

bool c_tag_group_vtable_interface::postprocess_tag_thunk(long,bool)const
{
    NOT_IMPLEMENTED;
}

bool c_tag_group_vtable_interface::has_custom_missing_tag_proc(void)const
{
    return false;
}

void c_tag_group_vtable_interface::handle_missing_tag_thunk(unsigned long,char const *,unsigned long,unsigned long,char const *,long *)const
{
    return s_tag_vtable_default_entry<void>::call();
}

bool c_tag_group_vtable_interface::has_on_save_tag_proc(void)const
{
    return false;
}

void c_tag_group_vtable_interface::on_save_tag_thunk(long)const
{
    return s_tag_vtable_default_entry<void>::call();
}

bool c_tag_group_vtable_interface::has_write_to_cache_file_proc(void)const
{
    return false;
}

void c_tag_group_vtable_interface::write_tag_to_cache_file_thunk(long,unsigned long,c_cache_file_scratch_allocator *,c_cache_file_resource_library *,c_cache_file_tracer *,void * *,void * *)const
{
    return s_tag_vtable_default_entry<void>::call();
}

bool c_tag_group_vtable_interface::has_valid_alternate_streams(void)const
{
    return false;
}

s_tag_group_stream_list * c_tag_group_vtable_interface::get_alterante_streams_thunk(void)const
{
    return s_tag_vtable_default_entry<s_tag_group_stream_list *>::call();
}

bool c_tag_group_vtable_interface::has_should_load_tag_stream_proc(void)const
{
    return false;
}

bool c_tag_group_vtable_interface::should_load_tag_stream_thunk(unsigned long,bool)const
{
    return s_tag_vtable_default_entry<bool>::call();
}

bool c_tag_group_vtable_interface::has_custom_xsync_runtime_platforms(void)const
{
    return false;
}

unsigned long c_tag_group_vtable_interface::get_xsync_runtime_platforms_thunk(void)const
{
    return s_tag_vtable_default_entry<unsigned long>::call();
}

bool c_tag_group_vtable_interface::has_get_current_xsync_version_proc(void)const
{
    return false;
}

unsigned long c_tag_group_vtable_interface::get_current_xsync_version_thunk(void)const
{
    return s_tag_vtable_default_entry<unsigned long>::call();
}

bool c_tag_group_vtable_interface::has_get_xsync_version_flags_proc(void)const
{
    return false;
}

unsigned long c_tag_group_vtable_interface::get_xsync_version_flags_thunk(unsigned long)const
{
    return s_tag_vtable_default_entry<unsigned long>::call();
}

bool c_tag_group_vtable_interface::has_postprocess_on_sync_proc(void)const
{
    return false;
}

bool c_tag_group_vtable_interface::postprocess_on_sync_thunk(long,e_runtime_platform_type,c_cache_file_global_tag_registry *,bool)const
{
    return s_tag_vtable_default_entry<bool>::call();
}

bool c_tag_group_vtable_interface::has_generate_tag_report_proc(void)const
{
    return false;
}

void c_tag_group_vtable_interface::generate_tag_report_thunk(long,c_tag_group_reporter *)const
{
    return s_tag_vtable_default_entry<void>::call();
}

bool c_tag_group_vtable_interface::has_build_tag_resource_prediction_proc(void)const
{
    return false;
}

void c_tag_group_vtable_interface::build_predicted_tag_resources_thunk(long,c_tag_resource_predictor *)const
{
    return s_tag_vtable_default_entry<void>::call();
}

bool c_tag_group_vtable_interface::has_collect_tag_resource_prediction_proc(void)const
{
    return false;
}

void c_tag_group_vtable_interface::collect_predicted_tag_resources_thunk(long,c_tag_resource_prediction_collector *)const
{
    return s_tag_vtable_default_entry<void>::call();
}

bool c_tag_group_vtable_interface::has_can_group_ever_load_in_game_proc(void)const
{
    return false;
}

bool c_tag_group_vtable_interface::can_group_ever_load_in_game_thunk(void)const
{
    return s_tag_vtable_default_entry<bool>::call();
}

bool c_tag_group_vtable_interface::has_optimize_for_cache_file_proc(void)const
{
    return false;
}

void c_tag_group_vtable_interface::optimize_for_cache_file_thunk(long,e_runtime_platform_type,c_cache_file_global_tag_registry *,bool)const
{
    return s_tag_vtable_default_entry<void>::call();
}

bool c_tag_group_vtable_interface::has_on_edit_field_proc(void)const
{
    return false;
}

unsigned long c_tag_group_vtable_interface::on_edit_field_thunk(long,__int64,s_tag_field const *)const
{
    return s_tag_vtable_default_entry<unsigned long>::call();
}

bool c_tag_group_vtable_interface::has_estimate_final_resource_size_proc(void)const
{
    return false;
}

bool c_tag_group_vtable_interface::estimate_final_resource_size_thunk(long,s_tag_resource_estimated_size *)const
{
    return s_tag_vtable_default_entry<bool>::call();
}

bool c_tag_group_vtable_interface::has_valid_for_reload_stage_proc(void)const
{
    return false;
}

bool c_tag_group_vtable_interface::valid_for_reload_stage_thunk(e_tag_reload_stage)const
{
    return s_tag_vtable_default_entry<bool>::call();
}

#endif // __TAG_GROUP_DEFINITIONS_H__
