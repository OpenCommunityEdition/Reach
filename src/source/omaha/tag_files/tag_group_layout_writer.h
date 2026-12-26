#pragma once
#ifndef __TAG_GROUP_LAYOUT_WRITER_H__
#define __TAG_GROUP_LAYOUT_WRITER_H__

/* ---------- headers */

#include "omaha\memory\array.h"
#include "omaha\memory\persist.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\tag_group_layout.h"
#include "omaha\tag_files\tag_group_series.h"
#include "omaha\toolbox\chunk_persist_stream_helpers.h"

#include <map>

/* ---------- constants */

/* ---------- definitions */

struct s_block_index_custom_search_definition;
struct s_tag_data_definition;
class c_persist_stream;

class c_tag_layout_builder
{
public:
    c_tag_layout_builder(e_tag_persist_layout_version version);

    s_tag_persist_index<_tag_persist_index_string_character> add_string(char const * string);
    s_tag_persist_index<_tag_persist_index_string_list> add_string_list(char const * const name, char const * const * strings, long string_count);
    s_tag_persist_index<_tag_persist_index_custom_search_definition> add_custom_search_definition(s_block_index_custom_search_definition const * definition);
    s_tag_persist_index<_tag_persist_index_data_definition> add_data_definition(s_tag_data_definition const * definition);
    s_tag_persist_index<_tag_persist_index_field_type> add_field_type(s_tag_persist_field_type const & field_type);
    s_tag_persist_index<_tag_persist_index_field> add_field_list(s_tag_persist_field const * fields, long field_count);
    s_tag_persist_index<_tag_persist_index_struct_definition> reserve_struct_definition(void);
    void add_struct_definition(s_tag_persist_index<_tag_persist_index_struct_definition> index, s_tag_persist_struct_definition const & definition);
    s_tag_persist_index<_tag_persist_index_array_definition> add_array_definition(s_tag_persist_array_definition const & definition);
    s_tag_persist_index<_tag_persist_index_block_definition> add_block_definition(s_tag_persist_block_definition const & definition);
    s_tag_persist_index<_tag_persist_index_resource_definition> add_resource_definition(s_tag_persist_resource_definition const & definition);
    s_tag_persist_index<_tag_persist_index_interop_definition> add_interop_definition(s_tag_persist_interop_definition const & definition);
    void set_root_block_definition_index(s_tag_persist_index<_tag_persist_index_block_definition> index);

    bool write(c_persist_stream * stream);

    bool save_string_characters(c_persist_stream * stream);
    bool save_string_offsets(c_persist_stream * stream);
    bool save_string_lists(c_persist_stream * stream);
    bool save_custom_search_names(c_persist_stream * stream);
    bool save_data_definition_names(c_persist_stream * stream);
    bool save_array_definitions(c_persist_stream * stream);
    bool save_field_types(c_persist_stream * stream);
    bool save_fields(c_persist_stream * stream);
    bool save_struct_definitions(c_persist_stream * stream);
    bool save_block_definitions(c_persist_stream * stream);
    bool save_resource_definitions(c_persist_stream * stream);
    bool save_interop_definitions(c_persist_stream * stream);

private:
    e_tag_persist_layout_version m_version; // 0x0
    s_tag_persist_index<_tag_persist_index_block_definition> m_root_block_definition_index; // 0x4
    array_template<char> m_string_characters; // 0x8
    array_template<s_tag_persist_string_character_index> m_string_offsets; // 0x1C
    array_template<s_tag_persist_string_list> m_string_lists; // 0x30
    array_template<s_tag_persist_string_character_index> m_custom_search_names; // 0x44
    array_template<s_tag_persist_string_character_index> m_data_definition_names; // 0x58
    array_template<s_tag_persist_array_definition> m_array_definitions; // 0x6C
    array_template<s_tag_persist_field_type> m_field_types; // 0x80
    array_template<s_tag_persist_field> m_fields; // 0x94
    array_template<s_tag_persist_struct_definition> m_struct_definitions; // 0xA8
    array_template<s_tag_persist_block_definition> m_block_definitions; // 0xBC
    array_template<s_tag_persist_resource_definition> m_resource_definitions; // 0xD0
    array_template<s_tag_persist_interop_definition> m_interop_definitions; // 0xE4
};

// walks a block definition and everything it references, and adds each definition to the builder once
class c_tag_layout_builder_context
{
public:
    c_tag_layout_builder_context(c_tag_layout_builder * builder);
    void build_from_root_block_definition(s_tag_block_definition const * block_definition);

private:
    class c_add_aggregate_args
    {
    public:
        c_add_aggregate_args(s_tag_struct_definition const * struct_definition);

        char const * name; // 0x0
        s_tag_field const * fields; // 0x4
        long struct_size; // 0x8
        void const * type_key; // 0xC
        s_tag_persistent_identifier persistent_identifier; // 0x10
    };

    typedef std::map<void const *, s_tag_persist_index<_tag_persist_index_struct_definition> > t_struct_definition_map;
    typedef std::map<s_string_list_definition const *, s_tag_persist_index<_tag_persist_index_string_list> > t_string_list_map;

    void add_root_block_definition(s_tag_block_definition const * block_definition);
    void add_all_field_types(void);
    s_tag_persist_index<_tag_persist_index_block_definition> add_block_definition_recursive(s_tag_block_definition const * block_definition);
    s_tag_persist_index<_tag_persist_index_struct_definition> add_aggregate_recursive(c_add_aggregate_args args);
    s_tag_persist_index<_tag_persist_index_field_type> get_persist_field_type(e_tag_field field_type);
    s_tag_persist_index<_tag_persist_index_string_list> add_string_list(s_string_list_definition const * string_list_definition);
    s_tag_persist_index<_tag_persist_index_array_definition> add_array_definition_recursive(s_tag_array_definition const * array_definition);
    s_tag_persist_index<_tag_persist_index_interop_definition> add_interop_definition_recursive(s_tag_interop_definition const * interop_definition);
    s_tag_persist_index<_tag_persist_index_struct_definition> add_struct_definition_recursive(s_tag_struct_definition const * struct_definition);
    s_tag_persist_index<_tag_persist_index_resource_definition> add_resource_definition_recursive(s_tag_resource_definition const * resource_definition);

    c_tag_layout_builder * m_builder; // 0x0
    t_struct_definition_map m_struct_definition_indices; // 0x4
    s_static_array<s_tag_persist_index<_tag_persist_index_field_type>, k_tag_field_count> m_field_type_indices; // 0x20
    t_string_list_map m_string_list_indices; // 0x118
};

class c_simple_persist_archiver_visitor :
    public c_persist_archiver_visitor
{
public:
    template<typename t_type>
    c_simple_persist_archiver_visitor(t_type * object, c_persist_stream * stream) :
        m_object(object),
        m_stream(stream)
    {
    }

    virtual bool traverse_leaf(c_persist_archiver const * archiver);
    virtual bool traverse_node(c_persist_archiver const * archiver);
    virtual bool traverse(c_persist_archiver const * archiver);

private:
    bool visit(c_persist_archiver const * archiver);

    c_typed_pointer_holder m_object; // 0x4
    c_persist_stream * m_stream; // 0xC
};

/* ---------- prototypes */

extern bool store_tag_block_persist_layout(s_tag_block_definition const * block_definition, c_persist_stream * stream);

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_GROUP_LAYOUT_WRITER_H__

