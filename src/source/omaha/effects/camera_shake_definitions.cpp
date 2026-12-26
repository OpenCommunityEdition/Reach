/* ---------- headers */

#include "omaha\effects\camera_shake_definitions.h"
#include "omaha\math\function_definitions.h"
#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable const camera_impulse_struct_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const camera_impulse_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim camera_impulse_struct_vtable_shim(
    &camera_impulse_struct_legacy_vtable,
    &camera_impulse_struct_manual_fixup);

static s_tag_struct_legacy_vtable const global_camera_impulse_block_struct_definition_legacy_vtable =
{
    NULL,
    NULL,
    camera_impulse_globals_on_new_proc,
    NULL,
    NULL,
    NULL,
    NULL
};
static s_tag_struct_manual_fixup_definition const global_camera_impulse_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim global_camera_impulse_block_struct_definition_vtable_shim(
    &global_camera_impulse_block_struct_definition_legacy_vtable,
    &global_camera_impulse_block_struct_definition_manual_fixup);

c_tag_struct_vtable<c_camera_shake_struct_vtable> camera_shake_struct_struct_vtable;

static s_tag_struct_legacy_vtable const camera_shake_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const camera_shake_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim camera_shake_struct_definition_vtable_shim(
    &camera_shake_struct_definition_legacy_vtable,
    &camera_shake_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_camera_shake_vtable;
s_tag_group_stream_definition legacy_camera_shake_stream_definition;
s_tag_group_sync_definition legacy_camera_shake_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_camera_shake_vtable_shim(
    &legacy_camera_shake_vtable,
    &legacy_camera_shake_stream_definition,
    &legacy_camera_shake_xsync_declaration);

/* ---------- public code */

bool camera_impulse_globals_on_new_proc(void *address)
{
    c_function_definition *function = static_cast<c_function_definition *>(address);
    c_function_definition_editor editor(function);
    editor.set_color_graph_type(c_function_definition::_color_graph_type_scalar);
    editor.set_function_type(c_function_definition::_function_type_constant);
    editor.calc_default_values();
    editor.set_clamp_range_min(1.0f);
    editor.set_clamp_range_max(1.0f);
    return true;
}

bool c_camera_shake_struct_vtable::postprocess_proc(long tag_index, void *address, bool new_tag)
{
    if (!new_tag)
    {
        s_camera_shake *camera_shake = static_cast<s_camera_shake *>(address);
        if (realcmp(camera_shake->wobble_function_period, 0.0f))
        {
            camera_shake->wobble_function_period = 1.0f;
        }
    }
    return true;
}

/* ---------- private code */
