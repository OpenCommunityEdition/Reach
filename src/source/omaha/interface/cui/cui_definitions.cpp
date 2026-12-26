#include "omaha/interface/cui/cui_definitions.h"
#include "omaha/interface/cui/cui_tag_utilities.h"
#include "omaha/interface/cui/cui_binding_sequence.h"
#include "omaha/interface/cui/cui_render_view.h"
#include "omaha/interface/cui/animation/cui_property_animation.h"
#include "core/corelib/cseries/cseries_events.h"
#include "omaha/cseries/cseries.h"
#include "omaha/tag_files/tag_group_definitions.h"
#include "omaha/tag_files/tag_field_locator.h"
#include "omaha/tag_files/tag_groups.h"
#include "omaha/tag_files/string_ids.h"
#include "foundation/baselib/datatypes/static_string.h"

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_definitions.cpp"

long s_overlay_camera_definition_comparator::operator()(long key, t_element_type const * element) const
{
    return key - element->resolution_name;
}

bool s_overlay_camera_definition_comparator::operator()(t_element_type const * a, t_element_type const * b) const
{
    return a->resolution_name < b->resolution_name;
}

long s_property_binding_definition_comparator::operator()(s_key const & key, t_element_type const * element) const
{
    return key.target_component_name != element->target_component_name
        ? key.target_component_name - element->target_component_name
        : key.target_property_name - element->target_property_name;
}

bool s_property_binding_definition_comparator::operator()(t_element_type const * a, t_element_type const * b) const
{
    return a->target_component_name < b->target_component_name ||
        (a->target_component_name == b->target_component_name && a->target_property_name < b->target_property_name);
}

long const k_cui_default_resolution = 0x20045;
long const k_cui_default_theme = 0x2004D;

char * cui_definitions_overlay_format_proc(long, __int64, s_tag_block *, long, char *, long);
char * cui_definitions_overlay_editor_only_format_proc(long, __int64, s_tag_block *, long, char *, long);
char * cui_definitions_property_binding_format_proc(long, __int64, s_tag_block *, long, char *, long);
bool cui_definitions_postprocess_screen(s_cui_component_screen_definition *, bool);

bool cui_definitions_postprocess_screen_tag(long tag_index, bool for_editor)
{
    s_cui_component_screen_definition * screen_definition = static_cast<s_cui_component_screen_definition *>(tag_get('cusc', tag_index));
    cui_definitions_postprocess_screen(screen_definition, for_editor);
    return true;
}

static s_tag_struct_legacy_vtable const property_long_value_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const property_long_value_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim property_long_value_struct_definition_vtable_shim(
    &property_long_value_struct_definition_vtable, &property_long_value_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const property_real_value_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const property_real_value_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim property_real_value_struct_definition_vtable_shim(
    &property_real_value_struct_definition_vtable, &property_real_value_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const property_string_id_value_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const property_string_id_value_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim property_string_id_value_struct_definition_vtable_shim(
    &property_string_id_value_struct_definition_vtable, &property_string_id_value_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const property_tag_reference_value_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const property_tag_reference_value_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim property_tag_reference_value_struct_definition_vtable_shim(
    &property_tag_reference_value_struct_definition_vtable, &property_tag_reference_value_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const property_text_value_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const property_text_value_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim property_text_value_struct_definition_vtable_shim(
    &property_text_value_struct_definition_vtable, &property_text_value_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const property_argb_color_value_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const property_argb_color_value_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim property_argb_color_value_struct_definition_vtable_shim(
    &property_argb_color_value_struct_definition_vtable, &property_argb_color_value_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const properties_struct_vtable = {};
static s_tag_struct_manual_fixup_definition const properties_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim properties_struct_vtable_shim(
    &properties_struct_vtable, &properties_struct_manual_fixup);

static s_tag_struct_legacy_vtable const property_binding_struct_definition_vtable = { 0, 0, 0, 0, 0, cui_definitions_property_binding_format_proc };
static s_tag_struct_manual_fixup_definition const property_binding_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim property_binding_struct_definition_vtable_shim(
    &property_binding_struct_definition_vtable, &property_binding_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const binding_conversion_long_comparison_block_definition_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const binding_conversion_long_comparison_block_definition_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim binding_conversion_long_comparison_block_definition_struct_definition_vtable_shim(
    &binding_conversion_long_comparison_block_definition_struct_definition_vtable, &binding_conversion_long_comparison_block_definition_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const animation_scalar_function_vtable = {};
static s_tag_struct_manual_fixup_definition const animation_scalar_function_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim animation_scalar_function_vtable_shim(
    &animation_scalar_function_vtable, &animation_scalar_function_manual_fixup);

static s_tag_struct_legacy_vtable const animation_property_keyframe_real_value_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const animation_property_keyframe_real_value_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim animation_property_keyframe_real_value_struct_definition_vtable_shim(
    &animation_property_keyframe_real_value_struct_definition_vtable, &animation_property_keyframe_real_value_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const animation_property_keyframe_argb_color_value_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const animation_property_keyframe_argb_color_value_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim animation_property_keyframe_argb_color_value_struct_definition_vtable_shim(
    &animation_property_keyframe_argb_color_value_struct_definition_vtable, &animation_property_keyframe_argb_color_value_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const animation_component_real_property_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const animation_component_real_property_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim animation_component_real_property_struct_definition_vtable_shim(
    &animation_component_real_property_struct_definition_vtable, &animation_component_real_property_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const animation_component_argb_color_property_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const animation_component_argb_color_property_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim animation_component_argb_color_property_struct_definition_vtable_shim(
    &animation_component_argb_color_property_struct_definition_vtable, &animation_component_argb_color_property_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const animation_component_definition_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const animation_component_definition_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim animation_component_definition_struct_definition_vtable_shim(
    &animation_component_definition_struct_definition_vtable, &animation_component_definition_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const animation_definition_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const animation_definition_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim animation_definition_struct_definition_vtable_shim(
    &animation_definition_struct_definition_vtable, &animation_definition_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const static_data_column_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const static_data_column_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim static_data_column_struct_definition_vtable_shim(
    &static_data_column_struct_definition_vtable, &static_data_column_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const static_data_struct_vtable = {};
static s_tag_struct_manual_fixup_definition const static_data_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim static_data_struct_vtable_shim(
    &static_data_struct_vtable, &static_data_struct_manual_fixup);

static s_tag_struct_legacy_vtable const cui_static_data_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const cui_static_data_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim cui_static_data_struct_definition_vtable_shim(
    &cui_static_data_struct_definition_vtable, &cui_static_data_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_cui_static_data_vtable;
s_tag_group_stream_definition legacy_cui_static_data_stream_definition;
s_tag_group_sync_definition legacy_cui_static_data_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_cui_static_data_vtable_shim(
    &legacy_cui_static_data_vtable, &legacy_cui_static_data_stream_definition, &legacy_cui_static_data_xsync_declaration);

static s_tag_struct_legacy_vtable const static_data_table_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const static_data_table_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim static_data_table_struct_definition_vtable_shim(
    &static_data_table_struct_definition_vtable, &static_data_table_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const expression_step_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const expression_step_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim expression_step_struct_definition_vtable_shim(
    &expression_step_struct_definition_vtable, &expression_step_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const expression_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const expression_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim expression_struct_definition_vtable_shim(
    &expression_struct_definition_vtable, &expression_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const template_instantiation_block_definition_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const template_instantiation_block_definition_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim template_instantiation_block_definition_struct_definition_vtable_shim(
    &template_instantiation_block_definition_struct_definition_vtable, &template_instantiation_block_definition_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const component_definition_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const component_definition_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim component_definition_struct_definition_vtable_shim(
    &component_definition_struct_definition_vtable, &component_definition_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const component_index_block_definition_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const component_index_block_definition_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim component_index_block_definition_struct_definition_vtable_shim(
    &component_index_block_definition_struct_definition_vtable, &component_index_block_definition_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const component_properties_definition_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const component_properties_definition_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim component_properties_definition_struct_definition_vtable_shim(
    &component_properties_definition_struct_definition_vtable, &component_properties_definition_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const overlay_definition_struct_definition_vtable = { 0, 0, 0, 0, 0, cui_definitions_overlay_format_proc };
static s_tag_struct_manual_fixup_definition const overlay_definition_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim overlay_definition_struct_definition_vtable_shim(
    &overlay_definition_struct_definition_vtable, &overlay_definition_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const property_editor_only_definition_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const property_editor_only_definition_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim property_editor_only_definition_struct_definition_vtable_shim(
    &property_editor_only_definition_struct_definition_vtable, &property_editor_only_definition_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const component_editor_only_definition_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const component_editor_only_definition_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim component_editor_only_definition_struct_definition_vtable_shim(
    &component_editor_only_definition_struct_definition_vtable, &component_editor_only_definition_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const animation_editor_only_definition_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const animation_editor_only_definition_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim animation_editor_only_definition_struct_definition_vtable_shim(
    &animation_editor_only_definition_struct_definition_vtable, &animation_editor_only_definition_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const overlay_editor_only_definition_struct_definition_vtable = { 0, 0, 0, 0, 0, cui_definitions_overlay_editor_only_format_proc };
static s_tag_struct_manual_fixup_definition const overlay_editor_only_definition_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim overlay_editor_only_definition_struct_definition_vtable_shim(
    &overlay_editor_only_definition_struct_definition_vtable, &overlay_editor_only_definition_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const cui_screen_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const cui_screen_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim cui_screen_struct_definition_vtable_shim(
    &cui_screen_struct_definition_vtable, &cui_screen_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_cui_screen_vtable = { cui_definitions_postprocess_screen_tag };
s_tag_group_stream_definition legacy_cui_screen_stream_definition;
s_tag_group_sync_definition legacy_cui_screen_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_cui_screen_vtable_shim(
    &legacy_cui_screen_vtable, &legacy_cui_screen_stream_definition, &legacy_cui_screen_xsync_declaration);

/* ---------- CUI tag definitions */

extern s_tag_reference_definition global_multilingual_unicode_string_list_reference;

static long const k_cui_max_property_count = 8192;
static long const k_cui_max_property_binding_count = 8192;
static long const k_cui_max_component_count = 8192;
static long const k_cui_max_animation_count = 8192;
static long const k_cui_max_overlay_count = 24;

static char const * property_type_strings[] =
{
    "boolean",
    "long",
    "real",
    "string",
    "component",
    "tag reference",
    "string id",
    "argb color"
};
static s_string_list_definition property_type =
{
    "property_type", NUMBEROF(property_type_strings), property_type_strings,
    0, 0, { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 345 }
};

static s_tag_field static_data_column_struct_definition_fields[] =
{
    { _field_string_id, "name^" },
    { _field_enum, "type", &property_type },
    { _field_pad, "pad0", reinterpret_cast<void const *>(2) },
    { _field_terminator }
};
static s_tag_struct_definition static_data_column_struct_definition =
{
    "static_data_column", "static_data_column",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 524,
    { { 0x1FC0B041, 0xCFB94409, 0xBEB29306, 0x05894CD1 } },
    static_data_column_struct_definition_fields,
    sizeof(s_cui_static_data_column_definition), "sizeof(s_cui_static_data_column_definition)",
    0, -1, -1, 0, 0, 0, 0, 0, false, &static_data_column_struct_definition_vtable_shim
};

static s_tag_block_definition static_data_column_block_definition =
{
    "static_data_column", "static_data_column",
    128, "128", &static_data_column_struct_definition
};

static s_tag_field property_long_value_struct_definition_fields[] =
{
    { _field_string_id, "name^" },
    { _field_long_integer, "value" },
    { _field_terminator }
};
static s_tag_struct_definition property_long_value_struct_definition =
{
    "property_long_value", "property_long_value",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 259,
    { { 0x63DD2829, 0xD1F14D14, 0x96387952, 0x8FCC1FFC } },
    property_long_value_struct_definition_fields,
    sizeof(s_cui_property_value_long_definition), "sizeof(s_cui_property_value_long_definition)",
    0, -1, -1, 0, 0, 0, 0, 0, false, &property_long_value_struct_definition_vtable_shim
};

static s_tag_block_definition property_long_value_block_definition =
{
    "property_long_value", "property_long_value",
    8 * 1024, "8*k_kilo", &property_long_value_struct_definition
};

static s_tag_field property_real_value_struct_definition_fields[] =
{
    { _field_string_id, "name^" },
    { _field_real, "value" },
    { _field_terminator }
};
static s_tag_struct_definition property_real_value_struct_definition =
{
    "property_real_value", "property_real_value",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 271,
    { { 0x758DA8A4, 0x59124090, 0xA1FB5462, 0xD2453C69 } },
    property_real_value_struct_definition_fields,
    sizeof(s_cui_property_value_real_definition), "sizeof(s_cui_property_value_real_definition)",
    0, -1, -1, 0, 0, 0, 0, 0, false, &property_real_value_struct_definition_vtable_shim
};

static s_tag_block_definition property_real_value_block_definition =
{
    "property_real_value", "property_real_value",
    8 * 1024, "8*k_kilo", &property_real_value_struct_definition
};

static s_tag_field property_string_id_value_struct_definition_fields[] =
{
    { _field_string_id, "name^" },
    { _field_string_id, "value" },
    { _field_terminator }
};
static s_tag_struct_definition property_string_id_value_struct_definition =
{
    "property_string_id_value", "property_string_id_value",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 283,
    { { 0x63CAF970, 0x0FAF4EA9, 0xB3FEB12C, 0xA47C0015 } },
    property_string_id_value_struct_definition_fields,
    sizeof(s_cui_property_value_string_id_definition), "sizeof(s_cui_property_value_string_id_definition)",
    0, -1, -1, 0, 0, 0, 0, 0, false, &property_string_id_value_struct_definition_vtable_shim
};

static s_tag_block_definition property_string_id_value_block_definition =
{
    "property_string_id_value", "property_string_id_value",
    8 * 1024, "8*k_kilo", &property_string_id_value_struct_definition
};

static s_tag_reference_definition property_tag_reference = { 0, -1, 0 };

static s_tag_field property_tag_reference_value_struct_definition_fields[] =
{
    { _field_string_id, "name^" },
    { _field_tag_reference, "value", &property_tag_reference },
    { _field_terminator }
};
static s_tag_struct_definition property_tag_reference_value_struct_definition =
{
    "property_tag_reference_value", "property_tag_reference_value",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 295,
    { { 0xCAA80A14, 0x9B1245B5, 0xA53A40F5, 0xFFA44C2E } },
    property_tag_reference_value_struct_definition_fields,
    sizeof(s_cui_property_value_tag_reference_definition), "sizeof(s_cui_property_value_tag_reference_definition)",
    0, -1, -1, 0, 0, 0, 0, 0, false, &property_tag_reference_value_struct_definition_vtable_shim
};

static s_tag_block_definition property_tag_reference_value_block_definition =
{
    "property_tag_reference_value", "property_tag_reference_value",
    8 * 1024, "8*k_kilo", &property_tag_reference_value_struct_definition
};

static s_tag_field property_text_value_struct_definition_fields[] =
{
    { _field_string_id, "name^" },
    { _field_long_string, "value" },
    { _field_terminator }
};
static s_tag_struct_definition property_text_value_struct_definition =
{
    "property_text_value", "property_text_value",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 307,
    { { 0x9B80DCD3, 0xD0F84F46, 0xAF7A6043, 0x97549DDA } },
    property_text_value_struct_definition_fields,
    sizeof(s_cui_property_value_text_definition), "sizeof(s_cui_property_value_text_definition)",
    0, -1, -1, 0, 0, 0, 0, 0, false, &property_text_value_struct_definition_vtable_shim
};

static s_tag_block_definition property_text_value_block_definition =
{
    "property_text_value", "property_text_value",
    8 * 1024, "8*k_kilo", &property_text_value_struct_definition
};

static s_tag_field property_argb_color_value_struct_definition_fields[] =
{
    { _field_string_id, "name^" },
    { static_cast<e_tag_field>(32), "value" },
    { _field_terminator }
};
static s_tag_struct_definition property_argb_color_value_struct_definition =
{
    "property_argb_color_value", "property_argb_color_value",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 319,
    { { 0xA86FC89B, 0x478A4BAC, 0x97ED6B44, 0xC3099AB8 } },
    property_argb_color_value_struct_definition_fields,
    sizeof(s_cui_property_value_argb_color_definition), "sizeof(s_cui_property_value_argb_color_definition)",
    0, -1, -1, 0, 0, 0, 0, 0, false, &property_argb_color_value_struct_definition_vtable_shim
};

static s_tag_block_definition property_argb_color_value_block_definition =
{
    "property_argb_color_value", "property_argb_color_value",
    8 * 1024, "8*k_kilo", &property_argb_color_value_struct_definition
};

static s_tag_field properties_struct_fields[] =
{
    { _field_block, "long properties", &property_long_value_block_definition },
    { _field_block, "real properties", &property_real_value_block_definition },
    { _field_block, "string_id properties", &property_string_id_value_block_definition },
    { _field_block, "tag reference properties", &property_tag_reference_value_block_definition },
    { _field_block, "string properties", &property_text_value_block_definition },
    { _field_block, "argb color properties", &property_argb_color_value_block_definition },
    { _field_terminator }
};
static s_tag_struct_definition properties_struct =
{
    "properties_struct", "properties_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 332,
    { { 0xB1A7EC45, 0xBC3D439E, 0xA6D9F1A4, 0xA30957AF } },
    properties_struct_fields,
    sizeof(s_cui_properties_definition), "sizeof(s_cui_properties_definition)",
    0, 'cupd', -1, 0, 0, 0, 0, 0, false, &properties_struct_vtable_shim
};

static s_tag_block_definition static_data_row_block_definition =
{
    "static_data_row", "static_data_row",
    256, "256", &properties_struct
};

static s_tag_field static_data_struct_fields[] =
{
    { _field_block, "columns", &static_data_column_block_definition },
    { _field_block, "rows", &static_data_row_block_definition },
    { _field_terminator }
};
static s_tag_struct_definition static_data_struct =
{
    "static_data_struct", "static_data_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 540,
    { { 0x2618E512, 0x8FF9442B, 0x9F93FFB2, 0x90B8121F } },
    static_data_struct_fields,
    sizeof(s_cui_static_data), "sizeof(s_cui_static_data)",
    0, 'cusd', -1, 0, 0, 0, 0, 0, false, &static_data_struct_vtable_shim
};

static s_tag_field cui_static_data_struct_definition_fields[] =
{
    { _field_struct, "static data", &static_data_struct },
    { _field_terminator }
};
static s_tag_struct_definition cui_static_data_struct_definition =
{
    "cui_static_data_struct_definition", "cui_static_data_struct_definition",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 555,
    { { 0xA9592261, 0x3F3E4E98, 0xB9AA7A18, 0x4F381A53 } },
    cui_static_data_struct_definition_fields,
    sizeof(struct s_cui_static_data_group_definition), "sizeof(struct s_cui_static_data_group_definition)",
    0, -1, -1, 0, 0, 0, 0, 0, false, &cui_static_data_struct_definition_vtable_shim
};

s_tag_block_definition cui_static_data_block =
{
    "cui_static_data_block", "cui_static_data_block",
    1, "1", &cui_static_data_struct_definition
};

s_tag_group cui_static_data_group =
{
    "cui_static_data", 2, 'cust', -1, 1, false,
    &legacy_cui_static_data_vtable_shim, &cui_static_data_block
};

static s_tag_reference_definition cui_screen_reference = { 0, 'cusc', 0 };

static s_tag_field template_instantiation_block_definition_struct_definition_fields[] =
{
    { _field_tag_reference, "screen reference", &cui_screen_reference },
    { _field_terminator }
};
static s_tag_struct_definition template_instantiation_block_definition_struct_definition =
{
    "template_instantiation_block_definition", "template_instantiation_block_definition",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 647,
    { { 0x147959FC, 0xBEE943BB, 0xBBE561E4, 0x8E81088F } },
    template_instantiation_block_definition_struct_definition_fields,
    sizeof(s_cui_template_instantiation_definition), "sizeof(s_cui_template_instantiation_definition)",
    0, -1, -1, 0, 0, 0, 0, 0, false, &template_instantiation_block_definition_struct_definition_vtable_shim
};

static s_tag_block_definition template_instantiation_block_definition =
{
    "template_instantiation_block_definition", "template_instantiation_block_definition",
    k_cui_max_component_count, "k_cui_max_component_count", &template_instantiation_block_definition_struct_definition
};

static char const * component_definition_flags_strings[] =
{
    "hidden to tools user"
};
static s_string_list_definition component_definition_flags =
{
    "component_definition_flags", NUMBEROF(component_definition_flags_strings), component_definition_flags_strings,
    0, 0, { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 653 }
};

static s_tag_field component_definition_struct_definition_fields[] =
{
    { _field_string_id, "type" },
    { _field_string_id, "name^" },
    { _field_string_id, "parent" },
    { _field_word_flags, "flags", &component_definition_flags },
    { static_cast<e_tag_field>(46), "template instantiation index", &template_instantiation_block_definition },
    { _field_terminator }
};
static s_tag_struct_definition component_definition_struct_definition =
{
    "component_definition", "component_definition",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 663,
    { { 0xBD11BC6F, 0x13294A69, 0xA305D2C5, 0x095132FA } },
    component_definition_struct_definition_fields,
    sizeof(s_cui_component_definition), "sizeof(s_cui_component_definition)",
    0, -1, -1, 0, 0, 0, 0, 0, false, &component_definition_struct_definition_vtable_shim
};

static s_tag_block_definition component_definition_block_definition =
{
    "component_definition", "component_definition",
    k_cui_max_component_count, "k_cui_max_component_count", &component_definition_struct_definition
};

static s_tag_field component_index_block_definition_struct_definition_fields[] =
{
    { _field_string_id, "name^" },
    { static_cast<e_tag_field>(46), "component definition index", &component_definition_block_definition },
    { _field_pad, "pad0", reinterpret_cast<void const *>(2) },
    { _field_terminator }
};
static s_tag_struct_definition component_index_block_definition_struct_definition =
{
    "component_index_block_definition", "component_index_block_definition",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 678,
    { { 0xA6D04B81, 0x50744188, 0x85E92731, 0xCD29119E } },
    component_index_block_definition_struct_definition_fields,
    sizeof(s_cui_component_index_definition), "sizeof(s_cui_component_index_definition)",
    0, -1, -1, 0, 0, 0, 0, 0, false, &component_index_block_definition_struct_definition_vtable_shim
};

static s_tag_block_definition component_index_block_definition =
{
    "component_index_block_definition", "component_index_block_definition",
    k_cui_max_component_count, "k_cui_max_component_count", &component_index_block_definition_struct_definition
};

static s_tag_field component_properties_definition_struct_definition_fields[] =
{
    { _field_string_id, "name^" },
    { _field_struct, "property values", &properties_struct },
    { _field_terminator }
};
static s_tag_struct_definition component_properties_definition_struct_definition =
{
    "component_properties_definition", "component_properties_definition",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 701,
    { { 0x8420F7CF, 0x438C8C23, 0xFAC7919C, 0xF4E1FEF7 } },
    component_properties_definition_struct_definition_fields,
    sizeof(s_cui_component_properties_definition), "sizeof(s_cui_component_properties_definition)",
    0, -1, -1, 0, 0, 0, 0, 0, false, &component_properties_definition_struct_definition_vtable_shim
};

static s_tag_block_definition component_properties_definition_block_definition =
{
    "component_properties_definition", "component_properties_definition",
    k_cui_max_component_count, "k_cui_max_component_count", &component_properties_definition_struct_definition
};

static char const * animation_property_composition_type_strings[] =
{
    "relative to current",
    "absolute to screen",
    "absolute to parent"
};
static s_string_list_definition animation_property_composition_type =
{
    "animation_property_composition_type", NUMBEROF(animation_property_composition_type_strings), animation_property_composition_type_strings,
    0, 0, { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 450 }
};

static char const * animation_property_flags_strings[] =
{
    "loop"
};
static s_string_list_definition animation_property_flags =
{
    "animation_property_flags", NUMBEROF(animation_property_flags_strings), animation_property_flags_strings,
    0, 0, { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 457 }
};

static s_tag_field animation_scalar_function_fields[] =
{
    { _field_custom, 0, 0, reinterpret_cast<void const *>(-1) },
    { _field_struct, "scalar function", &mapping_function },
    { _field_terminator }
};
static s_tag_struct_definition animation_scalar_function =
{
    "animation_scalar_function", "animation_scalar_function",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 417,
    { { 0x93DF7492, 0x416A1688, 0x609C91AE, 0xC3D187EE } },
    animation_scalar_function_fields,
    sizeof(s_cui_animation_scalar_function), "sizeof(s_cui_animation_scalar_function)",
    0, 'CuiS', -1, 0, 0, 0, 0, 0, false, &animation_scalar_function_vtable_shim
};

static s_tag_field animation_property_keyframe_real_value_struct_definition_fields[] =
{
    { _field_long_integer, "duration:milliseconds#the amount of time from the previous keyframe to this keyframe" },
    { _field_real, "value#the value when the current time is on this keyframe" },
    { _field_struct, "transition function", &animation_scalar_function },
    { _field_terminator }
};
static s_tag_struct_definition animation_property_keyframe_real_value_struct_definition =
{
    "animation_property_keyframe_real_value", "animation_property_keyframe_real_value",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 429,
    { { 0xB0607499, 0x47B406C2, 0xB23AF68C, 0x3D147AFE } },
    animation_property_keyframe_real_value_struct_definition_fields,
    sizeof(s_cui_animation_property_keyframe_value_real_definition), "sizeof(s_cui_animation_property_keyframe_value_real_definition)",
    0, -1, -1, 0, 0, 0, 0, 0, false, &animation_property_keyframe_real_value_struct_definition_vtable_shim
};

static s_tag_block_definition animation_property_keyframe_real_value_block_definition =
{
    "animation_property_keyframe_real_value", "animation_property_keyframe_real_value",
    8 * 1024, "8*k_kilo", &animation_property_keyframe_real_value_struct_definition
};

static s_tag_field animation_component_real_property_struct_definition_fields[] =
{
    { _field_string_id, "name^" },
    { _field_enum, "composition", &animation_property_composition_type },
    { _field_byte_flags, "flags", &animation_property_flags },
    { _field_pad, "pad0", reinterpret_cast<void const *>(1) },
    { _field_long_integer, "total milliseconds" },
    { _field_block, "real keyframes", &animation_property_keyframe_real_value_block_definition },
    { _field_terminator }
};
static s_tag_struct_definition animation_component_real_property_struct_definition =
{
    "animation_component_real_property", "animation_component_real_property",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 467,
    { { 0xAD69E811, 0x433F6A19, 0x387DC3A8, 0x5FDA1B89 } },
    animation_component_real_property_struct_definition_fields,
    sizeof(s_cui_animation_component_property_real_definition), "sizeof(s_cui_animation_component_property_real_definition)",
    0, -1, -1, 0, 0, 0, 0, 0, false, &animation_component_real_property_struct_definition_vtable_shim
};

static s_tag_block_definition animation_component_real_property_block_definition =
{
    "animation_component_real_property", "animation_component_real_property",
    8 * 1024, "8*k_kilo", &animation_component_real_property_struct_definition
};

static s_tag_field animation_property_keyframe_argb_color_value_struct_definition_fields[] =
{
    { _field_long_integer, "duration:milliseconds#the amount of time from the previous keyframe to this keyframe" },
    { static_cast<e_tag_field>(32), "color#the value when the current time is on this keyframe" },
    { _field_struct, "transition function", &animation_scalar_function },
    { _field_terminator }
};
static s_tag_struct_definition animation_property_keyframe_argb_color_value_struct_definition =
{
    "animation_property_keyframe_argb_color_value", "animation_property_keyframe_argb_color_value",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 442,
    { { 0xF1EB2044, 0x455A54EA, 0x853771B2, 0x0ECC1161 } },
    animation_property_keyframe_argb_color_value_struct_definition_fields,
    sizeof(s_cui_animation_property_keyframe_value_argb_color_definition), "sizeof(s_cui_animation_property_keyframe_value_argb_color_definition)",
    0, -1, -1, 0, 0, 0, 0, 0, false, &animation_property_keyframe_argb_color_value_struct_definition_vtable_shim
};

static s_tag_block_definition animation_property_keyframe_argb_color_value_block_definition =
{
    "animation_property_keyframe_argb_color_value", "animation_property_keyframe_argb_color_value",
    8 * 1024, "8*k_kilo", &animation_property_keyframe_argb_color_value_struct_definition
};

static s_tag_field animation_component_argb_color_property_struct_definition_fields[] =
{
    { _field_string_id, "name^" },
    { _field_enum, "composition", &animation_property_composition_type },
    { _field_byte_flags, "flags", &animation_property_flags },
    { _field_pad, "pad0", reinterpret_cast<void const *>(1) },
    { _field_long_integer, "total milliseconds" },
    { _field_block, "argb color keyframes", &animation_property_keyframe_argb_color_value_block_definition },
    { _field_terminator }
};
static s_tag_struct_definition animation_component_argb_color_property_struct_definition =
{
    "animation_component_argb_color_property", "animation_component_argb_color_property",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 483,
    { { 0xF78AE30C, 0x400115B4, 0x80F685AF, 0xE11A81EC } },
    animation_component_argb_color_property_struct_definition_fields,
    sizeof(s_cui_animation_component_property_argb_color_definition), "sizeof(s_cui_animation_component_property_argb_color_definition)",
    0, -1, -1, 0, 0, 0, 0, 0, false, &animation_component_argb_color_property_struct_definition_vtable_shim
};

static s_tag_block_definition animation_component_argb_color_property_block_definition =
{
    "animation_component_argb_color_property", "animation_component_argb_color_property",
    8 * 1024, "8*k_kilo", &animation_component_argb_color_property_struct_definition
};

static s_tag_field animation_component_definition_struct_definition_fields[] =
{
    { _field_string_id, "name^" },
    { _field_long_integer, "total milliseconds" },
    { _field_block, "real properties", &animation_component_real_property_block_definition },
    { _field_block, "argb color properties", &animation_component_argb_color_property_block_definition },
    { _field_terminator }
};
static s_tag_struct_definition animation_component_definition_struct_definition =
{
    "animation_component_definition", "animation_component_definition",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 499,
    { { 0x37944A2F, 0x45B1B916, 0x3E72528B, 0xBE822639 } },
    animation_component_definition_struct_definition_fields,
    sizeof(s_cui_animation_component_definition), "sizeof(s_cui_animation_component_definition)",
    0, -1, -1, 0, 0, 0, 0, 0, false, &animation_component_definition_struct_definition_vtable_shim
};

static s_tag_block_definition animation_component_definition_block_definition =
{
    "animation_component_definition", "animation_component_definition",
    k_cui_max_component_count, "k_cui_max_component_count", &animation_component_definition_struct_definition
};

static s_tag_field animation_definition_struct_definition_fields[] =
{
    { _field_string_id, "name^" },
    { _field_block, "components", &animation_component_definition_block_definition },
    { _field_terminator }
};
static s_tag_struct_definition animation_definition_struct_definition =
{
    "animation_definition", "animation_definition",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 513,
    { { 0x28C2D946, 0x48183940, 0x28327897, 0x19C0A450 } },
    animation_definition_struct_definition_fields,
    sizeof(s_cui_animation_definition), "sizeof(s_cui_animation_definition)",
    0, -1, -1, 0, 0, 0, 0, 0, false, &animation_definition_struct_definition_vtable_shim
};

static s_tag_block_definition animation_definition_block_definition =
{
    "animation_definition", "animation_definition",
    k_cui_max_animation_count, "k_cui_max_animation_count", &animation_definition_struct_definition
};

static s_tag_field overlay_definition_struct_definition_fields[] =
{
    { _field_string_id, "resolution" },
    { _field_string_id, "theme" },
    { _field_block, "components", &component_properties_definition_block_definition },
    { _field_block, "animations", &animation_definition_block_definition },
    { _field_terminator }
};
static s_tag_struct_definition overlay_definition_struct_definition =
{
    "overlay_definition", "overlay_definition",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 713,
    { { 0x8836D58B, 0x4A6A6F0A, 0x66733DA3, 0x9BCB5AF9 } },
    overlay_definition_struct_definition_fields,
    sizeof(s_cui_overlay_definition), "sizeof(s_cui_overlay_definition)",
    0, -1, -1, 0, 0, 0, 0, 0, false, &overlay_definition_struct_definition_vtable_shim
};

static s_tag_block_definition overlay_definition_block_definition =
{
    "overlay_definition", "overlay_definition",
    k_cui_max_overlay_count, "k_cui_max_overlay_count", &overlay_definition_struct_definition
};

static char const * editor_overlay_info_flags_strings[] =
{
    "exclude overlay"
};
static s_string_list_definition editor_overlay_info_flags =
{
    "editor_overlay_info_flags", NUMBEROF(editor_overlay_info_flags_strings), editor_overlay_info_flags_strings,
    0, 0, { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 686 }
};

static char const * editor_property_info_flags_strings[] =
{
    "default value"
};
static s_string_list_definition editor_property_info_flags =
{
    "editor_property_info_flags", NUMBEROF(editor_property_info_flags_strings), editor_property_info_flags_strings,
    0, 0, { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 691 }
};

static s_tag_field property_editor_only_definition_struct_definition_fields[] =
{
    { _field_string_id, "name^" },
    { _field_byte_flags, "flags", &editor_property_info_flags },
    { _field_pad, "pad0", reinterpret_cast<void const *>(3) },
    { _field_terminator }
};
static s_tag_struct_definition property_editor_only_definition_struct_definition =
{
    "property_editor_only_definition", "property_editor_only_definition",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 729,
    { { 0x4F28B89C, 0x45CE002A, 0xE2FCC3A9, 0xC080DDDE } },
    property_editor_only_definition_struct_definition_fields,
    sizeof(s_cui_property_editor_only_definition), "sizeof(s_cui_property_editor_only_definition)",
    0, -1, -1, 0, 0, 0, 0, 0, false, &property_editor_only_definition_struct_definition_vtable_shim
};

static s_tag_block_definition property_editor_only_definition_block_definition =
{
    "property_editor_only_definition", "property_editor_only_definition",
    k_cui_max_property_count, "k_cui_max_property_count", &property_editor_only_definition_struct_definition
};

static s_tag_field component_editor_only_definition_struct_definition_fields[] =
{
    { _field_string_id, "name^" },
    { _field_block, "properties editor only", &property_editor_only_definition_block_definition },
    { _field_terminator }
};
static s_tag_struct_definition component_editor_only_definition_struct_definition =
{
    "component_editor_only_definition", "component_editor_only_definition",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 742,
    { { 0x6F53BEF3, 0x4AB6A37E, 0xF0C815BF, 0x45DEED38 } },
    component_editor_only_definition_struct_definition_fields,
    sizeof(s_cui_component_editor_only_definition), "sizeof(s_cui_component_editor_only_definition)",
    0, -1, -1, 0, 0, 0, 0, 0, false, &component_editor_only_definition_struct_definition_vtable_shim
};

static s_tag_block_definition component_editor_only_definition_block_definition =
{
    "component_editor_only_definition", "component_editor_only_definition",
    k_cui_max_component_count, "k_cui_max_component_count", &component_editor_only_definition_struct_definition
};

static s_tag_field animation_editor_only_definition_struct_definition_fields[] =
{
    { _field_string_id, "name^" },
    { _field_block, "components editor only", &component_editor_only_definition_block_definition },
    { _field_terminator }
};
static s_tag_struct_definition animation_editor_only_definition_struct_definition =
{
    "animation_editor_only_definition", "animation_editor_only_definition",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 754,
    { { 0xC40BEC36, 0x4C9065D3, 0x6192C5BE, 0x9CAE89F6 } },
    animation_editor_only_definition_struct_definition_fields,
    sizeof(s_cui_animation_editor_only_definition), "sizeof(s_cui_animation_editor_only_definition)",
    0, -1, -1, 0, 0, 0, 0, 0, false, &animation_editor_only_definition_struct_definition_vtable_shim
};

static s_tag_block_definition animation_editor_only_definition_block_definition =
{
    "animation_editor_only_definition", "animation_editor_only_definition",
    k_cui_max_animation_count, "k_cui_max_animation_count", &animation_editor_only_definition_struct_definition
};

static s_tag_field overlay_editor_only_definition_struct_definition_fields[] =
{
    { _field_string_id, "resolution" },
    { _field_string_id, "theme" },
    { _field_byte_flags, "flags", &editor_overlay_info_flags },
    { _field_block, "components editor only", &component_editor_only_definition_block_definition },
    { _field_block, "animations editor only", &animation_editor_only_definition_block_definition },
    { _field_pad, "pad0", reinterpret_cast<void const *>(3) },
    { _field_terminator }
};
static s_tag_struct_definition overlay_editor_only_definition_struct_definition =
{
    "overlay_editor_only_definition", "overlay_editor_only_definition",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 766,
    { { 0xE972B73F, 0x46783E11, 0x5D16EAAB, 0xC2D1B897 } },
    overlay_editor_only_definition_struct_definition_fields,
    sizeof(s_cui_overlay_editor_only_definition), "sizeof(s_cui_overlay_editor_only_definition)",
    0, -1, -1, 0, 0, 0, 0, 0, false, &overlay_editor_only_definition_struct_definition_vtable_shim
};

static s_tag_block_definition overlay_editor_only_definition_block_definition =
{
    "overlay_editor_only_definition", "overlay_editor_only_definition",
    k_cui_max_overlay_count, "k_cui_max_overlay_count", &overlay_editor_only_definition_struct_definition
};

static char const * property_binding_flags_strings[] =
{
    "source is in external screen"
};
static s_string_list_definition property_binding_flags =
{
    "property_binding_flags", NUMBEROF(property_binding_flags_strings), property_binding_flags_strings,
    0, 0, { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 357 }
};

static char const * binding_conversion_function_enum_definition_strings[] =
{
    "none",
    "negate bool",
    "compare long"
};
static s_string_list_definition binding_conversion_function_enum_definition =
{
    "binding_conversion_function_enum_definition", NUMBEROF(binding_conversion_function_enum_definition_strings), binding_conversion_function_enum_definition_strings,
    0, 0, { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 362 }
};

static s_tag_field property_binding_struct_definition_fields[] =
{
    { _field_word_flags, "flags", &property_binding_flags },
    { _field_enum, "conversion function", &binding_conversion_function_enum_definition },
    { _field_string_id, "source component name" },
    { _field_string_id, "source property name" },
    { _field_string_id, "target component name" },
    { _field_string_id, "target property name" },
    { _field_terminator }
};
static s_tag_struct_definition property_binding_struct_definition =
{
    "property_binding", "property_binding",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 375,
    { { 0x4888CD37, 0xF2EF410F, 0xB0BBC0C9, 0xD9F1582E } },
    property_binding_struct_definition_fields,
    sizeof(s_cui_property_binding_definition), "sizeof(s_cui_property_binding_definition)",
    0, -1, -1, 0, 0, 0, 0, 0, false, &property_binding_struct_definition_vtable_shim
};

static s_tag_block_definition property_binding_block_definition =
{
    "property_binding", "property_binding",
    k_cui_max_property_binding_count, "k_cui_max_property_binding_count", &property_binding_struct_definition
};

static char const * binding_conversion_comparison_operator_enum_definition_strings[] =
{
    "equality",
    "inequality",
    "less than",
    "less than or equal",
    "greater than or equal",
    "greater than"
};
static s_string_list_definition binding_conversion_comparison_operator_enum_definition =
{
    "binding_conversion_comparison_operator_enum_definition", NUMBEROF(binding_conversion_comparison_operator_enum_definition_strings), binding_conversion_comparison_operator_enum_definition_strings,
    0, 0, { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 386 }
};

static s_tag_field binding_conversion_long_comparison_block_definition_struct_definition_fields[] =
{
    { _field_string_id, "target component name" },
    { _field_string_id, "target property name" },
    { _field_char_enum, "comparison operator", &binding_conversion_comparison_operator_enum_definition },
    { _field_pad, "pad0", reinterpret_cast<void const *>(3) },
    { _field_long_integer, "comparison value" },
    { _field_terminator }
};
static s_tag_struct_definition binding_conversion_long_comparison_block_definition_struct_definition =
{
    "binding_conversion_long_comparison_block_definition", "binding_conversion_long_comparison_block_definition",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 401,
    { { 0x6D6E5043, 0x13D046D7, 0xB40DF853, 0xD5C4E390 } },
    binding_conversion_long_comparison_block_definition_struct_definition_fields,
    sizeof(s_cui_binding_conversion_long_comparison_definition), "sizeof(s_cui_binding_conversion_long_comparison_definition)",
    0, -1, -1, 0, 0, 0, 0, 0, false, &binding_conversion_long_comparison_block_definition_struct_definition_vtable_shim
};

static s_tag_block_definition binding_conversion_long_comparison_block_definition =
{
    "binding_conversion_long_comparison_block_definition", "binding_conversion_long_comparison_block_definition",
    k_cui_max_property_binding_count, "k_cui_max_property_binding_count", &binding_conversion_long_comparison_block_definition_struct_definition
};

static s_tag_field static_data_table_struct_definition_fields[] =
{
    { _field_string_id, "name^" },
    { _field_string_id, "mock data for component#a component on this screen that gets replaced in simulation with this data table" },
    { _field_struct, "static data", &static_data_struct },
    { _field_terminator }
};
static s_tag_struct_definition static_data_table_struct_definition =
{
    "static_data_table", "static_data_table",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 566,
    { { 0x5F2AD34A, 0x125E4C65, 0x9E9134E6, 0xD3E61871 } },
    static_data_table_struct_definition_fields,
    sizeof(s_cui_static_data_definition), "sizeof(s_cui_static_data_definition)",
    0, -1, -1, 0, 0, 0, 0, 0, false, &static_data_table_struct_definition_vtable_shim
};

static s_tag_block_definition static_data_table_block_definition =
{
    "static_data_table", "static_data_table",
    128, "128", &static_data_table_struct_definition
};

static char const * step_type_strings[] =
{
    "operator",
    "variable",
    "real value",
    "string id value"
};
static s_string_list_definition step_type =
{
    "step_type", NUMBEROF(step_type_strings), step_type_strings,
    0, 0, { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 574 }
};

static char const * step_operator_strings[] =
{
    "add",
    "subtract",
    "multiply",
    "divide",
    "negate",
    "not",
    "less than",
    "less than or equal to",
    "greater than",
    "greater than or equal to",
    "equals",
    "not equals",
    "and",
    "or",
    "mod"
};
static s_string_list_definition step_operator =
{
    "step_operator", NUMBEROF(step_operator_strings), step_operator_strings,
    0, 0, { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 582 }
};

static char const * step_variable_strings[] =
{
    "variable a",
    "variable b",
    "variable c",
    "variable d",
    "variable e",
    "variable f",
    "variable g",
    "variable h"
};
static s_string_list_definition step_variable =
{
    "step_variable", NUMBEROF(step_variable_strings), step_variable_strings,
    0, 0, { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 601 }
};

static s_tag_field expression_step_struct_definition_fields[] =
{
    { _field_char_enum, "step type^", &step_type },
    { _field_char_enum, "operator", &step_operator },
    { _field_char_enum, "variable", &step_variable },
    { _field_pad, "pad0", reinterpret_cast<void const *>(1) },
    { _field_real, "value&real value" },
    { _field_string_id, "string id value" },
    { _field_terminator }
};
static s_tag_struct_definition expression_step_struct_definition =
{
    "expression_step", "expression_step",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 618,
    { { 0xCC3B2DB9, 0x9A254A83, 0x8CA2994F, 0xF92E432B } },
    expression_step_struct_definition_fields,
    sizeof(s_cui_expression_step_definition), "sizeof(s_cui_expression_step_definition)",
    0, -1, -1, 0, 0, 0, 0, 0, false, &expression_step_struct_definition_vtable_shim
};

static s_tag_block_definition expression_step_block_definition =
{
    "expression_step", "expression_step",
    s_cui_expression_step_definition::k_maximum_step_count, "s_cui_expression_step_definition::k_maximum_step_count", &expression_step_struct_definition
};

static s_tag_field expression_struct_definition_fields[] =
{
    { _field_string_id, "name^" },
    { _field_long_string, "expression text" },
    { _field_block, "steps", &expression_step_block_definition },
    { _field_terminator }
};
static s_tag_struct_definition expression_struct_definition =
{
    "expression", "expression",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 634,
    { { 0xF090B187, 0x9D744CDD, 0x8C3A7A52, 0x1D6BE899 } },
    expression_struct_definition_fields,
    sizeof(s_cui_expression_definition), "sizeof(s_cui_expression_definition)",
    0, -1, -1, 0, 0, 0, 0, 0, false, &expression_struct_definition_vtable_shim
};

static s_tag_block_definition expression_block_definition =
{
    "expression", "expression",
    128, "128", &expression_struct_definition
};

static s_tag_field cui_screen_struct_definition_fields[] =
{
    { _field_tag_reference, "string list", &global_multilingual_unicode_string_list_reference },
    { _field_block, "template instantiations", &template_instantiation_block_definition },
    { _field_block, "components", &component_definition_block_definition },
    { _field_block, "component indices", &component_index_block_definition },
    { _field_block, "overlays", &overlay_definition_block_definition },
    { _field_block, "overlays editor only", &overlay_editor_only_definition_block_definition },
    { _field_block, "property bindings", &property_binding_block_definition },
    { _field_block, "binding conversion long comparisons", &binding_conversion_long_comparison_block_definition },
    { _field_block, "static data tables", &static_data_table_block_definition },
    { _field_block, "expressions", &expression_block_definition },
    { _field_terminator }
};
static s_tag_struct_definition cui_screen_struct_definition =
{
    "cui_screen_struct_definition", "cui_screen_struct_definition",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 786,
    { { 0xD56ED61C, 0x186245E4, 0xA93BB666, 0x7812E1B5 } },
    cui_screen_struct_definition_fields,
    sizeof(struct s_cui_component_screen_definition), "sizeof(struct s_cui_component_screen_definition)",
    0, -1, -1, 0, 0, 0, 0, 0, false, &cui_screen_struct_definition_vtable_shim
};

s_tag_block_definition cui_screen_block =
{
    "cui_screen_block", "cui_screen_block",
    1, "1", &cui_screen_struct_definition
};

s_tag_group cui_screen_group =
{
    "cui_screen", 2, 'cusc', -1, 1, false,
    &legacy_cui_screen_vtable_shim, &cui_screen_block
};

char * cui_definitions_overlay_format_proc(
    long tag_index, __int64 tag_address, s_tag_block * block, long index, char * buffer, long buffer_size)
{
    c_static_string<128> string;
    s_cui_overlay_definition const * definition = static_cast<s_cui_overlay_definition const *>(
        tag_block_get_element_with_size(block, index, sizeof(s_cui_overlay_definition)));
    if (definition->resolution)
    {
        char const * resolution = string_id_get_string_const(definition->resolution);
        string.append_print("%s", resolution);
    }
    string.append_print(" ");
    if (definition->theme)
    {
        char const * theme = string_id_get_string_const(definition->theme);
        string.append_print("%s", theme);
    }
    string.copy_to(buffer, buffer_size);
    return buffer;
}

char * cui_definitions_overlay_editor_only_format_proc(
    long tag_index, __int64 tag_address, s_tag_block * block, long index, char * buffer, long buffer_size)
{
    c_static_string<128> string;
    s_cui_overlay_editor_only_definition const * definition = static_cast<s_cui_overlay_editor_only_definition const *>(
        tag_block_get_element_with_size(block, index, sizeof(s_cui_overlay_editor_only_definition)));
    if (definition->resolution)
    {
        char const * resolution = string_id_get_string_const(definition->resolution);
        string.append_print("%s", resolution);
    }
    string.append_print(" ");
    if (definition->theme)
    {
        char const * theme = string_id_get_string_const(definition->theme);
        string.append_print("%s", theme);
    }
    string.copy_to(buffer, buffer_size);
    return buffer;
}

char * cui_definitions_property_binding_format_proc(
    long tag_index, __int64 tag_address, s_tag_block * block, long index, char * buffer, long buffer_size)
{
    c_static_string<128> string;
    s_cui_property_binding_definition const * definition = static_cast<s_cui_property_binding_definition const *>(
        tag_block_get_element_with_size(block, index, sizeof(s_cui_property_binding_definition)));
    if (definition->source_component_name)
    {
        char const * source_component_name = string_id_get_string_const(definition->source_component_name);
        string.append_print("%s", source_component_name);
    }
    string.append_print(".");
    if (definition->source_property_name)
    {
        char const * source_property_name = string_id_get_string_const(definition->source_property_name);
        string.append_print("%s", source_property_name);
    }
    string.append_print("->");
    if (definition->target_component_name)
    {
        char const * target_component_name = string_id_get_string_const(definition->target_component_name);
        string.append_print("%s", target_component_name);
    }
    string.append_print(".");
    if (definition->target_property_name)
    {
        char const * target_property_index = string_id_get_string_const(definition->target_property_name);
        string.append_print("%s", target_property_index);
    }
    string.copy_to(buffer, buffer_size);
    return buffer;
}

bool cui_definitions_postprocess_overlay_cameras_block(s_tag_block * overlay_cameras_block, bool for_editor)
{
    assert_tag_debug_untracked_jul_11_2011(1344, overlay_cameras_block);
    cui_tag_block_sort(overlay_cameras_block, s_overlay_camera_definition_comparator());
    return true;
}

s_cui_component_definition const * cui_definitions_find_component(
    s_cui_component_screen_definition const * screen_definition, long name)
{
    assert_tag_debug_untracked_jul_11_2011(1356, screen_definition);
    s_cui_component_definition const * result = 0;
    s_cui_component_index_definition const * index_definition = cui_tag_block_binary_search(
        &screen_definition->component_data, name, s_component_index_definition_comparator());
    if (index_definition && VALID_INDEX(index_definition->component_definition_index, screen_definition->components.count))
    {
        result = static_cast<s_cui_component_definition const *>(tag_block_get_element_with_size(
            &screen_definition->components, index_definition->component_definition_index, sizeof(s_cui_component_definition)));
    }
    return result;
}

bool cui_definitions_get_component_template(
    s_cui_component_screen_definition const * screen_definition,
    s_cui_component_definition const * component_definition,
    s_cui_component_screen_definition const ** out_template_screen_definition,
    s_cui_component_definition const ** out_template_component_definition)
{
    assert_tag_debug_untracked_jul_11_2011(1378, screen_definition);
    assert_tag_debug_untracked_jul_11_2011(1379, component_definition);
    assert_tag_debug_untracked_jul_11_2011(1380, out_template_screen_definition);
    assert_tag_debug_untracked_jul_11_2011(1381, out_template_component_definition);

    s_cui_component_screen_definition const * template_tag = 0;
    s_cui_component_definition const * template_component_definition = 0;
    bool result = false;
    if (component_definition->template_index != NONE &&
        VALID_INDEX(component_definition->template_index, screen_definition->templates.count))
    {
        s_cui_template_instantiation_definition const * instantiation =
            static_cast<s_cui_template_instantiation_definition const *>(tag_block_get_element_with_size(
                &screen_definition->templates, component_definition->template_index,
                sizeof(s_cui_template_instantiation_definition)));
        if (instantiation && instantiation->screen_reference.index != NONE)
        {
            template_tag = static_cast<s_cui_component_screen_definition const *>(
                tag_get('cusc', instantiation->screen_reference.index));
            if (template_tag)
            {
                template_component_definition = cui_definitions_find_component(template_tag, component_definition->type);
                if (template_component_definition)
                    result = true;
            }
        }
    }
    if (result)
    {
        *out_template_screen_definition = template_tag;
        *out_template_component_definition = template_component_definition;
    }
    return result;
}

s_cui_overlay_definition const * cui_definitions_find_overlay(
    s_tag_block const * overlays_block, long resolution, long theme)
{
    assert_tag_debug_untracked_jul_11_2011(1430, overlays_block);
    s_overlay_definition_comparator::s_key key = { resolution, theme };
    return cui_tag_block_binary_search(overlays_block, key, s_overlay_definition_comparator());
}

s_cui_overlay_definition * cui_definitions_find_overlay(
    s_tag_block * overlays_block, long resolution, long theme)
{
    assert_tag_debug_untracked_jul_11_2011(1442, overlays_block);
    s_overlay_definition_comparator::s_key key = { resolution, theme };
    return cui_tag_block_binary_search(overlays_block, key, s_overlay_definition_comparator());
}

s_cui_component_properties_definition const * cui_definitions_find_component_properties(
    s_tag_block const * component_properties_block, long name)
{
    assert_tag_debug_untracked_jul_11_2011(1453, component_properties_block);
    return cui_tag_block_binary_search(component_properties_block, name, s_component_properties_definition_comparator());
}

s_cui_animation_definition const * cui_definitions_find_animation(
    s_tag_block const * animations_block, long name)
{
    assert_tag_debug_untracked_jul_11_2011(1463, animations_block);
    return cui_tag_block_binary_search(animations_block, name, s_animation_definition_comparator());
}

s_cui_animation_component_definition const * cui_definitions_find_animation_component(
    s_tag_block const * animation_components_block, long name)
{
    assert_tag_debug_untracked_jul_11_2011(1473, animation_components_block);
    return cui_tag_block_binary_search(animation_components_block, name, s_animation_component_definition_comparator());
}

s_cui_animation_component_property_real_definition const * cui_definitions_find_animation_component_property_real(
    s_tag_block const * animation_component_property_reals_block, long name)
{
    assert_tag_debug_untracked_jul_11_2011(1506, animation_component_property_reals_block);
    return cui_tag_block_binary_search(animation_component_property_reals_block, name, s_animation_component_property_definition_comparator<s_cui_animation_component_property_real_definition>());
}

s_cui_animation_component_property_argb_color_definition const * cui_definitions_find_animation_component_property_argb_color(
    s_tag_block const * animation_component_property_argb_colors_block, long name)
{
    assert_tag_debug_untracked_jul_11_2011(1516, animation_component_property_argb_colors_block);
    return cui_tag_block_binary_search(animation_component_property_argb_colors_block, name, s_animation_component_property_definition_comparator<s_cui_animation_component_property_argb_color_definition>());
}

s_cui_property_binding_definition const * cui_definitions_find_property_binding(
    s_tag_block const * property_bindings_block, long target_component_name, long target_property_name, long * out_index)
{
    assert_tag_debug_untracked_jul_11_2011(1528, property_bindings_block);
    s_property_binding_definition_comparator::s_key key = { target_component_name, target_property_name };
    return cui_tag_block_binary_search(property_bindings_block, key, s_property_binding_definition_comparator(), out_index);
}

s_cui_binding_conversion_long_comparison_definition const * cui_definitions_find_binding_conversion_long_comparison(
    s_tag_block const * binding_conversion_long_comparisons_block, long target_component_name, long target_property_name)
{
    assert_tag_debug_untracked_jul_11_2011(1541, binding_conversion_long_comparisons_block);
    s_binding_conversion_definition_comparator<s_cui_binding_conversion_long_comparison_definition>::s_key key = { target_component_name, target_property_name };
    return cui_tag_block_binary_search(binding_conversion_long_comparisons_block, key, s_binding_conversion_definition_comparator<s_cui_binding_conversion_long_comparison_definition>());
}

s_cui_overlay_camera_definition const * cui_definitions_find_overlay_camera(
    s_tag_block const * overlay_cameras_block, long name)
{
    assert_tag_debug_untracked_jul_11_2011(1554, overlay_cameras_block);
    return cui_tag_block_binary_search(overlay_cameras_block, name, s_overlay_camera_definition_comparator());
}

static s_cui_animation_component_definition const * find_overlay_animation_component(
    s_tag_block const * overlays_block, long resolution, long theme, long animation_name, long component_name)
{
    s_cui_overlay_definition const * overlay = cui_definitions_find_overlay(overlays_block, resolution, theme);
    s_cui_animation_component_definition const * result = 0;
    if (overlay)
    {
        s_cui_animation_definition const * animation = cui_definitions_find_animation(&overlay->animations, animation_name);
        if (animation)
            result = cui_definitions_find_animation_component(&animation->components, component_name);
    }
    return result;
}

s_cui_animation_component_definition const * cui_definitions_find_overlay_animation_component(
    s_tag_block const * overlays_block, long resolution, long theme, long animation_name, long component_name)
{
    assert_tag_debug_untracked_jul_11_2011(1486, overlays_block);
    s_cui_animation_component_definition const * result = find_overlay_animation_component(
        overlays_block, resolution, theme, animation_name, component_name);
    // The retail fallback compares both identifiers with the default resolution.
    if (!result && (resolution != k_cui_default_resolution || theme != k_cui_default_resolution))
    {
        result = find_overlay_animation_component(overlays_block, k_cui_default_resolution,
            k_cui_default_theme, animation_name, component_name);
    }
    return result;
}

template<typename t_property>
void delete_pseudo_properties(s_tag_block * properties)
{
    long index = 0;
    while (index < properties->count)
    {
        t_property const * property = static_cast<t_property const *>(tag_block_get_element_with_size(properties, index, sizeof(t_property)));
        char const * name = string_id_get_string_const(property->name);
        if (name && *name == '_')
            tag_block_delete_element(properties, index);
        else
            ++index;
    }
}

template<typename t_property>
long find_animation_component_property_linear(s_tag_block const * properties, long name)
{
    long result = NONE;
    for (long index = 0; index < properties->count; ++index)
    {
        t_property const * property = static_cast<t_property const *>(tag_block_get_element_with_size(properties, index, sizeof(t_property)));
        if (property->property_name == name)
        {
            result = index;
            break;
        }
    }
    return result;
}

template<typename t_keyframe>
long get_keyframes_block_total_milliseconds(s_tag_block const * keyframes_block)
{
    assert_tag_debug_untracked_jul_11_2011(1152, keyframes_block);
    long total_milliseconds = 0;
    for (long index = 0; index < keyframes_block->count; ++index)
    {
        t_keyframe const * keyframe = static_cast<t_keyframe const *>(tag_block_get_element_with_size(
            keyframes_block, index, sizeof(t_keyframe)));
        total_milliseconds += keyframe->duration_milliseconds;
    }
    return total_milliseconds;
}

extern bool duplicate_recursive_tag_block(s_tag_block const * source, long source_index, s_tag_block * destination, long destination_index);

bool cui_definitions_postprocess_animation_component(
    s_cui_animation_component_definition * animation_component_definition,
    s_cui_animation_component_definition const * base_definition, bool for_editor)
{
    typedef s_cui_animation_component_property_real_definition t_real_property;
    typedef s_cui_animation_component_property_argb_color_definition t_color_property;
    assert_tag_debug_untracked_jul_11_2011(1192, animation_component_definition);
    animation_component_definition->total_milliseconds = 0;
    cui_tag_block_sort(&animation_component_definition->real_properties,
        s_animation_component_property_definition_comparator<t_real_property>());
    cui_tag_block_sort(&animation_component_definition->argb_color_properties,
        s_animation_component_property_definition_comparator<t_color_property>());
    if (!for_editor && base_definition)
    {
        unsigned char real_property_changes = 0;
        unsigned char color_property_changes = 0;
        for (long i = 0; i < base_definition->real_properties.count; ++i)
        {
            t_real_property const * property = static_cast<t_real_property const *>(
                tag_block_get_element_with_size(&base_definition->real_properties, i, sizeof(t_real_property)));
            long property_index = find_animation_component_property_linear<t_real_property>(
                &animation_component_definition->real_properties, property->property_name);
            if (property_index == NONE)
            {
                property_index = tag_block_add_element(&animation_component_definition->real_properties);
                if (property_index != NONE)
                {
                    if (duplicate_recursive_tag_block(&base_definition->real_properties, i,
                        &animation_component_definition->real_properties, property_index))
                    {
                        real_property_changes |= FLAG(0);
                    }
                    else
                    {
                        generate_event(_event_error,
                            "cui:definitions:postprocess_animation_component: failed to duplicate non-overridden real property keyframes");
                    }
                }
                else
                {
                    generate_event(_event_error,
                        "cui:definitions:postprocess_animation_component: failed to add new element to receive duplicate non-overridden real property keyframes");
                }
            }
        }
        for (long i = 0; i < base_definition->argb_color_properties.count; ++i)
        {
            t_color_property const * property = static_cast<t_color_property const *>(
                tag_block_get_element_with_size(&base_definition->argb_color_properties, i, sizeof(t_color_property)));
            long property_index = find_animation_component_property_linear<t_color_property>(
                &animation_component_definition->argb_color_properties, property->property_name);
            if (property_index == NONE)
            {
                property_index = tag_block_add_element(&animation_component_definition->argb_color_properties);
                if (property_index != NONE)
                {
                    if (duplicate_recursive_tag_block(&base_definition->argb_color_properties, i,
                        &animation_component_definition->argb_color_properties, property_index))
                    {
                        color_property_changes |= FLAG(0);
                    }
                    else
                    {
                        generate_event(_event_error,
                            "cui:definitions:postprocess_animation_component: failed to duplicate non-overridden argb color property keyframes");
                    }
                }
                else
                {
                    generate_event(_event_error,
                        "cui:definitions:postprocess_animation_component: failed to add new element to receive duplicate non-overridden argb color property keyframes");
                }
            }
        }
        if (real_property_changes)
            cui_tag_block_sort(&animation_component_definition->real_properties,
                s_animation_component_property_definition_comparator<t_real_property>());
        if (color_property_changes)
            cui_tag_block_sort(&animation_component_definition->argb_color_properties,
                s_animation_component_property_definition_comparator<t_color_property>());
    }
    for (long i = 0; i < animation_component_definition->real_properties.count; ++i)
    {
        t_real_property * property = static_cast<t_real_property *>(
            tag_block_get_element_with_size(&animation_component_definition->real_properties, i, sizeof(t_real_property)));
        property->total_milliseconds = get_keyframes_block_total_milliseconds<s_cui_animation_property_keyframe_value_real_definition>(
            &property->keyframes);
        animation_component_definition->total_milliseconds = MAX(animation_component_definition->total_milliseconds, property->total_milliseconds);
    }
    for (long i = 0; i < animation_component_definition->argb_color_properties.count; ++i)
    {
        t_color_property * property = static_cast<t_color_property *>(
            tag_block_get_element_with_size(&animation_component_definition->argb_color_properties, i, sizeof(t_color_property)));
        property->total_milliseconds = get_keyframes_block_total_milliseconds<s_cui_animation_property_keyframe_value_argb_color_definition>(
            &property->keyframes);
        animation_component_definition->total_milliseconds = MAX(animation_component_definition->total_milliseconds, property->total_milliseconds);
    }
    return true;
}

bool cui_definitions_postprocess_animation(s_cui_animation_definition * animation_definition,
    s_cui_animation_definition const * base_definition, bool for_editor)
{
    assert_tag_debug_untracked_jul_11_2011(1116, animation_definition);
    cui_tag_block_sort(&animation_definition->components, s_animation_component_definition_comparator());
    long index = 0;
    while (index < animation_definition->components.count)
    {
        s_cui_animation_component_definition * component = static_cast<s_cui_animation_component_definition *>(
            tag_block_get_element_with_size(&animation_definition->components, index, sizeof(s_cui_animation_component_definition)));
        s_cui_animation_component_definition const * base_component = base_definition ?
            cui_definitions_find_animation_component(&base_definition->components, component->name) : 0;
        cui_definitions_postprocess_animation_component(component, base_component, for_editor);
        if (!for_editor && !component->real_properties.count && !component->argb_color_properties.count)
            tag_block_delete_element(&animation_definition->components, index);
        else
            ++index;
    }
    return true;
}

bool cui_definitions_postprocess_component_properties(s_cui_component_properties_definition * properties, bool for_editor)
{
    if (!for_editor)
    {
        delete_pseudo_properties<s_cui_property_value_long_definition>(&properties->properties.long_properties);
        delete_pseudo_properties<s_cui_property_value_real_definition>(&properties->properties.real_properties);
        delete_pseudo_properties<s_cui_property_value_string_id_definition>(&properties->properties.string_id_properties);
        delete_pseudo_properties<s_cui_property_value_tag_reference_definition>(&properties->properties.tag_reference_properties);
        delete_pseudo_properties<s_cui_property_value_text_definition>(&properties->properties.string_properties);
        delete_pseudo_properties<s_cui_property_value_argb_color_definition>(&properties->properties.argb_color_properties);
    }
    return true;
}

bool cui_definitions_postprocess_overlay(s_cui_overlay_definition * overlay_definition,
    s_cui_overlay_definition const * base_definition, bool for_editor)
{
    assert_tag_debug_untracked_jul_11_2011(1023, overlay_definition);
    cui_tag_block_sort(&overlay_definition->component_properties, s_component_properties_definition_comparator());
    long index = 0;
    while (index < overlay_definition->component_properties.count)
    {
        s_cui_component_properties_definition * properties = static_cast<s_cui_component_properties_definition *>(
            tag_block_get_element_with_size(&overlay_definition->component_properties, index, sizeof(s_cui_component_properties_definition)));
        cui_definitions_postprocess_component_properties(properties, for_editor);
        if (!for_editor && !properties->properties.long_properties.count && !properties->properties.real_properties.count &&
            !properties->properties.string_id_properties.count && !properties->properties.tag_reference_properties.count &&
            !properties->properties.string_properties.count && !properties->properties.argb_color_properties.count)
        {
            tag_block_delete_element(&overlay_definition->component_properties, index);
        }
        else
        {
            ++index;
        }
    }

    cui_tag_block_sort(&overlay_definition->animations, s_animation_definition_comparator());
    for (long i = 0; i < overlay_definition->animations.count; ++i)
    {
        s_cui_animation_definition * animation = static_cast<s_cui_animation_definition *>(
            tag_block_get_element_with_size(&overlay_definition->animations, i, sizeof(s_cui_animation_definition)));
        s_cui_animation_definition const * base_animation_definition = base_definition ?
            cui_definitions_find_animation(&base_definition->animations, animation->name) : 0;
        cui_definitions_postprocess_animation(animation, base_animation_definition, for_editor);
    }
    return true;
}

enum e_scenario_type;
extern e_scenario_type global_scenario_get_type(unsigned short * flags);

bool cui_definitions_postprocess_screen(s_cui_component_screen_definition * screen_definition, bool for_editor)
{
    assert_tag_debug_untracked_jul_11_2011(928, screen_definition);
    tag_block_delete_all_elements(&screen_definition->component_data);
    for (long i = 0; i < screen_definition->components.count; ++i)
    {
        s_cui_component_definition const * component = static_cast<s_cui_component_definition const *>(
            tag_block_get_element_with_size(&screen_definition->components, i, sizeof(s_cui_component_definition)));
        if (component)
        {
            long index = tag_block_add_element(&screen_definition->component_data);
            if (index != NONE)
            {
                s_cui_component_index_definition * component_index = static_cast<s_cui_component_index_definition *>(
                    tag_block_get_element_with_size(&screen_definition->component_data, index, sizeof(s_cui_component_index_definition)));
                if (component_index)
                {
                    component_index->name = component->name;
                    component_index->component_definition_index = static_cast<short>(i);
                }
            }
        }
    }
    cui_tag_block_sort(&screen_definition->component_data, s_component_index_definition_comparator());

    if (!for_editor && global_scenario_get_type(0) == 2)
    {
        // Retain the second increment for accepted overlays used by the retail build.
        for (long index = 0; index < screen_definition->overlays.count; ++index)
        {
            s_cui_overlay_definition const * overlay = static_cast<s_cui_overlay_definition const *>(
                tag_block_get_element_with_size(&screen_definition->overlays, index, sizeof(s_cui_overlay_definition)));
            if ((overlay->resolution != k_cui_default_resolution && overlay->resolution != 0x20048) ||
                overlay->theme != k_cui_default_theme)
                tag_block_delete_element(&screen_definition->overlays, index);
            else
                ++index;
        }
    }
    cui_tag_block_sort(&screen_definition->overlays, s_overlay_definition_comparator());
    s_cui_overlay_definition * default_overlay = cui_definitions_find_overlay(
        &screen_definition->overlays, k_cui_default_resolution, k_cui_default_theme);
    if (default_overlay)
        cui_definitions_postprocess_overlay(default_overlay, 0, for_editor);
    for (long i = 0; i < screen_definition->overlays.count; ++i)
    {
        s_cui_overlay_definition * overlay = static_cast<s_cui_overlay_definition *>(
            tag_block_get_element_with_size(&screen_definition->overlays, i, sizeof(s_cui_overlay_definition)));
        if (overlay->resolution != k_cui_default_resolution || overlay->theme != k_cui_default_theme)
            cui_definitions_postprocess_overlay(overlay, default_overlay, for_editor);
    }
    if (!for_editor)
        tag_block_delete_all_elements(&screen_definition->overlay_data);
    cui_tag_block_sort(&screen_definition->bindings, s_property_binding_definition_comparator());
    cui_tag_block_sort(&screen_definition->binding_data,
        s_binding_conversion_definition_comparator<s_cui_binding_conversion_long_comparison_definition>());
    return true;
}
