#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\effects\\material_effect_definitions.cpp"

/* ---------- headers */

#include <string.h>

#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries_strings.h"
#include "foundation\baselib\algorithms\qsort.h"
#include "omaha\effects\effect_definitions.h"
#include "omaha\effects\material_effects.h"
#include "omaha\effects\material_effect_definitions.h"
#include "omaha\game\materials.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

bool prune_global_material_effects;

char const * material_effect_names_v2[] =
{
    "walk",
    "run",
    "sliding",
    "shuffle",
    "jump",
    "jump land",
    "sprint",
    "body fall",
    "jump land hard",
    "bipde unused 2",
    "collision small",
    "collision medium",
    "collision large",
    "grinding",
    "rolling",
    "impact/detonate (projectile)",
    "fizzle (projectile)",
    "overpenetrate (projectile)",
    "attach (projectile)",
    "bounce (projectile)",
    "ricochet/bounce dud (projectile)",
    "collision damage",
    "melee impact",
    "melee explosion",
    "sweetener default",
    "sweetener enabled",
};

extern s_tag_reference_definition global_effect_reference;
extern s_tag_reference_definition global_sound_and_looping_sound_reference;

s_tag_reference_definition global_material_effects_reference =
{
    0,
    k_material_effects_tag,
    NULL,
};

static unsigned long global_material_effects_group_tags[] =
{
    k_sound_tag,
    k_looping_sound_tag,
    k_effect_tag,
    static_cast<unsigned long>(NONE),
};

static s_tag_reference_definition material_effect_tag_reference =
{
    8,
    static_cast<unsigned long>(NONE),
    global_material_effects_group_tags,
};

static char const * const sweetener_mode_enum_strings[] =
{
    "sweetener default",
    "sweetener enabled",
    "sweetener disabled",
};

static s_string_list_definition sweetener_mode_enum =
{
    "sweeneter_mode_enum",
    NUMBEROF(sweetener_mode_enum_strings),
    sweetener_mode_enum_strings,
    NULL,
    NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 344 },
};

static s_tag_field material_effect_material_block_old_v1_fields[] =
{
    { _field_tag_reference, "effect", &global_effect_reference, NULL },
    { _field_tag_reference, "sound", &global_sound_and_looping_sound_reference, NULL },
    { _field_string_id, "material name", NULL, NULL },
    { _field_skip, "RPEQHV", reinterpret_cast<void const *>(4), NULL },
    { _field_char_enum, "sweetener mode", &sweetener_mode_enum, NULL },
    { _field_pad, "QVND", reinterpret_cast<void const *>(3), NULL },
    { _field_pad, "U", reinterpret_cast<void const *>(4), NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_legacy_vtable material_effect_material_block_old_v1_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition material_effect_material_block_old_v1_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim material_effect_material_block_old_v1_struct_definition_vtable_shim(&material_effect_material_block_old_v1_struct_definition_legacy_vtable, &material_effect_material_block_old_v1_struct_definition_manual_fixup);

static s_tag_struct_definition material_effect_material_block_old_v1_struct_definition =
{
    "material_effect_material_block_old_v1",
    "material_effect_material_block_old_v1",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    366,
    { 0xF5C3FC97, 0xA1FF4CF5, 0xBE1D1730, 0x4508268A },
    material_effect_material_block_old_v1_fields,
    sizeof(s_material_effect_material_old),
    "sizeof(s_material_effect_material_old_v1)",
    0,
    static_cast<unsigned long>(NONE),
    NONE,
    NULL,
    0,
    NULL,
    0,
    NULL,
    false,
    &material_effect_material_block_old_v1_struct_definition_vtable_shim,
};

static s_tag_block_definition material_effect_material_block_old_v1 =
{
    "material_effect_material_block_old_v1",
    "material_effect_material_block_old_v1",
    33,
    "33",
    &material_effect_material_block_old_v1_struct_definition,
};

static s_tag_field old_material_effect_material_block_fields[] =
{
    { _field_tag_reference, "effect", &global_effect_reference, NULL },
    { _field_tag_reference, "sound", &global_sound_and_looping_sound_reference, NULL },
    { _field_string_id, "material name^", NULL, NULL },
    { _field_short_integer, "runtime material index!", NULL, NULL },
    { _field_pad, "KTRVUIKB", reinterpret_cast<void const *>(2), NULL },
    { _field_char_enum, "sweetener mode", &sweetener_mode_enum, NULL },
    { _field_pad, "QNGPTA", reinterpret_cast<void const *>(3), NULL },
    { _field_useless_pad, NULL, reinterpret_cast<void const *>(4), NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_legacy_vtable old_material_effect_material_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition old_material_effect_material_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim old_material_effect_material_block_struct_definition_vtable_shim(&old_material_effect_material_block_struct_definition_legacy_vtable, &old_material_effect_material_block_struct_definition_manual_fixup);

static s_tag_struct_definition old_material_effect_material_block_struct_definition =
{
    "old_material_effect_material_block",
    "old_material_effect_material_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    384,
    { 0x4F36A27D, 0x89FD4598, 0x8E5E3AD5, 0xF3F90ADA },
    old_material_effect_material_block_fields,
    sizeof(s_material_effect_material),
    "sizeof(s_material_effect_material_old)",
    0,
    static_cast<unsigned long>(NONE),
    NONE,
    NULL,
    0,
    NULL,
    0,
    NULL,
    false,
    &old_material_effect_material_block_struct_definition_vtable_shim,
};

static s_tag_block_definition old_material_effect_material_block =
{
    "old_material_effect_material_block",
    "old_material_effect_material_block",
    33,
    "33",
    &old_material_effect_material_block_struct_definition,
};

static s_tag_field material_effect_material_fields_v1[] =
{
    { _field_tag_reference, "tag (effect or sound)", &material_effect_tag_reference, NULL },
    { _field_string_id, "material name^", NULL, NULL },
    { _field_short_integer, "runtime material index!", NULL, NULL },
    { _field_char_enum, "sweetener mode", &sweetener_mode_enum, NULL },
    { _field_pad, "DR", reinterpret_cast<void const *>(1), NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_field material_effect_material_fields_v2[] =
{
    { _field_tag_reference, "tag (effect or sound)", &material_effect_tag_reference, NULL },
    { _field_tag_reference, "secondary tag (effect or sound)", &material_effect_tag_reference, NULL },
    { _field_string_id, "material name^", NULL, NULL },
    { _field_short_integer, "runtime material index!", NULL, NULL },
    { _field_char_enum, "sweetener mode", &sweetener_mode_enum, NULL },
    { _field_pad, "L", reinterpret_cast<void const *>(1), NULL },
    { static_cast<e_tag_field>(0x14), "max_visibility_distance#manual override for the max distance this effect can be from the camera and still be rendered (not valid for sounds).", NULL, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition material_effect_material_field_set[] =
{
    declare_legacy_field_set(material_effect_material_fields_v1, "material_effect_material_fields_v1", sizeof(s_material_effect_material_v1), 0, NONE, material_effect_material_convert_from_v1),
    declare_legacy_field_set(material_effect_material_fields_v2, "material_effect_material_fields_v2", sizeof(s_material_effect_material), 0, NONE, NULL),
};

static s_tag_struct_legacy_vtable material_effect_material_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition material_effect_material_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim material_effect_material_block_struct_definition_vtable_shim(&material_effect_material_block_struct_definition_legacy_vtable, &material_effect_material_block_struct_definition_manual_fixup);

static s_tag_struct_definition material_effect_material_block_struct_definition =
{
    "material_effect_material_block",
    "material_effect_material_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    505,
    { 0x8FCE6765, 0x945C435C, 0x9241DE33, 0xDC8ED887 },
    material_effect_material_field_set[NUMBEROF(material_effect_material_field_set) - 1].fields,
    material_effect_material_field_set[NUMBEROF(material_effect_material_field_set) - 1].struct_size,
    material_effect_material_field_set[NUMBEROF(material_effect_material_field_set) - 1].size_string,
    material_effect_material_field_set[NUMBEROF(material_effect_material_field_set) - 1].alignment_bits,
    static_cast<unsigned long>(NONE),
    NONE,
    NULL,
    NUMBEROF(material_effect_material_field_set) - 1,
    material_effect_material_field_set,
    NUMBEROF(material_effect_material_field_set),
    NUMBEROF(material_effect_material_field_set) > 1 ? &material_effect_material_field_set[NUMBEROF(material_effect_material_field_set) - 2] : NULL,
    false,
    &material_effect_material_block_struct_definition_vtable_shim,
};

static s_tag_block_definition material_effect_material_block =
{
    "material_effect_material_block",
    "material_effect_material_block",
    k_maximum_material_effect_blocks,
    "k_maximum_material_effect_blocks",
    &material_effect_material_block_struct_definition,
};

static s_tag_struct_legacy_vtable material_effect_block_v1_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition material_effect_block_v1_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim material_effect_block_v1_struct_definition_vtable_shim(&material_effect_block_v1_struct_definition_legacy_vtable, &material_effect_block_v1_struct_definition_manual_fixup);

static s_tag_field material_effect_block_v1_fields[] =
{
    { _field_block, "materials", &material_effect_material_block_old_v1, NULL },
    { _field_pad, "YB", reinterpret_cast<void const *>(0x10), NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition material_effect_block_v1_struct_definition =
{
    "material_effect_block_v1",
    "material_effect_block_v1",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    522,
    { 0xA6890397, 0x2D4947BE, 0xB971E1AA, 0x8D63D8EA },
    material_effect_block_v1_fields,
    sizeof(s_material_effect_v1),
    "sizeof(s_material_effect_v1)",
    0,
    static_cast<unsigned long>(NONE),
    NONE,
    NULL,
    0,
    NULL,
    0,
    NULL,
    false,
    &material_effect_block_v1_struct_definition_vtable_shim,
};

static s_tag_block_definition material_effect_block_v1 =
{
    "material_effect_block_v1",
    "material_effect_block_v1",
    k_material_effect_v1_type_count,
    "k_material_effect_v1_type_count",
    &material_effect_block_v1_struct_definition,
};

static s_tag_struct_legacy_vtable material_effect_block_v2_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition material_effect_block_v2_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim material_effect_block_v2_struct_definition_vtable_shim(&material_effect_block_v2_struct_definition_legacy_vtable, &material_effect_block_v2_struct_definition_manual_fixup);

static s_tag_field material_effect_block_v2_fields[] =
{
    { _field_block, "old materials (DO NOT USE)!", &old_material_effect_material_block, NULL },
    { _field_block, "sounds", &material_effect_material_block, NULL },
    { _field_block, "effects", &material_effect_material_block, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition material_effect_block_v2_struct_definition =
{
    "material_effect_block_v2",
    "material_effect_block_v2",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    532,
    { 0xB0032D67, 0x821D41B8, 0xAE3F37AC, 0x6CC0FD16 },
    material_effect_block_v2_fields,
    sizeof(s_material_effect),
    "sizeof(s_material_effect)",
    0,
    static_cast<unsigned long>(NONE),
    NONE,
    NULL,
    0,
    NULL,
    0,
    NULL,
    false,
    &material_effect_block_v2_struct_definition_vtable_shim,
};

static s_tag_block_definition material_effect_block_v2 =
{
    "material_effect_block_v2",
    "material_effect_block_v2",
    k_material_effect_type_count,
    "k_material_effect_type_count",
    &material_effect_block_v2_struct_definition,
};

static s_tag_field material_effects_tags_v1[] =
{
    { _field_block, "effects", &material_effect_block_v1, NULL },
    { _field_pad, "NKLL", reinterpret_cast<void const *>(0x80), NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_field material_effects_tags_v2[] =
{
    { _field_block, "effects", &material_effect_block_v2, NULL },
    { _field_useless_pad, NULL, reinterpret_cast<void const *>(0x80), NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_field material_effects_group_fields[] =
{
    { _field_block, "effects", &material_effect_block_v2, NULL },
    { _field_useless_pad, NULL, reinterpret_cast<void const *>(0x80), NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition material_effects_field_set[] =
{
    declare_legacy_field_set(material_effects_tags_v1, "material_effects_tags_v1", sizeof(s_material_effects_definition_v1), 0, NONE, load_old_material_effects_v1),
    declare_legacy_field_set(material_effects_tags_v2, "material_effects_tags_v2", sizeof(s_material_effects_definition), 0, NONE, NULL),
};

c_tag_group_vtable<c_material_effects_definition_vtable> material_effects_vtable;
c_tag_struct_vtable<c_material_effects_definition_vtable> material_effects_block_struct_struct_vtable;

/* ---------- public code */

char * material_effect_format(long tag_index, __int64 block_index, s_tag_block * block, long event_index, char * buffer, long buffer_size)
{
    assert_tag_debug_untracked_jul_11_2011(110, event_index>=0 && event_index<k_material_effect_type_count);
    return csstrnzcpy(buffer, material_effect_names_v2[event_index], buffer_size);
}

bool material_effect_material_compare_function(void const * a, void const * b, void const * sort_data)
{
    bool result = false;
    s_material_effect_material const * material_a = static_cast<s_material_effect_material const *>(a);
    s_material_effect_material const * material_b = static_cast<s_material_effect_material const *>(b);
    char const * name_a = string_id_get_string_const(material_a->material_name);
    char const * name_b = string_id_get_string_const(material_b->material_name);

    if (material_b->material_name == k_material_effect_default_material_name || material_a->material_name == k_material_effect_invalid_material_name)
    {
        result = true;
    }
    else if (material_a->material_name == k_material_effect_default_material_name || material_b->material_name == k_material_effect_invalid_material_name)
    {
        result = false;
    }
    else
    {
        result = strcmp(name_a, name_b) > 0;
    }

    return result;
}

bool material_effect_block_postprocess(long tag_index, void * element, bool for_editor)
{
    s_tag_block * old_materials = static_cast<s_tag_block *>(element);
    if (!for_editor)
    {
        e_scenario_type scenario_type = global_scenario_try_and_get_type(NULL);
        if (scenario_type == _scenario_type_main_menu)
        {
            tag_block_resize(old_materials, 0);
        }
    }
    return true;
}

bool material_effect_material_convert_from_v1(
    unsigned long struct_tag,
    s_tag_field const * old_fields,
    long old_element_count,
    long old_element_size,
    void * old_elements,
    s_tag_field const * new_fields,
    long new_element_count,
    long new_element_size,
    void * new_elements)
{
    s_material_effect_material_v1 * old_material = static_cast<s_material_effect_material_v1 *>(old_elements);
    s_material_effect_material * new_material = static_cast<s_material_effect_material *>(new_elements);

    tag_reference_copy(&old_material->tag, &new_material->tag);
    new_material->material_name = old_material->material_name;
    new_material->runtime_material_index = old_material->runtime_material_index;
    new_material->sweetener_mode = old_material->sweetener_mode;
    return true;
}

bool load_old_material_effects_v1(
    unsigned long version,
    s_tag_field const * old_fields,
    long old_count,
    long old_element_size,
    void * old_elements,
    s_tag_field const * new_fields,
    long new_count,
    long new_element_size,
    void * new_elements)
{
    assert_tag_debug_untracked_jul_11_2011(596, old_count==new_count);
    vassert_tag_debug_untracked_jul_11_2011(597, old_count==1, "tag_groups can't have more than one instance");
    assert_tag_debug_untracked_jul_11_2011(598, version == 0);
    assert_tag_debug_untracked_jul_11_2011(599, old_element_size == sizeof(struct s_material_effects_definition_v1));
    assert_tag_debug_untracked_jul_11_2011(600, new_element_size == sizeof(struct s_material_effects_definition));

    s_material_effects_definition_v1 * source_effects = static_cast<s_material_effects_definition_v1 *>(old_elements);
    s_material_effects_definition * new_effects = static_cast<s_material_effects_definition *>(new_elements);
    bool has_collision_slot = (source_effects->effects.count > 9 && static_cast<s_material_effect_v1 *>(tag_block_get_element_with_size(&source_effects->effects, 9, sizeof(s_material_effect_v1)))->materials.count > 0) ? true : false;

    for (long old_index = 0; old_index < source_effects->effects.count; old_index++)
    {
        s_material_effect_v1 * old_material_effect = static_cast<s_material_effect_v1 *>(tag_block_get_element_with_size(&source_effects->effects, old_index, sizeof(s_material_effect_v1)));
        if (old_material_effect->materials.count > 0)
        {
            long new_index = NONE;
            switch (old_index)
            {
            case 0:
                new_index = 0;
                break;
            case 1:
                new_index = 1;
                break;
            case 2:
                new_index = 2;
                break;
            case 3:
                new_index = 3;
                break;
            case 4:
                new_index = 4;
                break;
            case 5:
                new_index = 5;
                break;
            case 6:
                new_index = 6;
                break;
            case 8:
                if (!has_collision_slot)
                {
                    new_index = 10;
                }
                break;
            case 9:
                new_index = 10;
                break;
            case 10:
                new_index = 11;
                break;
            case 11:
                new_index = 12;
                break;
            case 12:
                new_index = 13;
                break;
            case 13:
                new_index = 14;
                break;
            default:
                halt_tag_debug_untracked_jul_11_2011(639, "unreachable");
                break;
            }

            if (new_index != NONE)
            {
                while (new_effects->effects.count <= new_index)
                {
                    tag_block_add_element(&new_effects->effects);
                }
                copy_old_material_effect_to_new_material_effect(
                    static_cast<s_material_effect *>(tag_block_get_element_with_size(&new_effects->effects, new_index, sizeof(s_material_effect))),
                    old_material_effect);
            }
        }
        tag_block_delete_all_elements(&old_material_effect->materials);
    }

    tag_block_delete_all_elements(&source_effects->effects);
    return true;
}

void copy_old_material_effect_to_new_material_effect(s_material_effect * new_material_effect, s_material_effect_v1 const * old_material_effect)
{
    assert_tag_debug_untracked_jul_11_2011(568, new_material_effect->old_materials.count==0);

    for (long index = 0; index < old_material_effect->materials.count; index++)
    {
        tag_block_add_element(&new_material_effect->old_materials);
        s_material_effect_material * destination = static_cast<s_material_effect_material *>(tag_block_get_element_with_size(&new_material_effect->old_materials, index, sizeof(s_material_effect_material)));
        s_material_effect_material_old * source = static_cast<s_material_effect_material_old *>(tag_block_get_element_with_size(&old_material_effect->materials, index, sizeof(s_material_effect_material_old)));

        if (source->tag.name_length != 0)
        {
            tag_reference_copy(&source->tag, &destination->tag);
        }
        if (source->secondary_tag.name_length != 0)
        {
            tag_reference_copy(&source->secondary_tag, &destination->secondary_tag);
        }
        destination->material_name = source->material_name;
        destination->runtime_material_index = source->runtime_material_index;
    }
}

e_effect_type get_collision_material_effect_type_from_sweetener_size(long sweetener_size)
{
    assert_tag_debug_untracked_jul_11_2011(714, VALID_INDEX(sweetener_size, k_sweetener_size_count));
    return static_cast<e_effect_type>(sweetener_size + _effect_type_collision_small);
}

bool c_material_effects_definition_vtable::postprocess_tag(long tag_index, bool for_editor)
{
    return material_effect_tag_postprocess(tag_index, for_editor);
}

bool material_effect_tag_postprocess(long tag_index, bool for_editor)
{
    if (!for_editor)
    {
        s_material_effects_definition * definition = static_cast<s_material_effects_definition *>(tag_get(k_material_effects_tag, tag_index));
        long count = definition->effects.count;
        for (e_effect_type effect_type = k_effect_type_first; effect_type < count; effect_type++)
        {
            s_material_effect * block = static_cast<s_material_effect *>(tag_block_get_element_with_size(&definition->effects, effect_type, sizeof(s_material_effect)));
            material_effect_postprocess_single_block(tag_index, effect_type, block, for_editor);
        }
    }
    return true;
}

bool material_effect_postprocess_single_block(long tag_index, e_effect_type effect_type, void * data, bool for_editor)
{
    material_effect_postprocess_single_block_sort(tag_index, effect_type, data, for_editor);
    material_effect_postprocess_single_block_sounds(tag_index, effect_type, data, for_editor);
    material_effect_postprocess_single_block_effects(tag_index, effect_type, data, for_editor);
    return true;
}

void material_effect_postprocess_single_block_sort(long tag_index, e_effect_type effect_type, void * data, bool for_editor)
{
    s_material_effect * material_effect = static_cast<s_material_effect *>(data);
    qsort_elements(material_effect->sounds.address, material_effect->sounds.count, sizeof(s_material_effect_material), material_effect_material_compare_function, NULL);
    qsort_elements(material_effect->effects.address, material_effect->effects.count, sizeof(s_material_effect_material), material_effect_material_compare_function, NULL);
}

void material_effect_postprocess_single_block_sounds(long tag_index, e_effect_type effect_type, void * data, bool for_editor)
{
    bool is_looping = effect_type_is_looping(effect_type);
    s_material_effect * block = static_cast<s_material_effect *>(data);
    long sound_count = block->sounds.count;
    for (long index = 0; index < sound_count; index++)
    {
        s_material_effect_material * material = static_cast<s_material_effect_material *>(tag_block_get_element_with_size(&block->sounds, index, sizeof(s_material_effect_material)));
        if (material->tag.index != NONE)
        {
            if (is_looping)
            {
                if (material->tag.group_tag != k_looping_sound_tag)
                {
                    assert_tag_debug_untracked_jul_11_2011(194, VALID_INDEX(effect_type, k_material_effect_type_count));
                    generate_event(_event_warning, "sound: material effect tag (%s) has impulse sound set for effect type (%s) on material (%s).  Should be looping sound or not set at all",
                        tag_get_name(tag_index),
                        material_effect_names_v2[effect_type],
                        string_id_get_string_const(material->material_name));
                    tag_reference_clear(&material->tag);
                }
            }
            else
            {
                if (material->tag.group_tag != k_sound_tag)
                {
                    assert_tag_debug_untracked_jul_11_2011(204, VALID_INDEX(effect_type, k_material_effect_type_count));
                    generate_event(_event_warning, "sound: material effect tag (%s) has looping sound (%s) set for effect type (%s) on material (%s).  Should be impulse sound or not set at all",
                        tag_get_name(tag_index),
                        material->tag.name,
                        material_effect_names_v2[effect_type],
                        string_id_get_string_const(material->material_name));
                    tag_reference_clear(&material->tag);
                }
            }
        }

        if (!for_editor && material->sweetener_mode == _sweetener_mode_sweetener_default)
        {
            switch (effect_type)
            {
            case _effect_type_body_fall:
            case _effect_type_collision_small:
            case _effect_type_collision_medium:
            case _effect_type_collision_large:
            case _effect_type_grinding:
                material->sweetener_mode = _sweetener_mode_sweetener_enabled;
                break;
            default:
                material->sweetener_mode = _sweetener_mode_sweetener_disabled;
                break;
            }
        }

        material->runtime_material_index = global_material_name_resolve(material->material_name, _material_usage_type_none);
    }
}

void material_effect_postprocess_single_block_effects(long tag_index, e_effect_type effect_type, void * data, bool for_editor)
{
    s_material_effect * material_effect = static_cast<s_material_effect *>(data);
    long count = material_effect->effects.count;
    for (long index = 0; index < count; index++)
    {
        s_material_effect_material * material = static_cast<s_material_effect_material *>(tag_block_get_element_with_size(&material_effect->effects, index, sizeof(s_material_effect_material)));
        if (!for_editor)
        {
            if (material->sweetener_mode == _sweetener_mode_sweetener_default)
            {
                material->sweetener_mode = _sweetener_mode_sweetener_enabled;
            }

            if (material->tag.index != NONE && effect_type >= _effect_type_grinding && effect_type <= _effect_type_rolling)
            {
                effect_definition * effect = static_cast<effect_definition *>(tag_get(k_effect_tag, material->tag.index));
                if (effect->loop_start_event_index == NONE)
                {
                    generate_event(_event_warning, "effects: looping effect '%s' in material effects tag '%s' agiants material '%s' doesn't have its loop start event set",
                        tag_get_name(material->tag.index),
                        tag_get_name(tag_index),
                        string_id_get_string_const(material->material_name));
                }
            }
        }

        material->runtime_material_index = global_material_name_resolve(material->material_name, _material_usage_type_none);
    }
}

bool c_material_effects_definition_vtable::can_group_ever_load_in_game(void)
{
    return !prune_global_material_effects;
}

/* ---------- private code */
