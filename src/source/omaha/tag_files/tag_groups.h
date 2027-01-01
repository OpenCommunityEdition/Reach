#pragma once
#ifndef __TAG_GROUPS_H__
#define __TAG_GROUPS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_tag_block_definition;
struct s_tag_data_definition;
struct s_tag_group;
struct s_tag_field;
struct s_tag_struct_definition;
class c_allocation_interface;
class c_tag_identifier_unique_set;
class c_string_builder;
class c_tag_instance_loader_redirector;
enum e_tag_instance_loader_priority;

enum e_tag_instance_loader_priority
{
    _tag_instance_loader_priority_default = 0,
    _tag_instance_loader_priority_remote,
    k_tag_instance_loader_priority_count,
};

struct s_tag_block
{
    long count;
    void *address;
    s_tag_block_definition const *definition;
};

struct s_tag_data
{
    long size;
    long flags;
    long file_offset;
    void *address;
    s_tag_data_definition const *definition;
};

struct s_tag_reference
{
    unsigned long group_tag;
    char const *name;
    long name_length;
    long index;
};

class c_tag_group_dictionary
{
public:
    virtual s_tag_group const * find_tag_group_by_name(char const * name) = 0;
    virtual s_tag_group const * find_tag_group_by_tag(unsigned long group_tag) = 0;
    virtual s_tag_group const * get_next_tag_group(s_tag_group const * group) = 0;
    virtual char const * get_tag_group_name(unsigned long group_tag) = 0;
};

class c_tag_allocator
{
public:
    virtual long string_id_new(char const * string) = 0;
    virtual char const * string_id_get_string_const(long string_id) = 0;
    virtual void string_id_release(long string_id) = 0;
    virtual char const * add_tracked_string(char const * string) = 0;
    virtual void remove_tracked_string(char const * string) = 0;
    virtual void * allocate(long size, long alignment_bits, char const * type, unsigned long flags) = 0;
    virtual void deallocate(void * pointer, long alignment_bits, unsigned long flags) = 0;
    virtual void * allocate_temporary(long size, long alignment_bits, char const * type) = 0;
    virtual void deallocate_temporary(void * pointer, long alignment_bits) = 0;
};

struct tag_iterator
{
    void * datum;
    struct s_data_array const * data;
    long index;
    long absolute_index;
    unsigned long signature;
    unsigned long key_group_tag;
};

class c_tag_index
{
public:
    c_tag_index(long index);
    operator long(void) const;

    long m_index;
};

/* ---------- prototypes */

extern s_tag_group const * tag_get_group(long tag_index);
extern long tag_loaded(unsigned long group_tag, char const * name);
extern void const * tag_field_type_byte_swap_codes(long field_type);
extern long tag_loaded_even_if_missing(unsigned long group_tag, char const * name);
extern bool tag_needs_reloading(long tag_index);
extern void tag_iterator_new(tag_iterator * iterator, unsigned long key_group_tag);
extern long tag_iterator_next(tag_iterator * iterator);
extern void tag_groups_clear_changes(enum e_tag_reload_stage reload_stage);
extern void * tag_get(unsigned long group_tag, long tag_index);
extern long tag_load(unsigned long group_tag, char const * name, unsigned long flags);
extern void tag_unload(long tag_index);
extern unsigned long tag_get_group_tag(long tag_index);
extern bool tag_has_changed(long tag_index);
extern bool reference_is_valid(s_tag_reference const * reference);
extern void tag_block_initialize(s_tag_block * block, s_tag_block_definition const * definition);
extern s_tag_group const * tag_group_get(unsigned long group_tag);
extern s_tag_group const * tag_group_get_next(s_tag_group const * group);
extern s_tag_block * tag_get_root_block(long tag_index);
extern c_string_builder tag_dump_name(long tag_index);
extern s_tag_block * tag_try_and_get_alternate_stream_block(long tag_index, unsigned long stream_name);
extern void * tag_block_get_element(s_tag_block const * block, long element_index);
extern void * tag_block_get_element_with_size(s_tag_block const * block, long element_index, long element_size);
extern void * tag_block_get_range_with_size(s_tag_block const * block, long first_element_index, long element_count, long element_size);
extern void tag_block_delete_element(s_tag_block * block, long element_index);
extern void tag_block_initialize(s_tag_block * block, s_tag_block_definition const * definition);
extern bool duplicate_recursive_tag_block_elements(s_tag_block const * source_block, s_tag_block * destination_block);
extern bool tag_block_resize(s_tag_block * block, long new_count);
extern long tag_block_add_element(s_tag_block * block);
extern bool tag_data_resize(s_tag_data * data, long size);
extern void tag_block_delete_all_elements(s_tag_block * block);
extern void tag_block_swap_all_elements(s_tag_block * block0, s_tag_block * block1);
extern void tag_groups_register_instance_loader(e_tag_instance_loader_priority priority, c_tag_instance_loader_redirector * redirector);
extern void tag_groups_unregister_instance_loader(e_tag_instance_loader_priority priority, c_tag_instance_loader_redirector * redirector);
extern void tag_block_delete_all_elements_internal(s_tag_block * block, bool unknown, char const * name);
extern void * tag_data_get_pointer(s_tag_data const * data, long offset, long size);
extern unsigned __int64 tag_groups_get_total_allocation_time(void);
extern char const * tag_get_name(long tag_index);
extern char const * tag_name_strip_path(char const * name);
extern char const * tag_group_get_name(unsigned long group_tag);
extern unsigned long group_name_to_group_tag(char const * name);
extern void tag_reference_initialize(s_tag_reference * reference);
extern void tag_reference_set(s_tag_reference * reference, unsigned long group_tag, char const * name);
extern void tag_reference_clear(s_tag_reference * reference);
extern void tag_reference_set_from_tag_index(s_tag_reference * reference, long tag_index);
extern char const * tag_field_type_name(long field_type);
extern bool tag_field_is_persistent(s_tag_field const * field);
extern char const * tag_name_new(char const * name);
extern void tag_name_free(char const * name);
extern void * tag_memory_realloc(void * ptr, long size, long alignment_bits, char const * file, char const * type, unsigned long flags);
extern void tag_memory_free(void * ptr, long alignment_bits);
extern class c_tag_group_dictionary * tag_groups_get_default_dictionary(void);
extern void build_byte_swap_codes_for_block_definition(s_tag_block_definition * block_definition, c_allocation_interface * allocator);
extern void destroy_byte_swap_codes_for_struct_definition_nonrecursive(s_tag_struct_definition * struct_definition, c_allocation_interface * allocator);
extern void verify_block_field_definitions(s_tag_block_definition * block_definition, c_tag_identifier_unique_set * unique_identifiers);
extern bool reference_points_somewhere(s_tag_reference const * reference);
extern void tag_reference_copy(s_tag_reference const * source_reference, s_tag_reference * destination_reference);
extern bool tag_rename(long tag_index, char const * name);
extern long tag_new(unsigned long group_tag, char const * name);
extern long tag_new_explicit(unsigned long group_tag, char const * name, unsigned long flags);
extern bool tag_exists(unsigned long group_tag, char const * name);
extern bool tag_save(long tag_index);
extern bool tag_is_editing(long tag_index);
extern void tag_reference_set(s_tag_reference * reference, unsigned long group_tag, char const * name);
extern bool resolve_tag_reference(s_tag_reference * reference);
extern bool resolve_tag_reference_tracked(long tag_index, s_tag_reference * reference);

typedef void (*t_tag_progress_callback)(unsigned long group_tag, char const * name);

extern void tag_load_missing_tags_reset(void);
extern void tag_load_missing_tags_report(void);
extern t_tag_progress_callback tag_set_progress_callback(t_tag_progress_callback callback);

/* ---------- globals */

/* ---------- public code */

inline c_tag_index::c_tag_index(long index) :
    m_index(index)
{
}

extern void tag_data_free(s_tag_data * data);
extern long tag_block_insert_element(s_tag_block * block, long index);
inline c_tag_index::operator long(void) const
{
    return m_index;
}

#endif // __TAG_GROUPS_H__
