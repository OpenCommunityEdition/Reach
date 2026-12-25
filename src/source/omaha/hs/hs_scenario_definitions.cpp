/* ---------- headers */

#include "omaha\hs\hs_scenario_definitions.h"
#include "omaha\cache\cache_file_builder_stream.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\hs\hs.h"
#include "omaha\memory\byte_swapping.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_resource_cache_scratch_allocator.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable hs_script_parameters_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition hs_script_parameters_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim hs_script_parameters_block_struct_definition_vtable_shim(&hs_script_parameters_block_struct_definition_legacy_vtable, &hs_script_parameters_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable hs_scripts_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition hs_scripts_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim hs_scripts_block_struct_definition_vtable_shim(&hs_scripts_block_struct_definition_legacy_vtable, &hs_scripts_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable hs_globals_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition hs_globals_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim hs_globals_block_struct_definition_vtable_shim(&hs_globals_block_struct_definition_legacy_vtable, &hs_globals_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable hs_references_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition hs_references_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim hs_references_block_struct_definition_vtable_shim(&hs_references_block_struct_definition_legacy_vtable, &hs_references_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable hs_source_files_block_struct_definition_legacy_vtable = { NULL, postprocess_hs_source_file };
static s_tag_struct_manual_fixup_definition hs_source_files_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim hs_source_files_block_struct_definition_vtable_shim(&hs_source_files_block_struct_definition_legacy_vtable, &hs_source_files_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable hs_syntax_datum_block_struct_definition_legacy_vtable = { NULL, NULL, NULL, NULL, NULL, NULL, write_hs_syntax_data_to_cache_file };
static s_tag_struct_manual_fixup_definition hs_syntax_datum_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim hs_syntax_datum_block_struct_definition_vtable_shim(&hs_syntax_datum_block_struct_definition_legacy_vtable, &hs_syntax_datum_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable hs_unit_seat_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition hs_unit_seat_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim hs_unit_seat_block_struct_definition_vtable_shim(&hs_unit_seat_block_struct_definition_legacy_vtable, &hs_unit_seat_block_struct_definition_manual_fixup);

/* ---------- public code */

bool postprocess_hs_source_file(long tag_index, void * element, bool for_editor)
{
    if (!for_editor)
    {
        hs_source_file * source_file = static_cast<hs_source_file *>(element);
        tag_block_delete_all_elements(&source_file->external_references);
    }
    return true;
}

void write_hs_syntax_data_to_cache_file(
    long tag_index,
    s_tag_block * block,
    s_cache_file_builder_stream_context const * context,
    void ** out_scratch_address,
    void ** out_virtual_base_address)
{
    c_cache_file_scratch_allocator * allocator = context->scratch_allocator;
    char const * string_base_address = static_cast<char const *>(static_cast<scenario *>(tag_get('scnr', tag_index))->hs_string_constants.address);

    if (allocator->byte_swap_destination())
    {
        for (long node_index = 0; node_index < block->count; node_index++)
        {
            hs_syntax_node const * syntax_node = static_cast<hs_syntax_node const *>(tag_block_get_element_with_size(block, node_index, sizeof(hs_syntax_node)));
            hs_syntax_node * node = const_cast<hs_syntax_node *>(syntax_node);

            if (hs_type_valid(syntax_node->type) && TEST_BIT(syntax_node->flags, _hs_syntax_node_primitive_bit) && !TEST_BIT(syntax_node->flags, _hs_syntax_node_variable_bit))
            {
                if (node->type == _hs_type_string)
                {
                    node->data.long_value = node->source_offset;
                }

                long type_size = hs_type_sizes[syntax_node->constant_type];
                long const long_size = sizeof(node->data.long_value);

                if (type_size != 0 && type_size != long_size)
                {
                    if (type_size > 1)
                    {
                        byte_swap_memory(&node->data, 1, -type_size);
                    }
                    byte_swap_memory(&node->data, 1, _4byte);
                }
            }
        }
    }

    cache_file_builder_stream_tag_block_default(tag_index, block, context, out_virtual_base_address);

    if (allocator->byte_swap_destination())
    {
        for (long node_index = 0; node_index < block->count; node_index++)
        {
            hs_syntax_node const * syntax_node = static_cast<hs_syntax_node const *>(tag_block_get_element_with_size(block, node_index, sizeof(hs_syntax_node)));
            hs_syntax_node * node = const_cast<hs_syntax_node *>(syntax_node);

            if (hs_type_valid(syntax_node->type) && TEST_BIT(syntax_node->flags, _hs_syntax_node_primitive_bit) && !TEST_BIT(syntax_node->flags, _hs_syntax_node_variable_bit))
            {
                long type_size = hs_type_sizes[syntax_node->constant_type];
                long const long_size = sizeof(node->data.long_value);

                if (type_size != 0 && type_size != long_size)
                {
                    byte_swap_memory(&node->data, 1, _4byte);
                    if (type_size > 1)
                    {
                        byte_swap_memory(&node->data, 1, -type_size);
                    }
                }

                if (node->type == _hs_type_string)
                {
                    node->data.string_value = string_base_address + node->source_offset;
                }
            }
        }
    }
}

/* ---------- private code */
