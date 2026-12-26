#pragma once

#include "omaha\game\incidents\incident_definitions.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\tag_files\tag_group_definitions.h"

struct s_incident_definition_v1
{
    long name;
    c_flags_no_init<e_incident_definition_flag, unsigned char, k_incident_definition_flag_count> flags;
    c_flags<e_game_type_legacy, unsigned char, k_game_type_legacy_count> disallowed_game_types;
    s_tag_block suppressed_incidents;
    s_tag_block specialized_incidents;
    s_tag_block accumulator_incidents;
    s_tag_block responses;
};

struct s_incident_globals_definition_v1
{
    c_flags<e_game_type_legacy, unsigned char, k_game_type_legacy_count> disallowed_game_types;
    s_tag_block incidents;
};

extern s_tag_block_definition incident_definition_block_v1;
extern s_tag_block_definition incident_globals_definition_v1_block;
extern s_string_list_definition campaign_metagame_bucket_type_with_none_enum;
extern s_string_list_definition campaign_metagame_bucket_class_with_none_enum;

class c_incident_definition_block_vtable
{
public:
    static s_tag_struct_definition * get_fixup_source_definition_proc(void);
    static bool fixup_old_struct_proc(
        c_basic_buffer<void> & source, s_tag_struct_definition const * source_definition,
        c_basic_buffer<void> & destination, s_tag_struct_definition const * destination_definition,
        c_tag_allocator * allocator, bool source_from_disk);
};

class c_incident_globals_group_vtable
{
public:
    static s_tag_struct_definition * get_fixup_source_definition_proc(void);
    static bool fixup_old_struct_proc(
        c_basic_buffer<void> & source, s_tag_struct_definition const * source_definition,
        c_basic_buffer<void> & destination, s_tag_struct_definition const * destination_definition,
        c_tag_allocator * allocator, bool source_from_disk);
};

extern bool game_is_campaign(void);
extern char const * find_tag_string_end_explicit(char const * string, char const * terminators);

class c_tag_field_name_splitter
{
public:
    c_tag_field_name_splitter(char const * name);
    c_wrapped_array<char const> const & get_field_name(void) const;

private:
    c_wrapped_array<char const> m_field_name;
    c_wrapped_array<char const> m_description;
};
