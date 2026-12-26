/* ---------- headers */

#include "omaha\effects\particle_emitter_custom_shapes.h"

#include "core\corelib\cseries\cseries_string.h"
#include "omaha\tag_files\tag_field_locator.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_group_series.h"

/* ---------- constants */

#define __PARTICLE_EMITTER_CUSTOM_SHAPES_FILE__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\effects\\particle_emitter_custom_shapes.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_tag_reference_definition particle_emitter_custom_shape_reference = { 0, PARTICLE_EMITTER_CUSTOM_POINTS_TAG, NULL };
s_tag_reference_definition particle_model_reference = { 0, 'pmdf', NULL };

static s_tag_field particle_emitter_custom_point_fields[] =
{
    { _field_short_integer, "position_x", NULL, NULL },
    { _field_short_integer, "position_y", NULL, NULL },
    { _field_short_integer, "position_z", NULL, NULL },
    { _field_char_integer, "normal_x", NULL, NULL },
    { _field_char_integer, "normal_y", NULL, NULL },
    { _field_char_integer, "normal_z", NULL, NULL },
    { _field_char_integer, "correlation", NULL, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_legacy_vtable const particle_emitter_custom_point_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const particle_emitter_custom_point_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim particle_emitter_custom_point_block_struct_definition_vtable_shim(
    &particle_emitter_custom_point_block_struct_definition_legacy_vtable,
    &particle_emitter_custom_point_block_struct_definition_manual_fixup);

static s_tag_struct_definition particle_emitter_custom_point_block_struct_definition =
{
    "particle_emitter_custom_point_block",
    "particle_emitter_custom_point_block",
    __PARTICLE_EMITTER_CUSTOM_SHAPES_FILE__,
    35,
    { 0x705d9ddc, 0x15864bbc, 0x898a1244, 0x8425bcae },
    particle_emitter_custom_point_fields,
    sizeof(s_particle_emitter_custom_points::s_point),
    "sizeof(s_particle_emitter_custom_points::s_point)",
    0,
    0xffffffff,
    -1,
    NULL,
    0,
    NULL,
    0,
    NULL,
    false,
    &particle_emitter_custom_point_block_struct_definition_vtable_shim,
};

static s_tag_block_definition particle_emitter_custom_point_block =
{
    "particle_emitter_custom_point_block",
    "particle_emitter_custom_point_block",
    s_particle_emitter_custom_points::k_maximum_points,
    "s_particle_emitter_custom_points::k_maximum_points",
    &particle_emitter_custom_point_block_struct_definition,
};

s_custom_tool_command_definition particle_emitter_custom_points_import_definition =
{
    "import particle emitter custom points",
    particle_emitter_custom_points_import_callback,
    NULL,
};

static s_tag_field particle_emitter_custom_points_fields[] =
{
    { _field_custom, "import", &particle_emitter_custom_points_import_definition, (void const *)'ctcd' },
    { _field_explanation, "PARTICLE POINTS", "Explanation goes here.\nWoo....\n", NULL },
    { _field_tag_reference, "source reference!", &particle_model_reference, NULL },
    { _field_real_vector_3d, "compression scale", NULL, NULL },
    { _field_real_vector_3d, "compression offset", NULL, NULL },
    { _field_block, "points", &particle_emitter_custom_point_block, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_legacy_vtable const particle_emitter_custom_points_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const particle_emitter_custom_points_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim particle_emitter_custom_points_struct_definition_vtable_shim(
    &particle_emitter_custom_points_struct_definition_legacy_vtable,
    &particle_emitter_custom_points_struct_definition_manual_fixup);

static s_tag_struct_definition particle_emitter_custom_points_struct_definition =
{
    "particle_emitter_custom_points_struct_definition",
    "particle_emitter_custom_points_struct_definition",
    __PARTICLE_EMITTER_CUSTOM_SHAPES_FILE__,
    101,
    { 0xb96e0d8b, 0xd98049cd, 0xb32eb972, 0x2fbdcddb },
    particle_emitter_custom_points_fields,
    sizeof(s_particle_emitter_custom_points),
    "sizeof(s_particle_emitter_custom_points)",
    0,
    0xffffffff,
    -1,
    NULL,
    0,
    NULL,
    0,
    NULL,
    false,
    &particle_emitter_custom_points_struct_definition_vtable_shim,
};

s_tag_block_definition particle_emitter_custom_points_block =
{
    "particle_emitter_custom_points_block",
    "particle_emitter_custom_points_block",
    1,
    "1",
    &particle_emitter_custom_points_struct_definition,
};

s_tag_group_legacy_vtable legacy_particle_emitter_custom_points_vtable = {};
s_tag_group_stream_definition legacy_particle_emitter_custom_points_stream_definition = {};
s_tag_group_sync_definition legacy_particle_emitter_custom_points_xsync_declaration = {};

c_legacy_tag_group_vtable_shim legacy_particle_emitter_custom_points_vtable_shim(
    &legacy_particle_emitter_custom_points_vtable,
    &legacy_particle_emitter_custom_points_stream_definition,
    &legacy_particle_emitter_custom_points_xsync_declaration);

s_tag_group particle_emitter_custom_points_group =
{
    "particle_emitter_custom_points",
    2,
    PARTICLE_EMITTER_CUSTOM_POINTS_TAG,
    0xffffffff,
    1,
    false,
    &legacy_particle_emitter_custom_points_vtable_shim,
    &particle_emitter_custom_points_block,
};

/* ---------- public code */

void particle_emitter_custom_points_import_callback(long tag_index, long argument_index, char * buffer, long buffer_size)
{
    switch (argument_index)
    {
    case 0:
        csnzprintf(buffer, buffer_size, "%s", tag_get_name(tag_index));
        break;

    default:
        s_particle_emitter_custom_points * custom_points = s_particle_emitter_custom_points::get(tag_index);
        if (!custom_points->source_reference.name)
            csnzprintf(buffer, buffer_size, "");
        else
            csnzprintf(buffer, buffer_size, "%s", custom_points->source_reference.name);
        break;
    }
}

/* ---------- private code */
