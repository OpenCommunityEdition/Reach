/* ---------- headers */

#include "omaha\game\megalogamengine\megalogamengine_string_id_table.h"

#include "omaha\cseries\cseries.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\multiplayer_definitions.h"
#include "omaha\memory\array.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- globals */

static s_tag_struct_legacy_vtable const megalo_string_id_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const megalo_string_id_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim megalo_string_id_block_struct_definition_vtable_shim(
    &megalo_string_id_block_struct_definition_vtable,
    &megalo_string_id_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const megalo_string_id_table_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const megalo_string_id_table_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim megalo_string_id_table_struct_definition_vtable_shim(
    &megalo_string_id_table_struct_definition_vtable,
    &megalo_string_id_table_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_megalo_string_id_table_vtable = {};
s_tag_group_stream_definition legacy_megalo_string_id_table_stream_definition = {};
s_tag_group_sync_definition legacy_megalo_string_id_table_xsync_declaration = {};
c_legacy_tag_group_vtable_shim legacy_megalo_string_id_table_vtable_shim(
    &legacy_megalo_string_id_table_vtable,
    &legacy_megalo_string_id_table_stream_definition,
    &legacy_megalo_string_id_table_xsync_declaration);

/* ---------- public code */

long megalo_string_id_table_get_count(void)
{
    s_megalo_string_id_table_definition const * string_id_table = try_and_get_global_megalo_string_id_table();
    long count = 0;
    if (string_id_table)
        count = string_id_table->string_ids.count;

    return count;
}

long megalo_string_id_table_get_string_id(long string_id_table_index)
{
    s_megalo_string_id_table_definition const * table_definition = try_and_get_global_megalo_string_id_table();
    long value = NONE;
    if (table_definition && string_id_table_index >= 0 && string_id_table_index < table_definition->string_ids.count)
        value = *static_cast<long const *>(tag_block_get_element_with_size(&table_definition->string_ids, string_id_table_index, sizeof(long)));

    return value;
}

s_megalo_string_id_table_definition const * try_and_get_global_megalo_string_id_table(void)
{
    s_game_globals const * globals = static_cast<s_game_globals const *>(tag_get('matg', global_scenario_game_globals_index_get()));
    s_multiplayer_globals_definition const * multiplayer_globals = globals->multiplayer_globals.index != NONE
        ? static_cast<s_multiplayer_globals_definition const *>(tag_get('mulg', globals->multiplayer_globals.index))
        : NULL;
    s_multiplayer_runtime_globals_definition const * runtime = multiplayer_globals_try_and_get_runtime_data(multiplayer_globals);
    long table_index = runtime ? runtime->megalo_string_id_table.index : NONE;

    return table_index == NONE
        ? NULL
        : static_cast<s_megalo_string_id_table_definition const *>(tag_get('msit', table_index));
}

void megalo_string_id_table_add_to_list(array_template<long> * list)
{
    s_megalo_string_id_table_definition const * string_id_table = try_and_get_global_megalo_string_id_table();
    if (string_id_table)
        list->append(static_cast<long const *>(string_id_table->string_ids.address), string_id_table->string_ids.count);
}
