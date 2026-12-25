#pragma once
#ifndef __TAG_GROUP_LAYOUT_H__
#define __TAG_GROUP_LAYOUT_H__

/* ---------- headers */

#include "omaha\tag_files\tag_group_series.h"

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
    _tag_persist_index_string_list = 2,
    _tag_persist_index_field_type = 3,
    _tag_persist_index_field = 5,
    _tag_persist_index_custom_search_definition = 6,
    _tag_persist_index_data_definition = 7,
    _tag_persist_index_array_definition = 8,
    _tag_persist_index_struct_definition = 9,
    _tag_persist_index_block_definition = 10,
};

/* ---------- definitions */

template<long k_index_type>
struct s_tag_persist_index
{
    long get_raw_index(void) const
    {
        return m_index;
    }

    long m_index;
};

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
};

struct s_tag_persist_field
{
    s_tag_persist_index<_tag_persist_index_string_character> name;
    s_tag_persist_index<_tag_persist_index_field_type> type;
    long definition;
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
    s_tag_persist_index<_tag_persist_index_string_character> name;
    long element_count;
    s_tag_persist_index<_tag_persist_index_struct_definition> struct_definition;
};

struct s_tag_persist_block_definition
{
    s_tag_persist_index<_tag_persist_index_string_character> name;
    long maximum_element_count;
    s_tag_persist_index<_tag_persist_index_struct_definition> struct_definition;
};

struct s_tag_persist_resource_definition
{
    s_tag_persist_index<_tag_persist_index_string_character> name;
    unsigned long flags;
    s_tag_persist_index<_tag_persist_index_struct_definition> struct_definition;
};

struct s_tag_persist_interop_definition
{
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

class c_persist_stream;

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
        s_tag_persist_layout_header_prechunk m_prechunk;
        long m_storage[13];
    };
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_GROUP_LAYOUT_H__

