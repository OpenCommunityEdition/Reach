#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\tag_files\\tag_group_layout_writer.cpp"

/* ---------- headers */

#include "omaha\tag_files\tag_group_layout_writer.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\tag_files\tag_field_editors\tag_field_editor_defaults.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_group_editing.h"
#include "omaha\tag_files\tag_group_layout_layout.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\toolbox\chunk_persist_streams.h"

#include <algorithm>
#include <set>
#include <string>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

template<typename t_type>
long add_explicit_list(t_type const * begin, t_type const * end, array_template<t_type> & list);

template<typename t_type>
long find_or_add_explicit_list(t_type const * begin, t_type const * end, array_template<t_type> & list);

/* ---------- globals */

/* ---------- public code */

c_tag_layout_builder::c_tag_layout_builder(e_tag_persist_layout_version version) :
    m_version(version)
{
    m_root_block_definition_index.clear();
}

s_tag_persist_index<_tag_persist_index_string_character> c_tag_layout_builder::add_string(char const * string)
{
    char string_buffer[256];
    char const * actual_string = string ? string : "";
    char const * actual_string_end = tag_field_name_find_end(actual_string);

    // only the part of a field name before its first markup character is stored
    if (*actual_string_end)
    {
        csstrnzcpy(string_buffer, actual_string, MIN(sizeof(string_buffer), actual_string_end - actual_string + 1));
        actual_string_end = string_buffer + (actual_string_end - actual_string);
        actual_string = string_buffer;
    }
    assert_tag_debug_untracked_jul_11_2011(92, *actual_string_end=='\0');
    actual_string_end++;

    s_tag_persist_index<_tag_persist_index_string_character> index = { find_or_add_explicit_list(actual_string, actual_string_end, m_string_characters) };

    return index;
}

s_tag_persist_index<_tag_persist_index_string_list> c_tag_layout_builder::add_string_list(char const * const name, char const * const * strings, long string_count)
{
    array_template<s_tag_persist_string_character_index> string_indices;

    string_indices.resize(string_count);
    for (long string_index = 0; string_index < string_count; string_index++)
    {
        string_indices[string_index] = add_string(strings[string_index]);
    }

    s_tag_persist_string_list persist_definition = { add_string(name), string_count, { add_explicit_list<s_tag_persist_string_character_index>(string_indices.begin(), string_indices.end(), m_string_offsets) } };
    s_tag_persist_index<_tag_persist_index_string_list> string_list_index = { m_string_lists.append(persist_definition) };

    return string_list_index;
}

s_tag_persist_index<_tag_persist_index_custom_search_definition> c_tag_layout_builder::add_custom_search_definition(s_block_index_custom_search_definition const * definition)
{
    s_tag_persist_string_character_index name = add_string(definition->name);
    s_tag_persist_index<_tag_persist_index_custom_search_definition> index = { find_or_add_explicit_list(&name, &name + 1, m_custom_search_names) };

    return index;
}

s_tag_persist_index<_tag_persist_index_data_definition> c_tag_layout_builder::add_data_definition(s_tag_data_definition const * definition)
{
    s_tag_persist_string_character_index name = add_string(definition->name);
    s_tag_persist_index<_tag_persist_index_data_definition> index = { find_or_add_explicit_list(&name, &name + 1, m_data_definition_names) };

    return index;
}

s_tag_persist_index<_tag_persist_index_field_type> c_tag_layout_builder::add_field_type(s_tag_persist_field_type const & field_type)
{
    s_tag_persist_index<_tag_persist_index_field_type> index = { m_field_types.append(field_type) };

    return index;
}

s_tag_persist_index<_tag_persist_index_field> c_tag_layout_builder::add_field_list(s_tag_persist_field const * fields, long field_count)
{
    s_tag_persist_index<_tag_persist_index_field> index = { m_fields.size() };

    m_fields.append(fields, field_count);

    return index;
}

s_tag_persist_index<_tag_persist_index_struct_definition> c_tag_layout_builder::reserve_struct_definition(void)
{
    s_tag_persist_index<_tag_persist_index_struct_definition> index = { m_struct_definitions.new_element_index() };

    return index;
}

void c_tag_layout_builder::add_struct_definition(s_tag_persist_index<_tag_persist_index_struct_definition> index, s_tag_persist_struct_definition const & definition)
{
    m_struct_definitions.element(index.get_raw_index()) = definition;
}

s_tag_persist_index<_tag_persist_index_array_definition> c_tag_layout_builder::add_array_definition(s_tag_persist_array_definition const & definition)
{
    s_tag_persist_index<_tag_persist_index_array_definition> index = { find_or_add_explicit_list(&definition, &definition + 1, m_array_definitions) };

    return index;
}

s_tag_persist_index<_tag_persist_index_block_definition> c_tag_layout_builder::add_block_definition(s_tag_persist_block_definition const & definition)
{
    s_tag_persist_index<_tag_persist_index_block_definition> index = { find_or_add_explicit_list(&definition, &definition + 1, m_block_definitions) };

    return index;
}

s_tag_persist_index<_tag_persist_index_resource_definition> c_tag_layout_builder::add_resource_definition(s_tag_persist_resource_definition const & definition)
{
    s_tag_persist_index<_tag_persist_index_resource_definition> index = { find_or_add_explicit_list(&definition, &definition + 1, m_resource_definitions) };

    return index;
}

s_tag_persist_index<_tag_persist_index_interop_definition> c_tag_layout_builder::add_interop_definition(s_tag_persist_interop_definition const & definition)
{
    s_tag_persist_index<_tag_persist_index_interop_definition> index = { find_or_add_explicit_list(&definition, &definition + 1, m_interop_definitions) };

    return index;
}

void c_tag_layout_builder::set_root_block_definition_index(s_tag_persist_index<_tag_persist_index_block_definition> index)
{
    assert_tag_debug_untracked_jul_11_2011(245, m_root_block_definition_index.get_raw_index()==NONE);
    m_root_block_definition_index = index;
}

bool c_tag_layout_builder::write(c_persist_stream * stream)
{
    bool success = true;
    long version = m_version;

    switch (m_version)
    {
    case _tag_persist_layout_version_preinterop:
    {
        assert_tag_debug_untracked_jul_11_2011(299, m_interop_definitions.size()==0);

        s_tag_persist_layout_header_preinterop preinterop_header =
        {
            m_root_block_definition_index,
            m_string_characters.size(),
            m_string_offsets.size(),
            m_string_lists.size(),
            m_custom_search_names.size(),
            m_data_definition_names.size(),
            m_array_definitions.size(),
            m_field_types.size(),
            m_fields.size(),
            m_struct_definitions.size(),
            m_block_definitions.size(),
            m_resource_definitions.size(),
        };

        success = true;
        success = success && stream->write_typed(&version, 1);
        success = success && stream->write_typed(&preinterop_header, 1);
        break;
    }
    case _tag_persist_layout_version_v3:
    {
        s_tag_persist_layout_header_v3 header =
        {
            m_root_block_definition_index,
            m_string_characters.size(),
            m_string_offsets.size(),
            m_string_lists.size(),
            m_custom_search_names.size(),
            m_data_definition_names.size(),
            m_array_definitions.size(),
            m_field_types.size(),
            m_fields.size(),
            m_struct_definitions.size(),
            m_block_definitions.size(),
            m_resource_definitions.size(),
            m_interop_definitions.size(),
        };

        success = true;
        success = success && stream->write_typed(&version, 1);
        success = success && stream->write_typed(&header, 1);
        break;
    }
    default:
        success = false;
        halt_tag_debug_untracked_jul_11_2011(352, "unreachable");
        break;
    }

    if (success)
    {
        c_simple_persist_archiver_visitor visitor(this, stream);
        traverse_tag_persist_layout(&visitor, _tag_persist_layout_traversal_load, m_version);
    }

    return success;
}

bool c_tag_layout_builder::save_string_characters(c_persist_stream * stream)
{
    return stream->write_typed(m_string_characters.get_elements(), m_string_characters.size());
}

bool c_tag_layout_builder::save_string_offsets(c_persist_stream * stream)
{
    return stream->write_typed(m_string_offsets.get_elements(), m_string_offsets.size());
}

bool c_tag_layout_builder::save_string_lists(c_persist_stream * stream)
{
    return stream->write_typed(m_string_lists.get_elements(), m_string_lists.size());
}

bool c_tag_layout_builder::save_custom_search_names(c_persist_stream * stream)
{
    return stream->write_typed(m_custom_search_names.get_elements(), m_custom_search_names.size());
}

bool c_tag_layout_builder::save_data_definition_names(c_persist_stream * stream)
{
    return stream->write_typed(m_data_definition_names.get_elements(), m_data_definition_names.size());
}

bool c_tag_layout_builder::save_array_definitions(c_persist_stream * stream)
{
    return stream->write_typed(m_array_definitions.get_elements(), m_array_definitions.size());
}

bool c_tag_layout_builder::save_field_types(c_persist_stream * stream)
{
    return stream->write_typed(m_field_types.get_elements(), m_field_types.size());
}

bool c_tag_layout_builder::save_fields(c_persist_stream * stream)
{
    return stream->write_typed(m_fields.get_elements(), m_fields.size());
}

bool c_tag_layout_builder::save_struct_definitions(c_persist_stream * stream)
{
    return stream->write_typed(m_struct_definitions.get_elements(), m_struct_definitions.size());
}

bool c_tag_layout_builder::save_block_definitions(c_persist_stream * stream)
{
    return stream->write_typed(m_block_definitions.get_elements(), m_block_definitions.size());
}

bool c_tag_layout_builder::save_resource_definitions(c_persist_stream * stream)
{
    return stream->write_typed(m_resource_definitions.get_elements(), m_resource_definitions.size());
}

bool c_tag_layout_builder::save_interop_definitions(c_persist_stream * stream)
{
    return stream->write_typed(m_interop_definitions.get_elements(), m_interop_definitions.size());
}

bool store_tag_block_persist_layout(s_tag_block_definition const * block_definition, c_persist_stream * stream)
{
    c_tag_layout_builder builder(_tag_persist_layout_version_v3);
    c_tag_layout_builder_context context(&builder);

    context.build_from_root_block_definition(block_definition);
    bool success = builder.write(stream);

    return success;
}

c_tag_layout_builder_context::c_tag_layout_builder_context(c_tag_layout_builder * builder) :
    m_builder(builder)
{
}

void c_tag_layout_builder_context::build_from_root_block_definition(s_tag_block_definition const * block_definition)
{
    add_all_field_types();
    add_root_block_definition(block_definition);
}

/* ---------- private code */

void c_tag_layout_builder_context::add_root_block_definition(s_tag_block_definition const * block_definition)
{
    s_tag_persist_index<_tag_persist_index_block_definition> index = add_block_definition_recursive(block_definition);

    m_builder->set_root_block_definition_index(index);
}

void c_tag_layout_builder_context::add_all_field_types(void)
{
    // field types are added when a field first uses them
    s_tag_persist_index<_tag_persist_index_field_type> index = { NONE };

    m_field_type_indices.set_all(index);
}

s_tag_persist_index<_tag_persist_index_block_definition> c_tag_layout_builder_context::add_block_definition_recursive(s_tag_block_definition const * block_definition)
{
    s_tag_persist_index<_tag_persist_index_struct_definition> struct_definition_index = add_aggregate_recursive(block_definition->struct_definition);
    s_tag_persist_block_definition persist_definition =
    {
        m_builder->add_string(block_definition->get_block_name()),
        block_definition->maximum_element_count,
        struct_definition_index,
    };

    return m_builder->add_block_definition(persist_definition);
}

c_tag_layout_builder_context::c_add_aggregate_args::c_add_aggregate_args(s_tag_struct_definition const * struct_definition)
{
    name = struct_definition->get_name();
    fields = struct_definition->get_fields();
    struct_size = struct_definition->get_struct_size();
    type_key = struct_definition->get_type_key();
    persistent_identifier = struct_definition->get_persistent_identifier();
}

s_tag_persist_index<_tag_persist_index_struct_definition> c_tag_layout_builder_context::add_aggregate_recursive(c_add_aggregate_args args)
{
    std::pair<t_struct_definition_map::iterator, bool> insert_result = m_struct_definition_indices.insert(std::make_pair(args.type_key, s_tag_persist_index<_tag_persist_index_struct_definition>()));
    s_tag_persist_index<_tag_persist_index_struct_definition> & aggregate_index = insert_result.first->second;
    std::set<std::pair<std::string, long> > field_names;

    if (insert_result.second)
    {
        // reserve the index before visiting the fields: they can refer back to this struct
        aggregate_index = m_builder->reserve_struct_definition();

        long field_count = 0;
        for (s_tag_field const * field = args.fields; field->type != _field_terminator; field_count++, field++)
        {
        }
        field_count++;

        array_template<s_tag_persist_field> persist_fields;
        persist_fields.resize(field_count);

        for (long field_index = 0; field_index < field_count; field_index++)
        {
            s_tag_persist_field * persist_field = persist_fields.get_element(field_index);
            s_tag_field const * tag_field = &args.fields[field_index];

            if (tag_field_is_persistent(tag_field))
            {
                persist_field->name = m_builder->add_string(tag_field->name);
                persist_field->type = get_persist_field_type(tag_field->type);

                switch (tag_field->type)
                {
                case _field_data:
                {
                    s_tag_data_definition const * data_definition = get_field_definition<_field_data>(tag_field);
                    persist_field->data_definition = m_builder->add_data_definition(data_definition);
                    break;
                }
                case _field_block:
                {
                    s_tag_block_definition const * block_definition = get_field_definition<_field_block>(tag_field);
                    persist_field->block_definition = add_block_definition_recursive(block_definition);
                    break;
                }
                case _field_struct:
                {
                    s_tag_struct_definition const * struct_definition = get_field_definition<_field_struct>(tag_field);
                    persist_field->struct_definition = add_struct_definition_recursive(struct_definition);
                    break;
                }
                case _field_resource:
                {
                    s_tag_resource_definition const * resource_definition = get_field_definition<_field_resource>(tag_field);
                    persist_field->resource_definition = add_resource_definition_recursive(resource_definition);
                    break;
                }
                case _field_array:
                {
                    s_tag_array_definition const * array_definition = get_field_definition<_field_array>(tag_field);
                    persist_field->array_definition = add_array_definition_recursive(array_definition);
                    break;
                }
                case _field_interop:
                {
                    s_tag_interop_definition const * interop_definition = get_field_definition<_field_interop>(tag_field);
                    persist_field->interop_definition = add_interop_definition_recursive(interop_definition);
                    break;
                }
                case _field_pad:
                case _field_skip:
                    // the definition of padding is its size
                    persist_field->definition = reinterpret_cast<long>(tag_field->definition);
                    break;
                default:
                    switch (tag_field_get_base_type(tag_field))
                    {
                    case _tag_field_base_type_block:
                    case _tag_field_base_type_custom_block:
                    {
                        s_tag_block_definition const * block_definition = void_cast<s_tag_block_definition const *>(tag_field->definition);
                        persist_field->block_definition = add_block_definition_recursive(block_definition);
                        break;
                    }
                    case _tag_field_base_type_custom_block_index:
                    {
                        s_block_index_custom_search_definition const * custom_search_definition = get_field_definition<_tag_field_base_type_custom_block_index>(tag_field);
                        persist_field->custom_search_definition = m_builder->add_custom_search_definition(custom_search_definition);
                        break;
                    }
                    case _tag_field_base_type_char_enum:
                    case _tag_field_base_type_long_block_flags:
                        persist_field->string_list = add_string_list(void_cast<s_string_list_definition const *>(tag_field->definition));
                        break;
                    }
                    break;
                }
            }
            else
            {
                persist_field->name = m_builder->add_string("");
                persist_field->type = get_persist_field_type(_field_custom);
            }
        }

        s_tag_persist_struct_definition persist_struct =
        {
            args.persistent_identifier,
            m_builder->add_string(args.name),
            m_builder->add_field_list(persist_fields.get_elements(), persist_fields.size()),
        };
        m_builder->add_struct_definition(aggregate_index, persist_struct);
    }

    return aggregate_index;
}

s_tag_persist_index<_tag_persist_index_field_type> c_tag_layout_builder_context::get_persist_field_type(e_tag_field field_type)
{
    s_tag_persist_index<_tag_persist_index_field_type> & index = m_field_type_indices[field_type];

    if (index.get_raw_index() == NONE)
    {
        s_tag_persist_field_type persist_type =
        {
            m_builder->add_string(tag_field_type_name(field_type)),
            tag_field_type_raw_size(field_type),
            tag_field_has_storage_chunk(field_type),
        };
        index = m_builder->add_field_type(persist_type);
    }

    return index;
}

s_tag_persist_index<_tag_persist_index_string_list> c_tag_layout_builder_context::add_string_list(s_string_list_definition const * string_list_definition)
{
    std::pair<t_string_list_map::iterator, bool> insert_result = m_string_list_indices.insert(std::make_pair(string_list_definition, s_tag_persist_index<_tag_persist_index_string_list>()));
    s_tag_persist_index<_tag_persist_index_string_list> & index = insert_result.first->second;

    if (insert_result.second)
    {
        index = m_builder->add_string_list(string_list_definition->name, string_list_definition->strings, string_list_definition->string_count);
    }

    return index;
}

s_tag_persist_index<_tag_persist_index_array_definition> c_tag_layout_builder_context::add_array_definition_recursive(s_tag_array_definition const * array_definition)
{
    s_tag_persist_index<_tag_persist_index_struct_definition> struct_definition_index = add_aggregate_recursive(array_definition->struct_definition);
    s_tag_persist_array_definition persist_definition =
    {
        m_builder->add_string(array_definition->get_array_name()),
        array_definition->element_count,
        struct_definition_index,
    };

    return m_builder->add_array_definition(persist_definition);
}

s_tag_persist_index<_tag_persist_index_interop_definition> c_tag_layout_builder_context::add_interop_definition_recursive(s_tag_interop_definition const * interop_definition)
{
    s_tag_persist_index<_tag_persist_index_struct_definition> struct_definition_index = add_aggregate_recursive(interop_definition->get_descriptor_definition());
    s_tag_persist_interop_definition persist_definition =
    {
        m_builder->add_string(interop_definition->get_interop_name()),
        struct_definition_index,
        interop_definition->get_interop_type_identifier(),
    };

    return m_builder->add_interop_definition(persist_definition);
}

s_tag_persist_index<_tag_persist_index_struct_definition> c_tag_layout_builder_context::add_struct_definition_recursive(s_tag_struct_definition const * struct_definition)
{
    s_tag_persist_index<_tag_persist_index_struct_definition> index = add_aggregate_recursive(struct_definition);

    return index;
}

s_tag_persist_index<_tag_persist_index_resource_definition> c_tag_layout_builder_context::add_resource_definition_recursive(s_tag_resource_definition const * resource_definition)
{
    s_tag_persist_index<_tag_persist_index_struct_definition> struct_definition_index = add_aggregate_recursive(resource_definition->struct_definition);
    s_tag_persist_resource_definition persist_definition =
    {
        m_builder->add_string(resource_definition->get_resource_name()),
        resource_definition->persistent_flags,
        struct_definition_index,
    };

    return m_builder->add_resource_definition(persist_definition);
}

bool c_simple_persist_archiver_visitor::traverse_leaf(c_persist_archiver const * archiver)
{
    halt_tag_debug_untracked_jul_11_2011(258, "halt()");
    return false;
}

bool c_simple_persist_archiver_visitor::traverse_node(c_persist_archiver const * archiver)
{
    halt_tag_debug_untracked_jul_11_2011(264, "halt()");
    return false;
}

bool c_simple_persist_archiver_visitor::traverse(c_persist_archiver const * archiver)
{
    return visit(archiver);
}

bool c_simple_persist_archiver_visitor::visit(c_persist_archiver const * archiver)
{
    c_persist_chunk_writer chunk_writer(m_stream);
    bool success = persist_chunk_with_archiver(archiver, m_object, &chunk_writer);

    return success;
}

template<typename t_type>
long add_explicit_list(t_type const * begin, t_type const * end, array_template<t_type> & list)
{
    long first_index = list.size();
    long count = end - begin;

    list.append(begin, count);

    return first_index;
}

template<typename t_type>
long find_or_add_explicit_list(t_type const * begin, t_type const * end, array_template<t_type> & list)
{
    t_type const * elements = list.begin();
    t_type const * elements_end = list.end();
    t_type const * found = std::search(elements, elements_end, begin, end);
    long index = found - elements;

    if (found == elements_end)
    {
        index = add_explicit_list(begin, end, list);
    }

    return index;
}
