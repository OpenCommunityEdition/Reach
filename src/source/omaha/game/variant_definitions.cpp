#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\variant_definitions.cpp"

/* ---------- headers */

#include "omaha\game\variant_definitions.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\memory\bitstream.h"
#include "omaha\scenario\scenario.h"
#include "omaha\scenario\scenario_map_variant.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- globals */

static s_tag_struct_legacy_vtable const single_variant_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const single_variant_block_struct_definition_fixup = {};
static c_legacy_tag_struct_vtable_shim single_variant_block_struct_definition_vtable_shim(
    &single_variant_block_struct_definition_vtable, &single_variant_block_struct_definition_fixup);

static s_tag_struct_legacy_vtable const variant_globals_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const variant_globals_struct_definition_fixup = {};
static c_legacy_tag_struct_vtable_shim variant_globals_struct_definition_vtable_shim(
    &variant_globals_struct_definition_vtable, &variant_globals_struct_definition_fixup);

s_tag_group_legacy_vtable legacy_variant_globals_vtable;
s_tag_group_stream_definition legacy_variant_globals_stream_definition;
s_tag_group_sync_definition legacy_variant_globals_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_variant_globals_vtable_shim(
    &legacy_variant_globals_vtable, &legacy_variant_globals_stream_definition, &legacy_variant_globals_xsync_declaration);

/* ---------- public code */

bool s_single_variant_definition::get_metadata(c_content_item_metadata * out_metadata) const
{
    bool valid = false;
    c_bitstream bitstream(static_cast<unsigned char *>(metadata.address), metadata.size);
    assert_tag_debug_untracked_jul_11_2011(78, out_metadata);

    bitstream.begin_reading();
    content_item_metadata_decode(&bitstream, out_metadata);
    bitstream.finish_reading();

    assert_tag_debug_untracked_jul_11_2011(84, !bitstream.error_occurred());
    valid = content_item_metadata_valid(out_metadata);
    return valid;
}

s_variant_globals_definition const * variant_globals_try_and_get(void)
{
    s_variant_globals_definition const * variant_globals = NULL;
    scenario const * scenario = global_scenario_try_and_get();
    if (scenario)
    {
        // The vtgl reference at 0x85C follows the currently declared scenario fields.
        variant_globals = reinterpret_cast<s_tag_reference const *>(reinterpret_cast<unsigned char const *>(scenario) + 0x85C)->index != NONE
            ? static_cast<s_variant_globals_definition const *>(tag_get('vtgl',
                reinterpret_cast<s_tag_reference const *>(reinterpret_cast<unsigned char const *>(scenario) + 0x85C)->index))
            : NULL;
    }
    return variant_globals;
}

bool variant_definition_decode_map_variant(s_single_variant_definition const * map_variant_definition, c_map_variant * out_map_variant)
{
    assert_tag_debug_untracked_jul_11_2011(109, map_variant_definition);
    assert_tag_debug_untracked_jul_11_2011(110, out_map_variant);

    c_bitstream bitstream(static_cast<unsigned char *>(tag_data_get_pointer(&map_variant_definition->full_data, 0, 0)),
        map_variant_definition->full_data.size);
    bitstream.begin_reading();
    out_map_variant->decode(&bitstream);
    bitstream.finish_reading();
    return !bitstream.error_occurred();
}

bool variant_definition_decode_custom_game_variant(s_single_variant_definition const * game_variant_definition, c_game_variant * out_game_variant)
{
    assert_tag_debug_untracked_jul_11_2011(127, game_variant_definition);
    assert_tag_debug_untracked_jul_11_2011(128, out_game_variant);

    c_bitstream bitstream(static_cast<unsigned char *>(tag_data_get_pointer(&game_variant_definition->full_data, 0, 0)),
        game_variant_definition->full_data.size);
    out_game_variant->set_game_engine_index(_game_engine_type_custom);
    c_game_engine_custom_variant * custom_variant = out_game_variant->get_custom_variant_writeable();
    custom_variant->initialize();
    bitstream.begin_reading();
    custom_variant->decode(&bitstream);
    bitstream.finish_reading();
    custom_variant->validate();
    return !bitstream.error_occurred();
}

