#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\units\\giant_definitions.cpp"

/* ---------- headers */

#include "omaha\units\giant_definitions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_tag_group_legacy_vtable legacy_giant_vtable =
{
    post_process_giant_tag,
    NULL,
    NULL,
    NULL,
};
s_tag_group_stream_definition legacy_giant_stream_definition;
s_tag_group_sync_definition legacy_giant_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_giant_vtable_shim(&legacy_giant_vtable, &legacy_giant_stream_definition, &legacy_giant_xsync_declaration);

static s_tag_struct_legacy_vtable giant_buckle_parameters_block_struct_definition_legacy_vtable =
{
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    format_buckling_settings,
    NULL,
};
static s_tag_struct_manual_fixup_definition const giant_buckle_parameters_block_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim giant_buckle_parameters_block_struct_definition_vtable_shim(&giant_buckle_parameters_block_struct_definition_legacy_vtable, &giant_buckle_parameters_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const giant_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const giant_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim giant_struct_definition_vtable_shim(&giant_struct_definition_legacy_vtable, &giant_struct_definition_manual_fixup);

/* ---------- public code */

bool post_process_giant_tag(long tag_index, bool for_editor)
{
    giant_definition * definition = static_cast<giant_definition *>(tag_get(k_giant_definition_tag, tag_index));
    assert_tag_debug_untracked_jul_11_2011(105, definition);

    definition->accel_time = MAX(definition->accel_time, 0.0f);
    definition->decel_time = MAX(definition->decel_time, 0.0f);
    definition->minimum_accel = MAX(definition->minimum_accel, 0.05f);
    definition->maximum_accel = MAX(definition->maximum_accel, 0.05f);
    definition->elevation_change_rate = MAX(definition->elevation_change_rate, 0.0f);

    tag_block_resize(&definition->buckle_settings, k_giant_buckle_total_types);

    for (long index = 0; index < k_giant_buckle_total_types; index++)
    {
        giant_buckle_parameters * buckle_parameters = static_cast<giant_buckle_parameters *>(tag_block_get_element(&definition->buckle_settings, index));
        post_process_giant_buckling_parameters(buckle_parameters);
    }

    return true;
}

bool post_process_giant_buckling_parameters(giant_buckle_parameters * buckle_parameters)
{
    assert_tag_debug_untracked_jul_11_2011(83, buckle_parameters);

    buckle_parameters->buckle_lower_time = MAX(buckle_parameters->buckle_lower_time, 0.0f);
    buckle_parameters->buckle_gravity_scale = MAX(buckle_parameters->buckle_gravity_scale, 0.0f);

    for (short index = 0; index < k_giant_buckle_difficulty_count; index++)
    {
        buckle_parameters->buckle_pause_time[index] = MAX(buckle_parameters->buckle_pause_time[index], 0.0f);
    }

    buckle_parameters->facing_scan_distance = MAX(buckle_parameters->facing_scan_distance, 0.0f);
    buckle_parameters->side_scan_distance = MAX(buckle_parameters->side_scan_distance, 0.0f);
    buckle_parameters->forward_scan_step = PIN(buckle_parameters->forward_scan_step, 1, k_giant_buckle_scan_step_max);
    buckle_parameters->side_scan_step = PIN(buckle_parameters->side_scan_step, 1, k_giant_buckle_scan_step_max);

    return true;
}

char * format_buckling_settings(long tag_index, __int64 unused, s_tag_block * block, long element_index, char * buffer, long buffer_size)
{
    switch (element_index)
    {
    case _giant_buckle_type_damage:
        csnzprintf(buffer, buffer_size, "%i: damage buckle", element_index);
        break;
    case _giant_buckle_type_crouch:
        csnzprintf(buffer, buffer_size, "%i: crouch buckle", element_index);
        break;
    case _giant_buckle_type_death:
        csnzprintf(buffer, buffer_size, "%i: death buckle", element_index);
        break;
    default:
        csnzprintf(buffer, buffer_size, "%i: unused", element_index);
        break;
    }

    return buffer;
}

/* ---------- private code */
