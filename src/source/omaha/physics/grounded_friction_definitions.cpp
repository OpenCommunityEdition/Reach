/* ---------- headers */

#include "omaha\physics\grounded_friction_definitions.h"
#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- prototypes */

bool grounded_friction_postprocess(c_tag_index tag_index, bool for_editor);

/* ---------- globals */

static s_tag_struct_legacy_vtable const grounded_friction_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const grounded_friction_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim grounded_friction_struct_definition_vtable_shim(
    &grounded_friction_struct_definition_legacy_vtable,
    &grounded_friction_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_grounded_friction_vtable =
{
    reinterpret_cast<bool (*)(long, bool)>(grounded_friction_postprocess),
};
s_tag_group_stream_definition legacy_grounded_friction_stream_definition;
s_tag_group_sync_definition legacy_grounded_friction_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_grounded_friction_vtable_shim(
    &legacy_grounded_friction_vtable,
    &legacy_grounded_friction_stream_definition,
    &legacy_grounded_friction_xsync_declaration);

/* ---------- public code */

bool grounded_friction_postprocess(c_tag_index tag_index, bool for_editor)
{
    s_grounded_friction_definition * definition = static_cast<s_grounded_friction_definition *>(tag_get('grfr', tag_index));
    if (realcmp(definition->rolling_axis_ratio, 0.0f))
    {
        float default_rolling_axis_ratio = 2.0f;
        definition->rolling_axis_ratio = default_rolling_axis_ratio;
    }
    return true;
}
