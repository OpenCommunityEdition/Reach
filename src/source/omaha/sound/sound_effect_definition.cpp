#include "omaha\sound\sound_effect_definition.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\tag_field_locator.h"

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\sound\\sound_effect_definition.cpp"

static long const k_time_string_id = 0x1B5;

bool convert_legacy_sound_effect_override(unsigned long, s_tag_field const *, long, long, void *, s_tag_field const *, long, long, void *);
bool create_default_sound_effect_override(void *);
bool create_sound_effect_template_parameter(void *);
bool create_sound_effect_template_sound_input(void *);

char const *sound_effect_input_string_list_definition_strings[] = { "time", "scale", "rolloff" };
s_string_list_definition sound_effect_input_string_list_definition =
{
    "sound_effect_input_string_list_definition", 3, sound_effect_input_string_list_definition_strings,
    NULL, NULL, { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 52 }
};

s_tag_field g_sound_effect_override_parameters_fields_v1[] =
{
    { _field_string_id, "name" },
    { _field_long_integer, "integer value" },
    { _field_real, "real value" },
    { _field_terminator }
};

s_tag_field g_sound_effect_override_parameters_fields_v2[] =
{
    { _field_string_id, "name" },
    { _field_string_id, "input", &sound_effect_input_string_list_definition, (void const *)'fnin' },
    { _field_string_id, "range", &sound_effect_input_string_list_definition, (void const *)'fnir' },
    { _field_real, "time period: seconds", NULL, (void const *)'fn**' },
    { _field_long_integer, "integer value" },
    { _field_real, "real value" },
    { _field_custom, NULL, NULL, (void const *)-1 },
    { _field_struct, "function value", &mapping_function },
    { _field_terminator }
};

static s_tag_struct_definition sound_effect_override_parameter_field_set[] =
{
    declare_legacy_field_set(g_sound_effect_override_parameters_fields_v1, "g_sound_effect_override_parameters_fields_v1",
        sizeof(s_sound_effect_override_parameter_v1), 0, -1, convert_legacy_sound_effect_override),
    declare_legacy_field_set(g_sound_effect_override_parameters_fields_v2, "g_sound_effect_override_parameters_fields_v2",
        sizeof(s_sound_effect_override_parameter), 0, -1, NULL)
};

static s_tag_struct_legacy_vtable const sound_effect_component_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const sound_effect_component_block_struct_definition_fixup = {};
static c_legacy_tag_struct_vtable_shim sound_effect_component_block_struct_definition_vtable_shim(
    &sound_effect_component_block_struct_definition_vtable, &sound_effect_component_block_struct_definition_fixup);

static s_tag_struct_legacy_vtable sound_effect_override_parameters_block_struct_definition_vtable = { NULL, NULL, create_default_sound_effect_override };
static s_tag_struct_manual_fixup_definition const sound_effect_override_parameters_block_struct_definition_fixup = {};
static c_legacy_tag_struct_vtable_shim sound_effect_override_parameters_block_struct_definition_vtable_shim(
    &sound_effect_override_parameters_block_struct_definition_vtable, &sound_effect_override_parameters_block_struct_definition_fixup);

static s_tag_struct_legacy_vtable const sound_effect_overrides_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const sound_effect_overrides_block_struct_definition_fixup = {};
static c_legacy_tag_struct_vtable_shim sound_effect_overrides_block_struct_definition_vtable_shim(
    &sound_effect_overrides_block_struct_definition_vtable, &sound_effect_overrides_block_struct_definition_fixup);

static s_tag_struct_legacy_vtable const sound_effect_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const sound_effect_struct_definition_fixup = {};
static c_legacy_tag_struct_vtable_shim sound_effect_struct_definition_vtable_shim(
    &sound_effect_struct_definition_vtable, &sound_effect_struct_definition_fixup);

static s_tag_struct_legacy_vtable sound_effect_template_parameter_block_struct_definition_vtable = { NULL, NULL, create_sound_effect_template_parameter };
static s_tag_struct_manual_fixup_definition const sound_effect_template_parameter_block_struct_definition_fixup = {};
static c_legacy_tag_struct_vtable_shim sound_effect_template_parameter_block_struct_definition_vtable_shim(
    &sound_effect_template_parameter_block_struct_definition_vtable, &sound_effect_template_parameter_block_struct_definition_fixup);

static s_tag_struct_legacy_vtable const sound_effect_templates_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const sound_effect_templates_block_struct_definition_fixup = {};
static c_legacy_tag_struct_vtable_shim sound_effect_templates_block_struct_definition_vtable_shim(
    &sound_effect_templates_block_struct_definition_vtable, &sound_effect_templates_block_struct_definition_fixup);

static s_tag_struct_legacy_vtable sound_effect_template_additional_sound_input_block_struct_definition_vtable = { NULL, NULL, create_sound_effect_template_sound_input };
static s_tag_struct_manual_fixup_definition const sound_effect_template_additional_sound_input_block_struct_definition_fixup = {};
static c_legacy_tag_struct_vtable_shim sound_effect_template_additional_sound_input_block_struct_definition_vtable_shim(
    &sound_effect_template_additional_sound_input_block_struct_definition_vtable, &sound_effect_template_additional_sound_input_block_struct_definition_fixup);

static s_tag_struct_legacy_vtable const sound_effect_template_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const sound_effect_template_struct_definition_fixup = {};
static c_legacy_tag_struct_vtable_shim sound_effect_template_struct_definition_vtable_shim(
    &sound_effect_template_struct_definition_vtable, &sound_effect_template_struct_definition_fixup);

static long const k_sound_effect_override_parameter_version = 1;
static s_tag_struct_definition sound_effect_override_parameters_block_struct_definition =
{
    "sound_effect_override_parameters_block", "sound_effect_override_parameters_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 175,
    { { 0xEC26EA0E, 0xBFC34134, 0xA6C94143, 0xCF9B3F78 } },
    sound_effect_override_parameter_field_set[k_sound_effect_override_parameter_version].fields,
    sound_effect_override_parameter_field_set[k_sound_effect_override_parameter_version].struct_size,
    sound_effect_override_parameter_field_set[k_sound_effect_override_parameter_version].size_string,
    sound_effect_override_parameter_field_set[k_sound_effect_override_parameter_version].alignment_bits,
    (unsigned long)-1, -1, NULL,
    k_sound_effect_override_parameter_version, sound_effect_override_parameter_field_set, k_sound_effect_override_parameter_version + 1,
    k_sound_effect_override_parameter_version > 0 ? &sound_effect_override_parameter_field_set[k_sound_effect_override_parameter_version - 1] : NULL,
    false, &sound_effect_override_parameters_block_struct_definition_vtable_shim
};

extern s_tag_reference_definition global_sound_and_looping_sound_reference;
extern s_tag_block_definition g_null_block;

static char const *sound_effect_component_flag_names[] =
{
    "don't play at start", "play on stop", "play alternate", "sync with origin looping sound"
};

static s_string_list_definition sound_effect_component_flags =
{
    "sound_effect_component_flags", 4, sound_effect_component_flag_names,
    NULL, NULL, { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 61 }
};

static s_tag_field sound_effect_component_fields[] =
{
    { _field_tag_reference, "sound^", &global_sound_and_looping_sound_reference },
    { _field_real, "gain:dB#additional attenuation to sound", NULL, (void const *)'+dB+' },
    { (e_tag_field)13, "flags", &sound_effect_component_flags },
    { _field_terminator }
};

static s_tag_struct_definition sound_effect_component_block_struct_definition =
{
    "sound_effect_component_block", "sound_effect_component_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 69,
    { { 0xA4A3D138, 0x566D48A0, 0x88AEB28B, 0x5913927F } },
    sound_effect_component_fields, sizeof(s_sound_effect_component_definition),
    "sizeof(s_sound_effect_component_definition)", 0,
    (unsigned long)-1, -1, NULL, 0, NULL, 0, NULL, false,
    &sound_effect_component_block_struct_definition_vtable_shim
};

static s_tag_block_definition sound_effect_component_block =
{
    "sound_effect_component_block", "sound_effect_component_block",
    16, "k_maximum_number_of_sound_effect_components", &sound_effect_component_block_struct_definition
};

static s_tag_block_definition sound_effect_override_parameters_block =
{
    "sound_effect_override_parameters_block", "sound_effect_override_parameters_block",
    128, "k_maximum_number_of_sound_effect_parameters", &sound_effect_override_parameters_block_struct_definition
};

static s_tag_field sound_effect_overrides_fields[] =
{
    { _field_string_id, "name" },
    { _field_block, "overrides", &sound_effect_override_parameters_block },
    { _field_terminator }
};

static s_tag_struct_definition sound_effect_overrides_block_struct_definition =
{
    "sound_effect_overrides_block", "sound_effect_overrides_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 181,
    { { 0xD9CF12E6, 0x0F1C4C2F, 0xBDB2AFEC, 0xDEBFA826 } },
    sound_effect_overrides_fields, sizeof(s_sound_effect_override_collection),
    "sizeof(s_sound_effect_override_collection)", 0,
    (unsigned long)-1, -1, NULL, 0, NULL, 0, NULL, false,
    &sound_effect_overrides_block_struct_definition_vtable_shim
};

static s_tag_block_definition sound_effect_overrides_block =
{
    "sound_effect_overrides_block", "sound_effect_overrides_block",
    128, "128", &sound_effect_overrides_block_struct_definition
};

static s_tag_data_definition sound_effect_hardware_format_data_definition =
{
    "sound_effect_hardware_format_data_definition", 0, 2, 1024, "k_maximum_sound_effect_hardware_format_size"
};

s_tag_reference_definition sound_effect_template_reference = { 0, '<fx>', NULL };

static s_tag_field sound_effect_fields[] =
{
    { _field_custom, "sound effect", (void const *)'ssfx', (void const *)'tmpl' },
    { _field_tag_reference, "template!", &sound_effect_template_reference },
    { _field_block, "components", &sound_effect_component_block },
    { _field_block, "template overrides!", &sound_effect_overrides_block },
    { _field_data, "hardware format!", &sound_effect_hardware_format_data_definition },
    { _field_block, "platform effect!", &g_null_block },
    { _field_terminator }
};

s_tag_struct_definition sound_effect_struct_definition =
{
    "sound_effect_struct_definition", "sound_effect_struct_definition",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 190,
    { { 0xDDEAC512, 0x7C2646FE, 0xB674EE36, 0x6763C486 } },
    sound_effect_fields, sizeof(s_sound_effect_definition),
    "sizeof(s_sound_effect_definition)", 0,
    'ssfx', -1, NULL, 0, NULL, 0, NULL, false, &sound_effect_struct_definition_vtable_shim
};

static char const *sound_effect_template_type_names[] = { "integer", "real", "filter type" };
static s_string_list_definition sound_effect_template_type_enum_definition =
{
    "sound_effect_template_type_enum_definition", 3, sound_effect_template_type_names,
    NULL, NULL, { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 203 }
};

static char const *sound_effect_template_parameter_flag_names[] = { "expose as function" };
static s_string_list_definition sound_effect_template_parameter_flags_definition =
{
    "sound_effect_template_parameter_flags_definition", 1, sound_effect_template_parameter_flag_names,
    NULL, NULL, { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 210 }
};

static char const *sound_effect_template_flag_names[] = { "use high level parameters", "custom parameters" };
static s_string_list_definition sound_effect_template_flags_definition =
{
    "sound_effect_template_flags_definition", 2, sound_effect_template_flag_names,
    NULL, NULL, { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 215 }
};

static s_tag_field sound_effect_template_parameter_fields[] =
{
    { _field_string_id, "name" },
    { _field_enum, "type", &sound_effect_template_type_enum_definition },
    { _field_word_flags, "flags", &sound_effect_template_parameter_flags_definition },
    { _field_long_integer, "hardware offset" },
    { _field_long_integer, "default enum integer value" },
    { _field_real, "default scalar value" },
    { _field_custom, NULL, NULL, (void const *)-1 },
    { _field_struct, "default function", &mapping_function },
    { _field_real, "minimum scalar value" },
    { _field_real, "maximum scalar value" },
    { _field_terminator }
};

static s_tag_struct_definition sound_effect_template_parameter_block_struct_definition =
{
    "sound_effect_template_parameter_block", "sound_effect_template_parameter_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 240,
    { { 0x0C097B16, 0x12DF427A, 0xA170402E, 0xBFD48E4F } },
    sound_effect_template_parameter_fields, sizeof(s_sound_effect_template_parameter_definition),
    "sizeof(s_sound_effect_template_parameter_definition)", 0,
    (unsigned long)-1, -1, NULL, 0, NULL, 0, NULL, false,
    &sound_effect_template_parameter_block_struct_definition_vtable_shim
};

static s_tag_block_definition sound_effect_template_parameter_block =
{
    "sound_effect_template_parameter_block", "sound_effect_template_parameter_block",
    128, "k_maximum_number_of_sound_effect_parameters", &sound_effect_template_parameter_block_struct_definition
};

extern s_tag_field g_sound_effect_template_fields[];

static s_tag_struct_definition sound_effect_template_block_field_set[] =
{
    declare_legacy_field_set(g_sound_effect_template_fields, "g_sound_effect_template_fields",
        sizeof(s_sound_effect_template_definition), 0, -1, NULL)
};

static long const k_sound_effect_template_block_version = 0;
static s_tag_struct_definition sound_effect_templates_block_struct_definition =
{
    "sound_effect_templates_block", "sound_effect_templates_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 279,
    { { 0x5C8458F8, 0x94B84560, 0x93EBB56F, 0xA67E6E02 } },
    sound_effect_template_block_field_set[k_sound_effect_template_block_version].fields,
    sound_effect_template_block_field_set[k_sound_effect_template_block_version].struct_size,
    sound_effect_template_block_field_set[k_sound_effect_template_block_version].size_string,
    sound_effect_template_block_field_set[k_sound_effect_template_block_version].alignment_bits,
    (unsigned long)-1, -1, NULL,
    k_sound_effect_template_block_version, sound_effect_template_block_field_set, k_sound_effect_template_block_version + 1,
    k_sound_effect_template_block_version > 0 ? &sound_effect_template_block_field_set[k_sound_effect_template_block_version - 1] : NULL,
    false, &sound_effect_templates_block_struct_definition_vtable_shim
};

static s_tag_data_definition sound_effect_template_explanation =
{
    "sound_effect_template_explanation", 10, 0, 64 * 1024, "64*k_kilo"
};

static s_tag_block_definition sound_effect_templates_block =
{
    "sound_effect_templates_block", "sound_effect_templates_block",
    8, "k_maximum_number_of_sound_effect_templates", &sound_effect_templates_block_struct_definition
};

s_tag_field g_sound_effect_template_fields[] =
{
    { _field_string_id, "dsp effect" },
    { _field_explanation, "WARNING", "DON'T MODIFY THIS TAG UNLESS YOU KNOW WHAT YOU ARE DOING" },
    { _field_data, "explanation", &sound_effect_template_explanation },
    { (e_tag_field)13, "flags", &sound_effect_template_flags_definition },
    { _field_short_integer, "dsp state offset!" },
    { _field_short_integer, "dsp state size!" },
    { _field_block, "parameters", &sound_effect_template_parameter_block },
    { _field_terminator }
};

static s_tag_field sound_effect_template_additional_sound_input_fields[] =
{
    { _field_string_id, "dsp effect" },
    { _field_custom, NULL, NULL, (void const *)-1 },
    { _field_struct, "low frequency sound", &mapping_function },
    { _field_real, "time period: seconds", NULL, (void const *)'fn**' },
    { _field_terminator }
};

s_tag_struct_definition sound_effect_template_additional_sound_input_block_struct_definition =
{
    "sound_effect_template_additional_sound_input_block", "sound_effect_template_additional_sound_input_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 313,
    { { 0xC146FB4E, 0x44454229, 0xB830C667, 0x1A9F31F0 } },
    sound_effect_template_additional_sound_input_fields, sizeof(s_sound_effect_template_sound_input_definition),
    "sizeof(s_sound_effect_template_sound_input_definition)", 0,
    (unsigned long)-1, -1, NULL, 0, NULL, 0, NULL, false,
    &sound_effect_template_additional_sound_input_block_struct_definition_vtable_shim
};

s_tag_block_definition sound_effect_template_additional_sound_input_block =
{
    "sound_effect_template_additional_sound_input_block", "sound_effect_template_additional_sound_input_block",
    1, "1", &sound_effect_template_additional_sound_input_block_struct_definition
};

static s_tag_field sound_effect_template_collection_fields[] =
{
    { _field_block, "template collection", &sound_effect_templates_block },
    { _field_string_id, "internal dsp effect name{input effect name}" },
    { _field_block, "additional sound inputs", &sound_effect_template_additional_sound_input_block },
    { _field_terminator }
};

static s_tag_struct_definition sound_effect_template_struct_definition =
{
    "sound_effect_template_struct_definition", "sound_effect_template_struct_definition",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 333,
    { { 0xAB4E33F8, 0x77314AE8, 0x9EC2A912, 0x98B0CCCD } },
    sound_effect_template_collection_fields, sizeof(s_sound_effect_template_collection),
    "sizeof(struct s_sound_effect_template_collection)", 0,
    (unsigned long)-1, -1, NULL, 0, NULL, 0, NULL, false,
    &sound_effect_template_struct_definition_vtable_shim
};

s_tag_block_definition sound_effect_template_block =
{
    "sound_effect_template_block", "sound_effect_template_block", 1, "1", &sound_effect_template_struct_definition
};

s_tag_group_legacy_vtable legacy_sound_effect_template_vtable = {};
s_tag_group_stream_definition legacy_sound_effect_template_stream_definition = {};
s_tag_group_sync_definition legacy_sound_effect_template_xsync_declaration = {};
c_legacy_tag_group_vtable_shim legacy_sound_effect_template_vtable_shim(
    &legacy_sound_effect_template_vtable, &legacy_sound_effect_template_stream_definition,
    &legacy_sound_effect_template_xsync_declaration);

s_tag_group sound_effect_template_group =
{
    "sound_effect_template", 2, '<fx>', (unsigned long)-1, 1, false,
    &legacy_sound_effect_template_vtable_shim, &sound_effect_template_block
};

bool convert_legacy_sound_effect_override(unsigned long struct_tag,
    s_tag_field const *old_fields, long old_count, long old_element_size, void *old_elements,
    s_tag_field const *new_fields, long new_count, long new_element_size, void *new_elements)
{
    assert_tag_debug_untracked_jul_11_2011(122, old_fields==g_sound_effect_override_parameters_fields_v1);
    assert_tag_debug_untracked_jul_11_2011(123, new_fields==g_sound_effect_override_parameters_fields_v2);
    assert_tag_debug_untracked_jul_11_2011(124, old_count==1);
    assert_tag_debug_untracked_jul_11_2011(125, new_count==1);
    assert_tag_debug_untracked_jul_11_2011(126, old_count==new_count);
    assert_tag_debug_untracked_jul_11_2011(127, old_element_size==sizeof(s_sound_effect_override_parameter_v1));
    assert_tag_debug_untracked_jul_11_2011(128, new_element_size==sizeof(s_sound_effect_override_parameter));

    bool success = true;
    s_sound_effect_override_parameter_v1 const *source = (s_sound_effect_override_parameter_v1 const *)old_elements;

    {
        s_sound_effect_override_parameter *new_parameter = (s_sound_effect_override_parameter *)new_elements;
        new_parameter->integer_value = source->integer_value;
        new_parameter->real_value = source->real_value;

        c_function_definition_editor editor(&new_parameter->function_value);
        editor.set_function_type(c_function_definition::_function_type_constant);
        editor.set_color_graph_type(c_function_definition::_color_graph_type_scalar);
        editor.set_constant(0, source->integer_value ? (float)source->integer_value :
            (source->real_value ? source->real_value : 0.0f));
        new_parameter->input = k_time_string_id;
        new_parameter->time_period = 1.0f;
        new_parameter->name = source->name;
    }

    return success;
}

bool create_default_sound_effect_override(void *element)
{
    s_sound_effect_override_parameter *parameter = (s_sound_effect_override_parameter *)element;
    parameter->time_period = 1.0f;
    parameter->input = k_time_string_id;
    return true;
}

bool create_sound_effect_template_parameter(void *element)
{
    s_sound_effect_template_parameter_definition *definition = (s_sound_effect_template_parameter_definition *)element;
    {
        c_function_definition_editor editor(&definition->default_function);
        editor.set_function_type(c_function_definition::_function_type_constant);
        editor.set_ranged(false);
    }
    return true;
}

bool create_sound_effect_template_sound_input(void *element)
{
    s_sound_effect_template_sound_input_definition *definition = (s_sound_effect_template_sound_input_definition *)element;
    {
        c_function_definition_editor editor(&definition->low_frequency_sound);
        editor.set_function_type(c_function_definition::_function_type_periodic);
        editor.set_ranged(false);
        editor.set_function_index(0, 2);
        editor.set_amplitude_range_min(0, 0.0f);
        editor.set_amplitude_range_max(0, 1.0f);
        editor.set_clamp_range_min(0.0f);
        editor.set_clamp_range_max(1.0f);
    }
    definition->time_period = 1.0f;
    return true;
}
