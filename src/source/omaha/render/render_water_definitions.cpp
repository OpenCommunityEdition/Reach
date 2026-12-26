/* ---------- headers */

#include "omaha\render\render_water_definitions.h"

#include "omaha\tag_files\tag_field_locator.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_group_series.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

#define __RENDER_WATER_DEFINITIONS_FILE__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\render\\render_water_definitions.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static char const * ripple_behavior_flags_strings[] =
{
    "ripple drifted by flow",
    "amplitude changed by pendulum function",
    "display flash foam",
    "foam size defined in game unit",
};

static s_string_list_definition ripple_behavior_flags =
{
    "ripple_behavior_flags",
    NUMBEROF(ripple_behavior_flags_strings),
    ripple_behavior_flags_strings,
    NULL,
    NULL,
    { __RENDER_WATER_DEFINITIONS_FILE__, 13 },
};

static char const * transition_function_strings[] =
{
    "linear",
    "early",
    "very early",
    "late",
    "very late",
    "cosine",
    "one",
    "zero",
};

static s_string_list_definition transition_function_enum =
{
    "transition_function_enum",
    NUMBEROF(transition_function_strings),
    transition_function_strings,
    NULL,
    NULL,
    { __RENDER_WATER_DEFINITIONS_FILE__, 21 },
};

static s_tag_field render_water_ripple_fields[] =
{
    { _field_explanation, "TYPE FLAGS", "", NULL },
    { _field_long_flags, "flags", &ripple_behavior_flags, NULL },
    { _field_explanation, "INITIAL SETTINGS", "", NULL },
    { _field_real, "initial radius{radius}", NULL, NULL },
    { _field_real, "initial amplitude{amplitude}", NULL, NULL },
    { _field_real, "spread speed", NULL, NULL },
    { _field_real, "speed bias", NULL, NULL },
    { _field_real, "position random range", NULL, NULL },
    { _field_real, "max visibility distance", NULL, NULL },
    { _field_explanation, "LIFE SETTINGS", "what happens during the ripple life. damping should be always larger than 0.", NULL },
    { _field_real, "duration max", NULL, NULL },
    { _field_real, "duration min", NULL, NULL },
    { _field_real, "rise period ratio", NULL, NULL },
    { _field_enum, "rise function", &transition_function_enum, NULL },
    { _field_enum, "descend function", &transition_function_enum, NULL },
    { _field_explanation, "PENDULUM SETTINGS", "Only valid in case of the predulum flag has been checked.", NULL },
    { _field_real, "phase revolution speed", NULL, NULL },
    { _field_real, "phase repeat along radius", NULL, NULL },
    { _field_explanation, "SHAPE TRANSITION", "interpolate between shapes in ripple pattern array", NULL },
    { _field_real, "pattern start idx", NULL, NULL },
    { _field_real, "pattern end idx", NULL, NULL },
    { _field_enum, "pattern transition", &transition_function_enum, NULL },
    { _field_pad, "SexyPadding1", (void const *)2, NULL },
    { _field_explanation, "FOAM", "quick flashed foam", NULL },
    { _field_real, "foam out radius", NULL, NULL },
    { _field_real, "foam fade distance", NULL, NULL },
    { _field_real, "foam duration", NULL, NULL },
    { _field_enum, "foam fade function", &transition_function_enum, NULL },
    { _field_pad, "SexyPadding2", (void const *)2, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_legacy_vtable const render_water_ripple_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const render_water_ripple_struct_definition_manual_fixup = {};

static c_legacy_tag_struct_vtable_shim render_water_ripple_struct_definition_vtable_shim(
    &render_water_ripple_struct_definition_legacy_vtable,
    &render_water_ripple_struct_definition_manual_fixup);

static s_tag_struct_definition render_water_ripple_struct_definition =
{
    "render_water_ripple_struct_definition",
    "render_water_ripple_struct_definition",
    __RENDER_WATER_DEFINITIONS_FILE__,
    34,
    { 0xcb60d088, 0x882e4775, 0x883c8c94, 0x8ce7cd58 },
    render_water_ripple_fields,
    sizeof(s_render_water_ripple_definition),
    "sizeof(struct s_render_water_ripple_definition)",
    0,
    0xffffffff,
    -1,
    NULL,
    0,
    NULL,
    0,
    NULL,
    false,
    &render_water_ripple_struct_definition_vtable_shim,
};

s_tag_block_definition render_water_ripple_block =
{
    "render_water_ripple_block",
    "render_water_ripple_block",
    1,
    "1",
    &render_water_ripple_struct_definition,
};

s_tag_group_legacy_vtable legacy_render_water_ripple_vtable = {};
s_tag_group_stream_definition legacy_render_water_ripple_stream_definition = {};
s_tag_group_sync_definition legacy_render_water_ripple_xsync_declaration = {};

c_legacy_tag_group_vtable_shim legacy_render_water_ripple_vtable_shim(
    &legacy_render_water_ripple_vtable,
    &legacy_render_water_ripple_stream_definition,
    &legacy_render_water_ripple_xsync_declaration);

s_tag_group render_water_ripple_group =
{
    "render_water_ripple",
    2,
    RENDER_WATER_RIPPLE_TAG,
    0xffffffff,
    0,
    false,
    &legacy_render_water_ripple_vtable_shim,
    &render_water_ripple_block,
};

/* ---------- public code */

/* ---------- private code */
