/* ---------- headers */

#include "omaha\objects\cheap_light_definitions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "core\corelib\cseries\cseries_macros.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_tag_group_legacy_vtable legacy_cheap_light_vtable =
{
    cheap_light_postprocess,
    NULL,
    NULL,
    NULL,
};
s_tag_group_stream_definition legacy_cheap_light_stream_definition;
s_tag_group_sync_definition legacy_cheap_light_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_cheap_light_vtable_shim(&legacy_cheap_light_vtable, &legacy_cheap_light_stream_definition, &legacy_cheap_light_xsync_declaration);

static s_tag_struct_legacy_vtable cheap_light_struct_definition_legacy_vtable =
{
    NULL,
    NULL,
    new_cheap_light_tag_proc,
    NULL,
    NULL,
    NULL,
    NULL,
};
static s_tag_struct_manual_fixup_definition const cheap_light_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim cheap_light_struct_definition_vtable_shim(&cheap_light_struct_definition_legacy_vtable, &cheap_light_struct_definition_manual_fixup);

/* ---------- public code */

bool new_cheap_light_tag_proc(void * tag)
{
    s_cheap_light_definition * definition = static_cast<s_cheap_light_definition *>(tag);
    c_function_definition_editor color(&definition->color.mapping);
    c_function_definition_editor intensity(&definition->intensity.mapping);
    c_function_definition_editor radius_editor(&definition->radius.mapping);

    color.set_color_graph_type(c_function_definition::_color_graph_one_color);
    color.set_function_type(c_function_definition::_function_type_constant);
    color.calc_default_values();
    color.set_color(0, 0x00000000);
    color.set_color(1, 0x0000FF00);
    color.set_color(2, 0x00FF0000);
    color.set_color(3, 0xFFFFFFFF);

    intensity.set_color_graph_type(c_function_definition::_color_graph_type_scalar);
    intensity.set_function_type(c_function_definition::_function_type_constant);
    intensity.calc_default_values();
    intensity.set_clamp_range_min(0.0f);
    intensity.set_clamp_range_max(50.0f);
    intensity.set_constant(0, 1.0f);

    radius_editor.set_color_graph_type(c_function_definition::_color_graph_type_scalar);
    radius_editor.set_function_type(c_function_definition::_function_type_constant);
    radius_editor.calc_default_values();
    radius_editor.set_clamp_range_min(0.0f);
    radius_editor.set_clamp_range_max(10.0f);
    radius_editor.set_constant(0, 0.25f);

    return true;
}

bool cheap_light_postprocess(long tag_index, bool for_editor)
{
    s_cheap_light_definition * definition = static_cast<s_cheap_light_definition *>(tag_get(k_cheap_light_definition_tag, tag_index));
    definition->falloff = PIN(definition->falloff, 0.0f, 1.0f);
    return true;
}

/* ---------- private code */
