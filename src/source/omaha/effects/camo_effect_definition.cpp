/* ---------- headers */

#include "omaha\effects\camo_effect_definition.h"

#include "omaha\math\random_math.h"
#include "omaha\objects\objects.h"
#include "graphicslib\render_time.h"
#include "omaha\tag_files\tag_field_locator.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_group_series.h"

/* ---------- constants */

#define __CAMO_FILE__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\effects\\camo_effect_definition.cpp"

enum
{
    k_string_id_render_time = 0x1B6,
    k_string_id_event_time = 0x4AA,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_field camo_scalar_function_fields[] =
{
    { _field_string_id, "Input Variable!", NULL, (void const *)'fnin' },
    { _field_string_id, "Range Variable!", NULL, (void const *)'fnir' },
    { _field_custom, NULL, NULL, (void const *)-1 },
    { _field_struct, "Mapping", &mapping_function, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_legacy_vtable const camo_scalar_function_struct_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const camo_scalar_function_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim camo_scalar_function_struct_vtable_shim(
    &camo_scalar_function_struct_legacy_vtable,
    &camo_scalar_function_struct_manual_fixup);

static s_tag_struct_definition camo_scalar_function_struct =
{
    "camo_scalar_function_struct",
    "camo_scalar_function_struct",
    __CAMO_FILE__,
    30,
    { 0xd6e8140f, 0xb16b4278, 0x9b69a726, 0x95b494ac },
    camo_scalar_function_fields,
    sizeof(s_camo_function),
    "sizeof(s_camo_function)",
    0,
    'csxs',
    -1,
    NULL,
    0,
    NULL,
    0,
    NULL,
    false,
    &camo_scalar_function_struct_vtable_shim,
};

static char const * camo_flags_strings[] =
{
    "also apply to object children",
};

static s_string_list_definition camo_flags =
{
    "camo_flags",
    NUMBEROF(camo_flags_strings),
    camo_flags_strings,
    NULL,
    NULL,
    { __CAMO_FILE__, 41 },
};

static s_tag_field camo_fields[] =
{
    { _field_explanation, "Active Camo Controls", "", NULL },
    { _field_word_flags, "Flags", &camo_flags, NULL },
    { _field_pad, "KKHKKHKKL", (void const *)2, NULL },
    { _field_struct, "Active Camo Amount", &camo_scalar_function_struct, NULL },
    { _field_struct, "Shadow Amount", &camo_scalar_function_struct, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_legacy_vtable const camo_struct_definition_legacy_vtable =
{
    NULL,
    s_camo_effect_definition::postprocess,
    s_camo_effect_definition::on_new,
    NULL,
    NULL,
    NULL,
    NULL,
};

static s_tag_struct_manual_fixup_definition const camo_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim camo_struct_definition_vtable_shim(
    &camo_struct_definition_legacy_vtable,
    &camo_struct_definition_manual_fixup);

static s_tag_struct_definition camo_struct_definition =
{
    "camo_struct_definition",
    "camo_struct_definition",
    __CAMO_FILE__,
    60,
    { 0xfd484e57, 0xeaa0419e, 0x95ba9341, 0xed21a3d5 },
    camo_fields,
    sizeof(s_camo_effect_definition),
    "sizeof(s_camo_effect_definition)",
    0,
    0xffffffff,
    -1,
    NULL,
    0,
    NULL,
    0,
    NULL,
    false,
    &camo_struct_definition_vtable_shim,
};

s_tag_block_definition camo_block =
{
    "camo_block",
    "camo_block",
    1,
    "1",
    &camo_struct_definition,
};

s_tag_reference_definition global_camo_effect_reference = { 0, CAMO_EFFECT_TAG, NULL };

s_tag_group_legacy_vtable legacy_camo_vtable = {};
s_tag_group_stream_definition legacy_camo_stream_definition = {};
s_tag_group_sync_definition legacy_camo_xsync_declaration = {};

c_legacy_tag_group_vtable_shim legacy_camo_vtable_shim(
    &legacy_camo_vtable,
    &legacy_camo_stream_definition,
    &legacy_camo_xsync_declaration);

s_tag_group camo_group =
{
    "camo",
    2,
    CAMO_EFFECT_TAG,
    0xffffffff,
    1,
    false,
    &legacy_camo_vtable_shim,
    &camo_block,
};

/* ---------- public code */

bool s_camo_effect_definition::on_new(void * address)
{
    s_camo_effect_definition * definition = static_cast<s_camo_effect_definition *>(address);
    init_scalar_function(&definition->active_camo_amount, 0.0f, 1.0f);
    return true;
}

void init_scalar_function(s_camo_function * function, float minimum, float maximum)
{
    c_function_definition_editor editor(&function->mapping);
    editor.set_color_graph_type(c_function_definition::_color_graph_type_scalar);
    editor.set_function_type(c_function_definition::_function_type_linear);
    editor.calc_default_values();
    editor.set_control_point_y(0, 0, 0.0f);
    editor.set_control_point_y(0, 1, 1.0f);
    editor.set_clamp_range_min(minimum);
    editor.set_clamp_range_max(maximum);
}

bool s_camo_effect_definition::postprocess(long tag_index, void * address, bool new_tag)
{
    return true;
}

void s_camo_effect_definition::evaluate(long object_index, float event_time, long * out_camo, long * out_shadow) const
{
    s_camo_function_state state;
    state.object_index = object_index;
    state.render_time = g_render_time.game_delta_time;
    state.event_time = event_time;

    float camo = eval_scalar_function(&active_camo_amount, &state);
    float shadow = eval_scalar_function(&shadow_amount, &state);
    *out_shadow = static_cast<long>(shadow * 255.0f + 0.5f);
    *out_camo = static_cast<long>(camo * 255.0f + 0.5f);
}

float eval_scalar_function(s_camo_function const * function, s_camo_function_state const * state)
{
    float function_input = state->eval_string_id(function->input_variable, g_render_time.four_hour_time);
    float range = state->eval_string_id(function->range_variable, _real_random(get_local_random_seed_address(), NULL, __CAMO_FILE__, 160));
    return function->mapping.evaluate_scalar(function_input, range);
}

float s_camo_function_state::eval_string_id(long string_id, float default_value) const
{
    float result = default_value;
    switch (string_id)
    {
    case 0:
        break;
    case k_string_id_render_time:
        result = render_time;
        break;
    case k_string_id_event_time:
        result = event_time;
        break;
    default:
        if (object_index != NONE)
            result = object_get_function_value_simple(object_index, string_id, NONE);
        break;
    }
    return result;
}

/* ---------- private code */
