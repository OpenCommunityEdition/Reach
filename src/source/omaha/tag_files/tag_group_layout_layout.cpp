#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\tag_files\\tag_group_layout_layout.cpp"

/* ---------- headers */

#include "omaha\tag_files\tag_group_layout_layout.h"

/* ---------- constants */

/* ---------- definitions */

typedef c_load_or_save_chunk_section_archiver<c_tag_layout_builder, c_tag_layout_rebuilder, c_tag_layout_rebuilder> c_tag_layout_section_archiver;

/* ---------- prototypes */

template<typename t_proc>
t_proc select_traversal(e_tag_persist_layout_traversal_type traversal_type, t_proc persist_proc, t_proc calculate_sizes_proc, t_proc initialize_proc);

/* ---------- globals */

/* ---------- public code */

bool traverse_tag_persist_layout(c_persist_archiver_visitor * visitor, e_tag_persist_layout_traversal_type traversal_type, e_tag_persist_layout_version version)
{
	c_tag_layout_section_archiver string_data_archiver(
		"string data",
		'str*',
		0,
		&c_tag_layout_builder::save_string_characters,
		&c_tag_layout_rebuilder::load_string_characters,
		select_traversal(
			traversal_type,
			&c_tag_layout_rebuilder::dont_know_dont_care_but_dont_call,
			&c_tag_layout_rebuilder::calculate_strings_size,
			&c_tag_layout_rebuilder::initialize_strings));
	c_tag_layout_section_archiver string_offsets_archiver(
		"string offsets",
		'sz+x',
		0,
		&c_tag_layout_builder::save_string_offsets,
		&c_tag_layout_rebuilder::load_string_list_indices,
		select_traversal(
			traversal_type,
			&c_tag_layout_rebuilder::dont_know_dont_care_but_dont_call,
			&c_tag_layout_rebuilder::calculate_string_list_indices_sizes,
			&c_tag_layout_rebuilder::initialize_string_list_indices));
	c_tag_layout_section_archiver string_lists_archiver(
		"string lists",
		'sz[]',
		0,
		&c_tag_layout_builder::save_string_lists,
		&c_tag_layout_rebuilder::load_string_lists,
		select_traversal(
			traversal_type,
			&c_tag_layout_rebuilder::dont_know_dont_care_but_dont_call,
			&c_tag_layout_rebuilder::calculate_string_lists_sizes,
			&c_tag_layout_rebuilder::initialize_string_lists));
	c_tag_layout_section_archiver custom_search_names_archiver(
		"custom block index search names",
		'csbn',
		0,
		&c_tag_layout_builder::save_custom_search_names,
		&c_tag_layout_rebuilder::load_custom_search_definitions,
		select_traversal(
			traversal_type,
			&c_tag_layout_rebuilder::dont_know_dont_care_but_dont_call,
			&c_tag_layout_rebuilder::calculate_custom_search_definitions_sizes,
			&c_tag_layout_rebuilder::initialize_custom_search_defintions));
	c_tag_layout_section_archiver data_definitions_archiver(
		"data definition names",
		'dtnm',
		0,
		&c_tag_layout_builder::save_data_definition_names,
		&c_tag_layout_rebuilder::load_data_definitions,
		select_traversal(
			traversal_type,
			&c_tag_layout_rebuilder::dont_know_dont_care_but_dont_call,
			&c_tag_layout_rebuilder::calculate_data_definitions_sizes,
			&c_tag_layout_rebuilder::initialize_data_definitions));
	c_tag_layout_section_archiver array_definitions_archiver(
		"array definitions",
		'arr!',
		0,
		&c_tag_layout_builder::save_array_definitions,
		&c_tag_layout_rebuilder::load_array_definitions,
		select_traversal(
			traversal_type,
			&c_tag_layout_rebuilder::dont_know_dont_care_but_dont_call,
			&c_tag_layout_rebuilder::calculate_array_definitions_sizes,
			&c_tag_layout_rebuilder::initialize_array_definitions));
	c_tag_layout_section_archiver field_types_archiver(
		"field types",
		'tgft',
		0,
		&c_tag_layout_builder::save_field_types,
		&c_tag_layout_rebuilder::load_field_types,
		select_traversal(
			traversal_type,
			&c_tag_layout_rebuilder::dont_know_dont_care_but_dont_call,
			&c_tag_layout_rebuilder::calculate_field_types_sizes,
			&c_tag_layout_rebuilder::initialize_field_types));
	c_tag_layout_section_archiver fields_archiver(
		"fields",
		'gras',
		0,
		&c_tag_layout_builder::save_fields,
		&c_tag_layout_rebuilder::load_fields,
		select_traversal(
			traversal_type,
			&c_tag_layout_rebuilder::dont_know_dont_care_but_dont_call,
			&c_tag_layout_rebuilder::calculate_fields_sizes,
			&c_tag_layout_rebuilder::initialize_fields));
	c_tag_layout_section_archiver aggregate_definitions_prechunk_archiver(
		"aggregate definitions",
		'agro',
		0,
		NULL,
		&c_tag_layout_rebuilder::load_aggregates_prechunk,
		select_traversal(
			traversal_type,
			&c_tag_layout_rebuilder::dont_know_dont_care_but_dont_call,
			&c_tag_layout_rebuilder::calculate_aggregates_sizes_prechunk,
			&c_tag_layout_rebuilder::initialize_aggregates_prechunk));
	c_tag_layout_section_archiver struct_definitions_v2_archiver(
		"struct definitions",
		'stv2',
		0,
		&c_tag_layout_builder::save_struct_definitions,
		&c_tag_layout_rebuilder::load_struct_definitions_v2,
		select_traversal(
			traversal_type,
			&c_tag_layout_rebuilder::dont_know_dont_care_but_dont_call,
			&c_tag_layout_rebuilder::calculate_struct_definitions_sizes_v2,
			&c_tag_layout_rebuilder::initialize_struct_definitions_v2));
	c_tag_layout_section_archiver block_definitions_v2_archiver(
		"block definitions",
		'blv2',
		0,
		&c_tag_layout_builder::save_block_definitions,
		&c_tag_layout_rebuilder::load_block_definitions_v2,
		select_traversal(
			traversal_type,
			&c_tag_layout_rebuilder::dont_know_dont_care_but_dont_call,
			&c_tag_layout_rebuilder::calculate_block_definitions_sizes_v2,
			&c_tag_layout_rebuilder::initialize_block_definitions_v2));
	c_tag_layout_section_archiver resource_definitions_v2_archiver(
		"resource definitions",
		'rcv2',
		0,
		&c_tag_layout_builder::save_resource_definitions,
		&c_tag_layout_rebuilder::load_resource_definitions_v2,
		select_traversal(
			traversal_type,
			&c_tag_layout_rebuilder::dont_know_dont_care_but_dont_call,
			&c_tag_layout_rebuilder::calculate_resource_definitions_sizes_v2,
			&c_tag_layout_rebuilder::initialize_resource_definitions_v2));
	c_tag_layout_section_archiver interop_definitions_archiver(
		"interop definitions",
		']==[',
		0,
		&c_tag_layout_builder::save_interop_definitions,
		&c_tag_layout_rebuilder::load_interop_definitions,
		select_traversal(
			traversal_type,
			&c_tag_layout_rebuilder::dont_know_dont_care_but_dont_call,
			&c_tag_layout_rebuilder::calculate_interop_definitions_sizes,
			&c_tag_layout_rebuilder::initialize_interop_definitions));
	bool success = false;

	switch (version)
	{
	case _tag_persist_layout_version_prechunk:
	{
		s_persist_archiver_holder section_archivers[] =
		{
			s_persist_archiver_holder::make(string_data_archiver),
			s_persist_archiver_holder::make(string_offsets_archiver),
			s_persist_archiver_holder::make(string_lists_archiver),
			s_persist_archiver_holder::make(custom_search_names_archiver),
			s_persist_archiver_holder::make(data_definitions_archiver),
			s_persist_archiver_holder::make(array_definitions_archiver),
			s_persist_archiver_holder::make(field_types_archiver),
			s_persist_archiver_holder::make(fields_archiver),
			s_persist_archiver_holder::make(aggregate_definitions_prechunk_archiver),
		};
		c_chunk_with_sections_archiver tag_layout_pre_chunk_archiver("tag layout pre chunk", 'tgly', 1, section_archivers);
		success = visitor->traverse(&tag_layout_pre_chunk_archiver);
		break;
	}
	case _tag_persist_layout_version_preinterop:
	{
		s_persist_archiver_holder section_archivers[] =
		{
			s_persist_archiver_holder::make(string_data_archiver),
			s_persist_archiver_holder::make(string_offsets_archiver),
			s_persist_archiver_holder::make(string_lists_archiver),
			s_persist_archiver_holder::make(custom_search_names_archiver),
			s_persist_archiver_holder::make(data_definitions_archiver),
			s_persist_archiver_holder::make(array_definitions_archiver),
			s_persist_archiver_holder::make(field_types_archiver),
			s_persist_archiver_holder::make(fields_archiver),
			s_persist_archiver_holder::make(block_definitions_v2_archiver),
			s_persist_archiver_holder::make(resource_definitions_v2_archiver),
			s_persist_archiver_holder::make(struct_definitions_v2_archiver),
		};
		c_chunk_with_sections_archiver tag_layout_pre_interop_archiver("tag layout pre interop", 'tgly', 2, section_archivers);
		success = visitor->traverse(&tag_layout_pre_interop_archiver);
		break;
	}
	case _tag_persist_layout_version_v3:
	{
		s_persist_archiver_holder section_archivers[] =
		{
			s_persist_archiver_holder::make(string_data_archiver),
			s_persist_archiver_holder::make(string_offsets_archiver),
			s_persist_archiver_holder::make(string_lists_archiver),
			s_persist_archiver_holder::make(custom_search_names_archiver),
			s_persist_archiver_holder::make(data_definitions_archiver),
			s_persist_archiver_holder::make(array_definitions_archiver),
			s_persist_archiver_holder::make(field_types_archiver),
			s_persist_archiver_holder::make(fields_archiver),
			s_persist_archiver_holder::make(block_definitions_v2_archiver),
			s_persist_archiver_holder::make(resource_definitions_v2_archiver),
			s_persist_archiver_holder::make(interop_definitions_archiver),
			s_persist_archiver_holder::make(struct_definitions_v2_archiver),
		};
		c_chunk_with_sections_archiver tag_layout_v3_archiver("tag layout v3", 'tgly', 3, section_archivers);
		success = visitor->traverse(&tag_layout_v3_archiver);
		break;
	}
	default:
		halt_tag_debug_untracked_jul_11_2011(379, "unreachable");
		break;
	}

	return success;
}

/* ---------- private code */

template<typename t_proc>
t_proc select_traversal(e_tag_persist_layout_traversal_type traversal_type, t_proc persist_proc, t_proc calculate_sizes_proc, t_proc initialize_proc)
{
	switch (traversal_type)
	{
	case _tag_persist_layout_traversal_load:
		return persist_proc;
	case _tag_persist_layout_traversal_calculate_sizes:
		return calculate_sizes_proc;
	case _tag_persist_layout_traversal_initialize_storage:
		return initialize_proc;
	default:
		return NULL;
	}
}
