#pragma once
#ifndef __TAG_GROUP_LAYOUT_H__
#define __TAG_GROUP_LAYOUT_H__

/* ---------- headers */

#include "omaha\memory\wrapped_arrays.h"
#include "omaha\tag_files\tag_group_series.h"
#include "omaha\toolbox\chunk_persist_stream_helpers.h"

/* ---------- constants */

enum e_tag_persist_layout_version
{
    _tag_persist_layout_version_prechunk = 1,
    _tag_persist_layout_version_preinterop = 2,
    _tag_persist_layout_version_v3 = 3,
};

enum e_tag_persist_index_type
{
    _tag_persist_index_string_character = 0,
    _tag_persist_index_string_list_entry = 1,
    _tag_persist_index_field_type = 3,
    _tag_persist_index_string_list = 4,
    _tag_persist_index_field = 5,
    _tag_persist_index_custom_search_definition = 6,
    _tag_persist_index_data_definition = 7,
    _tag_persist_index_array_definition = 8,
    _tag_persist_index_struct_definition = 9,
    _tag_persist_index_block_definition = 10,
    _tag_persist_index_resource_definition = 11,
    _tag_persist_index_interop_definition = 12,
};

/* ---------- definitions */

class c_allocation_interface;
class c_persist_stream;
class c_tag_layout_rebuilder;

template<long k_index_type>
struct s_tag_persist_index
{
    long get_raw_index(void) const
    {
        return m_index;
    }

    void clear(void)
    {
        m_index = NONE;
    }

    bool operator==(s_tag_persist_index const & other) const
    {
        return m_index == other.m_index;
    }

    long m_index;
};

typedef s_tag_persist_index<_tag_persist_index_string_character> s_tag_persist_string_character_index;
typedef s_tag_persist_index<_tag_persist_index_string_list_entry> s_tag_persist_string_index;

struct s_tag_persist_string_list
{
    s_tag_persist_index<_tag_persist_index_string_character> name;
    long string_count;
    s_tag_persist_index<_tag_persist_index_string_list_entry> first_string;
};

struct s_tag_persist_field_type
{
    s_tag_persist_index<_tag_persist_index_string_character> name;
    long size;
    bool needs_sub_chunk;
    char pad[3];
};

struct s_tag_persist_field
{
    s_tag_persist_index<_tag_persist_index_string_character> name;
    s_tag_persist_index<_tag_persist_index_field_type> type;
    union
    {
        long definition;
        s_tag_persist_index<_tag_persist_index_string_list> string_list;
        s_tag_persist_index<_tag_persist_index_custom_search_definition> custom_search_definition;
        s_tag_persist_index<_tag_persist_index_data_definition> data_definition;
        s_tag_persist_index<_tag_persist_index_array_definition> array_definition;
        s_tag_persist_index<_tag_persist_index_struct_definition> struct_definition;
        s_tag_persist_index<_tag_persist_index_block_definition> block_definition;
        s_tag_persist_index<_tag_persist_index_resource_definition> resource_definition;
        s_tag_persist_index<_tag_persist_index_interop_definition> interop_definition;
    };
};

struct s_tag_persist_aggregate_prechunk
{
    s_tag_persistent_identifier persistent_identifier;
    s_tag_persist_index<_tag_persist_index_string_character> name;
    long maximum_element_count;
    s_tag_persist_index<_tag_persist_index_field> fields;
};

struct s_tag_persist_struct_definition
{
    s_tag_persistent_identifier persistent_identifier;
    s_tag_persist_index<_tag_persist_index_string_character> name;
    s_tag_persist_index<_tag_persist_index_field> fields;
};

struct s_tag_persist_array_definition
{
    bool operator==(s_tag_persist_array_definition const & other) const
    {
        return name == other.name && element_count == other.element_count && struct_definition == other.struct_definition;
    }

    s_tag_persist_index<_tag_persist_index_string_character> name;
    long element_count;
    s_tag_persist_index<_tag_persist_index_struct_definition> struct_definition;
};

struct s_tag_persist_block_definition
{
    bool operator==(s_tag_persist_block_definition const & other) const
    {
        return name == other.name && maximum_element_count == other.maximum_element_count && struct_definition == other.struct_definition;
    }

    s_tag_persist_index<_tag_persist_index_string_character> name;
    long maximum_element_count;
    s_tag_persist_index<_tag_persist_index_struct_definition> struct_definition;
};

struct s_tag_persist_resource_definition
{
    bool operator==(s_tag_persist_resource_definition const & other) const
    {
        return name == other.name && flags == other.flags && struct_definition == other.struct_definition;
    }

    s_tag_persist_index<_tag_persist_index_string_character> name;
    unsigned long flags;
    s_tag_persist_index<_tag_persist_index_struct_definition> struct_definition;
};

struct s_tag_persist_interop_definition
{
    bool operator==(s_tag_persist_interop_definition const & other) const
    {
        return name == other.name && struct_definition == other.struct_definition && tag_persistent_identifiers_equal(persistent_identifier, other.persistent_identifier);
    }

    s_tag_persist_index<_tag_persist_index_string_character> name;
    s_tag_persist_index<_tag_persist_index_struct_definition> struct_definition;
    s_tag_persistent_identifier persistent_identifier;
};

struct s_tag_persist_layout_header_prechunk
{
    long string_character_count;
    long string_list_entry_count;
    long string_list_count;
    long custom_search_definition_count;
    long data_definition_count;
    long array_definition_count;
    long field_type_count;
    long field_count;
    long aggregate_count;
};

struct s_tag_persist_layout_header_preinterop
{
    s_tag_persist_index<_tag_persist_index_block_definition> root_block_definition;
    long string_character_count;
    long string_list_entry_count;
    long string_list_count;
    long custom_search_definition_count;
    long data_definition_count;
    long array_definition_count;
    long field_type_count;
    long field_count;
    long struct_definition_count;
    long block_definition_count;
    long resource_definition_count;
};

struct s_tag_persist_layout_header_v3
{
    s_tag_persist_index<_tag_persist_index_block_definition> root_block_definition;
    long string_character_count;
    long string_list_entry_count;
    long string_list_count;
    long custom_search_definition_count;
    long data_definition_count;
    long array_definition_count;
    long field_type_count;
    long field_count;
    long struct_definition_count;
    long block_definition_count;
    long resource_definition_count;
    long interop_definition_count;
};

class c_tag_persist_layout_versioned_header
{
public:
    c_tag_persist_layout_versioned_header(e_tag_persist_layout_version version);

    s_tag_persist_layout_header_prechunk const * get_header_prechunk(void) const;
    s_tag_persist_layout_header_preinterop const * get_header_preinterop(void) const;
    s_tag_persist_layout_header_v3 const * get_header_v3(void) const;
    bool read_header(c_persist_stream * stream);

private:
    s_tag_persist_layout_header_prechunk * get_header_prechunk_mutable(void);
    s_tag_persist_layout_header_preinterop * get_header_preinterop_mutable(void);
    s_tag_persist_layout_header_v3 * get_header_v3_mutable(void);

    e_tag_persist_layout_version m_version;
    union
    {
        s_tag_persist_layout_header_prechunk m_header_prechunk;
        s_tag_persist_layout_header_preinterop m_header_preinterop;
        s_tag_persist_layout_header_v3 m_header_v3;
    };
};

struct s_tag_persist_layout_rebuild_result
{
    s_tag_persist_layout_rebuild_result(void);

    void * storage;
    unsigned long storage_size;
    unsigned long unknown8;
    unsigned long layout_checksum;
    c_wrapped_array_no_init<char const> character_storage;
    c_wrapped_array_no_init<s_tag_struct_definition> struct_definitions;
    c_wrapped_array_no_init<s_tag_field> fields;
    s_tag_block_definition * definition;
};

class c_simple_archiver_visitor :
    public c_persist_archiver_visitor
{
public:
    template<typename t_type>
    c_simple_archiver_visitor(t_type * object) :
        m_object(object)
    {
    }

    virtual bool traverse_leaf(c_persist_archiver const * archiver);
    virtual bool traverse_node(c_persist_archiver const * archiver);
    virtual bool traverse(c_persist_archiver const * archiver);

private:
    c_typed_pointer_holder m_object;
};

class c_simple_restore_archiver_visitor :
    public c_persist_archiver_visitor
{
public:
    template<typename t_type>
    c_simple_restore_archiver_visitor(t_type * object, c_persist_stream * stream) :
        m_object(object),
        m_stream(stream)
    {
    }

    virtual bool traverse_leaf(c_persist_archiver const * archiver);
    virtual bool traverse_node(c_persist_archiver const * archiver);
    virtual bool traverse(c_persist_archiver const * archiver);

private:
    bool visit(c_persist_archiver const * archiver);

    c_typed_pointer_holder m_object;
    c_persist_stream * m_stream;
};

class c_pre_chunk_layout_load_visitor :
    public c_persist_archiver_visitor
{
public:
    c_pre_chunk_layout_load_visitor(c_tag_layout_rebuilder * rebuilder, c_persist_stream * stream);
    virtual bool traverse_leaf(c_persist_archiver const * archiver);
    virtual bool traverse_node(c_persist_archiver const * archiver);
    virtual bool traverse(c_persist_archiver const * archiver);

private:
    c_typed_pointer_holder m_rebuilder;
    c_persist_stream * m_stream;
};

/* ---------- prototypes */

extern bool store_tag_persist_layout(unsigned long group_tag, c_persist_stream * stream);
extern bool calculate_layout_sizes(c_tag_layout_rebuilder * rebuilder, e_tag_persist_layout_version layout_version);
extern bool initialize_layout_storage(c_tag_layout_rebuilder * rebuilder, e_tag_persist_layout_version layout_version);
extern bool load_pre_chunk_layout(c_tag_layout_rebuilder * rebuilder, c_persist_stream * stream, e_tag_persist_layout_version layout_version);
extern bool load_chunked_layout(c_tag_layout_rebuilder * rebuilder, c_persist_stream * stream, e_tag_persist_layout_version layout_version);
extern bool build_tag_persist_layout_from_stream(c_persist_stream * stream, c_allocation_interface * allocator, s_tag_persist_layout_rebuild_result * result);
extern bool build_tag_persist_layout_from_stream_dont_verify(c_persist_stream * stream, c_allocation_interface * allocator, s_tag_persist_layout_rebuild_result * result);
extern void verify_tag_persist_layout(s_tag_persist_layout_rebuild_result * result, c_allocation_interface * allocator);
extern void dispose_tag_persist_layout(c_allocation_interface * allocator, s_tag_persist_layout_rebuild_result * result);

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_GROUP_LAYOUT_H__

