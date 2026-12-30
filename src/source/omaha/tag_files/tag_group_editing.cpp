/* ---------- headers */

#include <stdio.h>
#include <string.h>
#include <malloc.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\cseries\cseries_windows_debug.h"
#include "omaha\math\color_math.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_api_interop.h"
#include "omaha\tag_files\tag_field_locator.h"
#include "omaha\tag_files\tag_field_scan.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_group_editing.h"
#include "omaha\tag_files\tag_group_series.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\tag_files\tag_resource_runtime.h"
#include "omaha\tag_files\tag_struct_fixup.h"

/* ---------- constants */

static char const k_field_name_delimiters[] = ":*#^|!{}&~\x01";
static long const k_tag_group_editing_string_id_length = 128;

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\tag_files\\tag_group_editing.cpp"

/* ---------- definitions */

enum e_debug_memory_flags;

/* ---------- prototypes */

extern char const *scenario_get_name(void);
extern unsigned long tag_group_get_parent_group_tag(unsigned long group_tag);
extern bool tag_is_of_tag(unsigned long group_tag, unsigned long base_group_tag);
extern bool tag_is_of_tag_list(unsigned long group_tag, unsigned long const *group_tags);
extern void tag_data_initialize(s_tag_data *data, s_tag_data_definition const *definition);
extern bool tag_data_copy(s_tag_data *destination, s_tag_data const *source);
extern void tag_block_delete_indices(s_tag_block *block, unsigned long const *deleted_items_bit_vector);
extern long tag_block_insert_element(s_tag_block *block, long element_index);
extern bool tag_array_construct_in_place(s_tag_array_definition const *definition, c_basic_buffer<void> &buffer, unsigned long count);
extern void tag_resource_initialize(s_tag_resource *resource, s_tag_resource_definition const *definition);
extern bool tag_resource_copy(s_tag_resource *destination, s_tag_resource const *source);
extern bool tag_field_scan_any_fields_set_exist_recursively(tag_field_scan_state const *state);
extern bool tag_block_definitions_match(s_tag_block_definition const *a, s_tag_block_definition const *b, bool assert_on_mismatch);
extern void *debug_malloc(unsigned int size, e_debug_memory_flags flags, char const *file, long line, long source_line, char const *function, char const *type, char const *description);
extern void debug_free(void *pointer, char const *file, long line);

/* ---------- globals */

bool display_colors_in_banded_gamma;
static unsigned long g_tag_field_delimiter_bits[8];
static bool g_tag_field_delimiter_bits_initialized;

/* ---------- public code */

s_tag_block *tag_block_index_resolve_top_level_block(
    long tag_index,
    s_tag_field const *field,
    void const *block_index_reference,
    void const *parent_element_address)
{
    if ((field->type == k_field_custom_char_block_index ||
         field->type == _field_custom_short_block_index ||
         field->type == _field_custom_long_block_index) &&
        field->definition != NULL)
    {
        assert_tag_debug_untracked_jul_11_2011(88, parent_element_address<=block_index_reference);
        s_tag_block_resolve_custom_result custom_result;
        s_tag_block *resolved_block = NULL;
        if (reinterpret_cast<s_tag_block_index_custom_search_callbacks const *>(field->definition)->resolve_block_proc(
                tag_index,
                field,
                block_index_reference,
                parent_element_address,
                0,
                &custom_result))
        {
            resolved_block = const_cast<s_tag_block *>(custom_result.block);
        }
        return resolved_block;
    }
    else
    {
        return tag_block_index_resolve_recursive(tag_get_root_block(tag_index), field, block_index_reference);
    }
}

s_tag_block *tag_block_index_resolve_slow(
    long tag_index,
    s_tag_field const *field,
    void const *block_index_reference,
    void const *parent_element_address)
{
    return tag_block_index_resolve_top_level_block(tag_index, field, block_index_reference, parent_element_address);
}

s_tag_block *tag_block_resolve_custom_index_kludge(
    long tag_index,
    s_tag_field const *field,
    void const *block_index_reference,
    void const *parent_element_address,
    __int64 locator_offset,
    __int64 *out_block_locator_offset)
{
    s_tag_block *resolved_block = NULL;
    s_tag_block_resolve_custom_result result;
    if (reinterpret_cast<s_tag_block_index_custom_search_callbacks const *>(field->definition)->resolve_block_proc(
            tag_index,
            field,
            block_index_reference,
            parent_element_address,
            locator_offset,
            &result))
    {
        vassert_tag_debug_untracked_jul_11_2011(
            128,
            tag_is_field_locator_valid(tag_index, result.locator_offset, result.block),
            "tag_is_field_locator_valid(tag_index, result.block_locator_offset, result.referenced_block)");
        resolved_block = const_cast<s_tag_block *>(result.block);
        *out_block_locator_offset = result.locator_offset;
    }
    return resolved_block;
}

s_tag_block *tag_block_index_resolve_with_reference(
    long tag_index,
    s_tag_field const *field,
    void const *block_index_reference,
    void const *parent_element_address,
    s_tag_block *owner_block)
{
    if ((field->type == k_field_custom_char_block_index ||
         field->type == _field_custom_short_block_index ||
         field->type == _field_custom_long_block_index) &&
        field->definition != NULL)
    {
        return tag_block_index_resolve_slow(tag_index, field, block_index_reference, parent_element_address);
    }
    else
    {
        long depth = 0;
        long closest_depth = NONE;
        bool found = false;
        return tag_block_index_resolve_recursive_with_reference(
            tag_get_root_block(tag_index),
            field,
            block_index_reference,
            owner_block,
            0,
            &depth,
            &closest_depth,
            &found);
    }
}

s_tag_block *tag_block_index_resolve_with_locator(
    long tag_index,
    s_tag_field const *field,
    void const *block_index_reference,
    __int64 locator_offset,
    __int64 *out_block_locator_offset)
{
    e_tag_field_base_type base_type = tag_field_get_base_type(field);
    s_tag_block *resolved_block = NULL;
    assert_tag_debug_untracked_jul_11_2011(173, out_block_locator_offset);
    switch (base_type)
    {
    case _tag_field_base_type_block:
    case _tag_field_base_type_custom_block:
        {
            s_tag_block *top_block;
            __int64 relative_locator_offset;
            bool found_block = tag_get_root_block_containing_locator_offset(tag_index, locator_offset, &top_block, &relative_locator_offset);
            if (found_block)
            {
                resolved_block = tag_block_index_resolve_relative_to_block_element_with_definition_and_locator(
                    top_block,
                    0,
                    tag_field_get_block_reference_definition(field),
                    relative_locator_offset,
                    out_block_locator_offset);
                if (resolved_block != NULL)
                {
                    *out_block_locator_offset += locator_offset - relative_locator_offset;
                }
            }
        }
        break;
    case _tag_field_base_type_custom_block_index:
        {
            s_tag_block_from_offset_result owner_block_result;
            bool found_block = tag_get_block_from_offset(tag_index, locator_offset, &owner_block_result);
            if (found_block)
            {
                assert_tag_debug_untracked_jul_11_2011(216, block_index_reference==owner_block_result.field_address);
                void const *parent = offset_pointer(
                    const_cast<void *>(owner_block_result.field_address),
                    static_cast<long>(-owner_block_result.field_locator_offset));
                resolved_block = tag_block_resolve_custom_index_kludge(
                    tag_index,
                    field,
                    block_index_reference,
                    parent,
                    locator_offset,
                    out_block_locator_offset);
            }
        }
        break;
    default:
        vassert_tag_debug_untracked_jul_11_2011(225, false, "unreachable");
        break;
    }
    return resolved_block;
}

s_tag_block *tag_block_index_resolve_with_definition_and_locator(
    long tag_index,
    s_tag_block_definition const *block_definition,
    __int64 locator_offset,
    __int64 *out_block_locator_offset)
{
    assert_tag_debug_untracked_jul_11_2011(244, out_block_locator_offset);
    s_tag_block *top_block;
    __int64 local_offset;
    s_tag_block *found_block = NULL;
    if (bool success = tag_get_root_block_containing_locator_offset(tag_index, locator_offset, &top_block, &local_offset))
    {
        found_block = tag_block_index_resolve_relative_to_block_element_with_definition_and_locator(
            top_block,
            0,
            block_definition,
            local_offset,
            out_block_locator_offset);
        if (found_block != NULL)
        {
            *out_block_locator_offset += locator_offset - local_offset;
        }
    }
    return found_block;
}

s_tag_block *tag_block_index_resolve_relative_to_block_element_with_definition_and_locator(
    s_tag_block const *root_block,
    long element_index,
    s_tag_block_definition const *block_definition,
    __int64 locator_offset,
    __int64 *out_block_locator_offset)
{
    assert_tag_debug_untracked_jul_11_2011(409, out_block_locator_offset);
    vassert_tag_debug_untracked_jul_11_2011(410, locator_offset!=NONE, "field_locator_offset!=NONE");
    assert_tag_debug_untracked_jul_11_2011(411, block_definition);
    assert_tag_debug_untracked_jul_11_2011(412, root_block);
    assert_tag_debug_untracked_jul_11_2011(413, VALID_INDEX(element_index, root_block->count));

    s_tag_block *resolved = NULL;
    c_tag_block_resolver finder(block_definition, locator_offset);
    if (finder.find_block(c_tag_aggregate_wrapper(root_block, element_index)))
    {
        resolved = finder.get_block();
        *out_block_locator_offset = finder.get_block_offset();
    }
    return resolved;
}

c_tag_block_resolver::c_tag_block_resolver(s_tag_block_definition const *block_definition, __int64 locator_offset) :
    m_block_definition(block_definition),
    m_original_offset(locator_offset),
    m_found_offset(NONE),
    m_found_block(NULL)
{
}

bool c_tag_block_resolver::find_block(c_tag_aggregate_wrapper const &aggregate)
{
    bool found = find_block_recursive(aggregate, aggregate, 0, m_original_offset);
    return found;
}

__int64 c_tag_block_resolver::get_block_offset(void) const
{
    return m_found_offset;
}

s_tag_block *c_tag_block_resolver::get_block(void) const
{
    return m_found_block;
}

bool c_tag_block_resolver::find_block_recursive(
    c_tag_aggregate_wrapper const &root_aggregate,
    c_tag_aggregate_wrapper const &current_aggregate,
    __int64 offset_to_this_element,
    __int64 field_locator_offset)
{
    bool found_block = false;
    assert_tag_debug_untracked_jul_11_2011(330, offset_to_this_element+field_locator_offset==m_original_offset);

    s_tag_locator_next_link next_link;
    if (tag_get_next_link_from_locator_offset(current_aggregate, field_locator_offset, &next_link))
    {
        __int64 child_element_offset = m_original_offset - next_link.remaining_locator_offset;
        assert_tag_debug_untracked_jul_11_2011(340, child_element_offset>=0);
        assert_tag_debug_untracked_jul_11_2011(341, child_element_offset<=m_original_offset);
        found_block = find_block_recursive(
            root_aggregate,
            next_link.aggregate,
            child_element_offset,
            next_link.remaining_locator_offset);
    }
    if (!found_block)
    {
        found_block = find_block_in_element(root_aggregate, current_aggregate, offset_to_this_element);
    }
    return found_block;
}

bool c_tag_block_resolver::find_block_in_element(
    c_tag_aggregate_wrapper const &root_aggregate,
    c_tag_aggregate_wrapper const &current_aggregate,
    __int64 offset_to_this_element)
{
    bool found_match = false;
    void const *address = current_aggregate.get_element_address();
    c_tag_field_scanner scanner(current_aggregate.get_element_definition(), address);
    scanner.add_scan_type(_field_block);
    while (scanner.next())
    {
        if (scanner.definition() == m_block_definition)
        {
            m_found_offset = offset_to_this_element + scanner.base_address_offset();
            m_found_block = const_cast<s_tag_block *>(reinterpret_cast<s_tag_block const *>(scanner.address()));
            found_match = true;
        }
    }
    return found_match;
}

void tag_block_indexes_adjust(
    long tag_index,
    s_tag_block *block,
    long const *old_block_index_to_new_block_index_map,
    long count)
{
    s_tag_block_index_adjust_context context;
    context.old_to_new_map = old_block_index_to_new_block_index_map;
    context.map_count = count;
    tag_process_block_references(tag_index, block, tag_field_adjust_block_index, &context);
}

void tag_process_block_references(
    long tag_index,
    s_tag_block *block,
    void (*process_proc)(s_tag_field const *, void *, s_tag_block *, long, void *),
    void *context)
{
    s_tag_block *root_block = tag_get_root_block(tag_index);
    bool found_block = false;
    bool block_exists_in_tag = false;
    tag_process_block_references_recursive(root_block, tag_index, 0, block, process_proc, context, found_block, &found_block, &block_exists_in_tag);
    assert_tag_debug_untracked_jul_11_2011(464, found_block || !block_exists_in_tag);
}

bool tag_block_remap_elements(
    s_tag_block *in_block,
    long const *old_block_index_to_new_block_index_map,
    long count)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(477, in_block);
    assert_tag_debug_untracked_jul_11_2011(478, old_block_index_to_new_block_index_map || in_block->count==0);
    assert_tag_debug_untracked_jul_11_2011(479, count==in_block->count);

    unsigned long *used_flags = reinterpret_cast<unsigned long *>(debug_malloc(
        sizeof(unsigned long) * ((count + 31) >> 5),
        static_cast<e_debug_memory_flags>(0),
        __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
        483,
        NONE,
        NULL,
        NULL,
        NULL));
    {
        long index;
        {
            long destination_index;
            void *temp_buffer;
            long element_size;
            {
                long old_index;
                {
                    long mapped_index;

                    if (used_flags != NULL)
                    {
                        success = true;
                        memset(used_flags, 0, sizeof(unsigned long) * ((count + 31) >> 5));
                        for (index = 0; index < count; ++index)
                        {
                            destination_index = old_block_index_to_new_block_index_map[index];
                            if (destination_index >= 0 && destination_index < count && (used_flags[destination_index >> 5] & FLAG(destination_index & 0x1F)) == 0)
                            {
                                unsigned long set_word;
                                unsigned long updated_word;
                                if (true)
                                {
                                    set_word = used_flags[destination_index >> 5] | FLAG(destination_index & 0x1F);
                                    used_flags[destination_index >> 5] = set_word;
                                    updated_word = set_word;
                                }
                                else
                                {
                                    unsigned long cleared_word = used_flags[destination_index >> 5] & ~FLAG(destination_index & 0x1F);
                                    used_flags[destination_index >> 5] = cleared_word;
                                    updated_word = cleared_word;
                                }
                            }
                            else
                            {
                                success = false;
                                break;
                            }
                        }
                        debug_free(used_flags, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 505);
                    }

                    if (success)
                    {
                        success = false;
                        element_size = in_block->definition->get_element_size();
                        temp_buffer = debug_malloc(
                            element_size * count,
                            static_cast<e_debug_memory_flags>(0),
                            __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
                            515,
                            NONE,
                            NULL,
                            NULL,
                            NULL);
                        if (temp_buffer != NULL)
                        {
                            for (old_index = 0; old_index < count; ++old_index)
                            {
                                mapped_index = old_block_index_to_new_block_index_map[old_index];
                                memcpy(
                                    offset_pointer(temp_buffer, element_size * mapped_index),
                                    tag_block_get_element(in_block, old_index),
                                    element_size);
                            }
                            memcpy(in_block->address, temp_buffer, element_size * count);
                            success = true;
                            debug_free(temp_buffer, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 531);
                        }
                    }
                }
            }
        }
    }
    return success;
}

long tag_insert_block_element(long tag_index, s_tag_block *block, long element_index)
{
    assert_tag_debug_untracked_jul_11_2011(543, tag_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(544, block);

    long inserted_index = tag_block_insert_element(block, element_index);
    if (inserted_index != NONE)
    {
        long old_count = block->count - 1;
        long *index_map = reinterpret_cast<long *>(_alloca(sizeof(long) * old_count));
        for (long index = 0; index < old_count; ++index)
        {
            index_map[index] = index + (index < inserted_index ? 0 : 1);
        }
        tag_block_indexes_adjust(tag_index, block, index_map, old_count);
    }
    return inserted_index;
}

void tag_remove_block_indices(long tag_index, s_tag_block *block, unsigned long const *deleted_items_bit_vector)
{
    assert_tag_debug_untracked_jul_11_2011(569, tag_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(570, block);
    assert_tag_debug_untracked_jul_11_2011(571, deleted_items_bit_vector || block->count==0);

    long deleted_count;
    {
    long *index_map;
    long original_count;
    index_map = reinterpret_cast<long *>(_alloca(sizeof(long) * block->count));
    original_count = block->count;
    deleted_count = 0;
    for (long index = 0; index < original_count; ++index)
    {
        if ((deleted_items_bit_vector[index >> 5] & (1UL << (index & 0x1F))) != 0)
        {
            ++deleted_count;
            index_map[index] = NONE;
        }
        else
        {
            index_map[index] = index - deleted_count;
        }
    }
    if (deleted_count > 0)
    {
        tag_block_indexes_adjust(tag_index, block, index_map, original_count);
    }
    }
    tag_block_delete_indices(block, deleted_items_bit_vector);
}

void tag_remove_block_element(long tag_index, s_tag_block *block, long index)
{
    assert_tag_debug_untracked_jul_11_2011(612, tag_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(613, block);
    assert_tag_debug_untracked_jul_11_2011(614, index>=0&&index<block->count);

    long old_count;
    long *index_map = reinterpret_cast<long *>(_alloca(sizeof(long) * block->count));
    old_count = block->count;
    long deleted_count = 0;
    for (long element_index = 0; element_index < old_count; ++element_index)
    {
        if (index == element_index)
        {
            ++deleted_count;
            index_map[element_index] = NONE;
        }
        else
        {
            index_map[element_index] = element_index - deleted_count;
        }
    }
    tag_block_indexes_adjust(tag_index, block, index_map, old_count);
    tag_block_delete_element(block, index);
}

void tag_remove_all_block_elements(long tag_index, s_tag_block *block)
{
    assert_tag_debug_untracked_jul_11_2011(652, tag_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(653, block);

    long old_count;
    long *index_map;
    index_map = reinterpret_cast<long *>(_alloca(sizeof(long) * block->count));
    old_count = block->count;
    memset(index_map, -1, sizeof(long) * block->count);
    tag_block_indexes_adjust(tag_index, block, index_map, old_count);
    tag_block_delete_all_elements(block);
}

void tag_process_block_references_recursive(
    s_tag_block *block,
    long tag_index,
    __int64 offset_to_block,
    s_tag_block *target_block,
    void (*process_proc)(s_tag_field const *, void *, s_tag_block *, long, void *),
    void *context,
    bool found_target,
    bool *out_any_found,
    bool *out_found_target)
{
    long element_index;
    long stride = block->definition->get_element_size();
    tag_field_scan_state state;
    for (element_index = 0; element_index < block->count; ++element_index)
    {
        void *element;
        bool contains_target;
        __int64 offset;
        offset = static_cast<__int64>(element_index) * block->definition->struct_definition->get_exploded_struct_size();
        element = tag_block_get_element_unchecked(block, element_index);
        contains_target = found_target ||
            (!*out_any_found &&
             target_block >= element &&
             target_block <= offset_pointer(element, stride));

        tag_field_scan_state_new(&state, block->definition, element);
        tag_field_scan_state_add_field_type(&state, _field_block);
        tag_field_scan_state_add_field_type(&state, static_cast<e_tag_field>(k_field_custom_char_block_index));
        tag_field_scan_state_add_field_type(&state, _field_custom_short_block_index);
        tag_field_scan_state_add_field_type(&state, _field_custom_long_block_index);
        if (contains_target)
        {
            tag_field_scan_state_add_field_type(&state, _field_char_block_index);
            tag_field_scan_state_add_field_type(&state, _field_short_block_index);
            tag_field_scan_state_add_field_type(&state, _field_long_block_index);
            tag_field_scan_state_add_field_type(&state, static_cast<e_tag_field>(k_field_long_block_flags));
            tag_field_scan_state_add_field_type(&state, _field_word_block_flags);
            tag_field_scan_state_add_field_type(&state, static_cast<e_tag_field>(k_field_byte_block_flags));
        }

        if (tag_field_scan_any_fields_set_exist_recursively(&state))
        {
            while (tag_field_scan(&state))
            {
                switch (state.field->type)
                {
                case _field_block:
                    if (target_block == state.address)
                    {
                        *out_found_target = true;
                    }
                    vassert_tag_debug_untracked_jul_11_2011(
                        739,
                        state.external_element_locator_base != NONE,
                        "state.external_element_locator_offset!=NONE");
                    tag_process_block_references_recursive(
                        const_cast<s_tag_block *>(reinterpret_cast<s_tag_block const *>(state.address)),
                        tag_index,
                        offset_to_block + offset + state.external_element_locator_base,
                        target_block,
                        process_proc,
                        context,
                        contains_target,
                        out_any_found,
                        out_found_target);
                    break;
                case k_field_long_block_flags:
                case _field_word_block_flags:
                case k_field_byte_block_flags:
                case _field_char_block_index:
                case _field_short_block_index:
                case _field_long_block_index:
                    if (contains_target && tag_field_matches_block_definition(state.field, target_block->definition))
                    {
                        process_proc(state.field, const_cast<void *>(state.address), block, element_index, context);
                    }
                    break;
                case k_field_custom_char_block_index:
                case _field_custom_short_block_index:
                case _field_custom_long_block_index:
                    if (tag_field_matches_block_definition(state.field, target_block->definition))
                    {
                        __int64 resolved_locator;
                        if (tag_block_index_resolve_with_locator(
                                tag_index,
                                state.field,
                                state.address,
                                offset_to_block + offset + state.base_address_offset,
                                &resolved_locator) == target_block)
                        {
                            process_proc(state.field, const_cast<void *>(state.address), block, element_index, context);
                        }
                    }
                    break;
                }
            }
        }

        *out_any_found = *out_any_found || contains_target;
    }
}

void tag_field_adjust_block_index(
    s_tag_field const *field,
    void *address,
    s_tag_block *block,
    long element_index,
    void *context)
{
    assert_tag_debug_untracked_jul_11_2011(818, context);
    s_tag_block_index_adjust_context *adjust_context = reinterpret_cast<s_tag_block_index_adjust_context *>(context);
    switch (tag_field_get_base_type(field))
    {
    case _tag_field_base_type_block:
    case _tag_field_base_type_custom_block_index:
        {
            long old_index = tag_field_get_block_index(field, address);
            long new_index = NONE;
            if (old_index >= 0 && old_index < adjust_context->map_count)
            {
                new_index = adjust_context->old_to_new_map[old_index];
            }
            tag_field_set_block_index(field, address, new_index);
        }
        break;
    case _tag_field_base_type_custom_block:
        {
            unsigned long old_flags = tag_field_get_flag_bits(field, address);
            unsigned long new_flags = 0;
            for (long bit_index = 0; bit_index < adjust_context->map_count; ++bit_index)
            {
                if ((old_flags & FLAG(bit_index)) != 0)
                {
                    if (adjust_context->old_to_new_map[bit_index] != NONE)
                    {
                        SET_FLAG(new_flags, adjust_context->old_to_new_map[bit_index], true);
                    }
                }
            }
            tag_field_set_flag_bits(field, address, new_flags);
        }
        break;
    default:
        vassert_tag_debug_untracked_jul_11_2011(857, false, "invalid block reference type");
        break;
    }
}

s_tag_block *tag_block_index_resolve_recursive(
    s_tag_block *block,
    s_tag_field const *field,
    void const *block_index_reference)
{
    long element_index;
    s_tag_block *resolved_block = NULL;
    tag_field_scan_state state;
    for (element_index = 0; element_index < block->count; ++element_index)
    {
        bool found_reference = false;
        tag_field_scan_state_new(
            &state,
            block->definition,
            reinterpret_cast<char *>(block->address) + element_index * block->definition->get_element_size());
        tag_field_scan_state_add_field_type(&state, _field_block);
        tag_field_scan_state_add_field_type(&state, _field_char_block_index);
        tag_field_scan_state_add_field_type(&state, _field_short_block_index);
        tag_field_scan_state_add_field_type(&state, _field_long_block_index);

        if (tag_field_scan_any_fields_set_exist_recursively(&state))
        {
            while (tag_field_scan(&state) && resolved_block == NULL)
            {
                switch (state.field->type)
                {
                case _field_block:
                    if (state.field->definition == field->definition)
                    {
                        resolved_block = const_cast<s_tag_block *>(reinterpret_cast<s_tag_block const *>(state.address));
                    }
                    else
                    {
                        resolved_block = tag_block_index_resolve_recursive(
                            const_cast<s_tag_block *>(reinterpret_cast<s_tag_block const *>(state.address)),
                            field,
                            block_index_reference);
                    }
                    break;
                case _field_char_block_index:
                case _field_short_block_index:
                case _field_long_block_index:
                    if (state.address == block_index_reference)
                    {
                        found_reference = true;
                    }
                    break;
                }
            }
        }
        if (found_reference && resolved_block != NULL)
        {
            break;
        }
    }
    return resolved_block;
}

s_tag_block *tag_block_index_resolve_recursive_with_reference(
    s_tag_block *block,
    s_tag_field const *field,
    void const *block_index_reference,
    s_tag_block *owner_block,
    long depth,
    long *current_depth,
    long *best_depth,
    bool *found_reference)
{
    long block_element_index;
    s_tag_block *result_block = NULL;
    tag_field_scan_state state;
    if (block->address != NULL)
    {
        block_element_index = block->count;
        if (!*found_reference)
        {
            for (block_element_index = 0; block_element_index < block->count; ++block_element_index)
            {
                tag_field_scan_state_new(
                    &state,
                    block->definition,
                    reinterpret_cast<char *>(block->address) + block_element_index * block->definition->get_element_size());
                tag_field_scan_state_add_field_type(&state, _field_block);
                tag_field_scan_state_add_field_type(&state, _field_char_block_index);
                tag_field_scan_state_add_field_type(&state, _field_short_block_index);
                tag_field_scan_state_add_field_type(&state, _field_long_block_index);

                if (tag_field_scan_any_fields_set_exist_recursively(&state))
                {
                    while (!*found_reference && tag_field_scan(&state))
                    {
                        switch (state.field->type)
                        {
                        case _field_block:
                            if (owner_block != NULL && owner_block == reinterpret_cast<s_tag_block const *>(state.address))
                            {
                                ++(*current_depth);
                                *found_reference = true;
                            }
                            else
                            {
                                ++(*current_depth);
                                result_block = tag_block_index_resolve_recursive_with_reference(
                                    const_cast<s_tag_block *>(reinterpret_cast<s_tag_block const *>(state.address)),
                                    field,
                                    block_index_reference,
                                    owner_block,
                                    depth + 1,
                                    current_depth,
                                    best_depth,
                                    found_reference);
                                --(*current_depth);
                            }
                            break;
                        case _field_char_block_index:
                        case _field_short_block_index:
                        case _field_long_block_index:
                            if (state.address == block_index_reference)
                            {
                                *found_reference = true;
                            }
                            break;
                        }
                    }
                    if (*found_reference)
                    {
                        break;
                    }
                }
            }
        }

        vassert_tag_debug_untracked_jul_11_2011(990, block_element_index>=0 && block_element_index<=block->count, "element_index>=0 && element_index<=block->count");
        if (*found_reference && result_block == NULL && block_element_index != block->count)
        {
            tag_field_scan_state_new(
                &state,
                block->definition,
                reinterpret_cast<char *>(block->address) + block_element_index * block->definition->get_element_size());
            tag_field_scan_state_add_field_type(&state, _field_block);
            if (tag_field_scan_any_fields_set_exist_recursively(&state))
            {
                while (tag_field_scan(&state) && result_block == NULL)
                {
                    switch (state.field->type)
                    {
                    case _field_block:
                        if (state.field->definition == field->definition && *current_depth > *best_depth)
                        {
                            result_block = const_cast<s_tag_block *>(reinterpret_cast<s_tag_block const *>(state.address));
                            *best_depth = *current_depth;
                        }
                        else if (result_block == NULL)
                        {
                            result_block = tag_block_index_resolve_recursive_with_reference(
                                const_cast<s_tag_block *>(reinterpret_cast<s_tag_block const *>(state.address)),
                                field,
                                block_index_reference,
                                owner_block,
                                depth + 1,
                                current_depth,
                                best_depth,
                                found_reference);
                        }
                        break;
                    }
                }
            }
        }

        *current_depth = (*current_depth > depth) ? depth : *current_depth;
    }
    return result_block;
}

bool tag_field_copy(s_tag_field const *field, void *destination, void const *source)
{
    bool success = false;
    switch (field->type)
    {
    case _field_block:
        {
            s_tag_block const *source_block = reinterpret_cast<s_tag_block const *>(source);
            s_tag_block *destination_block = reinterpret_cast<s_tag_block *>(destination);
            tag_block_delete_all_elements(destination_block);
            success = duplicate_recursive_tag_block_elements(source_block, destination_block);
        }
        break;
    case _field_data:
        {
            s_tag_data const *src_data = reinterpret_cast<s_tag_data const *>(source);
            s_tag_data *dst_data = reinterpret_cast<s_tag_data *>(destination);
            success = tag_data_copy(dst_data, src_data);
        }
        break;
    case _field_tag_reference:
        {
            s_tag_reference const *src_ref = reinterpret_cast<s_tag_reference const *>(source);
            s_tag_reference *dst_ref = reinterpret_cast<s_tag_reference *>(destination);
            tag_reference_copy(src_ref, dst_ref);
            dst_ref->index = src_ref->index;
            success = true;
        }
        break;
    case _field_interop:
        {
            s_tag_interop const *source_interop = reinterpret_cast<s_tag_interop const *>(source);
            s_tag_interop *destination_interop = reinterpret_cast<s_tag_interop *>(destination);
            success = tag_interop_copy(source_interop, destination_interop);
        }
        break;
    case _field_struct:
        {
            s_tag_struct_definition const *struct_definition = reinterpret_cast<s_tag_struct_definition const *>(field->definition);
            success = tag_struct_copy(source, struct_definition, destination, struct_definition);
        }
        break;
    case _field_resource:
        {
            s_tag_resource const *src_resource = reinterpret_cast<s_tag_resource const *>(source);
            s_tag_resource *dst_resource = reinterpret_cast<s_tag_resource *>(destination);
            success = tag_resource_copy(dst_resource, src_resource);
        }
        break;
    default:
        memcpy(destination, source, tag_field_size(field));
        success = true;
        break;
    }
    return success;
}

bool tag_field_initialize(s_tag_field const *field, c_basic_buffer<void> &buffer)
{
    bool success = false;
    switch (field->type)
    {
    case _field_resource:
        tag_resource_initialize(buffer.checked_cast(), get_field_definition<_field_resource>(field));
        success = true;
        break;
    case _field_block:
        tag_block_initialize(buffer.checked_cast(), get_field_definition<_field_block>(field));
        success = true;
        break;
    case _field_data:
        tag_data_initialize(buffer.checked_cast(), get_field_definition<_field_data>(field));
        success = true;
        break;
    case _field_struct:
        success = tag_struct_construct_in_place(get_field_definition<_field_struct>(field), buffer, 0);
        break;
    case _field_array:
        success = tag_array_construct_in_place(get_field_definition<_field_array>(field), buffer, 0);
        break;
    case _field_tag_reference:
        tag_reference_initialize(buffer.checked_cast());
        success = true;
        break;
    case _field_interop:
        tag_interop_initialize(buffer.checked_cast(), get_field_definition<_field_interop>(field));
        success = true;
        break;
    default:
        switch (tag_field_get_base_type(field))
        {
        case _tag_field_base_type_block:
        case _tag_field_base_type_custom_block_index:
            tag_field_set_block_index(field, buffer.get_range(0, tag_field_size(field)), NONE);
            success = true;
            break;
        default:
            memset(buffer.begin(), 0, buffer.size());
            success = true;
            break;
        }
        break;
    }
    return success;
}

bool tag_field_matches_block_definition(s_tag_field const *field, s_tag_block_definition const *block_definition)
{
    assert_tag_debug_untracked_jul_11_2011(1186, field);
    assert_tag_debug_untracked_jul_11_2011(1187, block_definition);

    bool matches = false;
    switch (field->type)
    {
    case k_field_long_block_flags:
    case _field_word_block_flags:
    case k_field_byte_block_flags:
    case _field_char_block_index:
    case _field_short_block_index:
    case _field_long_block_index:
        matches = (field->definition == block_definition);
        break;
    case k_field_custom_char_block_index:
    case _field_custom_short_block_index:
    case _field_custom_long_block_index:
        {
            s_block_index_custom_search_definition const *custom_search =
                reinterpret_cast<s_block_index_custom_search_definition const *>(field->definition);
            if (custom_search != NULL)
            {
                matches = tag_field_custom_search_matches_block_definition(field, custom_search, block_definition);
            }
        }
        break;
    default:
        vassert_tag_debug_untracked_jul_11_2011(1216, false, "tried to match a block_definition to a non-block-index field");
        break;
    }
    return matches;
}

bool tag_field_custom_search_matches_block_definition(
    s_tag_field const *field,
    s_block_index_custom_search_definition const *custom_search_definition,
    s_tag_block_definition const *block_definition)
{
    assert_tag_debug_untracked_jul_11_2011(1176, custom_search_definition);
    bool matches = reinterpret_cast<s_tag_block_index_custom_search_callbacks const *>(custom_search_definition)->matches_definition_proc(field, block_definition);
    return matches;
}

long tag_field_get_block_index(s_tag_field const *field, void const *address)
{
    assert_tag_debug_untracked_jul_11_2011(1226, address);
    long result = NONE;
    switch (field->type)
    {
    case _field_char_block_index:
    case k_field_custom_char_block_index:
        result = *reinterpret_cast<char const *>(address);
        break;
    case _field_short_block_index:
    case _field_custom_short_block_index:
        result = *reinterpret_cast<short const *>(address);
        break;
    case _field_long_block_index:
    case _field_custom_long_block_index:
        result = *reinterpret_cast<long const *>(address);
        break;
    default:
        vassert_tag_debug_untracked_jul_11_2011(1247, false, "tried to get the index of a non-block-index field");
        break;
    }
    return result;
}

bool tag_field_try_to_set_block_index(s_tag_field const *field, void *address, long index)
{
    assert_tag_debug_untracked_jul_11_2011(1258, address);
    bool valid = false;
    switch (field->type)
    {
    case _field_char_block_index:
    case k_field_custom_char_block_index:
        valid = (index == NONE || (index >= 0 && index <= 127));
        break;
    case _field_short_block_index:
    case _field_custom_short_block_index:
        valid = (index == NONE || (index >= 0 && index <= 32767));
        break;
    case _field_long_block_index:
    case _field_custom_long_block_index:
        valid = (index == NONE || (index >= 0 && index <= 2147483647));
        break;
    default:
        vassert_tag_debug_untracked_jul_11_2011(1280, false, "tried to set the index on a non-block-index field");
        break;
    }
    if (valid)
    {
        tag_field_set_block_index(field, address, index);
    }
    return valid;
}

void tag_field_set_block_index(s_tag_field const *field, void *address, long index)
{
    assert_tag_debug_untracked_jul_11_2011(1297, address);
    switch (field->type)
    {
    case _field_char_block_index:
    case k_field_custom_char_block_index:
        if (index == NONE || (index >= 0 && index <= 127))
        {
            *reinterpret_cast<char *>(address) = static_cast<char>(index);
        }
        else
        {
            vassert_tag_debug_untracked_jul_11_2011(1311, false, "index out of bounds for a char block index");
        }
        break;
    case _field_short_block_index:
    case _field_custom_short_block_index:
        if (index == NONE || (index >= 0 && index <= 32767))
        {
            *reinterpret_cast<short *>(address) = static_cast<short>(index);
        }
        else
        {
            vassert_tag_debug_untracked_jul_11_2011(1326, false, "index out of bounds for a short block index");
        }
        break;
    case _field_long_block_index:
    case _field_custom_long_block_index:
        if (index == NONE || index >= 0)
        {
            *reinterpret_cast<long *>(address) = index;
        }
        else
        {
            vassert_tag_debug_untracked_jul_11_2011(1340, false, "index out of bounds for a long block index");
        }
        break;
    default:
        vassert_tag_debug_untracked_jul_11_2011(1346, false, "tried to set the index on a non-block-index field");
        break;
    }
}

long tag_field_get_enum(s_tag_field const *field, void const *address)
{
    assert_tag_debug_untracked_jul_11_2011(1356, address);
    long value = NONE;
    switch (field->type)
    {
    case _field_char_enum:
        value = *reinterpret_cast<unsigned char const *>(address);
        break;
    case _field_enum:
        value = *reinterpret_cast<unsigned short const *>(address);
        break;
    case _field_long_enum:
        value = *reinterpret_cast<long const *>(address);
        break;
    default:
        vassert_tag_debug_untracked_jul_11_2011(1374, false, "tried to get the enum of a non-enum field");
        break;
    }
    return value;
}

void tag_field_set_enum(s_tag_field const *field, void *address, long new_value)
{
    assert_tag_debug_untracked_jul_11_2011(1385, address);
    switch (field->type)
    {
    case _field_char_enum:
        vassert_tag_debug_untracked_jul_11_2011(1390, IN_RANGE_INCLUSIVE(new_value, 0, 255), "IN_RANGE_INCLUSIVE(new_value, 0, UNSIGNED_CHAR_MAX)");
        *reinterpret_cast<unsigned char *>(address) = static_cast<unsigned char>(new_value);
        break;
    case _field_enum:
        vassert_tag_debug_untracked_jul_11_2011(1395, IN_RANGE_INCLUSIVE(new_value, 0, 65535), "IN_RANGE_INCLUSIVE(new_value, 0, UNSIGNED_SHORT_MAX)");
        *reinterpret_cast<unsigned short *>(address) = static_cast<unsigned short>(new_value);
        break;
    case _field_long_enum:
        *reinterpret_cast<long *>(address) = new_value;
        break;
    default:
        vassert_tag_debug_untracked_jul_11_2011(1404, false, "tried to set the enum of a non-enum field");
        break;
    }
}

long tag_field_max_string_size(s_tag_field const *field)
{
    long size = NONE;
    switch (field->type)
    {
    case _field_string:
        size = 32;
        break;
    case _field_long_string:
        size = 256;
        break;
    case _field_string_id:
    case _field_old_string_id:
        size = k_tag_group_editing_string_id_length;
        break;
    }
    return size;
}

void tag_field_get_string(s_tag_field const *field, void const *address, char *out_string, long out_string_size)
{
    assert_tag_debug_untracked_jul_11_2011(1440, field);
    assert_tag_debug_untracked_jul_11_2011(1441, address);
    assert_tag_debug_untracked_jul_11_2011(1442, out_string);
    switch (field->type)
    {
    case _field_string:
    case _field_long_string:
        csstrnzcpy(out_string, reinterpret_cast<char const *>(address), out_string_size);
        break;
    case _field_string_id:
        if (out_string_size >= k_tag_group_editing_string_id_length)
        {
            string_id_get_string(*reinterpret_cast<long const *>(address), out_string, out_string_size);
        }
        else
        {
            vassert_tag_debug_untracked_jul_11_2011(1458, false, "buffer for string_id is too small");
        }
        break;
    case _field_old_string_id:
        if (out_string_size >= k_tag_group_editing_string_id_length)
        {
            string_id_get_string(*reinterpret_cast<long const *>(address), out_string, out_string_size);
        }
        else
        {
            vassert_tag_debug_untracked_jul_11_2011(1469, false, "buffer for string_id is too small");
        }
        break;
    default:
        vassert_tag_debug_untracked_jul_11_2011(1474, false, "trying to get a string from a non-string field");
        break;
    }
}

void tag_field_set_string(s_tag_field const *field, void *address, char const *in_string)
{
    assert_tag_debug_untracked_jul_11_2011(1485, field);
    assert_tag_debug_untracked_jul_11_2011(1486, address);
    assert_tag_debug_untracked_jul_11_2011(1487, in_string);
    switch (field->type)
    {
    case _field_string:
        csstrnzcpy(reinterpret_cast<char *>(address), in_string, 32);
        break;
    case _field_long_string:
        csstrnzcpy(reinterpret_cast<char *>(address), in_string, 256);
        break;
    case _field_string_id:
        *reinterpret_cast<long *>(address) = string_id_new(in_string);
        break;
    case _field_old_string_id:
        reinterpret_cast<c_old_string_id *>(address)->set_string(in_string);
        break;
    default:
        vassert_tag_debug_untracked_jul_11_2011(1508, false, "trying to set a string for a non-string field");
        break;
    }
}

char const *tag_field_get_string_const(s_tag_field const *field, void const *address)
{
    char const *result = NULL;
    assert_tag_debug_untracked_jul_11_2011(1520, field);
    assert_tag_debug_untracked_jul_11_2011(1521, address);
    switch (field->type)
    {
    case _field_string:
    case _field_long_string:
        result = reinterpret_cast<char const *>(address);
        break;
    case _field_string_id:
        result = string_id_get_string_const(*reinterpret_cast<long const *>(address));
        break;
    case _field_old_string_id:
        result = string_id_get_string_const(*reinterpret_cast<long const *>(address));
        break;
    default:
        vassert_tag_debug_untracked_jul_11_2011(1539, false, "trying to get a string from a non-string field");
        break;
    }
    return result;
}

unsigned long tag_field_get_flag_bits(s_tag_field const *field, void const *address)
{
    assert_tag_debug_untracked_jul_11_2011(1549, field);
    assert_tag_debug_untracked_jul_11_2011(1550, address);
    unsigned long result = 0;
    switch (field->type)
    {
    case _field_byte_flags:
    case k_field_byte_block_flags:
        result = *reinterpret_cast<unsigned char const *>(address);
        break;
    case _field_word_flags:
    case _field_word_block_flags:
        result = *reinterpret_cast<unsigned short const *>(address);
        break;
    case _field_long_flags:
    case k_field_long_block_flags:
        result = *reinterpret_cast<unsigned long const *>(address);
        break;
    default:
        vassert_tag_debug_untracked_jul_11_2011(1571, false, "trying to retrieve flags for a non-flag field");
        break;
    }
    return result;
}

void tag_field_set_flag_bits(s_tag_field const *field, void *address, unsigned long flags)
{
    assert_tag_debug_untracked_jul_11_2011(1582, field);
    assert_tag_debug_untracked_jul_11_2011(1583, address);
    switch (field->type)
    {
    case _field_byte_flags:
    case k_field_byte_block_flags:
        *reinterpret_cast<unsigned char *>(address) = static_cast<unsigned char>(flags);
        break;
    case _field_word_flags:
    case _field_word_block_flags:
        *reinterpret_cast<unsigned short *>(address) = static_cast<unsigned short>(flags);
        break;
    case _field_long_flags:
    case k_field_long_block_flags:
        *reinterpret_cast<unsigned long *>(address) = flags;
        break;
    default:
        vassert_tag_debug_untracked_jul_11_2011(1603, false, "trying to retrieve flags for a non-flag field");
        break;
    }
}

bool tag_field_get_flag(s_tag_field const *field, void const *address, long flag_index)
{
    return (tag_field_get_flag_bits(field, address) & (1UL << flag_index)) != 0;
}

void tag_field_set_flag(s_tag_field const *field, void *address, long flag_index, bool value)
{
    unsigned long flags = tag_field_get_flag_bits(field, address);
    SET_FLAG(flags, flag_index, value);
    tag_field_set_flag_bits(field, address, flags);
}

long tag_field_get_component_count(s_tag_field const *field)
{
    assert_tag_debug_untracked_jul_11_2011(1633, field);
    long count = 1;
    switch (field->type)
    {
    case k_field_short_integer_bounds:
    case _field_angle_bounds:
    case _field_real_bounds:
    case k_field_real_fraction_bounds:
        count = 2;
        break;
    }
    return count;
}

long tag_field_get_integer(s_tag_field const *field, void const *address, long index)
{
    assert_tag_debug_untracked_jul_11_2011(1655, field);
    assert_tag_debug_untracked_jul_11_2011(1656, address);
    long result = 0;
    switch (field->type)
    {
    case _field_char_integer:
        if (index == 0)
        {
            result = *reinterpret_cast<char const *>(address);
        }
        else
        {
            vassert_tag_debug_untracked_jul_11_2011(1669, false, "trying to get an integer with an index!=0 on a _field_char_integer");
        }
        break;
    case _field_short_integer:
        if (index == 0)
        {
            result = *reinterpret_cast<short const *>(address);
        }
        else
        {
            vassert_tag_debug_untracked_jul_11_2011(1680, false, "trying to get an integer with an index!=0 on a _field_short_integer");
        }
        break;
    case _field_long_integer:
        if (index == 0)
        {
            result = *reinterpret_cast<long const *>(address);
        }
        else
        {
            vassert_tag_debug_untracked_jul_11_2011(1691, false, "trying to get an integer with an index!=0 on a _field_long_integer");
        }
        break;
    case k_field_short_integer_bounds:
        if (index >= 0 && index < 2)
        {
            result = reinterpret_cast<short const *>(address)[index];
        }
        else
        {
            vassert_tag_debug_untracked_jul_11_2011(1702, false, "trying to get a short with an index out of range on a _field_short_integer_bounds");
        }
        break;
    default:
        vassert_tag_debug_untracked_jul_11_2011(1707, false, "trying to get an integer from a non-integral field");
        break;
    }
    return result;
}

void tag_field_set_integer(s_tag_field const *field, void *address, long index, long value)
{
    tag_field_set_integer_and_check_precision(field, address, index, value, NULL);
}

void tag_field_set_integer_and_check_precision(s_tag_field const *field, void *address, long index, long value, bool *out_clamped)
{
    assert_tag_debug_untracked_jul_11_2011(1729, field);
    assert_tag_debug_untracked_jul_11_2011(1730, address);
    long maximum_value;
    long minimum_value;
    minimum_value = -2147483647 - 1;
    maximum_value = 2147483647;
    switch (field->type)
    {
    case _field_char_integer:
        if (index == 0)
        {
            *reinterpret_cast<char *>(address) = static_cast<char>(PIN(value, -128, 127));
            minimum_value = -128;
            maximum_value = 127;
        }
        else
        {
            vassert_tag_debug_untracked_jul_11_2011(1747, false, "trying to set an integer with an index!=0 on a _field_char_integer");
        }
        break;
    case _field_short_integer:
        if (index == 0)
        {
            *reinterpret_cast<short *>(address) = static_cast<short>(PIN(value, -32768, 32767));
            minimum_value = -32768;
            maximum_value = 32767;
        }
        else
        {
            vassert_tag_debug_untracked_jul_11_2011(1761, false, "trying to set an integer with an index!=0 on a _field_short_integer");
        }
        break;
    case _field_long_integer:
        if (index == 0)
        {
            *reinterpret_cast<long *>(address) = value;
        }
        else
        {
            vassert_tag_debug_untracked_jul_11_2011(1772, false, "trying to set an integer with an index!=0 on a _field_long_integer");
        }
        break;
    case k_field_short_integer_bounds:
        if (index >= 0 && index < 2)
        {
            reinterpret_cast<short *>(address)[index] = static_cast<short>(PIN(value, -32768, 32767));
            minimum_value = -32768;
            maximum_value = 32767;
        }
        else
        {
            vassert_tag_debug_untracked_jul_11_2011(1786, false, "trying to set a short with an index out of range on a _field_short_integer_bounds");
        }
        break;
    default:
        vassert_tag_debug_untracked_jul_11_2011(1791, false, "trying to set an integer from a non-integral field");
        break;
    }
    if (out_clamped != NULL)
    {
        *out_clamped = (value < minimum_value || value > maximum_value);
    }
}

float tag_field_get_real(s_tag_field const *field, void const *address, long index)
{
    float result = 0.0f;
    switch (field->type)
    {
    case _field_real:
        if (index == 0)
        {
            result = *reinterpret_cast<float const *>(address);
        }
        else
        {
            vassert_tag_debug_untracked_jul_11_2011(1818, false, "trying to get a real with an index!=0 on a _field_real");
        }
        break;
    case _field_real_fraction:
        if (index == 0)
        {
            result = *reinterpret_cast<float const *>(address);
        }
        else
        {
            vassert_tag_debug_untracked_jul_11_2011(1829, false, "trying to get a real with an index!=0 on a _field_real_fraction");
        }
        break;
    case _field_real_bounds:
        if (index >= 0 && index < 2)
        {
            result = reinterpret_cast<float const *>(address)[index];
        }
        else
        {
            vassert_tag_debug_untracked_jul_11_2011(1840, false, "trying to get a real with an index out of range on a _field_real_bounds");
        }
        break;
    case k_field_real_fraction_bounds:
        if (index >= 0 && index < 2)
        {
            result = reinterpret_cast<float const *>(address)[index];
        }
        else
        {
            vassert_tag_debug_untracked_jul_11_2011(1851, false, "trying to get a real with an index out of range on a _field_real_fraction_bounds");
        }
        break;
    default:
        vassert_tag_debug_untracked_jul_11_2011(1856, false, "trying to get a real from a non-real field");
        break;
    }
    return result;
}

void tag_field_set_real(s_tag_field const *field, void *address, long index, float value)
{
    tag_field_set_real_and_check_precision(field, address, index, value, NULL);
}

void tag_field_set_real_and_check_precision(s_tag_field const *field, void *address, long index, float value, bool *out_clamped)
{
    assert_tag_debug_untracked_jul_11_2011(1878, field);
    assert_tag_debug_untracked_jul_11_2011(1879, address);
    switch (field->type)
    {
    case _field_real:
        if (index == 0)
        {
            *reinterpret_cast<float *>(address) = value;
        }
        else
        {
            vassert_tag_debug_untracked_jul_11_2011(1890, false, "trying to set a real with an index!=0 on a _field_real");
        }
        break;
    case _field_real_fraction:
        if (index == 0)
        {
            *reinterpret_cast<float *>(address) = PIN(value, 0.0f, 1.0f);
            if (out_clamped != NULL)
            {
                *out_clamped = (value < 0.0f || value > 1.0f);
            }
        }
        else
        {
            vassert_tag_debug_untracked_jul_11_2011(1906, false, "trying to set a real with an index!=0 on a _field_real_fraction");
        }
        break;
    case _field_real_bounds:
        if (index >= 0 && index < 2)
        {
            reinterpret_cast<float *>(address)[index] = value;
        }
        else
        {
            vassert_tag_debug_untracked_jul_11_2011(1917, false, "trying to get a real with an index out of range on a _field_real_bounds");
        }
        break;
    case k_field_real_fraction_bounds:
        if (index >= 0 && index < 2)
        {
            reinterpret_cast<float *>(address)[index] = PIN(value, 0.0f, 1.0f);
            if (out_clamped != NULL)
            {
                *out_clamped = (value < 0.0f || value > 1.0f);
            }
        }
        else
        {
            vassert_tag_debug_untracked_jul_11_2011(1933, false, "trying to get a real with an index out of range on a _field_real_fraction_bounds");
        }
        break;
    default:
        vassert_tag_debug_untracked_jul_11_2011(1938, false, "trying to set a real from a non-real field");
        break;
    }
}

void tag_field_get_color(s_tag_field const *field, void const *address, argb_color *out_color)
{
    switch (field->type)
    {
    case _field_real_rgb_color:
        out_color->alpha = 1.0f;
        out_color->rgb = *reinterpret_cast<rgb_color const *>(address);
        break;
    case k_field_real_argb_color:
        *out_color = *reinterpret_cast<argb_color const *>(address);
        break;
    case k_field_real_hsv_color:
        out_color->alpha = 1.0f;
        real_hsv_color_to_real_rgb_color(reinterpret_cast<hsv_color const *>(address), &out_color->rgb);
        break;
    case k_field_real_ahsv_color:
        out_color->alpha = reinterpret_cast<argb_color const *>(address)->alpha;
        real_hsv_color_to_real_rgb_color(reinterpret_cast<hsv_color const *>(&reinterpret_cast<argb_color const *>(address)->rgb), &out_color->rgb);
        break;
    case _field_rgb_color:
    case k_field_argb_color:
        pixel32_to_real_argb_color(*reinterpret_cast<unsigned long const *>(address), out_color);
        break;
    default:
        vassert_tag_debug_untracked_jul_11_2011(1976, false, "trying to get a color from a non-color field");
        *out_color = *global_real_argb_black;
        break;
    }
}

void tag_field_set_color(s_tag_field const *field, void *address, argb_color const *in_color)
{
    switch (field->type)
    {
    case _field_real_rgb_color:
        *reinterpret_cast<rgb_color *>(address) = in_color->rgb;
        break;
    case k_field_real_argb_color:
        *reinterpret_cast<argb_color *>(address) = *in_color;
        break;
    case k_field_real_hsv_color:
        real_rgb_color_to_real_hsv_color(&in_color->rgb, reinterpret_cast<hsv_color *>(address));
        break;
    case k_field_real_ahsv_color:
        reinterpret_cast<argb_color *>(address)->alpha = in_color->alpha;
        real_rgb_color_to_real_hsv_color(&in_color->rgb, reinterpret_cast<hsv_color *>(&reinterpret_cast<argb_color *>(address)->rgb));
        break;
    case _field_rgb_color:
        *reinterpret_cast<unsigned long *>(address) = real_rgb_color_to_pixel32(&in_color->rgb);
        break;
    case k_field_argb_color:
        *reinterpret_cast<unsigned long *>(address) = real_argb_color_to_pixel32(in_color);
        break;
    default:
        vassert_tag_debug_untracked_jul_11_2011(2013, false, "trying to set a color on a non-color field");
        break;
    }
}

void tag_field_convert_color_to_native(e_tag_field field_type, void *address)
{
    switch (field_type)
    {
    case _field_rgb_color:
        {
            rgb_color gamma_color;
            {
                unsigned long pixel = *reinterpret_cast<unsigned long const *>(address);
                pixel32_to_real_rgb_color(pixel, &gamma_color);
            }
            {
                rgb_color linear_color;
                color_degamma(&gamma_color, reinterpret_cast<real_linear_rgb_color *>(&linear_color));
                *reinterpret_cast<unsigned long *>(address) = real_rgb_color_to_pixel32(&linear_color);
            }
        }
        break;
    case k_field_argb_color:
        {
            argb_color gamma_color;
            {
                unsigned long pixel = *reinterpret_cast<unsigned long const *>(address);
                pixel32_to_real_argb_color(pixel, &gamma_color);
            }
            {
                argb_color linear_color;
                linear_color.alpha = gamma_color.alpha;
                color_degamma(&gamma_color.rgb, reinterpret_cast<real_linear_rgb_color *>(&linear_color.rgb));
                *reinterpret_cast<unsigned long *>(address) = real_argb_color_to_pixel32(&linear_color);
            }
        }
        break;
    case k_field_real_argb_color:
        {
            argb_color gamma_color = *reinterpret_cast<argb_color const *>(address);
            argb_color linear_color;
            linear_color.alpha = gamma_color.alpha;
            color_degamma(&gamma_color.rgb, reinterpret_cast<real_linear_rgb_color *>(&linear_color.rgb));
            *reinterpret_cast<argb_color *>(address) = linear_color;
        }
        break;
    case _field_real_rgb_color:
        {
            rgb_color gamma_color = *reinterpret_cast<rgb_color const *>(address);
            real_linear_rgb_color linear_color;
            color_degamma(&gamma_color, &linear_color);
            *reinterpret_cast<rgb_color *>(address) = *reinterpret_cast<rgb_color const *>(&linear_color);
        }
        break;
    case k_field_real_ahsv_color:
        {
            rgb_color gamma_rgb;
            argb_color linear_ahsv;
            {
                argb_color gamma_ahsv = *reinterpret_cast<argb_color const *>(address);
                {
                    real_linear_rgb_color linear_rgb;
                    real_hsv_color_to_real_rgb_color(reinterpret_cast<hsv_color const *>(&gamma_ahsv.rgb), &gamma_rgb);
                    color_degamma(&gamma_rgb, &linear_rgb);
                    real_rgb_color_to_real_hsv_color(reinterpret_cast<rgb_color const *>(&linear_rgb), reinterpret_cast<hsv_color *>(&linear_ahsv.rgb));
                    linear_ahsv.alpha = gamma_ahsv.alpha;
                }
            }
            *reinterpret_cast<argb_color *>(address) = linear_ahsv;
        }
        break;
    case k_field_real_hsv_color:
        {
            rgb_color gamma_rgb;
            hsv_color linear_hsv;
            {
                hsv_color gamma_hsv = *reinterpret_cast<hsv_color const *>(address);
                {
                    real_linear_rgb_color linear_rgb;
                    real_hsv_color_to_real_rgb_color(&gamma_hsv, &gamma_rgb);
                    color_degamma(&gamma_rgb, &linear_rgb);
                    real_rgb_color_to_real_hsv_color(reinterpret_cast<rgb_color const *>(&linear_rgb), &linear_hsv);
                }
            }
            *reinterpret_cast<hsv_color *>(address) = linear_hsv;
        }
        break;
    default:
        vassert_tag_debug_untracked_jul_11_2011(2105, false, "Bad field_type to tag_field_convert_color_to_native.  Must be a color field.");
        break;
    }
}

void tag_field_convert_color_from_native(e_tag_field field_type, void *address)
{
    switch (field_type)
    {
    case _field_rgb_color:
        {
            rgb_color linear_color;
            unsigned long pixel = *reinterpret_cast<unsigned long const *>(address);
            pixel32_to_real_rgb_color(pixel, &linear_color);
            rgb_color gamma_color;
            color_regamma(reinterpret_cast<real_linear_rgb_color const *>(&linear_color), &gamma_color);
            *reinterpret_cast<unsigned long *>(address) = real_rgb_color_to_pixel32(&gamma_color);
        }
        break;
    case k_field_argb_color:
        {
            argb_color linear_color;
            unsigned long pixel = *reinterpret_cast<unsigned long const *>(address);
            pixel32_to_real_argb_color(pixel, &linear_color);
            argb_color gamma_color;
            gamma_color.alpha = linear_color.alpha;
            color_regamma(reinterpret_cast<real_linear_rgb_color const *>(&linear_color.rgb), &gamma_color.rgb);
            *reinterpret_cast<unsigned long *>(address) = real_argb_color_to_pixel32(&gamma_color);
        }
        break;
    case k_field_real_argb_color:
        {
            argb_color linear_color = *reinterpret_cast<argb_color const *>(address);
            argb_color gamma_color;
            gamma_color.alpha = linear_color.alpha;
            color_regamma(reinterpret_cast<real_linear_rgb_color const *>(&linear_color.rgb), &gamma_color.rgb);
            *reinterpret_cast<argb_color *>(address) = gamma_color;
        }
        break;
    case _field_real_rgb_color:
        {
            real_linear_rgb_color linear_color = *reinterpret_cast<real_linear_rgb_color const *>(address);
            rgb_color gamma_color;
            color_regamma(&linear_color, &gamma_color);
            *reinterpret_cast<rgb_color *>(address) = gamma_color;
        }
        break;
    case k_field_real_ahsv_color:
        {
            rgb_color linear_rgb;
            argb_color ahsv_native = *reinterpret_cast<argb_color const *>(address);
            argb_color ahsv_gamma;
            rgb_color gamma_rgb;
            real_hsv_color_to_real_rgb_color(reinterpret_cast<hsv_color const *>(&ahsv_native.rgb), &linear_rgb);
            color_regamma(reinterpret_cast<real_linear_rgb_color const *>(&linear_rgb), &gamma_rgb);
            real_rgb_color_to_real_hsv_color(&gamma_rgb, reinterpret_cast<hsv_color *>(&ahsv_gamma.rgb));
            ahsv_gamma.alpha = ahsv_native.alpha;
            *reinterpret_cast<argb_color *>(address) = ahsv_gamma;
        }
        break;
    case k_field_real_hsv_color:
        {
            rgb_color gamma_rgb;
            hsv_color hsv_native = *reinterpret_cast<hsv_color const *>(address);
            {
                hsv_color hsv_gamma;
                {
                    rgb_color linear_rgb;
                    real_hsv_color_to_real_rgb_color(&hsv_native, &linear_rgb);
                    color_regamma(reinterpret_cast<real_linear_rgb_color const *>(&linear_rgb), &gamma_rgb);
                    real_rgb_color_to_real_hsv_color(&gamma_rgb, &hsv_gamma);
                }
                *reinterpret_cast<hsv_color *>(address) = hsv_gamma;
            }
        }
        break;
    default:
        vassert_tag_debug_untracked_jul_11_2011(2196, false, "Bad field_type to tag_field_convert_color_from_native.  Must be a color field.");
        break;
    }
}

void tag_field_convert_color_for_display_from_native(e_tag_field field_type, void *address)
{
    if (display_colors_in_banded_gamma)
    {
        unsigned long pixel32;
        switch (field_type)
        {
        case k_field_real_argb_color:
            pixel32 = real_argb_color_to_pixel32(reinterpret_cast<argb_color const *>(address));
            break;
        case _field_real_rgb_color:
            pixel32 = real_rgb_color_to_pixel32(reinterpret_cast<rgb_color const *>(address));
            break;
        case k_field_real_ahsv_color:
            {
                argb_color const *ahsv_ptr = reinterpret_cast<argb_color const *>(address);
                rgb_color rgb;
                real_hsv_color_to_real_rgb_color(reinterpret_cast<hsv_color const *>(&ahsv_ptr->rgb), &rgb);
                pixel32 = real_rgb_color_to_pixel32(&rgb);
            }
            break;
        case k_field_real_hsv_color:
            {
                hsv_color const *hsv_ptr = reinterpret_cast<hsv_color const *>(address);
                rgb_color rgb;
                real_hsv_color_to_real_rgb_color(hsv_ptr, &rgb);
                pixel32 = real_rgb_color_to_pixel32(&rgb);
            }
            break;
        }
        tag_field_convert_color_from_native(_field_rgb_color, &pixel32);
        tag_field_convert_color_to_native(_field_rgb_color, &pixel32);
        switch (field_type)
        {
        case k_field_real_argb_color:
            pixel32_to_real_argb_color(pixel32, reinterpret_cast<argb_color *>(address));
            break;
        case _field_real_rgb_color:
            pixel32_to_real_rgb_color(pixel32, reinterpret_cast<rgb_color *>(address));
            break;
        case k_field_real_ahsv_color:
            {
                argb_color *ahsv_ptr = reinterpret_cast<argb_color *>(address);
                rgb_color rgb;
                pixel32_to_real_rgb_color(pixel32, &rgb);
                real_rgb_color_to_real_hsv_color(&rgb, reinterpret_cast<hsv_color *>(&ahsv_ptr->rgb));
            }
            break;
        case k_field_real_hsv_color:
            {
                hsv_color *hsv_ptr = reinterpret_cast<hsv_color *>(address);
                rgb_color rgb;
                pixel32_to_real_rgb_color(pixel32, &rgb);
                real_rgb_color_to_real_hsv_color(&rgb, hsv_ptr);
            }
            break;
        }
    }
    else
    {
        tag_field_convert_color_from_native(field_type, address);
    }
}

e_tag_field_base_type tag_field_get_base_type(s_tag_field const *field)
{
    assert_tag_debug_untracked_jul_11_2011(2289, field);
    return tag_field_type_get_base_type(field->type);
}

e_tag_field_base_type tag_field_type_get_base_type(e_tag_field field_type)
{
    e_tag_field_base_type base_type = static_cast<e_tag_field_base_type>(9);
    switch (field_type)
    {
    case _field_char_integer:
    case _field_short_integer:
    case _field_long_integer:
    case k_field_short_integer_bounds:
        base_type = static_cast<e_tag_field_base_type>(0);
        break;
    case _field_char_enum:
    case _field_enum:
    case _field_long_enum:
        base_type = static_cast<e_tag_field_base_type>(7);
        break;
    case _field_char_block_index:
    case _field_short_block_index:
    case _field_long_block_index:
        base_type = static_cast<e_tag_field_base_type>(1);
        break;
    case k_field_custom_char_block_index:
    case _field_custom_short_block_index:
    case _field_custom_long_block_index:
        base_type = static_cast<e_tag_field_base_type>(2);
        break;
    case _field_rgb_color:
    case k_field_argb_color:
    case _field_real_rgb_color:
    case k_field_real_argb_color:
    case k_field_real_hsv_color:
    case k_field_real_ahsv_color:
        base_type = static_cast<e_tag_field_base_type>(3);
        break;
    case _field_long_flags:
    case _field_word_flags:
    case _field_byte_flags:
        base_type = static_cast<e_tag_field_base_type>(4);
        break;
    case k_field_long_block_flags:
    case _field_word_block_flags:
    case k_field_byte_block_flags:
        base_type = static_cast<e_tag_field_base_type>(5);
        break;
    case _field_real:
    case _field_real_fraction:
    case _field_real_bounds:
    case k_field_real_fraction_bounds:
        base_type = static_cast<e_tag_field_base_type>(6);
        break;
    case _field_string:
    case _field_long_string:
    case _field_string_id:
    case _field_old_string_id:
        base_type = static_cast<e_tag_field_base_type>(8);
        break;
    }
    return base_type;
}

long tag_field_get_long(s_tag_field const *field, void const *address)
{
    long result = NONE;
    switch (field->type)
    {
    case _field_char_integer:
    case _field_char_enum:
    case _field_char_block_index:
    case k_field_custom_char_block_index:
        result = *reinterpret_cast<char const *>(address);
        break;
    case _field_short_integer:
    case _field_enum:
    case _field_short_block_index:
    case _field_custom_short_block_index:
        result = *reinterpret_cast<short const *>(address);
        break;
    case _field_long_integer:
    case _field_long_enum:
    case _field_long_block_index:
    case _field_custom_long_block_index:
        result = *reinterpret_cast<long const *>(address);
        break;
    default:
        vassert_tag_debug_untracked_jul_11_2011(2394, false, "trying to get a long from a field that cannot be implicitly converted to an integer");
        break;
    }
    return result;
}

__int64 tag_field_get_int64(e_tag_field field_type, void const *address)
{
    __int64 result = -1;
    switch (field_type)
    {
    case _field_char_integer:
    case _field_char_enum:
    case k_field_byte_block_flags:
    case _field_char_block_index:
    case k_field_custom_char_block_index:
        result = *reinterpret_cast<char const *>(address);
        break;
    case _field_short_integer:
    case _field_enum:
    case _field_word_block_flags:
    case _field_short_block_index:
    case _field_custom_short_block_index:
        result = *reinterpret_cast<short const *>(address);
        break;
    case _field_long_integer:
    case _field_long_enum:
    case k_field_long_block_flags:
    case _field_long_block_index:
    case _field_custom_long_block_index:
        result = *reinterpret_cast<long const *>(address);
        break;
    case k_field_int64_integer:
        result = *reinterpret_cast<__int64 const *>(address);
        break;
    default:
        vassert_tag_debug_untracked_jul_11_2011(2437, false, "trying to get a long from a field that cannot be implicitly converted to an integer");
        break;
    }
    return result;
}

void tag_field_set_int64(e_tag_field field_type, void *address, __int64 value)
{
    switch (field_type)
    {
    case _field_char_integer:
    case _field_char_enum:
    case k_field_byte_block_flags:
    case _field_char_block_index:
    case k_field_custom_char_block_index:
        *reinterpret_cast<char *>(address) = static_cast<char>(PIN(value, -128LL, 127LL));
        break;
    case _field_short_integer:
    case _field_enum:
    case _field_word_block_flags:
    case _field_short_block_index:
    case _field_custom_short_block_index:
        *reinterpret_cast<short *>(address) = static_cast<short>(PIN(value, -32768LL, 32767LL));
        break;
    case _field_long_integer:
    case _field_long_enum:
    case k_field_long_block_flags:
    case _field_long_block_index:
    case _field_custom_long_block_index:
        *reinterpret_cast<long *>(address) = static_cast<long>(PIN(value, -2147483648LL, 2147483647LL));
        break;
    case k_field_int64_integer:
        *reinterpret_cast<__int64 *>(address) = PIN(value, (-9223372036854775807LL - 1LL), 9223372036854775807LL);
        break;
    default:
        vassert_tag_debug_untracked_jul_11_2011(2479, false, "trying to set a long from a field that cannot be implicitly converted from an integer");
        break;
    }
}

__int64 tag_field_get_int64_from_array(e_tag_field field_type, void const *address, long index)
{
    __int64 result = -1;
    switch (field_type)
    {
    case _field_rgb_color:
        result = reinterpret_cast<char const *>(address)[2 - index];
        break;
    case k_field_argb_color:
        result = reinterpret_cast<char const *>(address)[3 - index];
        break;
    case _field_point_2d:
    case k_field_rectangle_2d:
    case k_field_short_integer_bounds:
        result = reinterpret_cast<short const *>(address)[index];
        break;
    default:
        vassert_tag_debug_untracked_jul_11_2011(2508, false, "trying to get a long from a field that cannot be implicitly converted to an integer");
        break;
    }
    return result;
}

void tag_field_set_int64_from_array(e_tag_field field_type, void *address, long index, __int64 value)
{
    switch (field_type)
    {
    case _field_rgb_color:
        reinterpret_cast<char *>(address)[2 - index] = static_cast<char>(value);
        break;
    case k_field_argb_color:
        reinterpret_cast<char *>(address)[3 - index] = static_cast<char>(value);
        break;
    case _field_point_2d:
    case k_field_rectangle_2d:
    case k_field_short_integer_bounds:
        reinterpret_cast<short *>(address)[index] = static_cast<short>(value);
        break;
    default:
        vassert_tag_debug_untracked_jul_11_2011(2536, false, "trying to set a long from a field that cannot be implicitly converted to an integer");
        break;
    }
}

long tag_block_find_named_element(s_tag_block const *block, long name_id)
{
    s_tag_field const *first_field = block->definition->get_fields();
    vassert_tag_debug_untracked_jul_11_2011(2547, tag_field_get_base_type(first_field)==k_tag_field_type_string, "tag_field_get_base_type(first_field)==_tag_field_type_string");
    long result = NONE;
    for (long element_index = 0; element_index < block->count; ++element_index)
    {
        void *element = tag_block_get_element(block, element_index);
        switch (first_field->type)
        {
        case _field_string:
        case _field_long_string:
            {
                char const *search_string;
                char const *field_string = tag_field_get_string_const(first_field, element);
                search_string = string_id_get_string_const(name_id);
                if (strcmp(field_string, search_string) == 0)
                {
                    result = element_index;
                    goto done;
                }
            }
            break;
        case _field_string_id:
            {
                long const *string_id_ptr = reinterpret_cast<long const *>(element);
                if (*string_id_ptr == name_id)
                {
                    result = element_index;
                    goto done;
                }
            }
            break;
        case _field_old_string_id:
            {
                long const *old_string_id_ptr = reinterpret_cast<long const *>(element);
                if (*old_string_id_ptr == name_id)
                {
                    result = element_index;
                    goto done;
                }
            }
            break;
        default:
            vassert_tag_debug_untracked_jul_11_2011(2595, false, "unreachable");
            break;
        }
    }
done:
    return result;
}

long tag_block_find_or_create_named_element(s_tag_block *block, long name_id)
{
    long element_index = tag_block_find_named_element(block, name_id);
    if (element_index == NONE)
    {
        element_index = tag_block_add_element(block);
        if (element_index != NONE)
        {
            s_tag_field const *tag_field = block->definition->get_fields();
            vassert_tag_debug_untracked_jul_11_2011(2616, tag_field_get_base_type(tag_field)==k_tag_field_type_string, "tag_field_get_base_type(first_field)==_tag_field_type_string");
            void *element_ptr = tag_block_get_element(block, element_index);
            tag_field_set_string(tag_field, element_ptr, string_id_get_string_const(name_id));
        }
    }
    return element_index;
}

void *tag_block_get_element_unchecked(s_tag_block const *block, long element_index)
{
    return offset_pointer(block->address, element_index * block->definition->get_element_size());
}

void dump_loaded_tags(void)
{
    c_debug_output_path debug_path;
    FILE *fp;
    char filename[256];
    csnzprintf(filename, sizeof(filename), "%stag_dump_%s.txt", debug_path.get_root(), scenario_get_name());
    fp = fopen(filename, "w");
    if (fp != NULL)
    {
        tag_iterator iterator;
        tag_iterator_new(&iterator, static_cast<unsigned long>(NONE));
        long tag_index;
        while ((tag_index = tag_iterator_next(&iterator)) != NONE)
        {
            fprintf(fp, "%s.%s\n", tag_get_name(tag_index), tag_group_get(tag_get_group_tag(tag_index))->name);
        }
        fclose(fp);
    }
}

bool tag_valid_for_tag_reference(s_tag_reference_definition const *reference_definition, unsigned long group_tag)
{
    bool valid = false;
    if (reference_definition->group_tag != NONE)
    {
        valid = tag_is_of_tag(group_tag, reference_definition->group_tag);
    }
    else if (reference_definition->group_tags != NULL)
    {
        valid = tag_is_of_tag_list(group_tag, reference_definition->group_tags);
    }
    else
    {
        valid = true;
    }
    return valid;
}

bool tag_references_match(s_tag_reference const *lhs, s_tag_reference const *rhs)
{
    bool match = false;
    if (!reference_points_somewhere(lhs) && !reference_points_somewhere(rhs))
    {
        match = true;
    }
    else if (lhs->group_tag == rhs->group_tag)
    {
        if (lhs->name == rhs->name)
        {
            match = true;
        }
        else
        {
            long lhs_len = static_cast<long>(strlen(lhs->name));
            long rhs_len = static_cast<long>(strlen(rhs->name));
            if (lhs_len == rhs_len && strncmp(lhs->name, rhs->name, lhs_len) == 0)
            {
                match = true;
            }
        }
    }
    return match;
}

long find_tag_string_end(char const *string)
{
    long const k_bit_count = 256;
    {
        char const *cursor;
        {
            long character_count;
            if (!g_tag_field_delimiter_bits_initialized)
            {
                memset(g_tag_field_delimiter_bits, 0, k_bit_count / 8);
                char const *delimiter;
                {
                    unsigned long updated_word;
                    if (true)
                        updated_word = (g_tag_field_delimiter_bits[0] |= FLAG(0));
                    else
                        updated_word = (g_tag_field_delimiter_bits[0] &= ~FLAG(0));
                }
                for (delimiter = k_field_name_delimiters; *delimiter != '\0'; ++delimiter)
                {
                    unsigned long set_word;
                    unsigned long updated_word;
                    if (true)
                    {
                        set_word = g_tag_field_delimiter_bits[static_cast<unsigned char>(*delimiter) >> 5] | FLAG(static_cast<unsigned char>(*delimiter) & 0x1F);
                        g_tag_field_delimiter_bits[static_cast<unsigned char>(*delimiter) >> 5] = set_word;
                        updated_word = set_word;
                    }
                    else
                    {
                        unsigned long cleared_word = g_tag_field_delimiter_bits[static_cast<unsigned char>(*delimiter) >> 5] & ~FLAG(static_cast<unsigned char>(*delimiter) & 0x1F);
                        g_tag_field_delimiter_bits[static_cast<unsigned char>(*delimiter) >> 5] = cleared_word;
                        updated_word = cleared_word;
                    }
                }
                g_tag_field_delimiter_bits_initialized = true;
            }
            character_count = 0;
            cursor = string;
            while (*cursor != '\0' && (g_tag_field_delimiter_bits[static_cast<unsigned char>(*cursor) >> 5] & FLAG(static_cast<unsigned char>(*cursor) & 0x1F)) == 0)
            {
                ++cursor;
                ++character_count;
            }
            return character_count;
        }
    }
}

char const *find_tag_string_end_explicit(char const *string, char const *delimiters)
{
    assert_tag_debug_untracked_jul_11_2011(2759, string);
    assert_tag_debug_untracked_jul_11_2011(2760, delimiters);
    char const *end_pointer;
    long distance;
    if (delimiters == k_field_name_delimiters)
    {
        distance = find_tag_string_end(string);
    }
    else
    {
        distance = static_cast<long>(strcspn(string, delimiters));
    }
    end_pointer = string + distance;
    return end_pointer;
}

bool string_compare_exact(c_wrapped_array<char const> const &lhs, c_wrapped_array<char const> const &rhs)
{
    bool equal = false;
    if (lhs.count() == rhs.count())
    {
        equal = (strncmp(lhs.get_elements(), rhs.get_elements(), lhs.count()) == 0);
    }
    return equal;
}

bool strings_match_with_delimiters(
    char const *lhs_string,
    char const *lhs_delimiters,
    char const *rhs_string,
    char const *rhs_delimiters)
{
    assert_tag_debug_untracked_jul_11_2011(2798, lhs_string);
    assert_tag_debug_untracked_jul_11_2011(2799, lhs_delimiters);
    assert_tag_debug_untracked_jul_11_2011(2800, rhs_string);
    assert_tag_debug_untracked_jul_11_2011(2801, rhs_delimiters);
    char const *start1 = lhs_string;
    char const *start2 = rhs_string;
    char const *end_first = find_string_end(start1, lhs_delimiters);
    char const *end_second = find_string_end(start2, rhs_delimiters);
    return string_compare_exact(
        make_wrapped_array(start1, end_first),
        make_wrapped_array(start2, end_second));
}

char const *get_field_name_delimiters(void)
{
    return k_field_name_delimiters;
}

char const *tag_field_name_find_end(char const *name)
{
    return name ? find_tag_string_end_explicit(name, k_field_name_delimiters) : name;
}

bool tag_field_name_strings_match(char const *lhs, char const *rhs)
{
    bool matches = false;
    if (lhs == rhs || (string_is_null_or_empty(lhs) && string_is_null_or_empty(rhs)))
    {
        matches = true;
    }
    else if (lhs != NULL && rhs != NULL)
    {
        matches = strings_match_with_delimiters(lhs, k_field_name_delimiters, rhs, k_field_name_delimiters);
    }
    return matches;
}

bool string_is_null_or_empty(char const *string)
{
    return string == NULL || *string == '\0';
}

char *append_tag_field_name(char *out_string, char const *name, long buffer_length)
{
    assert_tag_debug_untracked_jul_11_2011(2854, out_string);
    if (name != NULL)
    {
    long length;
    char const *field_end = tag_field_name_find_end(name);
    long current_length;
    long field_length;
    field_length = static_cast<long>(field_end - name) + 1;
    current_length = static_cast<long>(csstrnlen(out_string, buffer_length));
    length = (current_length + field_length > buffer_length) ? buffer_length : (current_length + field_length);
        csstrnzcat(out_string, name, length);
    }
    return out_string;
}

c_wrapped_array<char const> get_bounded_tag_field_name(char const *name)
{
    return name ? make_wrapped_array(name, tag_field_name_find_end(name)) : make_wrapped_array(static_cast<char const *>(NULL), 0L);
}

long tag_block_find_element_with_name(s_tag_block const *block, char const *name)
{
    long element_count;
    c_tag_field_scanner scanner(block->definition, NULL);
    scanner.add_scan_type(_field_string);
    scanner.add_scan_type(_field_long_string);
    scanner.add_scan_type(_field_string_id);
    scanner.add_scan_type(_field_old_string_id);

    {
    long element_index;
        {
            bool found_first_string_field = scanner.next();
            assert_tag_debug_untracked_jul_11_2011(2887, found_first_string_field);

            long name_id = string_id_new(name);
            element_count = block->count;
            bool found = false;
            assert_tag_debug_untracked_jul_11_2011(2895, name_id!=k_string_id_invalid);

            for (element_index = 0; element_index < block->count; ++element_index)
            {
                void *element = tag_block_get_element(block, element_index);
                void const *field_address = offset_pointer(element, scanner.base_address_offset());
                found = (name_id == string_id_retrieve(tag_field_get_string_const(scanner.field(), field_address)));
                if (found)
                {
                    break;
                }
            }

            if (!found)
            {
                element_index = NONE;
            }
            else
            {
                assert_tag_debug_untracked_jul_11_2011(2916, VALID_INDEX(element_index, element_count));
            }
            return element_index;
        }
    }
}

long tag_field_get_external_element_count(s_tag_field const *field, void const *address)
{
    assert_tag_debug_untracked_jul_11_2011(2926, field);
    assert_tag_debug_untracked_jul_11_2011(2927, tag_field_is_external_aggregate(field));
    assert_tag_debug_untracked_jul_11_2011(2928, address);

    long count = NONE;
    switch (field->type)
    {
    case _field_block:
        count = reinterpret_cast<s_tag_block const *>(address)->count;
        break;
    case _field_resource:
        count = tag_resource_available(reinterpret_cast<s_tag_resource const *>(address)) ? 1 : 0;
        break;
    case _field_interop:
        count = tag_interop_descriptor_exists(reinterpret_cast<s_tag_interop const *>(address)) ? 1 : 0;
        break;
    default:
        vassert_tag_debug_untracked_jul_11_2011(2949, false, "unreachable");
        break;
    }
    return count;
}

long tag_field_get_external_maximum_element_count(s_tag_field const *field)
{
    assert_tag_debug_untracked_jul_11_2011(2958, field);
    assert_tag_debug_untracked_jul_11_2011(2959, tag_field_is_external_aggregate(field));

    long count = NONE;
    switch (field->type)
    {
    case _field_block:
        count = get_field_definition<_field_block>(field)->maximum_element_count;
        break;
    case _field_resource:
        count = 1;
        break;
    case _field_interop:
        count = 1;
        break;
    default:
        vassert_tag_debug_untracked_jul_11_2011(2980, false, "unreachable");
        break;
    }
    return count;
}

long tag_field_get_maximum_element_count(s_tag_field const *field)
{
    assert_tag_debug_untracked_jul_11_2011(2989, field);
    assert_tag_debug_untracked_jul_11_2011(2990, tag_field_is_aggregate(field));
    long count = NONE;
    if (tag_field_is_external_aggregate(field))
    {
        count = tag_field_get_external_maximum_element_count(field);
    }
    else
    {
        count = tag_field_get_inline_aggregate_count(field);
    }
    return count;
}

void *tag_field_get_external_element(s_tag_field const *field, void *address, long element_index)
{
    assert_tag_debug_untracked_jul_11_2011(3013, field);
    assert_tag_debug_untracked_jul_11_2011(3014, tag_field_is_external_aggregate(field));
    assert_tag_debug_untracked_jul_11_2011(3015, address);

    void *result = NULL;
    switch (field->type)
    {
    case _field_block:
        result = tag_block_get_element(reinterpret_cast<s_tag_block const *>(address), element_index);
        break;
    case _field_resource:
        assert_tag_debug_untracked_jul_11_2011(3028, element_index==0);
        assert_tag_debug_untracked_jul_11_2011(3029, tag_resource_available((const s_tag_resource *)address));
        result = tag_resource_get(reinterpret_cast<s_tag_resource const *>(address));
        break;
    case _field_interop:
        assert_tag_debug_untracked_jul_11_2011(3034, element_index==0);
        assert_tag_debug_untracked_jul_11_2011(3035, tag_interop_descriptor_exists((const s_tag_interop *)address));
        result = tag_interop_descriptor_get(reinterpret_cast<s_tag_interop const *>(address));
        break;
    default:
        vassert_tag_debug_untracked_jul_11_2011(3040, false, "unreachable");
        break;
    }
    return result;
}

void const *tag_field_get_external_element_const(s_tag_field const *field, void const *address, long element_index)
{
    assert_tag_debug_untracked_jul_11_2011(3051, field);
    assert_tag_debug_untracked_jul_11_2011(3052, tag_field_is_external_aggregate(field));
    assert_tag_debug_untracked_jul_11_2011(3053, address);

    void const *result = NULL;
    switch (field->type)
    {
    case _field_block:
        result = tag_block_get_element(reinterpret_cast<s_tag_block const *>(address), element_index);
        break;
    case _field_resource:
        assert_tag_debug_untracked_jul_11_2011(3066, element_index==0);
        assert_tag_debug_untracked_jul_11_2011(3067, tag_resource_available((const s_tag_resource *)address));
        result = tag_resource_get(reinterpret_cast<s_tag_resource const *>(address));
        break;
    case _field_interop:
        assert_tag_debug_untracked_jul_11_2011(3072, element_index==0);
        assert_tag_debug_untracked_jul_11_2011(3073, tag_interop_descriptor_exists((const s_tag_interop *)address));
        result = tag_interop_descriptor_get(reinterpret_cast<s_tag_interop const *>(address));
        break;
    default:
        vassert_tag_debug_untracked_jul_11_2011(3078, false, "unreachable");
        break;
    }
    return result;
}

__int64 tag_field_get_locator_adjustment(s_tag_field const *field)
{
    assert_tag_debug_untracked_jul_11_2011(3087, field);
    __int64 adjustment = 0;
    if (tag_field_is_aggregate(field))
    {
        s_tag_struct_definition const *aggregate_definition = tag_field_get_aggregate_definition(field);
        if (tag_field_is_inlined_aggregate(field))
        {
            adjustment = (aggregate_definition->get_exploded_struct_size() - aggregate_definition->get_struct_size()) * tag_field_get_inline_aggregate_count(field);
        }
        else if (tag_field_is_external_aggregate(field))
        {
            adjustment = aggregate_definition->get_exploded_struct_size() * tag_field_get_external_maximum_element_count(field);
        }
    }
    return adjustment;
}

bool tag_blocks_match_slow(s_tag_block const *lhs, s_tag_block const *rhs, bool assert_on_mismatch)
{
    bool matches = false;
    if (lhs == rhs)
    {
        matches = true;
    }
    else if (tag_block_definitions_match(lhs->definition, rhs->definition, assert_on_mismatch) && lhs->count == rhs->count)
    {
        matches = true;
        for (long element_index = 0; element_index < lhs->count; ++element_index)
        {
            void *lhs_element = tag_block_get_element(lhs, element_index);
            void *rhs_element = tag_block_get_element(rhs, element_index);
            c_tag_field_scanner scanner(lhs->definition, NULL);
            scanner.add_all_scan_types();
            while (matches && scanner.next())
            {
                long offset = scanner.base_address_offset();
                void *lhs_field = offset_pointer(lhs_element, offset);
                void *rhs_field = offset_pointer(rhs_element, offset);
                switch (scanner.type())
                {
                case _field_block:
                    matches = tag_blocks_match_slow(
                        reinterpret_cast<s_tag_block const *>(lhs_field),
                        reinterpret_cast<s_tag_block const *>(rhs_field),
                        assert_on_mismatch);
                    break;
                case _field_data:
                    {
                        s_tag_data const *lhs_data = reinterpret_cast<s_tag_data const *>(lhs_field);
                        s_tag_data const *rhs_data = reinterpret_cast<s_tag_data const *>(rhs_field);
                        matches = (lhs_data->size == rhs_data->size) &&
                            ((lhs_data->address == rhs_data->address && rhs_data->address == NULL) ||
                             memcmp(lhs_data->address, rhs_data->address, lhs_data->size) == 0);
                    }
                    break;
                case _field_tag_reference:
                    matches = tag_references_match(
                        reinterpret_cast<s_tag_reference const *>(lhs_field),
                        reinterpret_cast<s_tag_reference const *>(rhs_field));
                    break;
                default:
                    matches = (memcmp(lhs_field, rhs_field, tag_field_size(scanner.field())) == 0);
                    break;
                }
                assert_tag_debug_untracked_jul_11_2011(3164, !assert_on_mismatch || matches);
            }
        }
    }
    assert_tag_debug_untracked_jul_11_2011(3169, !assert_on_mismatch || matches);
    return matches;
}

long tag_block_find_element(
    s_tag_block const *block,
    s_tag_block const *source_block,
    long source_index,
    bool (*match_proc)(void *, void *))
{
    return tag_block_find_element_in_range(block, 0, block->count, source_block, source_index, match_proc);
}

long tag_block_find_element_in_range(
    s_tag_block const *block,
    long first_block_index,
    long one_past_last_block_index,
    s_tag_block const *source_block,
    long source_index,
    bool (*match_proc)(void *, void *))
{
    assert_tag_debug_untracked_jul_11_2011(3212, block->definition==source_block->definition);
    assert_tag_debug_untracked_jul_11_2011(3213, IN_RANGE_INCLUSIVE(first_block_index, 0, block->count));
    assert_tag_debug_untracked_jul_11_2011(3214, IN_RANGE_INCLUSIVE(one_past_last_block_index, 0, block->count));
    assert_tag_debug_untracked_jul_11_2011(3215, first_block_index<=one_past_last_block_index);

    void *target_element = tag_block_get_element(source_block, source_index);
    long index;
    for (index = first_block_index; index < one_past_last_block_index; ++index)
    {
        if (match_proc != NULL)
        {
            if (match_proc(tag_block_get_element(block, index), target_element))
            {
                break;
            }
        }
        else
        {
            if (tag_block_match_element_recursive(
                    block->definition->struct_definition,
                    tag_block_get_element(block, index),
                    target_element))
            {
                break;
            }
        }
    }
    return (index == one_past_last_block_index) ? NONE : index;
}

bool tag_block_match_element_recursive(
    s_tag_struct_definition const *struct_definition,
    void *lhs_element,
    void *rhs_element)
{
    bool matches = true;
    tag_field_scan_state state;
    tag_field_scan_state_new(&state, struct_definition, lhs_element);
    tag_field_scan_state_add_all_field_types(&state);

    while (matches && tag_field_scan(&state))
    {
        long field_offset = static_cast<char const *>(state.address) - static_cast<char const *>(lhs_element);
        void *lhs_field = offset_pointer(lhs_element, field_offset);
        void *rhs_field = offset_pointer(rhs_element, field_offset);
        switch (state.field->type)
        {
        case _field_pad:
        case _field_custom:
            break;
        case _field_resource:
            {
                matches = false;
                s_tag_resource const *lhs_resource = reinterpret_cast<s_tag_resource const *>(lhs_field);
                s_tag_resource const *rhs_resource = reinterpret_cast<s_tag_resource const *>(rhs_field);
                if (lhs_resource->definition == rhs_resource->definition &&
                    tag_resource_available(lhs_resource) &&
                    tag_resource_available(rhs_resource))
                {
                    if (!tag_block_match_element_recursive(
                            lhs_resource->definition->struct_definition,
                            tag_resource_get(lhs_resource),
                            tag_resource_get(rhs_resource)))
                    {
                        break;
                    }
                    matches = true;
                }
            }
            break;
        case _field_block:
            {
                matches = false;
                s_tag_block const *lhs_block = reinterpret_cast<s_tag_block const *>(lhs_field);
                s_tag_block const *rhs_block = reinterpret_cast<s_tag_block const *>(rhs_field);
                if (lhs_block->count == rhs_block->count)
                {
                    long count = lhs_block->count;
                    long child_index;
                    for (child_index = 0; child_index < count; ++child_index)
                    {
                        if (!tag_block_match_element_recursive(
                                lhs_block->definition->struct_definition,
                                tag_block_get_element(lhs_block, child_index),
                                tag_block_get_element(rhs_block, child_index)))
                        {
                            break;
                        }
                    }
                    matches = (child_index == count);
                }
            }
            break;
        case _field_tag_reference:
            {
                s_tag_reference const *lhs_reference = reinterpret_cast<s_tag_reference const *>(lhs_field);
                s_tag_reference const *rhs_reference = reinterpret_cast<s_tag_reference const *>(rhs_field);
                matches = (lhs_reference->group_tag == rhs_reference->group_tag) &&
                    (lhs_reference->name_length == rhs_reference->name_length) &&
                    (strncmp(lhs_reference->name, rhs_reference->name, rhs_reference->name_length) == 0);
            }
            break;
        default:
            matches = (memcmp(lhs_field, rhs_field, tag_field_size(state.field)) == 0);
            break;
        }
    }
    return matches;
}

bool tag_field_scanner_extract_field_path(
    c_tag_field_scanner const *field_scanner,
    c_wrapped_array<char> path,
    char separator)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(3347, field_scanner);
    if (path.count() > 0)
    {
        path[0] = '\0';
        char separator_string[2];
        separator_string[0] = separator;
        separator_string[1] = '\0';
        {
            long state_index = 0;
            {
                long state_count = field_scanner->get_state_index();
                for (; state_index < state_count; ++state_index)
                {
                    s_tag_field const *tag_field = field_scanner->extract_field_from_stack(state_index);
                    vassert_tag_debug_untracked_jul_11_2011(3359, VALID_INDEX(tag_field->type, k_tag_field_count), "VALID_INDEX(tag_field->type, NUMBER_OF_TAG_FIELD_TYPES)");
                    append_tag_field_name(path.begin(), tag_field->name, path.count());
                    csstrnzcat(path.begin(), separator_string, path.count());
                }
            }
        }
        {
            s_tag_field const *leaf_field = field_scanner->field();
            append_tag_field_name(path.begin(), leaf_field->name, path.count());
        }
        success = true;
    }
    return success;
}

long tag_get_distance_to_tag(unsigned long tag_a, unsigned long tag_b)
{
    unsigned long tag;
    long result = 0x7FFFFFFF;
    tag = tag_a;
    for (long distance = 0; tag != NONE; ++distance, tag = tag_group_get_parent_group_tag(tag))
    {
        if (tag == tag_b)
        {
            result = distance;
            break;
        }
    }
    return result;
}

long tag_get_distance_to_tag_list(unsigned long tag_a, c_wrapped_array<unsigned long const> const tag_list)
{
    long best_distance = 0x7FFFFFFF;
    for (long index = 0; index < tag_list.count(); ++index)
    {
        long distance = tag_get_distance_to_tag(tag_a, tag_list[index]);
        best_distance = (distance > best_distance) ? best_distance : distance;
    }
    return best_distance;
}

bool tag_fix_word_to_dword_or_long_backward_comaptibility(long *value)
{
    long old_value = *value;
    unsigned long unsigned_value = static_cast<unsigned long>(*value);
    if (old_value < 0 && (unsigned_value >> 16) == 0xFFFF)
    {
        unsigned short word_value = static_cast<unsigned short>(unsigned_value & 0xFFFF);
        *value = word_value;
        assert_tag_debug_untracked_jul_11_2011(3420, *value>=0);
        return true;
    }
    assert_tag_debug_untracked_jul_11_2011(3428, *value>=0);
    return false;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
