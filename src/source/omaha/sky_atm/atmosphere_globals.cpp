/* ---------- headers */

#include "omaha\sky_atm\atmosphere_globals.h"
#include "omaha\cseries\cseries.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- globals */

static s_tag_struct_legacy_vtable const underwater_setting_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const underwater_setting_block_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim underwater_setting_block_struct_definition_vtable_shim(
    &underwater_setting_block_struct_definition_legacy_vtable,
    &underwater_setting_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable atmosphere_globals_struct_definition_legacy_vtable =
{
    NULL,
    NULL,
    s_atmosphere_globals::on_new,
    NULL,
    NULL,
    NULL,
    NULL,
};
static s_tag_struct_manual_fixup_definition const atmosphere_globals_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim atmosphere_globals_struct_definition_vtable_shim(
    &atmosphere_globals_struct_definition_legacy_vtable,
    &atmosphere_globals_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_atmosphere_globals_vtable =
{
    s_atmosphere_globals::postprocess,
    NULL,
    NULL,
    NULL,
};
s_tag_group_stream_definition legacy_atmosphere_globals_stream_definition;
s_tag_group_sync_definition legacy_atmosphere_globals_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_atmosphere_globals_vtable_shim(
    &legacy_atmosphere_globals_vtable,
    &legacy_atmosphere_globals_stream_definition,
    &legacy_atmosphere_globals_xsync_declaration);

/* ---------- public code */

s_atmosphere_globals const * s_atmosphere_globals::get(void)
{
    s_atmosphere_globals const * globals = NULL;
    scenario const * scenario = global_scenario_get();
    if (scenario->atmosphere_globals.index != NONE)
    {
        globals = get(scenario->atmosphere_globals.index);
    }
    return globals;
}

s_atmosphere_globals const * s_atmosphere_globals::get(long tag_index)
{
    return static_cast<s_atmosphere_globals const *>(tag_get('atgf', tag_index));
}

bool s_atmosphere_globals::postprocess(long tag_index, bool for_editor)
{
    s_atmosphere_globals * atmosphere = get_modifiable(tag_index);
    bool valid = true;
    if (!for_editor)
    {
        atmosphere->transparent_sort_layer = 0;
    }
    return valid;
}

bool s_atmosphere_globals::on_new(void * element)
{
    s_atmosphere_globals * definition = static_cast<s_atmosphere_globals *>(element);
    definition->transparent_sort_distance = 100.0f;
    return true;
}
