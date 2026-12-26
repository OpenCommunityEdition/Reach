#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\objects\\damage_effect_definitions.cpp"

/* ---------- headers */

#include "omaha\objects\damage_effect_definitions.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\game_damage_globals.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_group_series.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_tag_field damage_outer_cone_angle_fields_v1[] =
{
    { _field_terminator, NULL, NULL, NULL },
};

s_tag_field damage_outer_cone_angle_fields_v2[] =
{
    { static_cast<e_tag_field>(8), "dmg outer cone angle", NULL, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition damage_outer_cone_angle_struct_field_set[] =
{
    declare_legacy_field_set(damage_outer_cone_angle_fields_v1, "damage_outer_cone_angle_fields_v1", 0, 0, -1, NULL),
    declare_legacy_field_set(damage_outer_cone_angle_fields_v2, "damage_outer_cone_angle_fields_v2", 4, 0, -1, NULL),
};

static s_tag_struct_legacy_vtable const damage_outer_cone_angle_struct_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const damage_outer_cone_angle_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim damage_outer_cone_angle_struct_vtable_shim(
    &damage_outer_cone_angle_struct_legacy_vtable,
    &damage_outer_cone_angle_struct_manual_fixup);

static s_tag_struct_definition damage_outer_cone_angle_struct =
{
    "damage_outer_cone_angle_struct",
    "damage_outer_cone_angle_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    36,
    { 0x728a16dc, 0x5ef1403b, 0x873b7f44, 0xc741a9f2 },
    damage_outer_cone_angle_struct_field_set[NUMBEROF(damage_outer_cone_angle_struct_field_set) - 1].fields,
    damage_outer_cone_angle_struct_field_set[NUMBEROF(damage_outer_cone_angle_struct_field_set) - 1].struct_size,
    damage_outer_cone_angle_struct_field_set[NUMBEROF(damage_outer_cone_angle_struct_field_set) - 1].size_string,
    damage_outer_cone_angle_struct_field_set[NUMBEROF(damage_outer_cone_angle_struct_field_set) - 1].alignment_bits,
    'masd',
    -1,
    NULL,
    NUMBEROF(damage_outer_cone_angle_struct_field_set) - 1,
    damage_outer_cone_angle_struct_field_set,
    NUMBEROF(damage_outer_cone_angle_struct_field_set),
    NUMBEROF(damage_outer_cone_angle_struct_field_set) > 1 ? &damage_outer_cone_angle_struct_field_set[NUMBEROF(damage_outer_cone_angle_struct_field_set) - 2] : NULL,
    false,
    &damage_outer_cone_angle_struct_vtable_shim,
};

static char const * const screen_flash_type_strings[] =
{
    "none", "lighten", "darken", "max", "min", "invert", "tint",
};
static s_string_list_definition screen_flash_type_enum =
{
    "screen_flash_types", NUMBEROF(screen_flash_type_strings), screen_flash_type_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 42 },
};

static char const * const screen_flash_priority_strings[] =
{
    "low", "medium", "high",
};
static s_string_list_definition screen_flash_priority_enum =
{
    "screen_flash_priorities", NUMBEROF(screen_flash_priority_strings), screen_flash_priority_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 61 },
};

static char const * const damage_side_effect_strings[] =
{
    "none", "harmless", "lethal to the unsuspecting", "emp",
};
static s_string_list_definition damage_side_effect_enum =
{
    "damage_side_effects", NUMBEROF(damage_side_effect_strings), damage_side_effect_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 68 },
};

static char const * const damage_category_strings[] =
{
    "none", "falling", "bullet", "grenade", "high explosive", "sniper", "melee",
    "flame", "mounted weapon", "vehicle", "plasma", "needle", "shotgun", "assassinated",
};
static s_string_list_definition damage_category_enum =
{
    "damage_categories", NUMBEROF(damage_category_strings), damage_category_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 76 },
};

static char const * const damage_death_vocalization_strings[] =
{
    "default#uses code to figure out what vocalization to use",
    "dth", "dth_fall", "dth_mjr", "dth_slw", "dth_hdsht", "dth_slnt",
    "dth_drama", "dth_reanimated", "thrwn", "die_space", "die_ass",
};
static s_string_list_definition damage_death_vocalization_enum =
{
    "damage_death_vocalizations", NUMBEROF(damage_death_vocalization_strings), damage_death_vocalization_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 94 },
};

static char const * const damage_definition_flags_strings[] =
{
    "does not hurt owner",
    "can cause headshots",
    "ignores headshot obstructions#arms, held weapons, attachments",
    "pings resistant units",
    "does not hurt friends",
    "does not ping units",
    "detonates explosives",
    "only hurts shields",
    "causes flaming death",
    "damage indicators always point down",
    "skips shields",
    "transfer dmg always uses min",
    "ignore seat scale for dir. dmg",
    "forces hard ping if body dmg{forces hard ping}",
    "forces hard ping always",
    "does not hurt players",
    "enables special death",
    "cannot cause betrayals",
    "uses old EMP behavior",
    "ignores damage resistance",
    "force s_kill on death",
    "cause magic deceleration",
    "aoe skip obstruction test",
    "does not spill over",
    "does not hurt boarders",
    "does not cause biped aoe effect",
};
static s_string_list_definition damage_definition_flags_enum =
{
    "damage_flags", NUMBEROF(damage_definition_flags_strings), damage_definition_flags_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 110 },
};

static char const * const damage_effect_definition_flags_strings[] =
{
    "don't scale damage by distance",
    "area damage players only#area of effect damage only affects players",
    "affects model targets#distribute the damage amongst the model targets. this is the default behavior for aoe damage, but can be set here for direct damage.",
};
static s_string_list_definition damage_effect_definition_flags_enum =
{
    "damage_effect_flags", NUMBEROF(damage_effect_definition_flags_strings), damage_effect_definition_flags_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 199 },
};

static s_tag_struct_legacy_vtable const custom_damage_response_label_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const custom_damage_response_label_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim custom_damage_response_label_block_struct_definition_vtable_shim(
    &custom_damage_response_label_block_struct_definition_legacy_vtable,
    &custom_damage_response_label_block_struct_definition_manual_fixup);

static s_tag_block_definition custom_damage_response_label_block =
{
    "custom_damage_response_label_block",
    "custom_damage_response_label_block",
    8,
    "8",
    NULL,
};

c_tag_struct_vtable<c_null_tag_vtable> damage_effect_sound_block_struct_struct_vtable;

static s_tag_block_definition damage_effect_sound_block =
{
    "damage_effect_sound_block",
    "damage_effect_sound_block",
    4,
    "4",
    NULL,
};

static s_tag_field damage_effect_fields_v1[] =
{
    { static_cast<e_tag_field>(37), "radius:world units", NULL, NULL },
    { static_cast<e_tag_field>(21), "cutoff scale:[0,1]", NULL, NULL },
    { static_cast<e_tag_field>(13), "flags", &damage_effect_definition_flags_enum, NULL },
    { static_cast<e_tag_field>(20), "AI stun radius:world units", NULL, NULL },
    { static_cast<e_tag_field>(37), "AI stun bounds:(0-1)", NULL, NULL },
    { static_cast<e_tag_field>(53), NULL, reinterpret_cast<void const *>(0x8), NULL },
    { static_cast<e_tag_field>(11), "type", &screen_flash_type_enum, NULL },
    { static_cast<e_tag_field>(11), "priority", &screen_flash_priority_enum, NULL },
    { static_cast<e_tag_field>(53), NULL, reinterpret_cast<void const *>(0xc), NULL },
    { static_cast<e_tag_field>(20), "duration:seconds", NULL, NULL },
    { static_cast<e_tag_field>(11), "fade function", &global_reverse_transition_functions_enum, NULL },
    { static_cast<e_tag_field>(52), "CNXLWZ", reinterpret_cast<void const *>(0x2), NULL },
    { static_cast<e_tag_field>(53), NULL, reinterpret_cast<void const *>(0x8), NULL },
    { static_cast<e_tag_field>(21), "maximum intensity:[0,1]", NULL, NULL },
    { static_cast<e_tag_field>(53), NULL, reinterpret_cast<void const *>(0x4), NULL },
    { static_cast<e_tag_field>(32), "color", NULL, NULL },
    { static_cast<e_tag_field>(21), "frequency:[0,1]", NULL, NULL },
    { static_cast<e_tag_field>(20), "duration:seconds", NULL, NULL },
    { static_cast<e_tag_field>(11), "fade function", &global_reverse_transition_functions_enum, NULL },
    { static_cast<e_tag_field>(52), "VLNPVCE", reinterpret_cast<void const *>(0x2), NULL },
    { static_cast<e_tag_field>(53), NULL, reinterpret_cast<void const *>(0x8), NULL },
    { static_cast<e_tag_field>(21), "frequency:[0,1]", NULL, NULL },
    { static_cast<e_tag_field>(20), "duration:seconds", NULL, NULL },
    { static_cast<e_tag_field>(11), "fade function", &global_reverse_transition_functions_enum, NULL },
    { static_cast<e_tag_field>(52), "BSZDDL", reinterpret_cast<void const *>(0x2), NULL },
    { static_cast<e_tag_field>(53), NULL, reinterpret_cast<void const *>(0x8), NULL },
    { static_cast<e_tag_field>(53), NULL, reinterpret_cast<void const *>(0x4), NULL },
    { static_cast<e_tag_field>(53), NULL, reinterpret_cast<void const *>(0x10), NULL },
    { static_cast<e_tag_field>(20), "duration:seconds", NULL, NULL },
    { static_cast<e_tag_field>(11), "fade function", &global_reverse_transition_functions_enum, NULL },
    { static_cast<e_tag_field>(52), "INF", reinterpret_cast<void const *>(0x2), NULL },
    { static_cast<e_tag_field>(8), "rotation:degrees", NULL, NULL },
    { static_cast<e_tag_field>(20), "pushback:world units", NULL, NULL },
    { static_cast<e_tag_field>(37), "jitter:world units", NULL, NULL },
    { static_cast<e_tag_field>(53), NULL, reinterpret_cast<void const *>(0x4), NULL },
    { static_cast<e_tag_field>(53), NULL, reinterpret_cast<void const *>(0x18), NULL },
    { static_cast<e_tag_field>(20), "duration:seconds#the effect will last for this duration.", NULL, NULL },
    { static_cast<e_tag_field>(11), "falloff function#a function to envelope the effect's magnitude over time", &global_reverse_transition_functions_enum, NULL },
    { static_cast<e_tag_field>(52), "AJPXZ", reinterpret_cast<void const *>(0x2), NULL },
    { static_cast<e_tag_field>(20), "random translation:world units#random translation in all directions", NULL, NULL },
    { static_cast<e_tag_field>(8), "random rotation:degrees#random rotation in all directions", NULL, NULL },
    { static_cast<e_tag_field>(53), NULL, reinterpret_cast<void const *>(0xc), NULL },
    { static_cast<e_tag_field>(11), "wobble function#a function to perturb the effect's behavior over time", &global_periodic_functions_enum, NULL },
    { static_cast<e_tag_field>(52), "FEB", reinterpret_cast<void const *>(0x2), NULL },
    { static_cast<e_tag_field>(20), "wobble function period:seconds", NULL, NULL },
    { static_cast<e_tag_field>(21), "wobble weight#a value of 0.0 signifies that the wobble function has no effect; a value of 1.0 signifies that the effect will not be felt when the wobble function's value is zero.", NULL, NULL },
    { static_cast<e_tag_field>(53), NULL, reinterpret_cast<void const *>(0x4), NULL },
    { static_cast<e_tag_field>(53), NULL, reinterpret_cast<void const *>(0x1c), NULL },
    { static_cast<e_tag_field>(39), "sound", &global_sound_reference, NULL },
    { static_cast<e_tag_field>(53), NULL, reinterpret_cast<void const *>(0x70), NULL },
    { static_cast<e_tag_field>(20), "forward velocity:world units per second", NULL, NULL },
    { static_cast<e_tag_field>(20), "forward radius:world units", NULL, NULL },
    { static_cast<e_tag_field>(20), "forward exponent", NULL, NULL },
    { static_cast<e_tag_field>(53), NULL, reinterpret_cast<void const *>(0xc), NULL },
    { static_cast<e_tag_field>(20), "outward velocity:world units per second", NULL, NULL },
    { static_cast<e_tag_field>(20), "outward radius:world units", NULL, NULL },
    { static_cast<e_tag_field>(20), "outward exponent", NULL, NULL },
    { static_cast<e_tag_field>(53), NULL, reinterpret_cast<void const *>(0xc), NULL },
    { static_cast<e_tag_field>(55), "damage", static_cast<void const *>(""), NULL },
    { static_cast<e_tag_field>(11), "side effect", &damage_side_effect_enum, NULL },
    { static_cast<e_tag_field>(11), "category", &damage_category_enum, NULL },
    { static_cast<e_tag_field>(13), "flags", &damage_definition_flags_enum, NULL },
    { static_cast<e_tag_field>(20), "AOE core radius:world units#if this is area of effect damage", NULL, NULL },
    { static_cast<e_tag_field>(20), "damage lower bound", NULL, NULL },
    { static_cast<e_tag_field>(37), "damage upper bound", NULL, NULL },
    { static_cast<e_tag_field>(8), "dmg inner cone angle", NULL, NULL },
    { static_cast<e_tag_field>(57), "blah", &damage_outer_cone_angle_struct, NULL },
    { static_cast<e_tag_field>(20), "active camouflage damage:[0,1]#how much more visible this damage makes a player who is active camouflaged", NULL, NULL },
    { static_cast<e_tag_field>(20), "stun:[0,1]#amount of stun added to damaged unit", NULL, NULL },
    { static_cast<e_tag_field>(20), "maximum stun:[0,1]#damaged unit's stun will never exceed this amount", NULL, NULL },
    { static_cast<e_tag_field>(20), "stun time:seconds#duration of stun due to this damage", NULL, NULL },
    { static_cast<e_tag_field>(53), NULL, reinterpret_cast<void const *>(0x4), NULL },
    { static_cast<e_tag_field>(20), "instantaneous acceleration:[0,+inf]", NULL, NULL },
    { static_cast<e_tag_field>(53), NULL, reinterpret_cast<void const *>(0x4), NULL },
    { static_cast<e_tag_field>(53), NULL, reinterpret_cast<void const *>(0x4), NULL },
    { static_cast<e_tag_field>(20), "", NULL, NULL },
    { static_cast<e_tag_field>(20), "", NULL, NULL },
    { static_cast<e_tag_field>(20), "", NULL, NULL },
    { static_cast<e_tag_field>(53), NULL, reinterpret_cast<void const *>(0x8c), NULL },
    { static_cast<e_tag_field>(2), "general_damage", NULL, NULL },
    { static_cast<e_tag_field>(2), "specific_damage", NULL, NULL },
    { static_cast<e_tag_field>(2), "custom damage response", NULL, NULL },
    { static_cast<e_tag_field>(61), NULL, NULL, NULL },
};

static s_tag_field damage_effect_fields_v2[] =
{
    { static_cast<e_tag_field>(37), "radius:world units", NULL, NULL },
    { static_cast<e_tag_field>(21), "cutoff scale:[0,1]", NULL, NULL },
    { static_cast<e_tag_field>(13), "effect flags", &damage_effect_definition_flags_enum, NULL },
    { static_cast<e_tag_field>(55), "damage", static_cast<void const *>(""), NULL },
    { static_cast<e_tag_field>(11), "side effect", &damage_side_effect_enum, NULL },
    { static_cast<e_tag_field>(11), "category", &damage_category_enum, NULL },
    { static_cast<e_tag_field>(12), "death vocalization", &damage_death_vocalization_enum, NULL },
    { static_cast<e_tag_field>(13), "flags", &damage_definition_flags_enum, NULL },
    { static_cast<e_tag_field>(20), "AOE core radius:world units#if this is area of effect damage", NULL, NULL },
    { static_cast<e_tag_field>(20), "damage lower bound", NULL, NULL },
    { static_cast<e_tag_field>(37), "damage upper bound", NULL, NULL },
    { static_cast<e_tag_field>(57), "damage falloff function", &scalar_function_named_struct, NULL },
    { static_cast<e_tag_field>(8), "dmg inner cone angle", NULL, NULL },
    { static_cast<e_tag_field>(57), "blah", &damage_outer_cone_angle_struct, NULL },
    { static_cast<e_tag_field>(20), "active camouflage damage:[0,1]#how much more visible this damage makes a player who is active camouflaged", NULL, NULL },
    { static_cast<e_tag_field>(20), "stun:[0,1]#amount of stun added to damaged unit", NULL, NULL },
    { static_cast<e_tag_field>(20), "maximum stun:[0,1]#damaged unit's stun will never exceed this amount", NULL, NULL },
    { static_cast<e_tag_field>(20), "stun time:seconds#duration of stun due to this damage", NULL, NULL },
    { static_cast<e_tag_field>(6), "damage stun:ticks#how long we stun recovering current body damage", NULL, NULL },
    { static_cast<e_tag_field>(20), "instantaneous acceleration:[0,+inf]", NULL, NULL },
    { static_cast<e_tag_field>(53), NULL, reinterpret_cast<void const *>(0x4), NULL },
    { static_cast<e_tag_field>(53), NULL, reinterpret_cast<void const *>(0x4), NULL },
    { static_cast<e_tag_field>(55), "DEPRECATED - rider damage scales", static_cast<void const *>(""), NULL },
    { static_cast<e_tag_field>(20), "rider direct damage scale", NULL, NULL },
    { static_cast<e_tag_field>(20), "rider maximum transfer damage scale", NULL, NULL },
    { static_cast<e_tag_field>(20), "rider minimum transfer damage scale", NULL, NULL },
    { static_cast<e_tag_field>(21), "soft ping pain screen scale:[0,1]#The maximum amount to apply the pain screen pose overlay", NULL, NULL },
    { static_cast<e_tag_field>(53), NULL, reinterpret_cast<void const *>(0x8c), NULL },
    { static_cast<e_tag_field>(2), "general_damage", NULL, NULL },
    { static_cast<e_tag_field>(2), "specific_damage", NULL, NULL },
    { static_cast<e_tag_field>(40), "custom response labels", &custom_damage_response_label_block, NULL },
    { static_cast<e_tag_field>(20), "AI stun radius:world units", NULL, NULL },
    { static_cast<e_tag_field>(37), "AI stun bounds:(0-1)", NULL, NULL },
    { static_cast<e_tag_field>(20), "shake radius", NULL, NULL },
    { static_cast<e_tag_field>(20), "EMP radius", NULL, NULL },
    { static_cast<e_tag_field>(20), "aoe spike radius", NULL, NULL },
    { static_cast<e_tag_field>(20), "aoe spike damage bump", NULL, NULL },
    { static_cast<e_tag_field>(20), "shield render effects scale", NULL, NULL },
    { static_cast<e_tag_field>(55), "damage response", static_cast<void const *>(""), NULL },
    { static_cast<e_tag_field>(39), "damage response", &global_damage_response_definition_reference, NULL },
    { static_cast<e_tag_field>(55), "sound", static_cast<void const *>(""), NULL },
    { static_cast<e_tag_field>(39), "old melee sound{sound}", &global_sound_reference, NULL },
    { static_cast<e_tag_field>(40), "damage sounds", &damage_effect_sound_block, NULL },
    { static_cast<e_tag_field>(53), NULL, reinterpret_cast<void const *>(0x70), NULL },
    { static_cast<e_tag_field>(55), "breaking effect", static_cast<void const *>("Controls particle velocities when a damage effect shatters a materal.\n\nAll particles created within 'forward radius' will be kicked along the\ndamage direction with a speed equivalent to 'forward velocity' at the\nepicenter of the damage and 0 at the outer radius.  'Forward exponent'\nis used to modify the velocity scale.  A low exponent (like 0.5) means that\nparticles between the epicenter and the radius will be kicked out with a speed\ncloser to 'forward velocity' than if a higher exponent (like 2.0) was used\n\nThe outward fields work in a similar way, except instead of kicking along the\ndamage direction, they get kick away from the damage epicenter."), NULL },
    { static_cast<e_tag_field>(20), "forward velocity:world units per second", NULL, NULL },
    { static_cast<e_tag_field>(20), "forward radius:world units", NULL, NULL },
    { static_cast<e_tag_field>(20), "forward exponent", NULL, NULL },
    { static_cast<e_tag_field>(53), NULL, reinterpret_cast<void const *>(0xc), NULL },
    { static_cast<e_tag_field>(20), "outward velocity:world units per second", NULL, NULL },
    { static_cast<e_tag_field>(20), "outward radius:world units", NULL, NULL },
    { static_cast<e_tag_field>(20), "outward exponent", NULL, NULL },
    { static_cast<e_tag_field>(53), NULL, reinterpret_cast<void const *>(0xc), NULL },
    { static_cast<e_tag_field>(61), NULL, NULL, NULL },
};

static s_tag_struct_definition damage_effect_field_set[] =
{
    declare_legacy_field_set(damage_effect_fields_v1, "damage_effect_fields_v1", sizeof(s_damage_effect_definition_v1), 0, -1, damage_effect_conversion_func),
    declare_legacy_field_set(damage_effect_fields_v2, "damage_effect_fields_v2", sizeof(s_damage_effect_definition), 0, -1, NULL),
};

s_tag_group_legacy_vtable legacy_damage_effect_vtable = { damage_effect_definition_postprocess, handle_missing_damage_effect, NULL, NULL };
s_tag_group_stream_definition legacy_damage_effect_stream_definition = { NULL, NULL };
s_tag_group_sync_definition legacy_damage_effect_xsync_declaration = { 0, 0, NULL };
c_legacy_tag_group_vtable_shim legacy_damage_effect_vtable_shim(
    &legacy_damage_effect_vtable,
    &legacy_damage_effect_stream_definition,
    &legacy_damage_effect_xsync_declaration);

static s_tag_struct_legacy_vtable const damage_effect_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const damage_effect_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim damage_effect_block_struct_definition_vtable_shim(
    &damage_effect_block_struct_definition_legacy_vtable,
    &damage_effect_block_struct_definition_manual_fixup);

static s_tag_struct_definition damage_effect_block_struct_definition =
{
    "damage_effect",
    "damage_effect_group",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    523,
    { 0x902c71fe, 0x22d24d90, 0x94283954, 0x36e07393 },
    damage_effect_field_set[NUMBEROF(damage_effect_field_set) - 1].fields,
    damage_effect_field_set[NUMBEROF(damage_effect_field_set) - 1].struct_size,
    damage_effect_field_set[NUMBEROF(damage_effect_field_set) - 1].size_string,
    damage_effect_field_set[NUMBEROF(damage_effect_field_set) - 1].alignment_bits,
    0xffffffff,
    -1,
    NULL,
    NUMBEROF(damage_effect_field_set) - 1,
    damage_effect_field_set,
    NUMBEROF(damage_effect_field_set),
    NUMBEROF(damage_effect_field_set) > 1 ? &damage_effect_field_set[NUMBEROF(damage_effect_field_set) - 2] : NULL,
    false,
    &damage_effect_block_struct_definition_vtable_shim,
};

/* ---------- public code */

bool damage_effect_definition_postprocess(long tag_index, bool for_editor)
{
    s_damage_effect_definition * definition = static_cast<s_damage_effect_definition *>(
        tag_get(DAMAGE_EFFECT_DEFINITION_TAG, tag_index));

    if (!for_editor && definition->damage_response.index == NONE)
    {
        s_game_globals_damage * damage_globals =
            static_cast<s_game_globals_damage *>(
                tag_block_get_element_with_size(
                    &scenario_get_game_globals()->damage_globals,
                    0,
                    sizeof(s_game_globals_damage)));
        tag_reference_copy(&damage_globals->default_damage_response, &definition->damage_response);
    }

    if (definition->shield_render_effects_scale == 0.0f)
    {
        definition->shield_render_effects_scale = 1.0f;
    }

    return true;
}

bool damage_effect_conversion_func(
    unsigned long group_tag,
    s_tag_field const * old_fields,
    long old_element_count,
    long old_element_size,
    void * old_elements,
    s_tag_field const * new_fields,
    long new_element_count,
    long new_element_size,
    void * new_elements)
{
    s_damage_effect_definition_v1 * old_def = static_cast<s_damage_effect_definition_v1 *>(old_elements);
    s_damage_effect_definition * new_def = static_cast<s_damage_effect_definition *>(new_elements);

    new_def->radius_min = old_def->radius_min;
    new_def->radius_max = old_def->radius_max;
    new_def->cutoff_scale = old_def->cutoff_scale;
    new_def->flags.set_unsafe(old_def->flags);
    new_def->ai_stun_radius = old_def->ai_stun_radius;
    new_def->ai_stun_min = old_def->ai_stun_min;
    new_def->ai_stun_max = old_def->ai_stun_max;
    new_def->old_melee_sound = old_def->sound;
    new_def->breaking_effect = old_def->breaking_effect;

    s_damage_definition_v1 * old_damage = &old_def->damage;
    s_damage_definition * new_damage = &new_def->damage;

    new_damage->soft_ping_pain_screen_scale = 0.0f;
    new_damage->side_effect = old_damage->side_effect;
    new_damage->category = old_damage->category;
    new_damage->flags.set_unsafe(old_damage->flags);
    new_damage->area_of_effect_core_radius = old_damage->area_of_effect_core_radius;
    new_damage->damage_lower_bound = old_damage->damage_lower_bound;
    new_damage->damage_upper_bound_min = old_damage->damage_upper_bound_min;
    new_damage->damage_upper_bound_max = old_damage->damage_upper_bound_max;
    new_damage->area_of_effect_inner_cone_angle = old_damage->area_of_effect_inner_cone_angle;
    new_damage->area_of_effect_outer_cone_angle = old_damage->area_of_effect_outer_cone_angle;
    new_damage->active_camouflage_damage = old_damage->active_camouflage_damage;
    new_damage->stun = old_damage->stun;
    new_damage->maximum_stun = old_damage->maximum_stun;
    new_damage->stun_time = old_damage->stun_time;
    new_damage->instantaneous_acceleration = old_damage->instantaneous_acceleration;
    new_damage->rider_direct_damage_scale = old_damage->rider_direct_damage_scale;
    new_damage->rider_maximum_transfer_damage_scale = old_damage->rider_maximum_transfer_damage_scale;
    new_damage->rider_minimum_transfer_damage_scale = old_damage->rider_minimum_transfer_damage_scale;
    new_damage->general_damage = old_damage->general_damage;
    new_damage->specific_damage = old_damage->specific_damage;

    if (old_damage->custom_response_label != 0)
    {
        long element_index = tag_block_add_element(&new_damage->custom_response_labels);
        if (element_index != NONE)
        {
            long * response_label = static_cast<long *>(
                tag_block_get_element_with_size(&new_damage->custom_response_labels, element_index, sizeof(long)));
            *response_label = old_damage->custom_response_label;
        }
    }

    return true;
}

/* ---------- private code */
