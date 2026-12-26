#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\structures\\detail_object_definitions.cpp"

#include "omaha\structures\detail_object_definitions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\bitmaps\bitmap_group.h"
#include "omaha\scenario\scenario.h"
#include "omaha\structures\instanced_geometry_definitions.h"
#include "omaha\tag_files\tag_group_definitions.h"

static s_tag_struct_legacy_vtable detail_object_type_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition detail_object_type_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim detail_object_type_block_struct_definition_vtable_shim(&detail_object_type_block_struct_definition_legacy_vtable, &detail_object_type_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable detail_object_collection_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition detail_object_collection_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim detail_object_collection_struct_definition_vtable_shim(&detail_object_collection_struct_definition_legacy_vtable, &detail_object_collection_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_detail_object_collection_vtable =
{
    postprocess_detail_object_collection,
    NULL,
    NULL,
    NULL
};
s_tag_group_stream_definition legacy_detail_object_collection_stream_definition;
s_tag_group_sync_definition legacy_detail_object_collection_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_detail_object_collection_vtable_shim(&legacy_detail_object_collection_vtable, &legacy_detail_object_collection_stream_definition, &legacy_detail_object_collection_xsync_declaration);

static s_tag_struct_legacy_vtable global_detail_object_cells_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition global_detail_object_cells_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim global_detail_object_cells_block_struct_definition_vtable_shim(&global_detail_object_cells_block_struct_definition_legacy_vtable, &global_detail_object_cells_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable global_detail_object_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition global_detail_object_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim global_detail_object_block_struct_definition_vtable_shim(&global_detail_object_block_struct_definition_legacy_vtable, &global_detail_object_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable global_detail_object_counts_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition global_detail_object_counts_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim global_detail_object_counts_block_struct_definition_vtable_shim(&global_detail_object_counts_block_struct_definition_legacy_vtable, &global_detail_object_counts_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable global_z_reference_vector_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition global_z_reference_vector_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim global_z_reference_vector_block_struct_definition_vtable_shim(&global_z_reference_vector_block_struct_definition_legacy_vtable, &global_z_reference_vector_block_struct_definition_manual_fixup);

void postprocess_detail_objects(scenario * scenario_definition, structure_detail_object_data * data)
{
    short cell_index;
    if (data->z_reference_vectors.count)
    {
        short layer_index;
        detail_object_collection_definition * collections[MAXIMUM_DETAIL_OBJECT_LAYERS_PER_STRUCTURE] = { NULL };
        for (layer_index = 0; layer_index < scenario_definition->detail_object_collection_palette.count; ++layer_index)
        {
            long collection_index = static_cast<scenario_detail_object_collection_palette_entry *>(tag_block_get_element_with_size(
                &scenario_definition->detail_object_collection_palette, layer_index, sizeof(scenario_detail_object_collection_palette_entry)))->collection.index;
            if (layer_index >= MAXIMUM_DETAIL_OBJECT_LAYERS_PER_STRUCTURE)
            {
                if (!assert_handle("layer_index<MAXIMUM_DETAIL_OBJECT_LAYERS_PER_STRUCTURE", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 29))
                {
                    if (assert_is_debugger_present())
                        __debugbreak();
                    else
                        assert_halt();
                }
            }
            collections[layer_index] = collection_index == NONE ? NULL :
                static_cast<detail_object_collection_definition *>(tag_get(DETAIL_OBJECT_COLLECTION_TAG, collection_index));
        }
        for (cell_index = 0; cell_index < data->cells.count; ++cell_index)
        {
            detail_object_cell * cell = static_cast<detail_object_cell *>(tag_block_get_element_with_size(&data->cells, cell_index, sizeof(detail_object_cell)));
            short vector_index = 0;
            for (layer_index = 0; layer_index < scenario_definition->detail_object_collection_palette.count; ++layer_index)
            {
                if ((cell->valid_layers & (1UL << layer_index)) && collections[layer_index])
                {
                    detail_object_z_reference_vector * vector = static_cast<detail_object_z_reference_vector *>(tag_block_get_element_with_size(
                        &data->z_reference_vectors, cell->first_z_reference_vector_index + vector_index, sizeof(detail_object_z_reference_vector)));
                    vector->offset += collections[layer_index]->global_z_offset / 8.0f;
                    ++vector_index;
                }
            }
        }
    }
}

bool postprocess_detail_object_collection(long tag_index, bool for_editor)
{
    bool success = true;
    if (!for_editor)
    {
        detail_object_collection_definition * collection = static_cast<detail_object_collection_definition *>(tag_get(DETAIL_OBJECT_COLLECTION_TAG, tag_index));
        if (collection->sprite_plate.index != NONE)
        {
            char const * error_string;
            short type_index;
            {
                bitmap_group * sprite_plate = static_cast<bitmap_group *>(tag_get(BITMAP_GROUP_TAG, collection->sprite_plate.index));
                error_string = NULL;
                for (type_index = 0; type_index < collection->types.count; ++type_index)
                {
                    detail_object_type_definition * type = static_cast<detail_object_type_definition *>(tag_block_get_element_with_size(
                        &collection->types, type_index, sizeof(detail_object_type_definition)));
                    success = success && postprocess_detail_object_type(sprite_plate, type, &error_string);
                    if (!success && error_string)
                    {
                        generate_event(_event_warning, "detail_object_type %s: %s", type->name, error_string);
                    }
                }
            }
        }
        else
        {
            generate_event(_event_warning, "bitmap '%s' does not exist", collection->sprite_plate.name);
            success = false;
        }
        if (!success)
        {
            generate_event(_event_warning, "error loading detail_object_collection '%s'", tag_get_name(tag_index));
        }
    }
    return success;
}

bool postprocess_detail_object_type(bitmap_group * bitmap, detail_object_type_definition * type, char const ** error_string)
{
    bool success = true;
    *error_string = NULL;
    if (type->sequence_index < 0 || type->sequence_index >= bitmap->sequences.count)
    {
        success = false;
        *error_string = "type does not reference a valid sequence";
    }
    else
    {
        bitmap_group_sequence * sequence = static_cast<bitmap_group_sequence *>(tag_block_get_element_with_size(
            &bitmap->sequences, type->sequence_index, sizeof(bitmap_group_sequence)));
        type->first_sprite_index = 0;
        for (short sequence_index = 0; sequence_index < type->sequence_index; ++sequence_index)
        {
            type->first_sprite_index += static_cast<bitmap_group_sequence *>(tag_block_get_element_with_size(
                &bitmap->sequences, sequence_index, sizeof(bitmap_group_sequence)))->sprites.count;
        }
        type->sprite_count = static_cast<unsigned char>(sequence->sprites.count);
    }
    return success;
}
