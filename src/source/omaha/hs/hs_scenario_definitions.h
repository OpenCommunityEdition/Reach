#pragma once
#ifndef __HS_SCENARIO_DEFINITIONS_H__
#define __HS_SCENARIO_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_maximum_hs_unit_seats = 64,
    k_maximum_hs_unit_seat_mappings = 65536,
};

enum
{
    _hs_syntax_node_primitive_bit = 0,
    _hs_syntax_node_script_bit,
    _hs_syntax_node_variable_bit,
    _hs_syntax_node_permanent_bit,
};

enum e_hs_script_type
{
    _hs_script_startup = 0,
    _hs_script_dormant,
    _hs_script_continuous,
    _hs_script_static,
};

/* ---------- definitions */

struct s_hs_unit_seat_mapping
{
    long unit_definition_index; // 0x0
    c_big_flags_typed_no_init<long, k_maximum_hs_unit_seats> unit_seats; // 0x4
};

struct s_cache_file_builder_stream_context;

struct hs_source_file
{
    char name[32];
    s_tag_data source;
    s_tag_block external_references;
    union
    {
    unsigned char unknown_40[4]; // hs_source_file stride is 0x44
        unsigned long flags;
    };
};

struct hs_syntax_node
{
    short identifier;
    union
    {
        short script_index;
        short function_index;
        short constant_type;
    };
    short type;
    unsigned short flags;
    long next_node_index;
    long source_offset;
    union
    {
        char const * string_value;
        long long_value;
        float real_value;
        short short_value;
        bool bool_value;
    } data;
    short line_number;
    short pad16;
};

struct hs_script
{
    long name; // 0x0
    short script_type; // 0x4, e_hs_script_type
    short return_type; // 0x6
    long root_expression_index; // 0x8
    s_tag_block parameters; // 0xC
}; // 0x18

/* ---------- prototypes */

extern bool postprocess_hs_source_file(long tag_index, void * element, bool for_editor);
extern void write_hs_syntax_data_to_cache_file(
    long tag_index,
    s_tag_block * block,
    s_cache_file_builder_stream_context const * context,
    void ** out_scratch_address,
    void ** out_virtual_base_address);

/* ---------- globals */

/* ---------- public code */

extern char const * script_get_name(hs_script const * script);

#endif // __HS_SCENARIO_DEFINITIONS_H__
