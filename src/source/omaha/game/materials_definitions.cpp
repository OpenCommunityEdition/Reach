#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\materials_definitions.cpp"

/* ---------- headers */

#include "omaha\game\materials_definitions.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\effects\effect_definitions.h"
#include "omaha\objects\object_types.h"
#include "omaha\physics\water_physics.h"
#include "omaha\scenario\scenario_object_definitions.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable object_type_drag_properties_block_struct_definition_legacy_vtable =
{
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    global_material_object_drag_properties_format,
};
static s_tag_struct_manual_fixup_definition object_type_drag_properties_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim object_type_drag_properties_block_struct_definition_vtable_shim(&object_type_drag_properties_block_struct_definition_legacy_vtable, &object_type_drag_properties_block_struct_definition_manual_fixup);

static s_tag_field object_type_drag_properties_block_fields[] =
{
    { _field_tag_reference, "drag properties", &water_physics_drag_properties_reference, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

s_tag_struct_definition object_type_drag_properties_block_struct_definition =
{
    "object_type_drag_properties_block",
    "object_type_drag_properties_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    41,
    { 0x12B22BB0, 0xAF9E4906, 0xB0CCE6BA, 0xB6C4E365 },
    object_type_drag_properties_block_fields,
    sizeof(s_material_water_drag_override),
    "sizeof(s_global_material_object_drag_properties)",
    0,
    static_cast<unsigned long>(NONE),
    NONE,
    NULL,
    0,
    NULL,
    0,
    NULL,
    false,
    &object_type_drag_properties_block_struct_definition_vtable_shim,
};

s_tag_block_definition object_type_drag_properties_block =
{
    "object_type_drag_properties_block",
    "object_type_drag_properties_block",
    NUMBER_OF_OBJECT_TYPES,
    "NUMBER_OF_OBJECT_TYPES",
    &object_type_drag_properties_block_struct_definition,
};

static s_tag_field material_physics_properties_fields_v1[] =
{
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_field material_physics_properties_fields[] =
{
    { _field_long_integer, "flags!", NULL, NULL },
    { _field_real, "friction", NULL, NULL },
    { _field_real_fraction, "restitution", NULL, NULL },
    { _field_real, "density:kg/m^3", NULL, NULL },
    { _field_explanation, "Drag", "", NULL },
    { _field_tag_reference, "water physics drag properties", &water_physics_drag_properties_reference, NULL },
    { _field_block, "drag overrides", &object_type_drag_properties_block, NULL },
    { _field_explanation, "Floatation", "objects of this flotation category have this density relative to being in this material (1.0f==neutral)", NULL },
    { _field_pad, "default", reinterpret_cast<void const *>(4), NULL },
    { _field_real, "super floater", NULL, NULL },
    { _field_real, "floater", NULL, NULL },
    { _field_real, "neutral", NULL, NULL },
    { _field_real, "sinker", NULL, NULL },
    { _field_real, "super sinker", NULL, NULL },
    { _field_pad, "none", reinterpret_cast<void const *>(4), NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition material_physics_properties_field_set[] =
{
    declare_legacy_field_set(material_physics_properties_fields_v1, "material_physics_properties_fields_v1", 0, 0, NONE, NULL),
    declare_legacy_field_set(material_physics_properties_fields, "material_physics_properties_fields", sizeof(s_material_physics_properties), 0, NONE, NULL),
};

static s_tag_struct_legacy_vtable material_physics_properties_struct_legacy_vtable =
{
    NULL,
    material_physics_properties_postprocess,
};
static s_tag_struct_manual_fixup_definition material_physics_properties_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim material_physics_properties_struct_vtable_shim(&material_physics_properties_struct_legacy_vtable, &material_physics_properties_struct_manual_fixup);

s_tag_struct_definition material_physics_properties_struct =
{
    "material_physics_properties_struct",
    "material_physics_properties_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    103,
    { 0x8DB8D6D8, 0x833D4150, 0xA47D3861, 0x5C3FDD97 },
    material_physics_properties_field_set[NUMBEROF(material_physics_properties_field_set) - 1].fields,
    material_physics_properties_field_set[NUMBEROF(material_physics_properties_field_set) - 1].struct_size,
    material_physics_properties_field_set[NUMBEROF(material_physics_properties_field_set) - 1].size_string,
    material_physics_properties_field_set[NUMBEROF(material_physics_properties_field_set) - 1].alignment_bits,
    'mphp',
    NONE,
    NULL,
    NUMBEROF(material_physics_properties_field_set) - 1,
    material_physics_properties_field_set,
    NUMBEROF(material_physics_properties_field_set),
    NUMBEROF(material_physics_properties_field_set) > 1 ? &material_physics_properties_field_set[NUMBEROF(material_physics_properties_field_set) - 2] : NULL,
    false,
    &material_physics_properties_struct_vtable_shim,
};

static s_tag_struct_legacy_vtable materials_sweeteners_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition materials_sweeteners_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim materials_sweeteners_struct_vtable_shim(&materials_sweeteners_struct_legacy_vtable, &materials_sweeteners_struct_manual_fixup);

static s_tag_struct_legacy_vtable underwater_proxies_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition underwater_proxies_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim underwater_proxies_block_struct_definition_vtable_shim(&underwater_proxies_block_struct_definition_legacy_vtable, &underwater_proxies_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable wet_proxies_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition wet_proxies_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim wet_proxies_struct_vtable_shim(&wet_proxies_struct_legacy_vtable, &wet_proxies_struct_manual_fixup);

static s_tag_struct_legacy_vtable materials_block_struct_definition_legacy_vtable =
{
    NULL,
    postprocess_material_block,
    NULL,
    NULL,
    NULL,
    global_material_format,
};
static s_tag_struct_manual_fixup_definition materials_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim materials_block_struct_definition_vtable_shim(&materials_block_struct_definition_legacy_vtable, &materials_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable runtime_materials_block_struct_definition_legacy_vtable =
{
    NULL,
    postprocess_material_block,
    NULL,
    NULL,
    NULL,
    global_material_format,
};
static s_tag_struct_manual_fixup_definition runtime_materials_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim runtime_materials_block_struct_definition_vtable_shim(&runtime_materials_block_struct_definition_legacy_vtable, &runtime_materials_block_struct_definition_manual_fixup);

/* ---------- public code */

char * global_material_object_drag_properties_format(long tag_index, __int64 locator, s_tag_block * block, long element_index, char * buffer, long buffer_size)
{
    assert_tag_debug_untracked_jul_11_2011(34, element_index<NUMBER_OF_OBJECT_TYPES);
    csnzprintf(buffer, buffer_size, "%s", object_type_enum_definition.strings[element_index]);
    return buffer;
}

bool material_physics_properties_postprocess(long tag_index, void * element, bool for_editor)
{
    s_material_physics_properties * physics_properties = static_cast<s_material_physics_properties *>(element);

    while (physics_properties->water_drag_overrides.count < NUMBER_OF_OBJECT_TYPES)
    {
        tag_block_add_element(&physics_properties->water_drag_overrides);
    }

    return true;
}

char * global_material_format(long tag_index, __int64 locator, s_tag_block * block, long element_index, char * buffer, long buffer_size)
{
    s_global_material_definition const * material = static_cast<s_global_material_definition const *>(tag_block_get_element_with_size(block, element_index, sizeof(s_global_material_definition)));
    char const * usage_symbol;

    if (material->flags.test(_global_material_used_directly_bit))
    {
        usage_symbol = "$";
    }
    else
    {
        usage_symbol = material->flags.test(_global_material_used_by_children_bit) ? "*" : "-";
    }

    csnzprintf(buffer, buffer_size, "%s%s", usage_symbol, string_id_get_string_const(material->name));
    return buffer;
}

bool postprocess_material_block(long tag_index, void * element, bool for_editor)
{
    s_global_material_definition * material = static_cast<s_global_material_definition *>(element);

    if (!for_editor)
    {
        long looping_effect_indices[] =
        {
            material->sweeteners.sweeteners[_global_material_sweeteners_effect_grinding].index,
            material->sweeteners.sweeteners[_global_material_sweeteners_effect_rolling].index,
        };

        for (long looping_effect_index = 0; looping_effect_index < NUMBEROF(looping_effect_indices); looping_effect_index++)
        {
            if (looping_effect_indices[looping_effect_index] != NONE)
            {
                effect_definition const * looping_effect = static_cast<effect_definition const *>(tag_get(EFFECT_DEFINITION_TAG, looping_effect_indices[looping_effect_index]));

                if (looping_effect->loop_start_event_index == NONE)
                {
                    generate_event(_event_warning, "effects: looping effect '%s' in tag '%s' material '%s' doesn't have its loop start event set", tag_get_name(looping_effect_indices[looping_effect_index]), tag_get_name(tag_index), string_id_get_string_const(material->name));
                }
            }
        }
    }

    return true;
}
