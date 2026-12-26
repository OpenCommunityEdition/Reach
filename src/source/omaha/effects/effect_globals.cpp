#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\effects\\effect_globals.cpp"

/* ---------- headers */

#include "omaha\effects\effect_globals.h"
#include "omaha\effects\effect_definitions.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\tag_files\tag_field_locator.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_group_series.h"

/* ---------- constants */

static long const k_effect_component_holdback_budgets[k_effect_holdback_type_max] =
{
    460,  // _effect_holdback_type_effect
    900,  // _effect_holdback_type_event
    690,  // _effect_holdback_type_location
    128,  // _effect_holdback_type_lightprobe
    512,  // _effect_holdback_type_effect_message
    160,  // _effect_holdback_type_beam_system
    160,  // _effect_holdback_type_beam_location
    160,  // _effect_holdback_type_beam
    160,  // _effect_holdback_type_beam_profile_row
    160,  // _effect_holdback_type_contrail_system
    160,  // _effect_holdback_type_contrail_location
    160,  // _effect_holdback_type_contrail
    160,  // _effect_holdback_type_contrail_profile_row
    256,  // _effect_holdback_type_decal_system
    256,  // _effect_holdback_type_decal
    2048, // _effect_holdback_type_decal_vertex
    8192, // _effect_holdback_type_decal_index
    160,  // _effect_holdback_type_light_volume_system
    160,  // _effect_holdback_type_light_volume_location
    160,  // _effect_holdback_type_light_volume
    160,  // _effect_holdback_type_light_volume_profile_row
    576,  // _effect_holdback_type_particle_system
    576,  // _effect_holdback_type_particle_location
    832,  // _effect_holdback_type_particle_emitter
    2048, // _effect_holdback_type_cpu_particle
    448,  // _effect_holdback_type_gpu_particle_row
    256,  // _effect_holdback_type_contrail_queue
    576,  // _effect_holdback_type_particle_queue
};

static char const *effect_holdback_type_description =
    "ALLOCATIONS ON THE MAIN THREAD\n"
    "type_effect:                     Number of effect slots\n"
    "type_event:                      Number of event slots\n"
    "type_location:                   Number of location slots\n"
    "type_lightprobe:                 Number of lightprobe slots\n"
    "\n"
    "THREAD MESSAGES\n"
    "type_effect_message:             Number of main-->render messages\n"
    "                                 Most effect components require 2 messages + 1 x number of locations\n"
    "type_effect_reverse_message:     Number of render-->main messages (attached effects to particles)\n"
    "                                 Holdback not implemented due to complexity.\n"
    "\n"
    "ALLOCATIONS ON THE RENDER THREAD\n"
    "type_beam_system                 Number of instances\n"
    "type_beam_location               Number of instances * markers\n"
    "type_beam                        Number of instances * markers * tag-block-entries\n"
    "type_beam_profile_row            x16 =Number of beam profiles\n"
    "\n"
    "type_contrail_system             Number of instances\n"
    "type_contrail_location           Number of instances * markers\n"
    "type_contrail                    Number of instances * markers * tag-block-entries\n"
    "type_contrail_profile_row        x16 =Number of contrail profiles\n"
    "\n"
    "type_decal_system                Number of instances\n"
    "type_decal                       Number of instances * tag-block-entries\n"
    "type_decal_vertex                Number of decal vertices\n"
    "type_decal_index                 Number of decal indices\n"
    "\n"
    "type_light_volume_system         Number of instances\n"
    "type_light_volume_location       Number of instances * markers\n"
    "type_light_volume                Number of instances * markers * tag-block-entries\n"
    "type_light_volume_profile_row    x16 =Number of light_volume profiles\n"
    "\n"
    "type_particle_system             Number of instances\n"
    "type_particle_location           Number of instances * markers\n"
    "type_particle_emitter            Number of instances * markers * tag-block-entries\n"
    "type_cpu_particle                Number of cpu particles\n"
    "type_gpu_particle_row            x16 =Number of gpu particles (includes cpu particles)\n"
    "\n"
    "SPAWNS TO THE GPU\n"
    "type_contrail_queue              Number of contrail profiles created in a frame\n"
    "type_particle_queue              Number of particles created in a frame (includes cpu particles)\n";

/* ---------- definitions */

/* ---------- prototypes */

extern void qsort_elements(void *base, long element_count, unsigned int element_size, bool (*const compare_proc)(void const *, void const *, void const *), void const *context);
extern long tag_block_insert_element(s_tag_block *block, long index);

/* ---------- globals */

s_effect_globals_definition const *const effect_globals = NULL;

char const *g_effect_priority_names[k_effect_priority_max] =
{
    "normal",
    "high",
    "essential",
};

char const *global_effect_priority_enum_strings[k_effect_priority_max] =
{
    "normal",
    "high",
    "essential",
};

s_string_list_definition global_effect_priority_enum =
{
    "global_effect_priority_enum",
    k_effect_priority_max,
    global_effect_priority_enum_strings,
    NULL,
    NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 45 },
};

char const *effect_holdback_type_enum_strings[k_effect_holdback_type_max] =
{
    "type_effect",
    "type_event",
    "type_location",
    "type_lightprobe",
    "type_effect_message",
    "type_beam_system",
    "type_beam_location",
    "type_beam",
    "type_beam_profile_row",
    "type_contrail_system",
    "type_contrail_location",
    "type_contrail",
    "type_contrail_profile_row",
    "type_decal_system",
    "type_decal",
    "type_decal_vertex",
    "type_decal_index",
    "type_light_volume_system",
    "type_light_volume_location",
    "type_light_volume",
    "type_light_volume_profile_row",
    "type_particle_system",
    "type_particle_location",
    "type_particle_emitter",
    "type_cpu_particle",
    "type_gpu_particle_row",
    "type_contrail_queue",
    "type_particle_queue",
};

s_string_list_definition effect_holdback_type_enum =
{
    "effect_holdback_type_enum",
    k_effect_holdback_type_max,
    effect_holdback_type_enum_strings,
    NULL,
    NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 102 },
};

static s_tag_struct_legacy_vtable effect_component_holdback_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition effect_component_holdback_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim effect_component_holdback_block_struct_definition_vtable_shim(
    &effect_component_holdback_block_struct_definition_legacy_vtable,
    &effect_component_holdback_block_struct_definition_manual_fixup);

static s_tag_field effect_component_holdback_block_fields[] =
{
    { _field_long_enum, "priority type^*", &global_effect_priority_enum },
    { _field_explanation, "SET ONE OF THE FOLLOWING", "Whichever is larger will be used" },
    { _field_long_integer, "absolute count" },
    { _field_real, "relative percentage:/ 100" },
    { _field_long_integer, "How many available at this priority*!" },
    { _field_terminator },
};

static s_tag_struct_definition effect_component_holdback_block_struct_definition =
{
    "effect_component_holdback_block",
    "effect_component_holdback_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    189,
    { 0xF1F9FECE, 0xDB96482E, 0x888A6653, 0xCAACCD84 },
    effect_component_holdback_block_fields,
    sizeof(s_effect_component_holdbacks::s_holdback),
    "sizeof(s_effect_component_holdbacks::s_holdback)",
    0,
    static_cast<unsigned long>(NONE),
    NONE,
    NULL,
    0,
    NULL,
    0,
    NULL,
    false,
    &effect_component_holdback_block_struct_definition_vtable_shim,
};

static s_tag_block_definition effect_component_holdback_block =
{
    "effect_component_holdback_block",
    "effect_component_holdback_block",
    k_effect_priority_max,
    "k_effect_priority_max",
    &effect_component_holdback_block_struct_definition,
};

static s_tag_struct_legacy_vtable effect_component_holdbacks_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition effect_component_holdbacks_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim effect_component_holdbacks_block_struct_definition_vtable_shim(
    &effect_component_holdbacks_block_struct_definition_legacy_vtable,
    &effect_component_holdbacks_block_struct_definition_manual_fixup);

static s_tag_field effect_component_holdbacks_block_fields[] =
{
    { _field_long_enum, "holdback type^*", &effect_holdback_type_enum },
    { _field_long_integer, "overall budget*#from code" },
    { _field_block, "priorities", &effect_component_holdback_block },
    { _field_terminator },
};

static s_tag_struct_definition effect_component_holdbacks_block_struct_definition =
{
    "effect_component_holdbacks_block",
    "effect_component_holdbacks_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    210,
    { 0x8CADDBFF, 0xC0E843FA, 0xB225FFEB, 0xB26D05DA },
    effect_component_holdbacks_block_fields,
    sizeof(s_effect_component_holdbacks),
    "sizeof(s_effect_component_holdbacks)",
    0,
    static_cast<unsigned long>(NONE),
    NONE,
    NULL,
    0,
    NULL,
    0,
    NULL,
    false,
    &effect_component_holdbacks_block_struct_definition_vtable_shim,
};

static s_tag_block_definition effect_component_holdbacks_block =
{
    "effect_component_holdbacks_block",
    "effect_component_holdbacks_block",
    k_effect_holdback_type_max,
    "k_effect_holdback_type_max",
    &effect_component_holdbacks_block_struct_definition,
};

static s_tag_struct_legacy_vtable effect_global_spawn_effects_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition effect_global_spawn_effects_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim effect_global_spawn_effects_block_struct_definition_vtable_shim(
    &effect_global_spawn_effects_block_struct_definition_legacy_vtable,
    &effect_global_spawn_effects_block_struct_definition_manual_fixup);

static s_tag_field effect_global_spawn_effects_block_fields[] =
{
    { _field_tag_reference, "biped spawn effect", &global_effect_reference },
    { _field_tag_reference, "vehicle spawn effect", &global_effect_reference },
    { _field_tag_reference, "weapon spawn effect", &global_effect_reference },
    { _field_terminator },
};

static s_tag_struct_definition effect_global_spawn_effects_block_struct_definition =
{
    "effect_global_spawn_effects_block",
    "effect_global_spawn_effects_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    228,
    { 0x43548FDC, 0x178A4ED6, 0x88EA2BD1, 0xC0B02BBE },
    effect_global_spawn_effects_block_fields,
    sizeof(s_effect_global_spawn_effects),
    "sizeof(s_effect_global_spawn_effects)",
    0,
    static_cast<unsigned long>(NONE),
    NONE,
    NULL,
    0,
    NULL,
    0,
    NULL,
    false,
    &effect_global_spawn_effects_block_struct_definition_vtable_shim,
};

static s_tag_block_definition effect_global_spawn_effects_block =
{
    "effect_global_spawn_effects_block",
    "effect_global_spawn_effects_block",
    1,
    "1",
    &effect_global_spawn_effects_block_struct_definition,
};

static s_tag_struct_legacy_vtable effect_globals_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition effect_globals_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim effect_globals_struct_definition_vtable_shim(
    &effect_globals_struct_definition_legacy_vtable,
    &effect_globals_struct_definition_manual_fixup);

static s_tag_field effect_globals_fields[] =
{
    { _field_explanation, "EFFECT HOLDBACKS", effect_holdback_type_description },
    { _field_block, "holdbacks", &effect_component_holdbacks_block },
    { _field_tag_reference, "grunt birthday effect", &global_effect_reference },
    { _field_explanation, "Spawn Effects", "Effect played when an object of this type spawns in during each game mode.\nCan be overridden per-object in the object definition tag" },
    { _field_block, "multiplayer", &effect_global_spawn_effects_block },
    { _field_block, "survival", &effect_global_spawn_effects_block },
    { _field_block, "campaign", &effect_global_spawn_effects_block },
    { _field_terminator },
};

static s_tag_struct_definition effect_globals_struct_definition =
{
    "effect_globals_struct_definition",
    "effect_globals_struct_definition",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    251,
    { 0xA7E2A204, 0x03B84418, 0xA6A9A385, 0x4797476F },
    effect_globals_fields,
    sizeof(s_effect_globals_definition),
    "sizeof(s_effect_globals_definition)",
    0,
    static_cast<unsigned long>(NONE),
    NONE,
    NULL,
    0,
    NULL,
    0,
    NULL,
    false,
    &effect_globals_struct_definition_vtable_shim,
};

s_tag_block_definition effect_globals_block =
{
    "effect_globals_block",
    "effect_globals_block",
    1,
    "1",
    &effect_globals_struct_definition,
};

s_tag_group_legacy_vtable legacy_effect_globals_vtable =
{
    reinterpret_cast<bool (*)(long, bool)>(&s_effect_globals_definition::postprocess_proc),
};
s_tag_group_stream_definition legacy_effect_globals_stream_definition;
s_tag_group_sync_definition legacy_effect_globals_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_effect_globals_vtable_shim(
    &legacy_effect_globals_vtable,
    &legacy_effect_globals_stream_definition,
    &legacy_effect_globals_xsync_declaration);

s_tag_group effect_globals_group =
{
    "effect_globals",
    2,
    k_effect_globals_definition_tag,
    static_cast<unsigned long>(NONE),
    1,
    false,
    &legacy_effect_globals_vtable_shim,
    &effect_globals_block,
};

s_tag_reference_definition global_effect_globals_reference =
{
    0,
    k_effect_globals_definition_tag,
    NULL,
};

/* ---------- public code */

char const *effect_globals_get_priority_name(unsigned char priority)
{
    assert_tag_debug_untracked_jul_11_2011(20, VALID_INDEX(priority, k_effect_priority_max));
    return g_effect_priority_names[priority];
}

bool s_effect_component_holdbacks::holdback_compare_proc(void const *a, void const *b, void const *context)
{
    s_holdback const *left = static_cast<s_holdback const *>(a);
    s_holdback const *right = static_cast<s_holdback const *>(b);
    return left->priority_type > right->priority_type;
}

bool s_effect_component_holdbacks::postprocess_block_proc(long tag_index, void *element, bool for_editor)
{
    bool success = true;
    s_effect_component_holdbacks *component = static_cast<s_effect_component_holdbacks *>(element);

    qsort_elements(component->priorities.address, component->priorities.count, sizeof(s_holdback), holdback_compare_proc, NULL);

    for (long priority = 0; priority < k_effect_priority_max; priority++)
    {
        if (priority < component->priorities.count)
        {
            s_holdback const *existing = component->get_holdback(priority);
            if (existing->priority_type == priority)
            {
                continue;
            }
        }
        tag_block_insert_element(&component->priorities, priority);
        s_holdback *holdback = component->get_holdback_modifiable(priority);
        holdback->priority_type = priority;
    }

    tag_block_resize(&component->priorities, k_effect_priority_max);

    if (!for_editor)
    {
        unsigned long used_count = 0;
        for (long priority = k_effect_priority_max - 1; priority >= 0; priority--)
        {
            s_holdback *holdback = component->get_holdback_modifiable(priority);
            holdback->available_count = component->overall_budget - CEILING(component->overall_budget, used_count);
            unsigned long reserved = static_cast<unsigned long>(MAX(static_cast<float>(holdback->absolute_count), (holdback->relative_percentage * static_cast<float>(component->overall_budget)) / 100.0f));
            used_count += reserved;
        }
    }

    return success;
}

s_effect_component_holdbacks::s_holdback *s_effect_component_holdbacks::get_holdback_modifiable(long index)
{
    return static_cast<s_holdback *>(tag_block_get_element_with_size(&priorities, index, sizeof(s_holdback)));
}

s_effect_component_holdbacks::s_holdback const *s_effect_component_holdbacks::get_holdback(long index) const
{
    return static_cast<s_holdback const *>(tag_block_get_element_with_size(&priorities, index, sizeof(s_holdback)));
}

bool s_effect_globals_definition::component_holdback_compare_proc(void const *a, void const *b, void const *context)
{
    s_effect_component_holdbacks const *left = static_cast<s_effect_component_holdbacks const *>(a);
    s_effect_component_holdbacks const *right = static_cast<s_effect_component_holdbacks const *>(b);
    return left->holdback_type > right->holdback_type;
}

bool s_effect_globals_definition::postprocess_proc(c_tag_index tag_index, bool for_editor)
{
    bool success = true;
    s_effect_globals_definition *definition = static_cast<s_effect_globals_definition *>(tag_get(k_effect_globals_definition_tag, tag_index));

    qsort_elements(definition->holdbacks.address, definition->holdbacks.count, sizeof(s_effect_component_holdbacks), component_holdback_compare_proc, NULL);

    for (long type = 0; type < k_effect_holdback_type_max; type++)
    {
        if (type < definition->holdbacks.count)
        {
            s_effect_component_holdbacks const *existing = definition->get_component_holdback(type);
            if (existing->holdback_type == type)
            {
                continue;
            }
        }
        tag_block_insert_element(&definition->holdbacks, type);
        s_effect_component_holdbacks *holdback = definition->get_component_holdback_modifiable(type);
        holdback->holdback_type = type;
        s_effect_component_holdbacks::postprocess_block_proc(NONE, holdback, for_editor);
    }

    tag_block_resize(&definition->holdbacks, k_effect_holdback_type_max);

    for (long type = 0; type < k_effect_holdback_type_max; type++)
    {
        s_effect_component_holdbacks *holdback = definition->get_component_holdback_modifiable(type);
        holdback->overall_budget = k_effect_component_holdback_budgets[type];
        s_effect_component_holdbacks::postprocess_block_proc(tag_index, holdback, for_editor);
    }

    return success;
}

s_effect_component_holdbacks *s_effect_globals_definition::get_component_holdback_modifiable(long index)
{
    return static_cast<s_effect_component_holdbacks *>(tag_block_get_element_with_size(&holdbacks, index, sizeof(s_effect_component_holdbacks)));
}

s_effect_component_holdbacks const *s_effect_globals_definition::get_component_holdback(long index) const
{
    return static_cast<s_effect_component_holdbacks const *>(tag_block_get_element_with_size(&holdbacks, index, sizeof(s_effect_component_holdbacks)));
}

/* ---------- private code */
