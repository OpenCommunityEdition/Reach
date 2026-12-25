/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\tag_files\\tag_group_layout_reader.cpp"

#include "omaha\tag_files\tag_group_layout_reader.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\memory\crc.h"
#include "omaha\tag_files\tag_field_locator.h"
#include "omaha\tag_files\tag_groups.h"

#include <algorithm>
#include <limits.h>
#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_data_definition g_raw_data_definition = { "g_raw_data_definition", 0, 0, LONG_MAX, "LONG_MAX" };

/* ---------- public code */

c_tag_layout_rebuilder::c_tag_layout_rebuilder(e_tag_persist_layout_version version, c_tag_persist_layout_versioned_header const * versioned_header) :
    m_version(version),
    m_scoped_temporary_storage_size(0),
    m_persistent_temporary_storage_size(0),
    m_permanent_storage_size(0)
{
    m_interop_definition_count = -1;

    switch (m_version)
    {
    case _tag_persist_layout_version_prechunk:
    {
        s_tag_persist_layout_header_prechunk const * header = versioned_header->get_header_prechunk();
        m_root_block_definition_index = 0;
        m_string_character_count = header->string_character_count;
        m_string_list_entry_count = header->string_list_entry_count;
        m_string_list_count = header->string_list_count;
        m_custom_search_definition_count = header->custom_search_definition_count;
        m_data_definition_count = header->data_definition_count;
        m_array_definition_count = header->array_definition_count;
        m_field_type_count = header->field_type_count;
        m_field_count = header->field_count;
        m_struct_definition_count = header->aggregate_count;
        m_block_definition_count = header->aggregate_count;
        m_resource_definition_count = header->aggregate_count;
        break;
    }
    case _tag_persist_layout_version_preinterop:
    {
        s_tag_persist_layout_header_preinterop const * header = versioned_header->get_header_preinterop();
        m_root_block_definition_index = header->root_block_definition.get_raw_index();
        m_string_character_count = header->string_character_count;
        m_string_list_entry_count = header->string_list_entry_count;
        m_string_list_count = header->string_list_count;
        m_custom_search_definition_count = header->custom_search_definition_count;
        m_data_definition_count = header->data_definition_count;
        m_array_definition_count = header->array_definition_count;
        m_field_type_count = header->field_type_count;
        m_field_count = header->field_count;
        m_struct_definition_count = header->struct_definition_count;
        m_block_definition_count = header->block_definition_count;
        m_resource_definition_count = header->resource_definition_count;
        break;
    }
    case _tag_persist_layout_version_v3:
    {
        s_tag_persist_layout_header_v3 const * header = versioned_header->get_header_v3();
        m_root_block_definition_index = header->root_block_definition.get_raw_index();
        m_string_character_count = header->string_character_count;
        m_string_list_entry_count = header->string_list_entry_count;
        m_string_list_count = header->string_list_count;
        m_custom_search_definition_count = header->custom_search_definition_count;
        m_data_definition_count = header->data_definition_count;
        m_array_definition_count = header->array_definition_count;
        m_field_type_count = header->field_type_count;
        m_field_count = header->field_count;
        m_struct_definition_count = header->struct_definition_count;
        m_block_definition_count = header->block_definition_count;
        m_resource_definition_count = header->resource_definition_count;
        m_interop_definition_count = header->interop_definition_count;
        break;
    }
    default:
        halt_tag_debug_untracked_jul_11_2011(133, "unreachable");
        break;
    }
}

void c_tag_layout_rebuilder::add_scoped_temporary_storage(unsigned long size)
{
    m_scoped_temporary_storage_size = MAX(m_scoped_temporary_storage_size, size);
}

void c_tag_layout_rebuilder::add_persistent_temporary_storage(unsigned long size)
{
    m_persistent_temporary_storage_size += size;
}

void c_tag_layout_rebuilder::add_permanent_storage(unsigned long size)
{
    m_permanent_storage_size += size;
}

bool c_tag_layout_rebuilder::calculate_strings_size(void)
{
    unsigned long permanent_size = get_total_unaligned_raw_size<char>(m_string_character_count);
    add_permanent_storage(permanent_size);
    return true;
}

bool c_tag_layout_rebuilder::initialize_strings(void)
{
    m_permanent_storage.set_wrapped_array(m_character_storage, m_string_character_count);
    return true;
}

bool c_tag_layout_rebuilder::load_string_characters(c_persist_stream * stream)
{
    bool success = stream->read_typed(m_character_storage.get_elements(), m_character_storage.count());
    return success;
}

bool c_tag_layout_rebuilder::calculate_string_list_indices_sizes(void)
{
    unsigned long temporary_storage_size = get_total_unaligned_raw_size<s_tag_persist_index<_tag_persist_index_string_list_entry>>(m_string_list_entry_count);
    add_scoped_temporary_storage(temporary_storage_size);
    unsigned long permanent_storage_size = get_total_unaligned_raw_size<char const *>(m_string_list_entry_count);
    add_permanent_storage(permanent_storage_size);
    return true;
}

bool c_tag_layout_rebuilder::initialize_string_list_indices(void)
{
    m_permanent_storage.set_wrapped_array(m_string_pointer_storage, m_string_list_entry_count);
    return true;
}

bool c_tag_layout_rebuilder::load_string_list_indices(c_persist_stream * stream)
{
    c_raw_storage_buffer_iterator storage_iterator = m_temporary_storage;
    c_wrapped_array<s_tag_persist_index<_tag_persist_index_string_character>> persist_strings;
    storage_iterator.set_wrapped_array(persist_strings, m_string_list_entry_count);

    bool success = stream->read_typed(persist_strings.get_elements(), persist_strings.count());
    if (success)
    {
        for (long string_list_index = 0, string_count = m_string_pointer_storage.count(); string_list_index < string_count; string_list_index++)
        {
            m_string_pointer_storage[string_list_index] = get_string(persist_strings[string_list_index]);
        }
    }

    return success;
}

bool c_tag_layout_rebuilder::calculate_string_lists_sizes(void)
{
    unsigned long scoped_size = get_total_unaligned_raw_size<s_tag_persist_string_list>(m_string_list_count);
    add_scoped_temporary_storage(scoped_size);
    unsigned long permanent_size = get_total_unaligned_raw_size<s_string_list_definition>(m_string_list_count);
    add_permanent_storage(permanent_size);
    return true;
}

bool c_tag_layout_rebuilder::initialize_string_lists(void)
{
    m_permanent_storage.set_wrapped_array(m_string_list_storage, m_string_list_count);
    return true;
}

bool c_tag_layout_rebuilder::load_string_lists(c_persist_stream * stream)
{
    c_raw_storage_buffer_iterator storage_iterator = m_temporary_storage;
    c_wrapped_array<s_tag_persist_string_list> persist_storage;
    storage_iterator.set_wrapped_array(persist_storage, m_string_list_count);

    bool success = stream->read_typed(persist_storage.get_elements(), persist_storage.count());
    if (success)
    {
        build_string_lists(persist_storage.get_elements(), persist_storage.count());
    }

    return success;
}

bool c_tag_layout_rebuilder::calculate_custom_search_definitions_sizes(void)
{
    unsigned long scoped_size = get_total_unaligned_raw_size<s_tag_persist_index<_tag_persist_index_custom_search_definition>>(m_custom_search_definition_count);
    add_scoped_temporary_storage(scoped_size);
    unsigned long permanent_size = get_total_unaligned_raw_size<s_block_index_custom_search_definition>(m_custom_search_definition_count);
    add_permanent_storage(permanent_size);
    return true;
}

bool c_tag_layout_rebuilder::initialize_custom_search_defintions(void)
{
    m_permanent_storage.set_wrapped_array(m_custom_search_definitions, m_custom_search_definition_count);
    return true;
}

bool c_tag_layout_rebuilder::load_custom_search_definitions(c_persist_stream * stream)
{
    c_raw_storage_buffer_iterator storage_iterator = m_temporary_storage;
    c_wrapped_array<s_tag_persist_index<_tag_persist_index_string_character>> persist_storage;
    storage_iterator.set_wrapped_array(persist_storage, m_custom_search_definition_count);

    bool success = stream->read_typed(persist_storage.get_elements(), persist_storage.count());
    if (success)
    {
        std::fill(m_custom_search_definitions.begin(), m_custom_search_definitions.end(), g_null_custom_search_block_reference);

        for (long index = 0, count = persist_storage.count(); index < count; index++)
        {
            m_custom_search_definitions[index].name = get_string(persist_storage[index]);
        }
    }

    return success;
}

bool c_tag_layout_rebuilder::calculate_data_definitions_sizes(void)
{
    unsigned long scoped_size = get_total_unaligned_raw_size<s_tag_persist_index<_tag_persist_index_data_definition>>(m_data_definition_count);
    add_scoped_temporary_storage(scoped_size);
    unsigned long permanent_size = get_total_unaligned_raw_size<s_tag_data_definition>(m_data_definition_count);
    add_permanent_storage(permanent_size);
    return true;
}

bool c_tag_layout_rebuilder::initialize_data_definitions(void)
{
    m_permanent_storage.set_wrapped_array(m_data_definitions, m_data_definition_count);
    return true;
}

bool c_tag_layout_rebuilder::load_data_definitions(c_persist_stream * stream)
{
    c_raw_storage_buffer_iterator storage_iterator = m_temporary_storage;
    c_wrapped_array<s_tag_persist_index<_tag_persist_index_string_character>> persist_storage;
    storage_iterator.set_wrapped_array(persist_storage, m_data_definition_count);

    bool success = stream->read_typed(persist_storage.get_elements(), persist_storage.count());
    if (success)
    {
        std::fill(m_data_definitions.begin(), m_data_definitions.end(), g_raw_data_definition);

        for (long index = 0, count = persist_storage.count(); index < count; index++)
        {
            m_data_definitions[index].name = get_string(persist_storage[index]);
            m_data_definitions[index].flags = FLAG(13);
        }
    }

    return success;
}

bool c_tag_layout_rebuilder::calculate_array_definitions_sizes(void)
{
    unsigned long scoped_size = get_total_unaligned_raw_size<s_tag_persist_index<_tag_persist_index_array_definition>>(m_array_definition_count);
    add_scoped_temporary_storage(scoped_size);
    unsigned long permanent_size = get_total_unaligned_raw_size<s_tag_array_definition>(m_array_definition_count);
    add_permanent_storage(permanent_size);
    return true;
}

bool c_tag_layout_rebuilder::initialize_array_definitions(void)
{
    m_permanent_storage.set_wrapped_array(m_array_definitions, m_array_definition_count);
    return true;
}

bool c_tag_layout_rebuilder::load_array_definitions(c_persist_stream * stream)
{
    c_raw_storage_buffer_iterator storage_iterator = m_temporary_storage;
    c_wrapped_array<s_tag_persist_array_definition> persist_storage;
    storage_iterator.set_wrapped_array(persist_storage, m_array_definition_count);

    bool success = stream->read_typed(persist_storage.get_elements(), persist_storage.count());
    if (success)
    {
        for (long index = 0, count = persist_storage.count(); index < count; index++)
        {
            s_tag_persist_array_definition const & persist_array_definition = persist_storage[index];
            m_array_definitions[index].name = get_string(persist_array_definition.name);
            m_array_definitions[index].element_count = persist_array_definition.element_count;
            m_array_definitions[index].element_count_string = "";
            m_array_definitions[index].struct_definition = &m_struct_definitions[persist_array_definition.struct_definition.get_raw_index()];
        }
    }

    return success;
}

bool c_tag_layout_rebuilder::calculate_field_types_sizes(void)
{
    unsigned long temporary_size = get_total_unaligned_raw_size<e_tag_field>(m_field_type_count);
    temporary_size += get_total_unaligned_raw_size<s_tag_persist_field_type>(m_field_type_count);
    add_persistent_temporary_storage(temporary_size);
    return true;
}

bool c_tag_layout_rebuilder::initialize_field_types(void)
{
    m_temporary_storage.set_wrapped_array(m_persist_to_code_field_type_map, m_field_type_count);
    m_temporary_storage.set_wrapped_array(m_persist_types, m_field_type_count);
    return true;
}

bool c_tag_layout_rebuilder::load_field_types(c_persist_stream * stream)
{
    bool success = stream->read_typed(m_persist_types.get_elements(), m_persist_types.count());
    if (success)
    {
        build_field_types();
    }

    return success;
}

bool c_tag_layout_rebuilder::calculate_fields_sizes(void)
{
    unsigned long scoped_size = get_total_unaligned_raw_size<s_tag_persist_field>(m_field_count);
    add_scoped_temporary_storage(scoped_size);
    unsigned long permanent_size = get_total_unaligned_raw_size<s_tag_field>(m_field_count);
    add_permanent_storage(permanent_size);
    return true;
}

bool c_tag_layout_rebuilder::initialize_fields(void)
{
    m_permanent_storage.set_wrapped_array(m_field_storage, m_field_count);
    return true;
}

bool c_tag_layout_rebuilder::load_fields(c_persist_stream * stream)
{
    c_raw_storage_buffer_iterator storage_iterator = m_temporary_storage;
    c_wrapped_array<s_tag_persist_field> persist_storage;
    storage_iterator.set_wrapped_array(persist_storage, m_field_count);

    bool success = stream->read_typed(persist_storage.get_elements(), persist_storage.count());
    if (success)
    {
        build_fields(persist_storage.get_elements(), persist_storage.count());
    }

    return success;
}

bool c_tag_layout_rebuilder::calculate_aggregates_sizes_prechunk(void)
{
    assert_tag_debug_untracked_jul_11_2011(453, m_version==_tag_persist_layout_version_prechunk);
    assert_tag_debug_untracked_jul_11_2011(454, m_struct_definition_count==m_block_definition_count);
    assert_tag_debug_untracked_jul_11_2011(455, m_struct_definition_count==m_resource_definition_count);

    long aggregate_count = m_struct_definition_count;
    unsigned long scoped_size = get_total_unaligned_raw_size<s_tag_persist_aggregate_prechunk>(aggregate_count);
    add_scoped_temporary_storage(scoped_size);
    unsigned long permanent_size =
        get_total_unaligned_raw_size<s_tag_struct_definition>(m_struct_definition_count) +
        get_total_unaligned_raw_size<s_tag_block_definition>(m_block_definition_count) +
        get_total_unaligned_raw_size<s_tag_resource_definition>(m_resource_definition_count);
    add_permanent_storage(permanent_size);
    return true;
}

bool c_tag_layout_rebuilder::initialize_aggregates_prechunk(void)
{
    assert_tag_debug_untracked_jul_11_2011(477, m_version==_tag_persist_layout_version_prechunk);

    m_permanent_storage.set_wrapped_array(m_struct_definitions, m_struct_definition_count);
    m_permanent_storage.set_wrapped_array(m_block_definitions, m_block_definition_count);
    m_permanent_storage.set_wrapped_array(m_resource_definitions, m_resource_definition_count);
    return true;
}

bool c_tag_layout_rebuilder::load_aggregates_prechunk(c_persist_stream * stream)
{
    assert_tag_debug_untracked_jul_11_2011(487, m_version==_tag_persist_layout_version_prechunk);
    assert_tag_debug_untracked_jul_11_2011(488, m_struct_definition_count==m_block_definition_count);
    assert_tag_debug_untracked_jul_11_2011(489, m_struct_definition_count==m_resource_definition_count);

    long aggregate_count = m_struct_definition_count;
    c_raw_storage_buffer_iterator storage_iterator = m_temporary_storage;
    c_wrapped_array<s_tag_persist_aggregate_prechunk> persist_definitions;
    storage_iterator.set_wrapped_array(persist_definitions, aggregate_count);

    bool success = stream->read_typed(persist_definitions.get_elements(), persist_definitions.count());
    if (success)
    {
        build_aggregates_prechunk(persist_definitions.get_elements(), persist_definitions.count());
    }

    return success;
}

bool c_tag_layout_rebuilder::calculate_struct_definitions_sizes_v2(void)
{
    unsigned long scoped_size = get_total_unaligned_raw_size<s_tag_persist_struct_definition>(m_struct_definition_count);
    add_scoped_temporary_storage(scoped_size);
    unsigned long permanent_size = get_total_unaligned_raw_size<s_tag_struct_definition>(m_struct_definition_count);
    add_permanent_storage(permanent_size);
    return true;
}

bool c_tag_layout_rebuilder::initialize_struct_definitions_v2(void)
{
    assert_tag_debug_untracked_jul_11_2011(522, m_version>_tag_persist_layout_version_prechunk);

    m_permanent_storage.set_wrapped_array(m_struct_definitions, m_struct_definition_count);
    return true;
}

bool c_tag_layout_rebuilder::load_struct_definitions_v2(c_persist_stream * stream)
{
    c_raw_storage_buffer_iterator storage_iterator = m_temporary_storage;
    c_wrapped_array<s_tag_persist_struct_definition> persist_struct_definitions;
    storage_iterator.set_wrapped_array(persist_struct_definitions, m_struct_definition_count);

    bool success = stream->read_typed(persist_struct_definitions.get_elements(), persist_struct_definitions.count());
    if (success)
    {
        build_struct_definitions(persist_struct_definitions.get_elements(), persist_struct_definitions.count());
    }

    return success;
}

bool c_tag_layout_rebuilder::calculate_block_definitions_sizes_v2(void)
{
    unsigned long scoped_size = get_total_unaligned_raw_size<s_tag_persist_block_definition>(m_block_definition_count);
    add_scoped_temporary_storage(scoped_size);
    unsigned long permanent_size = get_total_unaligned_raw_size<s_tag_block_definition>(m_block_definition_count);
    add_permanent_storage(permanent_size);
    return true;
}

bool c_tag_layout_rebuilder::initialize_block_definitions_v2(void)
{
    assert_tag_debug_untracked_jul_11_2011(559, m_version>_tag_persist_layout_version_prechunk);

    m_permanent_storage.set_wrapped_array(m_block_definitions, m_block_definition_count);
    return true;
}

bool c_tag_layout_rebuilder::load_block_definitions_v2(c_persist_stream * stream)
{
    c_raw_storage_buffer_iterator storage_iterator = m_temporary_storage;
    c_wrapped_array<s_tag_persist_block_definition> persist_storage;
    storage_iterator.set_wrapped_array(persist_storage, m_block_definition_count);

    bool success = stream->read_typed(persist_storage.get_elements(), persist_storage.count());
    if (success)
    {
        build_block_definitions(persist_storage.get_elements(), persist_storage.count());
    }

    return success;
}

bool c_tag_layout_rebuilder::calculate_resource_definitions_sizes_v2(void)
{
    unsigned long scoped_size = get_total_unaligned_raw_size<s_tag_persist_resource_definition>(m_resource_definition_count);
    add_scoped_temporary_storage(scoped_size);
    unsigned long permanent_size = get_total_unaligned_raw_size<s_tag_resource_definition>(m_resource_definition_count);
    add_permanent_storage(permanent_size);
    return true;
}

bool c_tag_layout_rebuilder::initialize_resource_definitions_v2(void)
{
    assert_tag_debug_untracked_jul_11_2011(596, m_version>_tag_persist_layout_version_prechunk);

    m_permanent_storage.set_wrapped_array(m_resource_definitions, m_resource_definition_count);
    return true;
}

bool c_tag_layout_rebuilder::load_resource_definitions_v2(c_persist_stream * stream)
{
    c_raw_storage_buffer_iterator storage_iterator = m_temporary_storage;
    c_wrapped_array<s_tag_persist_resource_definition> persist_storage;
    storage_iterator.set_wrapped_array(persist_storage, m_resource_definition_count);

    bool success = stream->read_typed(persist_storage.get_elements(), persist_storage.count());
    if (success)
    {
        build_resource_definitions(persist_storage.get_elements(), persist_storage.count());
    }

    return success;
}

bool c_tag_layout_rebuilder::calculate_interop_definitions_sizes(void)
{
    unsigned long scoped_size = get_total_unaligned_raw_size<s_tag_persist_interop_definition>(m_interop_definition_count);
    add_scoped_temporary_storage(scoped_size);
    unsigned long permanent_size = get_total_unaligned_raw_size<s_tag_interop_definition>(m_interop_definition_count);
    add_permanent_storage(permanent_size);
    return true;
}

bool c_tag_layout_rebuilder::initialize_interop_definitions(void)
{
    assert_tag_debug_untracked_jul_11_2011(633, m_version>_tag_persist_layout_version_prechunk);

    m_permanent_storage.set_wrapped_array(m_interop_definitions, m_interop_definition_count);
    return true;
}

bool c_tag_layout_rebuilder::load_interop_definitions(c_persist_stream * stream)
{
    c_raw_storage_buffer_iterator storage_iterator = m_temporary_storage;
    c_wrapped_array<s_tag_persist_interop_definition> persist_storage;
    storage_iterator.set_wrapped_array(persist_storage, m_interop_definition_count);

    bool success = stream->read_typed(persist_storage.get_elements(), persist_storage.count());
    if (success)
    {
        build_interop_definitions(persist_storage.get_elements(), persist_storage.count());
    }

    return success;
}

unsigned long c_tag_layout_rebuilder::get_temporary_storage_size(void)
{
    return m_scoped_temporary_storage_size + m_persistent_temporary_storage_size;
}

unsigned long c_tag_layout_rebuilder::get_permanent_storage_size(void)
{
    return m_permanent_storage_size;
}

bool c_tag_layout_rebuilder::dont_know_dont_care_but_dont_call(void)
{
    halt_tag_debug_untracked_jul_11_2011(669, "what the hell are you doing?");
    return false;
}

void c_tag_layout_rebuilder::initialize_storage(c_wrapped_array<unsigned char> & temporary_storage, c_wrapped_array<unsigned char> & permanent_storage)
{
    m_temporary_storage.initialize(temporary_storage.begin(), temporary_storage.end());
    m_permanent_storage.initialize(permanent_storage.begin(), permanent_storage.end());
}

s_tag_block_definition * c_tag_layout_rebuilder::get_root_block_definition(void)
{
    return &m_block_definitions[m_root_block_definition_index];
}

c_wrapped_array<s_tag_struct_definition> & c_tag_layout_rebuilder::get_struct_definitions(void)
{
    return m_struct_definitions;
}

c_wrapped_array<s_tag_field> & c_tag_layout_rebuilder::get_all_fields(void)
{
    return m_field_storage;
}

void c_tag_layout_rebuilder::get_character_storage(c_wrapped_array_no_init<char const> * out_character_storage) const
{
    assert_tag_debug_untracked_jul_11_2011(703, out_character_storage);
    out_character_storage->set_elements(m_character_storage.get_elements(), m_character_storage.count());
}

unsigned long c_tag_layout_rebuilder::calculate_layout_checksum(void) const
{
    unsigned long crc = crc_new();

    for (s_tag_field const * field = m_field_storage.begin(), * end = m_field_storage.end(); field != end; field++)
    {
        if (tag_field_is_persistent(field))
        {
            crc = crc_checksum_buffer(crc, &field->type, sizeof(field->type));
            crc = crc_checksum_buffer(crc, field->name, strlen(field->name));

            switch (field->type)
            {
            case _field_pad:
            case _field_skip:
                crc = crc_checksum_buffer(crc, &field->definition, sizeof(field->definition));
                break;
            case _field_array:
            {
                s_tag_array_definition const * array_definition = ::get_field_definition<_field_array>(field);
                long element_count = array_definition->element_count;
                crc = crc_checksum_buffer(crc, &element_count, sizeof(element_count));
            }
            case _field_block:
            case _field_struct:
            case _field_resource:
            case _field_interop:
            {
                s_tag_struct_definition const * struct_definition = tag_field_get_aggregate_definition(field);
                s_tag_persistent_identifier const & identifier = struct_definition->get_persistent_identifier();
                crc = crc_checksum_buffer(crc, &identifier, sizeof(identifier));
                break;
            }
            default:
                switch (tag_field_get_base_type(field))
                {
                case _tag_field_base_type_block:
                case _tag_field_base_type_custom_block:
                {
                    s_tag_block_definition const * block_definition = tag_field_get_block_reference_definition(field);
                    s_tag_persistent_identifier const & identifier = block_definition->get_persistent_identifier();
                    crc = crc_checksum_buffer(crc, &identifier, sizeof(identifier));
                    break;
                }
                case _tag_field_base_type_custom_block_index:
                {
                    s_block_index_custom_search_definition const * custom_search_definition = ::get_field_definition<_tag_field_base_type_custom_block_index>(field);
                    crc = crc_checksum_buffer(crc, custom_search_definition->name, strlen(custom_search_definition->name));
                    break;
                }
                case _tag_field_base_type_char_enum:
                case _tag_field_base_type_long_block_flags:
                {
                    s_string_list_definition const * string_list_definition = static_cast<s_string_list_definition const *>(field->definition);
                    crc = crc_checksum_buffer(crc, string_list_definition->name, strlen(string_list_definition->name));
                    break;
                }
                }
                break;
            }
        }
    }

    return crc;
}

/* ---------- private code */

void c_tag_layout_rebuilder::build_code_field_name_to_persisted_field_name_map(s_static_array<char const *, k_tag_field_count> * out_field_name_map) const
{
    for (long field_type = 0; field_type < k_tag_field_count; field_type++)
    {
        char const * code_name = tag_field_type_name(field_type);
        (*out_field_name_map)[field_type] = NULL;

        for (long persist_type_index = 0, persist_type_count = m_persist_types.count(); persist_type_index < persist_type_count; persist_type_index++)
        {
            s_tag_persist_field_type const & persist_type = m_persist_types[persist_type_index];
            char const * persist_type_name = get_string(persist_type.name);
            if (strcmp(persist_type_name, code_name) == 0)
            {
                (*out_field_name_map)[field_type] = persist_type_name;
                break;
            }
        }
    }
}

void c_tag_layout_rebuilder::match_persisted_types_to_code_types(s_static_array<char const *, k_tag_field_count> const & field_name_map)
{
    c_big_flags<k_tag_field_count> used_field_types;
    char const * const * begin = field_name_map.get_elements();
    char const * const * end = begin + field_name_map.get_count();

    for (long persist_type_index = 0, persist_type_count = m_persist_types.count(); persist_type_index < persist_type_count; persist_type_index++)
    {
        s_tag_persist_field_type & persist_type = m_persist_types[persist_type_index];
        char const * persist_type_name = get_string(persist_type.name);
        char const * const * found_name = std::find(begin, end, persist_type_name);
        long field_type = found_name - begin;
        if (field_type < k_tag_field_count)
        {
            assert_tag_debug_untracked_jul_11_2011(840, !used_field_types.test(field_type));
            used_field_types.set(field_type, true);
            m_persist_to_code_field_type_map[persist_type_index] = static_cast<e_tag_field>(field_type);
        }
        else
        {
            m_persist_to_code_field_type_map[persist_type_index] = _field_custom;
        }
    }
}

void c_tag_layout_rebuilder::build_field_types(void)
{
    assert_tag_debug_untracked_jul_11_2011(856, m_persist_types.count()==m_persist_to_code_field_type_map.count());

    s_static_array<char const *, k_tag_field_count> field_name_map;
    build_code_field_name_to_persisted_field_name_map(&field_name_map);
    match_persisted_types_to_code_types(field_name_map);
}

void c_tag_layout_rebuilder::build_fields(s_tag_persist_field const * persist_fields, long field_count)
{
    assert_tag_debug_untracked_jul_11_2011(869, m_field_storage.count()==field_count);

    for (long index = 0; index < field_count; index++)
    {
        s_tag_persist_field const & persist_field = persist_fields[index];
        s_tag_field & tag_field = m_field_storage[index];

        tag_field.name = get_string(persist_field.name);
        tag_field.type = get_field_type(persist_field.type);
        tag_field.definition = get_field_definition(&persist_field);
        tag_field.custom_data = NULL;
    }
}

void c_tag_layout_rebuilder::build_aggregates_prechunk(s_tag_persist_aggregate_prechunk const * persist_aggregates, long aggregate_count)
{
    assert_tag_debug_untracked_jul_11_2011(890, m_struct_definition_count==m_block_definition_count);
    assert_tag_debug_untracked_jul_11_2011(891, m_struct_definition_count==m_resource_definition_count);
    assert_tag_debug_untracked_jul_11_2011(892, aggregate_count==m_struct_definition_count);

    for (long index = 0; index < aggregate_count; index++)
    {
        s_tag_persist_aggregate_prechunk const * persist_aggregate = &persist_aggregates[index];
        char const * name = get_string(persist_aggregate->name);
        s_tag_struct_definition tag_struct_definition =
        {
            name,
            name,
            __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
            909,
            persist_aggregate->persistent_identifier,
            get_fields(persist_aggregate->fields),
            0,
            "0",
            0,
            -1,
            -1,
            NULL,
            0,
            0,
            NULL,
            NULL,
            false,
            &g_empty_tag_struct_legacy_vtable_shim,
        };

        m_struct_definitions[index] = tag_struct_definition;
        m_struct_definitions[index].runtime_data.runtime_flags |= FLAG(6);
        m_struct_definitions[index].runtime_data.field_types.set_all();
        m_struct_definitions[index].runtime_data.recursive_field_types.set_all();

        s_tag_block_definition block_definition =
        {
            name,
            name,
            LONG_MAX,
            "LONG_MAX",
            &m_struct_definitions[index],
        };

        m_block_definitions[index] = block_definition;

        s_tag_resource_definition new_resource_definition =
        {
            name,
            0,
            &m_struct_definitions[index],
            NULL,
            0,
            __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
            932,
        };

        m_resource_definitions[index] = new_resource_definition;
    }

    for (long index = 0; index < aggregate_count; index++)
    {
        s_tag_struct_definition * struct_definition = &m_struct_definitions[index];
        if (struct_definition->get_struct_size() == 0)
        {
            assert_tag_debug_untracked_jul_11_2011(953, ITERATOR_IN_RANGE(struct_definition->get_fields(), m_field_storage.begin(), m_field_storage.end()));
            struct_definition->struct_size = get_tag_field_list_size(struct_definition);
        }
    }
}

void c_tag_layout_rebuilder::build_string_lists(s_tag_persist_string_list const * persist_string_lists, long string_list_count)
{
    assert_tag_debug_untracked_jul_11_2011(967, string_list_count==m_string_list_storage.count());

    for (long index = 0; index < string_list_count; index++)
    {
        s_tag_persist_string_list const & persist_string_list = persist_string_lists[index];
        s_string_list_definition & string_list_definition = m_string_list_storage[index];

        string_list_definition.name = get_string(persist_string_list.name);
        string_list_definition.postprocess_proc = NULL;
        string_list_definition.strings = get_string_array(persist_string_list.first_string, persist_string_list.string_count);
        string_list_definition.string_count = persist_string_list.string_count;
        memset(&string_list_definition.runtime_data, 0, sizeof(string_list_definition.runtime_data));
    }
}

void c_tag_layout_rebuilder::build_struct_definitions(s_tag_persist_struct_definition const * persist_struct_definitions, long struct_definition_count)
{
    assert_tag_debug_untracked_jul_11_2011(991, struct_definition_count==m_struct_definition_count);

    for (long index = 0; index < struct_definition_count; index++)
    {
        s_tag_persist_struct_definition const * persist_struct_definition = &persist_struct_definitions[index];
        char const * struct_name = get_string(persist_struct_definition->name);
        s_tag_struct_definition struct_definition =
        {
            struct_name,
            struct_name,
            __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
            1004,
            persist_struct_definition->persistent_identifier,
            get_fields(persist_struct_definition->fields),
            0,
            "0",
            0,
            -1,
            -1,
            NULL,
            0,
            0,
            NULL,
            NULL,
            false,
            &g_empty_tag_struct_legacy_vtable_shim,
        };

        m_struct_definitions[index] = struct_definition;
        m_struct_definitions[index].runtime_data.runtime_flags |= FLAG(6);
        m_struct_definitions[index].runtime_data.field_types.set_all();
        m_struct_definitions[index].runtime_data.recursive_field_types.set_all();
    }

    for (long index = 0; index < struct_definition_count; index++)
    {
        s_tag_struct_definition * struct_definition = &m_struct_definitions[index];
        if (struct_definition->get_struct_size() == 0)
        {
            assert_tag_debug_untracked_jul_11_2011(1018, ITERATOR_IN_RANGE(struct_definition->get_fields(), m_field_storage.begin(), m_field_storage.end()));
            struct_definition->struct_size = get_tag_field_list_size(struct_definition);
        }
    }
}

void c_tag_layout_rebuilder::build_block_definitions(s_tag_persist_block_definition const * persist_block_definitions, long block_definition_count)
{
    assert_tag_debug_untracked_jul_11_2011(1032, block_definition_count==m_block_definition_count);

    for (long index = 0; index < block_definition_count; index++)
    {
        s_tag_persist_block_definition const * persist_block_definition = &persist_block_definitions[index];
        char const * block_name = get_string(persist_block_definition->name);
        s_tag_block_definition block_definition =
        {
            block_name,
            block_name,
            persist_block_definition->maximum_element_count,
            "persist_block_definition->maximum_element_count",
            &m_struct_definitions[persist_block_definition->struct_definition.get_raw_index()],
        };

        m_block_definitions[index] = block_definition;
    }
}

void c_tag_layout_rebuilder::build_resource_definitions(s_tag_persist_resource_definition const * persist_resource_definitions, long resource_definition_count)
{
    assert_tag_debug_untracked_jul_11_2011(1055, resource_definition_count==m_resource_definition_count);

    for (long index = 0; index < resource_definition_count; index++)
    {
        s_tag_persist_resource_definition const * persist_resource_definition = &persist_resource_definitions[index];
        char const * name = get_string(persist_resource_definition->name);
        s_tag_resource_definition new_resource_definition =
        {
            name,
            0,
            &m_struct_definitions[persist_resource_definition->struct_definition.get_raw_index()],
            NULL,
            0,
            __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
            1063,
        };

        new_resource_definition.persistent_flags = persist_resource_definition->flags;
        m_resource_definitions[index] = new_resource_definition;
    }
}

void c_tag_layout_rebuilder::build_interop_definitions(s_tag_persist_interop_definition const * persist_interop_definitions, long interop_definition_count)
{
    for (long index = 0; index < interop_definition_count; index++)
    {
        s_tag_persist_interop_definition const * persist_interop_definition = &persist_interop_definitions[index];
        char const * name = get_string(persist_interop_definition->name);
        s_tag_interop_definition interop_definition =
        {
            persist_interop_definition->persistent_identifier,
            &m_struct_definitions[persist_interop_definition->struct_definition.get_raw_index()],
            NULL,
            name,
            NULL,
        };

        m_interop_definitions[index] = interop_definition;
    }
}

long c_tag_layout_rebuilder::get_tag_field_list_size(s_tag_struct_definition * parent_struct_definition)
{
    for (s_tag_field * field = get_mutable_fields(parent_struct_definition); field->type != _field_terminator; field++)
    {
        if (field->type == _field_struct || field->type == _field_array)
        {
            s_tag_struct_definition const * struct_definition = tag_field_get_aggregate_definition(field);
            assert_tag_debug_untracked_jul_11_2011(1099, ITERATOR_IN_RANGE(struct_definition, m_struct_definitions.begin(), m_struct_definitions.end()));

            if (struct_definition->get_struct_size() == 0)
            {
                s_tag_struct_definition * mutable_struct_definition = const_cast<s_tag_struct_definition *>(struct_definition);
                assert_tag_debug_untracked_jul_11_2011(1104, ITERATOR_IN_RANGE(mutable_struct_definition->get_fields(), m_field_storage.begin(), m_field_storage.end()));
                mutable_struct_definition->struct_size = get_tag_field_list_size(mutable_struct_definition);
            }
        }
    }

    c_tag_field_scanner scanner(parent_struct_definition, NULL);
    while (scanner.next())
    {
    }

    return scanner.base_address_offset();
}

s_tag_field * c_tag_layout_rebuilder::get_mutable_fields(s_tag_struct_definition * struct_definition)
{
    s_tag_field const * struct_fields = struct_definition->get_fields();
    assert_tag_debug_untracked_jul_11_2011(1123, ITERATOR_IN_RANGE(struct_fields, m_field_storage.begin(), m_field_storage.end()));

    s_tag_field * mutable_struct_fields = m_field_storage.begin() + (struct_fields - m_field_storage.begin());
    assert_tag_debug_untracked_jul_11_2011(1128, mutable_struct_fields==struct_fields);
    return mutable_struct_fields;
}

char const * c_tag_layout_rebuilder::get_string(s_tag_persist_index<_tag_persist_index_string_character> string_index) const
{
    return &m_character_storage[string_index.get_raw_index()];
}

e_tag_field c_tag_layout_rebuilder::get_field_type(s_tag_persist_index<_tag_persist_index_field_type> field_type_index) const
{
    return m_persist_to_code_field_type_map[field_type_index.get_raw_index()];
}

void * c_tag_layout_rebuilder::get_field_definition(s_tag_persist_field const * persist_field)
{
    e_tag_field field_type = get_field_type(persist_field->type);
    void * definition = NULL;

    switch (field_type)
    {
    case _field_pad:
    {
        long persist_size = m_persist_types[persist_field->type.get_raw_index()].size;
        if (persist_size > 0)
        {
            vassert_tag_debug_untracked_jul_11_2011(
                1159,
                !m_persist_types[persist_field->type.get_raw_index()].needs_sub_chunk,
                "we don't support removal of tag field types with chunks. You did a whole lot of work to break the game");
            definition = reinterpret_cast<void *>(persist_size);
        }
        else
        {
            definition = reinterpret_cast<void *>(persist_field->definition);
        }
        assert_tag_debug_untracked_jul_11_2011(1170, definition!=NULL);
        break;
    }
    case _field_block:
        definition = &m_block_definitions[persist_field->definition];
        break;
    case _field_struct:
        definition = &m_struct_definitions[persist_field->definition];
        break;
    case _field_resource:
        definition = &m_resource_definitions[persist_field->definition];
        break;
    case _field_interop:
        definition = &m_interop_definitions[persist_field->definition];
        break;
    case _field_data:
        definition = &m_data_definitions[persist_field->definition];
        break;
    case _field_array:
        definition = &m_array_definitions[persist_field->definition];
        break;
    case _field_tag_reference:
        definition = &g_non_traversed_reference_definition;
        break;
    case _field_skip:
        definition = reinterpret_cast<void *>(persist_field->definition);
        break;
    default:
        switch (tag_field_type_get_base_type(field_type))
        {
        case _tag_field_base_type_block:
        case _tag_field_base_type_custom_block:
            definition = &m_block_definitions[persist_field->definition];
            break;
        case _tag_field_base_type_custom_block_index:
            definition = &m_custom_search_definitions[persist_field->definition];
            break;
        case _tag_field_base_type_char_enum:
        case _tag_field_base_type_long_block_flags:
            definition = &m_string_list_storage[persist_field->definition];
            break;
        }
        break;
    }

    return definition;
}

s_tag_field * c_tag_layout_rebuilder::get_fields(s_tag_persist_index<_tag_persist_index_field> field_index)
{
    return &m_field_storage[field_index.get_raw_index()];
}

char const ** c_tag_layout_rebuilder::get_string_array(s_tag_persist_index<_tag_persist_index_string_list_entry> string_index, long string_count)
{
    long actual_index = string_index.get_raw_index();
    bool valid_index = m_string_pointer_storage.valid_index(actual_index);
    assert_tag_debug_untracked_jul_11_2011(1243, valid_index || (m_string_pointer_storage.count()==0 && actual_index==0) || string_count==0);
    return valid_index ? &m_string_pointer_storage[actual_index] : NULL;
}
