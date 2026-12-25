#pragma once
#ifndef __TAG_GROUP_LAYOUT_READER_H__
#define __TAG_GROUP_LAYOUT_READER_H__

/* ---------- headers */

#include "omaha\memory\persist.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_group_layout.h"

/* ---------- constants */

/* ---------- definitions */

class c_tag_layout_rebuilder
{
public:
    c_tag_layout_rebuilder(e_tag_persist_layout_version version, c_tag_persist_layout_versioned_header const * versioned_header);

    void add_scoped_temporary_storage(unsigned long size);
    void add_persistent_temporary_storage(unsigned long size);
    void add_permanent_storage(unsigned long size);

    bool calculate_strings_size(void);
    bool initialize_strings(void);
    bool load_string_characters(c_persist_stream * stream);

    bool calculate_string_list_indices_sizes(void);
    bool initialize_string_list_indices(void);
    bool load_string_list_indices(c_persist_stream * stream);

    bool calculate_string_lists_sizes(void);
    bool initialize_string_lists(void);
    bool load_string_lists(c_persist_stream * stream);

    bool calculate_custom_search_definitions_sizes(void);
    bool initialize_custom_search_defintions(void);
    bool load_custom_search_definitions(c_persist_stream * stream);

    bool calculate_data_definitions_sizes(void);
    bool initialize_data_definitions(void);
    bool load_data_definitions(c_persist_stream * stream);

    bool calculate_array_definitions_sizes(void);
    bool initialize_array_definitions(void);
    bool load_array_definitions(c_persist_stream * stream);

    bool calculate_field_types_sizes(void);
    bool initialize_field_types(void);
    bool load_field_types(c_persist_stream * stream);

    bool calculate_fields_sizes(void);
    bool initialize_fields(void);
    bool load_fields(c_persist_stream * stream);

    bool calculate_aggregates_sizes_prechunk(void);
    bool initialize_aggregates_prechunk(void);
    bool load_aggregates_prechunk(c_persist_stream * stream);

    bool calculate_struct_definitions_sizes_v2(void);
    bool initialize_struct_definitions_v2(void);
    bool load_struct_definitions_v2(c_persist_stream * stream);

    bool calculate_block_definitions_sizes_v2(void);
    bool initialize_block_definitions_v2(void);
    bool load_block_definitions_v2(c_persist_stream * stream);

    bool calculate_resource_definitions_sizes_v2(void);
    bool initialize_resource_definitions_v2(void);
    bool load_resource_definitions_v2(c_persist_stream * stream);

    bool calculate_interop_definitions_sizes(void);
    bool initialize_interop_definitions(void);
    bool load_interop_definitions(c_persist_stream * stream);

    unsigned long get_temporary_storage_size(void);
    unsigned long get_permanent_storage_size(void);
    bool dont_know_dont_care_but_dont_call(void);
    void initialize_storage(c_wrapped_array<unsigned char> & temporary_storage, c_wrapped_array<unsigned char> & permanent_storage);

    s_tag_block_definition * get_root_block_definition(void);
    c_wrapped_array<s_tag_struct_definition> & get_struct_definitions(void);
    c_wrapped_array<s_tag_field> & get_all_fields(void);
    void get_character_storage(c_wrapped_array_no_init<char const> * out_character_storage) const;
    unsigned long calculate_layout_checksum(void) const;

private:
    void build_code_field_name_to_persisted_field_name_map(s_static_array<char const *, k_tag_field_count> * out_field_name_map) const;
    void match_persisted_types_to_code_types(s_static_array<char const *, k_tag_field_count> const & field_name_map);
    void build_field_types(void);
    void build_fields(s_tag_persist_field const * persist_fields, long field_count);
    void build_aggregates_prechunk(s_tag_persist_aggregate_prechunk const * persist_aggregates, long aggregate_count);
    void build_string_lists(s_tag_persist_string_list const * persist_string_lists, long string_list_count);
    void build_struct_definitions(s_tag_persist_struct_definition const * persist_struct_definitions, long struct_definition_count);
    void build_block_definitions(s_tag_persist_block_definition const * persist_block_definitions, long block_definition_count);
    void build_resource_definitions(s_tag_persist_resource_definition const * persist_resource_definitions, long resource_definition_count);
    void build_interop_definitions(s_tag_persist_interop_definition const * persist_interop_definitions, long interop_definition_count);

    long get_tag_field_list_size(s_tag_struct_definition * struct_definition);
    s_tag_field * get_mutable_fields(s_tag_struct_definition * struct_definition);
    char const * get_string(s_tag_persist_index<_tag_persist_index_string_character> string_index) const;
    e_tag_field get_field_type(s_tag_persist_index<_tag_persist_index_field_type> field_type_index) const;
    void * get_field_definition(s_tag_persist_field const * persist_field);
    s_tag_field * get_fields(s_tag_persist_index<_tag_persist_index_field> field_index);
    char const ** get_string_array(s_tag_persist_index<_tag_persist_index_string_list_entry> string_index, long string_count);

    e_tag_persist_layout_version m_version;
    long m_root_block_definition_index;
    long m_string_character_count;
    long m_string_list_entry_count;
    long m_string_list_count;
    long m_custom_search_definition_count;
    long m_data_definition_count;
    long m_array_definition_count;
    long m_field_type_count;
    long m_field_count;
    long m_struct_definition_count;
    long m_block_definition_count;
    long m_resource_definition_count;
    long m_interop_definition_count;
    unsigned long m_scoped_temporary_storage_size;
    unsigned long m_persistent_temporary_storage_size;
    unsigned long m_permanent_storage_size;
    c_wrapped_array<e_tag_field> m_persist_to_code_field_type_map;
    c_wrapped_array<s_tag_persist_field_type> m_persist_types;
    c_wrapped_array<char> m_character_storage;
    c_wrapped_array<s_block_index_custom_search_definition> m_custom_search_definitions;
    c_wrapped_array<s_tag_data_definition> m_data_definitions;
    c_wrapped_array<s_tag_array_definition> m_array_definitions;
    c_wrapped_array<s_tag_field> m_field_storage;
    c_wrapped_array<s_tag_struct_definition> m_struct_definitions;
    c_wrapped_array<s_tag_block_definition> m_block_definitions;
    c_wrapped_array<s_tag_resource_definition> m_resource_definitions;
    c_wrapped_array<s_tag_interop_definition> m_interop_definitions;
    c_wrapped_array<char const *> m_string_pointer_storage;
    c_wrapped_array<s_string_list_definition> m_string_list_storage;
    c_raw_storage_buffer_iterator m_temporary_storage;
    c_raw_storage_buffer_iterator m_permanent_storage;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_GROUP_LAYOUT_READER_H__

