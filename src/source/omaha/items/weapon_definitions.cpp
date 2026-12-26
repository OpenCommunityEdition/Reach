#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\items\\weapon_definitions.cpp"

#include "omaha\items\weapon_definitions.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\effects\effect_definitions.h"
#include "omaha\ai\actor_moving_hints.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\items\projectile_definitions.h"
#include "omaha\objects\damage_effect_definitions.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\tag_field_locator.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_group_dependencies.h"

#include <string.h>

enum
{
    k_first_person_weapon_offset_type_count = 3,
    k_melee_damage_class_count = 2,
    k_weapon_barrel_count = 2,
    MAXIMUM_NUMBER_OF_MAGAZINES_PER_WEAPON = 2
};

extern char * format_player_character_block_names(long tag_index, __int64 locator, s_tag_block * block, long block_index, char * buffer, long buffer_size);
extern void reassign_tag_reference_and_memory(s_tag_reference * destination, s_tag_reference * source);
extern void reassign_tag_block_and_memory(s_tag_block * destination, s_tag_block * source);

static bool g_strip_unused_first_person_animations;

char const * global_melee_class_enum_definition_strings[] =
{
    "default class",
    "elite class",
};
s_string_list_definition global_melee_class_enum_definition =
{
    "global_melee_class_enum_definition", NUMBEROF(global_melee_class_enum_definition_strings), global_melee_class_enum_definition_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1433 }
};

extern s_tag_reference_definition global_equipment_reference;
extern s_tag_reference_definition global_projectile_reference;
extern s_tag_reference_definition global_damage_reference;
extern s_tag_reference_definition global_damage_effect_or_response_definition_reference;
extern s_string_list_definition global_damage_reporting_enum_definition;
extern s_string_list_definition global_transition_functions_enum;
extern s_string_list_definition ai_sound_volume_enum;
extern s_tag_struct_definition scalar_function_named_struct;

extern s_tag_block_definition global_target_tracking_parameters_block;
extern s_tag_block_definition g_null_block;
extern s_tag_reference_definition global_area_screen_effect_reference;
extern s_tag_reference_definition global_effect_reference;
extern s_tag_reference_definition global_material_effects_reference;
extern s_tag_reference_definition global_chud_reference;

static s_tag_reference_definition weapon_vehicle_reference = { 0, 'vehi', NULL };
static s_tag_reference_definition weapon_first_person_model_reference = { 1UL << _tag_reference_definition_dont_resolve_in_editor_bit, 'mode', NULL };
static s_tag_reference_definition weapon_first_person_animation_reference = { 1UL << _tag_reference_definition_dont_resolve_in_editor_bit, 'jmad', NULL };

s_tag_reference_definition crate_projectile_reference = { 0, 'bloc', NULL };
static unsigned long const weapon_effect_group_tags[] = { 'snd!', 'effe', NONE };
static s_tag_reference_definition weapon_effect_reference = { 0, NONE, weapon_effect_group_tags };

static char const * magazine_flags_strings[] =
{
    "wastes rounds when reloaded",
    "every round must be chambered",
};
static s_string_list_definition magazine_flags =
{
    "magazine_flags", NUMBEROF(magazine_flags_strings), magazine_flags_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 148 }
};

static char const * weapon_barrel_enum_strings[] =
{
    "primary barrel",
    "secondary barrel",
};
static s_string_list_definition weapon_barrel_enum =
{
    "weapon_barrel_enum", NUMBEROF(weapon_barrel_enum_strings), weapon_barrel_enum_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 287 }
};

static char const * weapon_barrel_flags_strings[] =
{
    "random firing effects#rather than being chosen sequentially, firing effects are picked randomly",
    "can fire with partial ammo#allows a weapon to be fired as long as there is a non-zero amount of ammunition loaded",
    "projectiles use weapon origin#instead of coming out of the magic first person camera origin, the projectiles for this weapon actually come out of the gun",
    "ejects during chamber#this trigger's ejection port is started during the key frame of its chamber animation",
    "projectile vector cannot be adjusted#projectiles fired by this weapon cannot have their direction adjusted by the AI to hit the target",
    "projectiles have identical error",
    "projectiles fire parallel#If there are multiple guns for this trigger, the projectiles emerge in parallel beams (rather than independant aiming)",
    "cant fire when others firing",
    "cant fire when others recovering",
    "don't clear fire bit after recovering",
    "stagger fire across multiple markers",
    "can fire at maximum age",
    "use 1 firing effect per burst",
    "prevent marker deviation#the barrel will not fire if all markers are pointed further away from the desired aiming vector than the aim assist deviation angle",
    "error ignores zoom#disables of the barrel error inversely with the zoom magnification",
    "projectile fires in marker direction#projectiles shoot out the marker direction instead of the player's aim vector",
};
static s_string_list_definition weapon_barrel_flags =
{
    "weapon_barrel_flags", NUMBEROF(weapon_barrel_flags_strings), weapon_barrel_flags_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 437 }
};

static char const * weapon_barrel_distribution_functions_strings[] =
{
    "point",
    "horizontal fan",
};
static s_string_list_definition weapon_barrel_distribution_functions =
{
    "weapon_barrel_distribution_functions", NUMBEROF(weapon_barrel_distribution_functions_strings), weapon_barrel_distribution_functions_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 457 }
};

static char const * barrel_prediction_type_enum_strings[] =
{
    "none",
    "continuous",
    "instant",
};
static s_string_list_definition barrel_prediction_type_enum =
{
    "barrel_prediction_type_enum", NUMBEROF(barrel_prediction_type_enum_strings), barrel_prediction_type_enum_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 293 }
};

static char const * weapon_tracking_types_strings[] =
{
    "no tracking",
    "human tracking",
    "plasma tracking",
};
static s_string_list_definition weapon_tracking_types =
{
    "weapon_tracking_types", NUMBEROF(weapon_tracking_types_strings), weapon_tracking_types_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1391 }
};

static s_tag_field weapon_ammunition_object_fields_v1[] =
{
    { _field_short_integer, "rounds", NULL, NULL },
    { _field_pad, "WKBB", (void *)10, NULL },
    { _field_tag_reference, "equipment^", &global_equipment_reference, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_field weapon_ammunition_object_fields_v2[] =
{
    { _field_short_integer, "rounds", NULL, NULL },
    { _field_pad, "DTDPY", (void *)2, NULL },
    { _field_tag_reference, "equipment^", &global_equipment_reference, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition weapon_ammunition_object_field_set[] =
{
    declare_legacy_field_set(weapon_ammunition_object_fields_v1, "weapon_ammunition_object_fields_v1", sizeof(weapon_ammunition_object_v1), 0, NONE, weapon_ammunition_object_conversion_func),
    declare_legacy_field_set(weapon_ammunition_object_fields_v2, "weapon_ammunition_object_fields_v2", sizeof(weapon_ammunition_object), 0, NONE, NULL),
};

static s_tag_struct_legacy_vtable magazine_objects_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition magazine_objects_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim magazine_objects_struct_definition_vtable_shim(
    &magazine_objects_struct_definition_legacy_vtable, &magazine_objects_struct_definition_manual_fixup);

static s_tag_struct_definition magazine_objects_struct_definition =
{
    "magazine_objects", "magazine_objects",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 146,
    { 0x3EF33972, 0xC4AC4C51, 0x96B58412, 0x7427D4AC },
    weapon_ammunition_object_field_set[NUMBEROF(weapon_ammunition_object_field_set) - 1].fields,
    weapon_ammunition_object_field_set[NUMBEROF(weapon_ammunition_object_field_set) - 1].struct_size,
    weapon_ammunition_object_field_set[NUMBEROF(weapon_ammunition_object_field_set) - 1].size_string,
    weapon_ammunition_object_field_set[NUMBEROF(weapon_ammunition_object_field_set) - 1].alignment_bits,
    NONE, NONE, NULL,
    NUMBEROF(weapon_ammunition_object_field_set) - 1,
    weapon_ammunition_object_field_set,
    NUMBEROF(weapon_ammunition_object_field_set),
    NUMBEROF(weapon_ammunition_object_field_set) > 1 ? &weapon_ammunition_object_field_set[NUMBEROF(weapon_ammunition_object_field_set) - 2] : NULL,
    false,
    &magazine_objects_struct_definition_vtable_shim,
};

static s_tag_block_definition magazine_objects =
{
    "magazine_objects", "magazine_objects", 8, "MAXIMUM_NUMBER_OF_MAGAZINE_OBJECTS_PER_MAGAZINE", &magazine_objects_struct_definition
};

static s_tag_field weapon_magazine_fields_v1[] =
{
    { _field_long_flags, "flags", &magazine_flags, NULL },
    { _field_short_integer, "rounds recharged:per second", NULL, NULL },
    { _field_short_integer, "rounds total initial", NULL, NULL },
    { _field_short_integer, "rounds total maximum", NULL, NULL },
    { _field_short_integer, "rounds loaded maximum", NULL, NULL },
    { _field_pad, "NH", (void *)8, NULL },
    { _field_short_integer, "rounds reloaded", NULL, NULL },
    { _field_pad, "NWGAF", (void *)2, NULL },
    { _field_real, "chamber time:seconds#the length of time it takes to chamber the next round", NULL, NULL },
    { _field_pad, "HPMIV", (void *)8, NULL },
    { _field_pad, "P", (void *)16, NULL },
    { _field_tag_reference, "reloading effect", &weapon_effect_reference, NULL },
    { _field_tag_reference, "chambering effect", &weapon_effect_reference, NULL },
    { _field_pad, "M", (void *)12, NULL },
    { _field_block, "magazines", &magazine_objects, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_field weapon_magazine_fields_v2[] =
{
    { _field_long_flags, "flags", &magazine_flags, NULL },
    { _field_short_integer, "rounds recharged:per second", NULL, NULL },
    { _field_short_integer, "rounds total initial", NULL, NULL },
    { _field_short_integer, "rounds total maximum", NULL, NULL },
    { _field_short_integer, "rounds loaded maximum", NULL, NULL },
    { _field_short_integer, "runtime rounds inventory maximum", NULL, NULL },
    { _field_pad, "IIO", (void *)2, NULL },
    { _field_useless_pad, NULL, (void *)4, NULL },
    { _field_real, "reload dialogue time:seconds#the length of time we wait before saying the reload dialogue", NULL, NULL },
    { _field_short_integer, "rounds reloaded", NULL, NULL },
    { _field_pad, "VJGZW", (void *)2, NULL },
    { _field_real, "chamber time:seconds#the length of time it takes to chamber the next round", NULL, NULL },
    { _field_pad, "HPMIV", (void *)8, NULL },
    { _field_pad, "P", (void *)16, NULL },
    { _field_tag_reference, "reloading effect", &weapon_effect_reference, NULL },
    { _field_tag_reference, "reloading damage effect", &global_damage_effect_or_response_definition_reference, NULL },
    { _field_tag_reference, "chambering effect", &weapon_effect_reference, NULL },
    { _field_tag_reference, "chambering damage effect", &global_damage_effect_or_response_definition_reference, NULL },
    { _field_useless_pad, NULL, (void *)12, NULL },
    { _field_block, "magazines", &magazine_objects, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition weapon_magazine_field_set[] =
{
    declare_legacy_field_set(weapon_magazine_fields_v1, "weapon_magazine_fields_v1", sizeof(weapon_magazine_v1), 0, NONE, weapon_magazine_conversion_func),
    declare_legacy_field_set(weapon_magazine_fields_v2, "weapon_magazine_fields_v2", sizeof(weapon_magazine), 0, NONE, NULL),
};

static s_tag_struct_legacy_vtable magazines_struct_definition_legacy_vtable =
{
    NULL, NULL, NULL, NULL, NULL, format_magazine, NULL
};
static s_tag_struct_manual_fixup_definition magazines_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim magazines_struct_definition_vtable_shim(
    &magazines_struct_definition_legacy_vtable, &magazines_struct_definition_manual_fixup);

static s_tag_struct_definition magazines_struct_definition =
{
    "magazines", "magazines",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 283,
    { 0xB8FCF9A4, 0xA0194C8E, 0x8CFE64C5, 0xB1CFC041 },
    weapon_magazine_field_set[NUMBEROF(weapon_magazine_field_set) - 1].fields,
    weapon_magazine_field_set[NUMBEROF(weapon_magazine_field_set) - 1].struct_size,
    weapon_magazine_field_set[NUMBEROF(weapon_magazine_field_set) - 1].size_string,
    weapon_magazine_field_set[NUMBEROF(weapon_magazine_field_set) - 1].alignment_bits,
    NONE, NONE, NULL,
    NUMBEROF(weapon_magazine_field_set) - 1,
    weapon_magazine_field_set,
    NUMBEROF(weapon_magazine_field_set),
    NUMBEROF(weapon_magazine_field_set) > 1 ? &weapon_magazine_field_set[NUMBEROF(weapon_magazine_field_set) - 2] : NULL,
    false,
    &magazines_struct_definition_vtable_shim,
};

static s_tag_block_definition magazines =
{
    "magazines", "magazines", 2, "MAXIMUM_NUMBER_OF_MAGAZINES_PER_WEAPON", &magazines_struct_definition
};

static s_tag_struct_legacy_vtable weapon_barrel_first_person_offset_block_struct_definition_legacy_vtable =
{
    NULL, NULL, NULL, NULL, NULL, format_weapon_barrel_first_person_offset, NULL
};
static s_tag_struct_manual_fixup_definition weapon_barrel_first_person_offset_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim weapon_barrel_first_person_offset_block_struct_definition_vtable_shim(
    &weapon_barrel_first_person_offset_block_struct_definition_legacy_vtable, &weapon_barrel_first_person_offset_block_struct_definition_manual_fixup);

static s_tag_field weapon_barrel_first_person_offset_block_fields[] =
{
    { static_cast<e_tag_field>(23), "first person offset:world units#+x is forward, +z is up, +y is left", NULL, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition weapon_barrel_first_person_offset_block_struct_definition =
{
    "weapon_barrel_first_person_offset_block", "weapon_barrel_first_person_offset_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 319,
    { 0x0AEB3ED8, 0xCDED4570, 0xA10B29FD, 0xCFA4104A },
    weapon_barrel_first_person_offset_block_fields, 12, "sizeof(real_point3d)", 0,
    NONE, NONE, NULL, 0, NULL, 0, NULL, false,
    &weapon_barrel_first_person_offset_block_struct_definition_vtable_shim
};

static s_tag_block_definition weapon_barrel_first_person_offset_block =
{
    "weapon_barrel_first_person_offset_block", "weapon_barrel_first_person_offset_block", 3, "k_first_person_weapon_offset_type_count", &weapon_barrel_first_person_offset_block_struct_definition
};

static s_tag_field barrel_firing_effect_fields_v1[] =
{
    { _field_short_integer, "shot count lower bound#the minimum number of times this firing effect will be used, once it has been chosen", NULL, NULL },
    { _field_short_integer, "shot count upper bound#the maximum number of times this firing effect will be used, once it has been chosen", NULL, NULL },
    { _field_pad, "YOVCOMT", (void *)32, NULL },
    { _field_tag_reference, "firing effect^#this effect is used when the weapon is loaded and fired normally", &weapon_effect_reference, NULL },
    { _field_tag_reference, "misfire effect#this effect is used when the weapon is loaded but fired while overheated", &weapon_effect_reference, NULL },
    { _field_tag_reference, "empty effect#this effect is used when the weapon is not loaded", &weapon_effect_reference, NULL },
    { _field_tag_reference, "firing damage#this effect is used when the weapon is loaded and fired normally", &global_damage_effect_or_response_definition_reference, NULL },
    { _field_tag_reference, "misfire damage#this effect is used when the weapon is loaded but fired while overheated", &global_damage_effect_or_response_definition_reference, NULL },
    { _field_tag_reference, "empty damage#this effect is used when the weapon is not loaded", &global_damage_effect_or_response_definition_reference, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_field barrel_firing_effect_fields_v2[] =
{
    { _field_short_integer, "shot count lower bound#the minimum number of times this firing effect will be used, once it has been chosen", NULL, NULL },
    { _field_short_integer, "shot count upper bound#the maximum number of times this firing effect will be used, once it has been chosen", NULL, NULL },
    { _field_tag_reference, "firing effect^#this effect is used when the weapon is loaded and fired normally", &weapon_effect_reference, NULL },
    { _field_tag_reference, "misfire effect#this effect is used when the weapon is loaded but fired while overheated", &weapon_effect_reference, NULL },
    { _field_tag_reference, "empty effect#this effect is used when the weapon is not loaded", &weapon_effect_reference, NULL },
    { _field_tag_reference, "optional secondary firing effect#this effect is used when the weapon is not loaded", &weapon_effect_reference, NULL },
    { _field_tag_reference, "firing damage#this effect is used when the weapon is loaded and fired normally", &global_damage_effect_or_response_definition_reference, NULL },
    { _field_tag_reference, "misfire damage#this effect is used when the weapon is loaded but fired while overheated", &global_damage_effect_or_response_definition_reference, NULL },
    { _field_tag_reference, "empty damage#this effect is used when the weapon is not loaded", &global_damage_effect_or_response_definition_reference, NULL },
    { _field_tag_reference, "optional secondary firing damage#this effect is used when the weapon is loaded and fired normally", &global_damage_effect_or_response_definition_reference, NULL },
    { _field_tag_reference, "firing rider damage#this effect is used when the weapon is loaded and fired normally", &global_damage_effect_or_response_definition_reference, NULL },
    { _field_tag_reference, "misfire rider damage#this effect is used when the weapon is loaded but fired while overheated", &global_damage_effect_or_response_definition_reference, NULL },
    { _field_tag_reference, "empty rider damage#this effect is used when the weapon is not loaded", &global_damage_effect_or_response_definition_reference, NULL },
    { _field_tag_reference, "optional secondary firing rider damage#this effect is used when the weapon is loaded and fired normally", &global_damage_effect_or_response_definition_reference, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition barrel_firing_effect_field_set[] =
{
    declare_legacy_field_set(barrel_firing_effect_fields_v1, "barrel_firing_effect_fields_v1", sizeof(barrel_firing_effect_v1), 0, NONE, barrel_firing_effect_conversion_func),
    declare_legacy_field_set(barrel_firing_effect_fields_v2, "barrel_firing_effect_fields_v2", sizeof(barrel_firing_effect), 0, NONE, NULL),
};

static s_tag_struct_legacy_vtable barrel_firing_effect_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition barrel_firing_effect_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim barrel_firing_effect_block_struct_definition_vtable_shim(
    &barrel_firing_effect_block_struct_definition_legacy_vtable, &barrel_firing_effect_block_struct_definition_manual_fixup);

static s_tag_struct_definition barrel_firing_effect_block_struct_definition =
{
    "barrel_firing_effect_block", "barrel_firing_effect_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 414,
    { 0x28BBFA00, 0x756842B0, 0x94E75CD1, 0xB8E7F4E6 },
    barrel_firing_effect_field_set[NUMBEROF(barrel_firing_effect_field_set) - 1].fields,
    barrel_firing_effect_field_set[NUMBEROF(barrel_firing_effect_field_set) - 1].struct_size,
    barrel_firing_effect_field_set[NUMBEROF(barrel_firing_effect_field_set) - 1].size_string,
    barrel_firing_effect_field_set[NUMBEROF(barrel_firing_effect_field_set) - 1].alignment_bits,
    NONE, NONE, NULL,
    NUMBEROF(barrel_firing_effect_field_set) - 1,
    barrel_firing_effect_field_set,
    NUMBEROF(barrel_firing_effect_field_set),
    NUMBEROF(barrel_firing_effect_field_set) > 1 ? &barrel_firing_effect_field_set[NUMBEROF(barrel_firing_effect_field_set) - 2] : NULL,
    false,
    &barrel_firing_effect_block_struct_definition_vtable_shim,
};

static s_tag_block_definition barrel_firing_effect_block =
{
    "barrel_firing_effect_block", "barrel_firing_effect_block", 4, "k_weapon_barrel_effect_count", &barrel_firing_effect_block_struct_definition
};

s_tag_field weapon_barrel_damage_effect_fields_v1[] =
{
    { _field_terminator, NULL, NULL, NULL },
};

s_tag_field weapon_barrel_damage_effect_fields_v2[] =
{
    { _field_tag_reference, "damage effect", &global_damage_reference, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition weapon_barrel_damage_effect_field_set[] =
{
    declare_legacy_field_set(weapon_barrel_damage_effect_fields_v1, "weapon_barrel_damage_effect_fields_v1", 0, 0, NONE, NULL),
    declare_legacy_field_set(weapon_barrel_damage_effect_fields_v2, "weapon_barrel_damage_effect_fields_v2", sizeof(s_tag_reference), 0, NONE, NULL),
};

static s_tag_struct_legacy_vtable weapon_barrel_damage_effect_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition weapon_barrel_damage_effect_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim weapon_barrel_damage_effect_struct_vtable_shim(
    &weapon_barrel_damage_effect_struct_legacy_vtable, &weapon_barrel_damage_effect_struct_manual_fixup);

static s_tag_struct_definition weapon_barrel_damage_effect_struct =
{
    "weapon_barrel_damage_effect_struct", "weapon_barrel_damage_effect_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 479,
    { 0x0CC000C1, 0x6C214FBD, 0x8B1DF64F, 0xC75CB408 },
    weapon_barrel_damage_effect_field_set[NUMBEROF(weapon_barrel_damage_effect_field_set) - 1].fields,
    weapon_barrel_damage_effect_field_set[NUMBEROF(weapon_barrel_damage_effect_field_set) - 1].struct_size,
    weapon_barrel_damage_effect_field_set[NUMBEROF(weapon_barrel_damage_effect_field_set) - 1].size_string,
    weapon_barrel_damage_effect_field_set[NUMBEROF(weapon_barrel_damage_effect_field_set) - 1].alignment_bits,
    'wbde', NONE, NULL,
    NUMBEROF(weapon_barrel_damage_effect_field_set) - 1,
    weapon_barrel_damage_effect_field_set,
    NUMBEROF(weapon_barrel_damage_effect_field_set),
    NUMBEROF(weapon_barrel_damage_effect_field_set) > 1 ? &weapon_barrel_damage_effect_field_set[NUMBEROF(weapon_barrel_damage_effect_field_set) - 2] : NULL,
    false,
    &weapon_barrel_damage_effect_struct_vtable_shim,
};

static s_tag_struct_legacy_vtable weapon_barrel_firing_parameters_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition weapon_barrel_firing_parameters_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim weapon_barrel_firing_parameters_struct_vtable_shim(
    &weapon_barrel_firing_parameters_struct_legacy_vtable, &weapon_barrel_firing_parameters_struct_manual_fixup);

static s_tag_field weapon_barrel_firing_parameters_struct_fields[] =
{
    { _field_real_bounds, "rounds per second#the number of firing effects created per second", NULL, NULL },
    { _field_string_id, "rate of fire acceleration#function value sets the current rate of fire when the barrel is firing", NULL, NULL },
    { _field_real, "acceleration time:seconds#the continuous firing time it takes for the weapon to achieve its final rounds per second", NULL, NULL },
    { _field_string_id, "rate of fire deceleration#function value sets the current rate of fire when the barrel is not firing", NULL, NULL },
    { _field_real, "deceleration time:seconds#the continuous idle time it takes for the weapon to return from its final rounds per second to its initial", NULL, NULL },
    { _field_real, "barrel spin scale#scale the barrel spin speed by this amount", NULL, NULL },
    { _field_real_fraction, "blurred rate of fire#a percentage between 0 and 1 which controls how soon in its firing animation the weapon blurs", NULL, NULL },
    { static_cast<e_tag_field>(35), "shots per fire#allows designer caps to the shots you can fire from one firing action", NULL, NULL },
    { _field_real, "fire recovery time:seconds#how long after a set of shots it takes before the barrel can fire again", NULL, NULL },
    { _field_real_fraction, "soft recovery fraction#how much of the recovery allows shots to be queued", NULL, NULL },
    { _field_real, "melee  fire recovery time:seconds#how long after a set of shots it takes before the weapon can melee", NULL, NULL },
    { _field_real_fraction, "melee soft recovery fraction#how much of the melee recovery allows melee to be queued", NULL, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition weapon_barrel_firing_parameters_struct =
{
    "weapon_barrel_firing_parameters_struct", "weapon_barrel_firing_parameters_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 806,
    { 0x85D673EA, 0x92E147FF, 0xB5F3E5BA, 0x101796F3 },
    weapon_barrel_firing_parameters_struct_fields, 52, "sizeof(s_weapon_barrel_firing_params_definition)", 0,
    'wpfr', 52, NULL, 0, NULL, 0, NULL, false,
    &weapon_barrel_firing_parameters_struct_vtable_shim
};

static s_tag_struct_legacy_vtable weapon_barrel_firing_error_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition weapon_barrel_firing_error_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim weapon_barrel_firing_error_struct_vtable_shim(
    &weapon_barrel_firing_error_struct_legacy_vtable, &weapon_barrel_firing_error_struct_manual_fixup);

static s_tag_field weapon_barrel_firing_error_struct_fields[] =
{
    { _field_real, "deceleration time:seconds#the continuous idle time it takes for the weapon to return to its initial error", NULL, NULL },
    { _field_real_bounds, "damage error#the range of angles (in degrees) that a damaged weapon will skew fire", NULL, NULL },
    { _field_angle, "min error look pitch rate#yaw rate is doubled", NULL, NULL },
    { _field_angle, "full error look pitch rate#yaw rate is doubled", NULL, NULL },
    { _field_real, "look pitch error power#use to soften or sharpen the rate ding", NULL, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition weapon_barrel_firing_error_struct =
{
    "weapon_barrel_firing_error_struct", "weapon_barrel_firing_error_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 836,
    { 0xB76772F5, 0x98BB4797, 0xBC2BC6CD, 0x43C3E14E },
    weapon_barrel_firing_error_struct_fields, 24, "sizeof(real)*6", 0,
    'wper', 24, NULL, 0, NULL, 0, NULL, false,
    &weapon_barrel_firing_error_struct_vtable_shim
};

static s_tag_struct_legacy_vtable weapon_barrel_function_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition weapon_barrel_function_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim weapon_barrel_function_block_struct_definition_vtable_shim(
    &weapon_barrel_function_block_struct_definition_legacy_vtable, &weapon_barrel_function_block_struct_definition_manual_fixup);

static s_tag_field weapon_barrel_function_block_fields[] =
{
    { _field_struct, "function", &scalar_function_named_struct, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition weapon_barrel_function_block_struct_definition =
{
    "weapon_barrel_function_block", "weapon_barrel_function_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 846,
    { 0x7DB0BB50, 0xDD6D4AB6, 0xB1680928, 0x130AE1C8 },
    weapon_barrel_function_block_fields, 20, "sizeof(c_function_definition)", 0,
    NONE, NONE, NULL, 0, NULL, 0, NULL, false,
    &weapon_barrel_function_block_struct_definition_vtable_shim
};

static s_tag_block_definition weapon_barrel_function_block =
{
    "weapon_barrel_function_block", "weapon_barrel_function_block", 1, "1", &weapon_barrel_function_block_struct_definition
};

static s_tag_struct_legacy_vtable weapon_barrel_projectile_accuracy_penalty_function_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition weapon_barrel_projectile_accuracy_penalty_function_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim weapon_barrel_projectile_accuracy_penalty_function_struct_vtable_shim(
    &weapon_barrel_projectile_accuracy_penalty_function_struct_legacy_vtable, &weapon_barrel_projectile_accuracy_penalty_function_struct_manual_fixup);

static s_tag_field weapon_barrel_projectile_accuracy_penalty_function_struct_fields[] =
{
    { _field_block, "firing penalty function#percentage accuracy lost when the barrel has fired", &weapon_barrel_function_block, NULL },
    { _field_block, "firing crouched penalty function#percentage accuracy lost when the barrel has fired from a crouched position", &weapon_barrel_function_block, NULL },
    { _field_block, "moving penalty function#percentage accuracy lost when moving", &weapon_barrel_function_block, NULL },
    { _field_block, "turning penalty function#percentage accuracy lost when turning the camera", &weapon_barrel_function_block, NULL },
    { _field_real, "error angle max rotation#angle which represents the maximum input to the turning penalty function.", NULL, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition weapon_barrel_projectile_accuracy_penalty_function_struct =
{
    "weapon_barrel_projectile_accuracy_penalty_function_struct", "weapon_barrel_projectile_accuracy_penalty_function_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 852,
    { 0x7D45A208, 0xAA304F19, 0x847FE6F6, 0x5B453291 },
    weapon_barrel_projectile_accuracy_penalty_function_struct_fields, 52, "sizeof(s_projectile_accuracy_penalty_functions)", 0,
    'wpaf', NONE, NULL, 0, NULL, 0, NULL, false,
    &weapon_barrel_projectile_accuracy_penalty_function_struct_vtable_shim
};

static s_tag_struct_legacy_vtable weapon_barrel_projectile_accuracy_penalty_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition weapon_barrel_projectile_accuracy_penalty_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim weapon_barrel_projectile_accuracy_penalty_struct_vtable_shim(
    &weapon_barrel_projectile_accuracy_penalty_struct_legacy_vtable, &weapon_barrel_projectile_accuracy_penalty_struct_manual_fixup);

static s_tag_field weapon_barrel_projectile_accuracy_penalty_struct_fields[] =
{
    { _field_custom, "accuracy penalties", NULL, (void *)'fgrb' },
    { _field_real, "reload penalty#percentage accuracy lost when reloading", NULL, NULL },
    { _field_real, "switch penalty#percentage accuracy lost when switching weapons", NULL, NULL },
    { _field_real, "zoom penalty#percentage accuracy lost when zooming in/out", NULL, NULL },
    { _field_real, "jump penalty#percentage accuracy lost when jumping", NULL, NULL },
    { _field_custom, "single wield penalties", NULL, (void *)'fgrb' },
    { _field_struct, "single wield penalties", &weapon_barrel_projectile_accuracy_penalty_function_struct, NULL },
    { _field_custom, NULL, NULL, (void *)'fgre' },
    { _field_custom, "dual wield penalties", NULL, (void *)'fgrb' },
    { _field_struct, "dual wield penalties", &weapon_barrel_projectile_accuracy_penalty_function_struct, NULL },
    { _field_custom, NULL, NULL, (void *)'fgre' },
    { _field_custom, NULL, NULL, (void *)'fgre' },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition weapon_barrel_projectile_accuracy_penalty_struct =
{
    "weapon_barrel_projectile_accuracy_penalty_struct", "weapon_barrel_projectile_accuracy_penalty_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 866,
    { 0x058C5820, 0x7637243A, 0x2D036E58, 0x11C1972B },
    weapon_barrel_projectile_accuracy_penalty_struct_fields, 120, "sizeof(s_projectile_accuracy_penalty_info)", 0,
    'wpea', NONE, NULL, 0, NULL, 0, NULL, false,
    &weapon_barrel_projectile_accuracy_penalty_struct_vtable_shim
};

static s_tag_field weapon_barrel_definition_fields_v1[] =
{
    { _field_long_flags, "flags", &weapon_barrel_flags, NULL },
    { _field_real_bounds, "rounds per second#the number of firing effects created per second", NULL, NULL },
    { _field_real, "acceleration time:seconds#the continuous firing time it takes for the weapon to achieve its final rounds per second", NULL, NULL },
    { _field_real, "deceleration time:seconds#the continuous idle time it takes for the weapon to return from its final rounds per second to its initial", NULL, NULL },
    { _field_real_fraction, "blurred rate of fire#a percentage between 0 and 1 which controls how soon in its firing animation the weapon blurs", NULL, NULL },
    { static_cast<e_tag_field>(35), "shots per fire#allows designer caps to the shots you can fire from one firing action", NULL, NULL },
    { _field_real, "fire recovery time:seconds#how long after a set of shots it takes before the barrel can fire again", NULL, NULL },
    { _field_real_fraction, "soft recovery fraction#how much of the recovery allows shots to be queued", NULL, NULL },
    { _field_short_block_index, "magazine#the magazine from which this trigger draws its ammunition", &magazines, NULL },
    { _field_short_integer, "rounds per shot#the number of rounds expended to create a single firing effect", NULL, NULL },
    { _field_short_integer, "minimum rounds loaded#the minimum number of rounds necessary to fire the weapon", NULL, NULL },
    { _field_short_integer, "rounds between tracers#the number of non-tracer rounds fired between tracers", NULL, NULL },
    { _field_custom, NULL, NULL, (void *)'amkr' },
    { _field_string_id, "optional barrel marker name", NULL, NULL },
    { _field_pad, "HHH", (void *)2, NULL },
    { _field_enum, "firing noise#how loud this weapon appears to the AI", &ai_sound_volume_enum, NULL },
    { _field_pad, "JXHK", (void *)8, NULL },
    { _field_real, "acceleration time:seconds#the continuous firing time it takes for the weapon to achieve its final error", NULL, NULL },
    { _field_real, "deceleration time:seconds#the continuous idle time it takes for the weapon to return to its initial error", NULL, NULL },
    { _field_real_bounds, "damage error#the range of angles (in degrees) that a damaged weapon will skew fire", NULL, NULL },
    { _field_real, "acceleration time:seconds#the continuous firing time it takes for the weapon to achieve its final error", NULL, NULL },
    { _field_real, "deceleration time:seconds#the continuous idle time it takes for the weapon to return to its initial error", NULL, NULL },
    { _field_pad, "TQUSQGP", (void *)8, NULL },
    { _field_angle, "minimum error:degrees", NULL, NULL },
    { static_cast<e_tag_field>(36), "error angle:degrees", NULL, NULL },
    { _field_real_fraction, "dual wield damage scale", NULL, NULL },
    { _field_pad, "JKT", (void *)20, NULL },
    { _field_enum, "distribution function", &weapon_barrel_distribution_functions, NULL },
    { _field_short_integer, "projectiles per shot", NULL, NULL },
    { _field_real, "distribution angle:degrees", NULL, NULL },
    { _field_pad, "QHL", (void *)4, NULL },
    { _field_angle, "minimum error:degrees", NULL, NULL },
    { static_cast<e_tag_field>(36), "error angle:degrees", NULL, NULL },
    { static_cast<e_tag_field>(23), "first person offset:world units#+x is forward, +z is up, +y is left", NULL, NULL },
    { _field_char_enum, "damage effect reporting type", &global_damage_reporting_enum_definition, NULL },
    { _field_pad, "RYZQIHM", (void *)3, NULL },
    { _field_tag_reference, "projectile", &global_projectile_reference, NULL },
    { _field_struct, "eh", &weapon_barrel_damage_effect_struct, NULL },
    { _field_real, "ejection port recovery time#the amount of time (in seconds) it takes for the ejection port to transition from 1.0 (open) to 0.0 (closed) after a shot has been fired", NULL, NULL },
    { _field_real, "illumination recovery time#the amount of time (in seconds) it takes the illumination function to transition from 1.0 (bright) to 0.0 (dark) after a shot has been fired", NULL, NULL },
    { _field_pad, "KYNR", (void *)12, NULL },
    { _field_real_fraction, "heat generated per round:[0,1]#the amount of heat generated each time the trigger is fired", NULL, NULL },
    { _field_real_fraction, "age generated per round:[0,1]#the amount the weapon ages each time the trigger is fired", NULL, NULL },
    { _field_pad, "EN", (void *)4, NULL },
    { _field_real, "overload time:seconds#the next trigger fires this often while holding down this trigger", NULL, NULL },
    { _field_pad, "NBTAQHOM", (void *)8, NULL },
    { static_cast<e_tag_field>(36), "angle change per shot#angle change per shot of the weapon during firing", NULL, NULL },
    { _field_real, "acceleration time:seconds#the continuous firing time it takes for the weapon to achieve its final angle change per shot", NULL, NULL },
    { _field_real, "deceleration time:seconds#the continuous idle time it takes for the weapon to return to its initial angle change per shot", NULL, NULL },
    { _field_enum, "angle change function#function used to scale between initial and final angle change per shot", &global_transition_functions_enum, NULL },
    { _field_pad, "JNTM", (void *)2, NULL },
    { _field_pad, "PMLCMFI", (void *)8, NULL },
    { _field_enum, "prediction type", &barrel_prediction_type_enum, NULL },
    { _field_pad, "P", (void *)2, NULL },
    { _field_pad, "FW", (void *)24, NULL },
    { _field_block, "firing effects#firing effects determine what happens when this trigger is fired", &barrel_firing_effect_block, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_field weapon_barrel_definition_fields_v2[] =
{
    { _field_long_flags, "flags", &weapon_barrel_flags, NULL },
    { _field_explanation, "firing", "", NULL },
    { _field_real_bounds, "rounds per second#the number of firing effects created per second", NULL, NULL },
    { _field_real, "acceleration time:seconds#the continuous firing time it takes for the weapon to achieve its final rounds per second", NULL, NULL },
    { _field_real, "deceleration time:seconds#the continuous idle time it takes for the weapon to return from its final rounds per second to its initial", NULL, NULL },
    { _field_real_fraction, "blurred rate of fire#a percentage between 0 and 1 which controls how soon in its firing animation the weapon blurs", NULL, NULL },
    { static_cast<e_tag_field>(35), "shots per fire#allows designer caps to the shots you can fire from one firing action", NULL, NULL },
    { _field_real, "fire recovery time:seconds#how long after a set of shots it takes before the barrel can fire again", NULL, NULL },
    { _field_real_fraction, "soft recovery fraction#how much of the recovery allows shots to be queued", NULL, NULL },
    { _field_short_block_index, "magazine#the magazine from which this trigger draws its ammunition", &magazines, NULL },
    { _field_short_integer, "rounds per shot#the number of rounds expended to create a single firing effect", NULL, NULL },
    { _field_short_integer, "minimum rounds loaded#the minimum number of rounds necessary to fire the weapon", NULL, NULL },
    { _field_short_integer, "rounds between tracers#the number of non-tracer rounds fired between tracers", NULL, NULL },
    { _field_custom, NULL, NULL, (void *)'amkr' },
    { _field_string_id, "optional barrel marker name", NULL, NULL },
    { _field_explanation, "prediction properties", "what the behavior of this barrel is in a predicted network game", NULL },
    { _field_enum, "prediction type", &barrel_prediction_type_enum, NULL },
    { _field_enum, "firing noise#how loud this weapon appears to the AI", &ai_sound_volume_enum, NULL },
    { _field_explanation, "error", "", NULL },
    { _field_real, "acceleration time:seconds#the continuous firing time it takes for the weapon to achieve its final error", NULL, NULL },
    { _field_real, "deceleration time:seconds#the continuous idle time it takes for the weapon to return to its initial error", NULL, NULL },
    { _field_real_bounds, "damage error#the range of angles (in degrees) that a damaged weapon will skew fire", NULL, NULL },
    { _field_explanation, "dual weapon error", "", NULL },
    { _field_real, "acceleration time:seconds#the continuous firing time it takes for the weapon to achieve its final error", NULL, NULL },
    { _field_real, "deceleration time:seconds#the continuous idle time it takes for the weapon to return to its initial error", NULL, NULL },
    { _field_pad, "IIJ", (void *)8, NULL },
    { _field_angle, "minimum error:degrees", NULL, NULL },
    { static_cast<e_tag_field>(36), "error angle:degrees", NULL, NULL },
    { _field_real_fraction, "dual wield damage scale", NULL, NULL },
    { _field_explanation, "projectile", "", NULL },
    { _field_enum, "distribution function", &weapon_barrel_distribution_functions, NULL },
    { _field_short_integer, "projectiles per shot", NULL, NULL },
    { _field_real, "distribution angle:degrees", NULL, NULL },
    { _field_angle, "minimum error:degrees", NULL, NULL },
    { static_cast<e_tag_field>(36), "error angle:degrees", NULL, NULL },
    { static_cast<e_tag_field>(23), "first person offset:world units#+x is forward, +z is up, +y is left", NULL, NULL },
    { _field_char_enum, "damage effect reporting type", &global_damage_reporting_enum_definition, NULL },
    { _field_pad, "MDVFKBPYK", (void *)3, NULL },
    { _field_tag_reference, "projectile", &global_projectile_reference, NULL },
    { _field_struct, "eh", &weapon_barrel_damage_effect_struct, NULL },
    { _field_explanation, "misc", "", NULL },
    { _field_real, "ejection port recovery time#the amount of time (in seconds) it takes for the ejection port to transition from 1.0 (open) to 0.0 (closed) after a shot has been fired", NULL, NULL },
    { _field_real, "illumination recovery time#the amount of time (in seconds) it takes the illumination function to transition from 1.0 (bright) to 0.0 (dark) after a shot has been fired", NULL, NULL },
    { _field_real_fraction, "heat generated per round:[0,1]#the amount of heat generated each time the trigger is fired", NULL, NULL },
    { _field_real_fraction, "age generated per round:[0,1]#the amount the weapon ages each time the trigger is fired", NULL, NULL },
    { _field_real, "overload time:seconds#the next trigger fires this often while holding down this trigger", NULL, NULL },
    { _field_explanation, "angle change (recoil)", "", NULL },
    { static_cast<e_tag_field>(36), "angle change per shot#angle change per shot of the weapon during firing", NULL, NULL },
    { _field_real, "acceleration time:seconds#the continuous firing time it takes for the weapon to achieve its final angle change per shot", NULL, NULL },
    { _field_real, "deceleration time:seconds#the continuous idle time it takes for the weapon to return to its initial angle change per shot", NULL, NULL },
    { _field_enum, "angle change function#function used to scale between initial and final angle change per shot", &global_transition_functions_enum, NULL },
    { _field_pad, "YZHBVKFFY", (void *)2, NULL },
    { _field_pad, "B", (void *)8, NULL },
    { _field_pad, "FQHIF", (void *)24, NULL },
    { _field_block, "firing effects#firing effects determine what happens when this trigger is fired", &barrel_firing_effect_block, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_field weapon_barrel_definition_fields[] =
{
    { _field_long_flags, "flags", &weapon_barrel_flags, NULL },
    { _field_explanation, "firing", "", NULL },
    { _field_struct, "firing", &weapon_barrel_firing_parameters_struct, NULL },
    { _field_short_block_index, "magazine#the magazine from which this trigger draws its ammunition", &magazines, NULL },
    { _field_short_integer, "rounds per shot#the number of rounds expended to create a single firing effect", NULL, NULL },
    { _field_short_integer, "minimum rounds loaded#the minimum number of rounds necessary to fire the weapon", NULL, NULL },
    { _field_short_integer, "rounds between tracers#the number of non-tracer rounds fired between tracers", NULL, NULL },
    { _field_custom, NULL, NULL, (void *)'amkr' },
    { _field_string_id, "optional barrel marker name", NULL, NULL },
    { _field_enum, "firing noise#how loud this weapon appears to the AI", &ai_sound_volume_enum, NULL },
    { _field_explanation, "prediction properties", "what the behavior of this barrel is in a predicted network game", NULL },
    { _field_enum, "prediction type", &barrel_prediction_type_enum, NULL },
    { _field_real, "event_synchronized_projectiles_per_second#Valid only for barrels set to prediction type \"continuous\". Controls how many projectiles per second can be individually synchronized (use debug_projectiles to diagnose).", NULL, NULL },
    { _field_real, "maximum_barrel_error_for_event_synchronization#Valid only for barrels set to prediction type \"continuous\". If the barrel's current error level is over this value (zero to one scale), we will not consider synchronizing projectiles with individual events (use debug_projectiles to diagnose).", NULL, NULL },
    { _field_explanation, "firing error", "full error look pitch rate controlls how fast you can turn \nwith full error, yaw is implied from pitch. 0==130.\nfor reference, profile sensitivities are set to:\n1: 40\n3: 60\n9: 130\n", NULL },
    { _field_struct, "firing error", &weapon_barrel_firing_error_struct, NULL },
    { _field_explanation, "projectile", "", NULL },
    { _field_enum, "distribution function", &weapon_barrel_distribution_functions, NULL },
    { _field_short_integer, "projectiles per shot", NULL, NULL },
    { _field_real, "distribution angle:degrees", NULL, NULL },
    { _field_angle, "minimum error:degrees", NULL, NULL },
    { static_cast<e_tag_field>(36), "error angle:degrees", NULL, NULL },
    { _field_struct, "accuracy penalties", &weapon_barrel_projectile_accuracy_penalty_struct, NULL },
    { _field_block, "first person offset", &weapon_barrel_first_person_offset_block, NULL },
    { _field_char_enum, "damage effect reporting type", &global_damage_reporting_enum_definition, NULL },
    { _field_pad, "DGSXQ", (void *)3, NULL },
    { _field_tag_reference, "projectile", &global_projectile_reference, NULL },
    { _field_tag_reference, "optional secondary projectile", &global_projectile_reference, NULL },
    { _field_struct, "eh", &weapon_barrel_damage_effect_struct, NULL },
    { _field_tag_reference, "crate projectile", &crate_projectile_reference, NULL },
    { _field_real, "crate projectile speed", NULL, NULL },
    { _field_explanation, "misc", "", NULL },
    { _field_real, "ejection port recovery time#the amount of time (in seconds) it takes for the ejection port to transition from 1.0 (open) to 0.0 (closed) after a shot has been fired", NULL, NULL },
    { _field_real, "illumination recovery time#the amount of time (in seconds) it takes the illumination function to transition from 1.0 (bright) to 0.0 (dark) after a shot has been fired", NULL, NULL },
    { _field_real_fraction, "heat generated per round:[0,1]#the amount of heat generated each time the barrel fires. Unlike the name suggests, this amount of heat is NOT applied per projectile created.", NULL, NULL },
    { _field_string_id, "heat generated per round function&heat generated per round#function value sets the amount of heat to add to the weapon each tick the barrel is firing", NULL, NULL },
    { _field_real_fraction, "age generated per round:[0,1]#the amount the weapon ages each time the trigger is fired", NULL, NULL },
    { _field_real_fraction, "CAMPAIGN age generated per round:[0,1]#the amount the weapon ages each time the trigger is fired", NULL, NULL },
    { _field_real, "overload time:seconds#the next trigger fires this often while holding down this trigger", NULL, NULL },
    { _field_real, "runtime illumination recovery rate!", NULL, NULL },
    { _field_real, "runtime ejection port recovery rate!", NULL, NULL },
    { _field_real, "runtime rate of fire acceleration rate!", NULL, NULL },
    { _field_real, "runtime rate of fire deceleration rate!", NULL, NULL },
    { _field_real, "runtime error deceleration rate!", NULL, NULL },
    { _field_block, "firing effects#firing effects determine what happens when this trigger is fired", &barrel_firing_effect_block, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition weapon_barrel_definition_field_set[] =
{
    declare_legacy_field_set(weapon_barrel_definition_fields_v1, "weapon_barrel_definition_fields_v1", sizeof(weapon_barrel_definition_v1), 0, NONE, weapon_barrel_definition_conversion_func_v1),
    declare_legacy_field_set(weapon_barrel_definition_fields_v2, "weapon_barrel_definition_fields_v2", sizeof(weapon_barrel_definition_v2), 0, NONE, weapon_barrel_definition_conversion_func_v2),
    declare_legacy_field_set(weapon_barrel_definition_fields, "weapon_barrel_definition_fields", sizeof(weapon_barrel_definition), 0, NONE, NULL),
};

static s_tag_struct_legacy_vtable weapon_barrels_struct_definition_legacy_vtable =
{
    NULL, NULL, NULL, NULL, NULL, format_barrel_definition, NULL
};
static s_tag_struct_manual_fixup_definition weapon_barrels_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim weapon_barrels_struct_definition_vtable_shim(
    &weapon_barrels_struct_definition_legacy_vtable, &weapon_barrels_struct_definition_manual_fixup);

static s_tag_struct_definition weapon_barrels_struct_definition =
{
    "weapon_barrels", "weapon_barrels",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1117,
    { 0x52D6B3B0, 0x3234423B, 0x95125B72, 0xFC44714A },
    weapon_barrel_definition_field_set[NUMBEROF(weapon_barrel_definition_field_set) - 1].fields,
    weapon_barrel_definition_field_set[NUMBEROF(weapon_barrel_definition_field_set) - 1].struct_size,
    weapon_barrel_definition_field_set[NUMBEROF(weapon_barrel_definition_field_set) - 1].size_string,
    weapon_barrel_definition_field_set[NUMBEROF(weapon_barrel_definition_field_set) - 1].alignment_bits,
    NONE, NONE, NULL,
    NUMBEROF(weapon_barrel_definition_field_set) - 1,
    weapon_barrel_definition_field_set,
    NUMBEROF(weapon_barrel_definition_field_set),
    NUMBEROF(weapon_barrel_definition_field_set) > 1 ? &weapon_barrel_definition_field_set[NUMBEROF(weapon_barrel_definition_field_set) - 2] : NULL,
    false,
    &weapon_barrels_struct_definition_vtable_shim,
};

static s_tag_block_definition weapon_barrels =
{
    "weapon_barrels", "weapon_barrels", 2, "k_weapon_barrel_count", &weapon_barrels_struct_definition
};

static char const * weapon_trigger_inputs_strings[] =
{
    "right trigger",
    "left trigger",
    "melee attack",
};
static s_string_list_definition weapon_trigger_inputs =
{
    "weapon_trigger_inputs", NUMBEROF(weapon_trigger_inputs_strings), weapon_trigger_inputs_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1121 }
};

static char const * weapon_trigger_overcharged_actions_strings[] =
{
    "none",
    "explode",
    "discharge",
};
static s_string_list_definition weapon_trigger_overcharged_actions =
{
    "weapon_trigger_overcharged_actions", NUMBEROF(weapon_trigger_overcharged_actions_strings), weapon_trigger_overcharged_actions_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1128 }
};

static char const * weapon_trigger_behaviors_strings[] =
{
    "spew#fires its primary action barrel whenever the trigger is down",
    "latch#fires its primary action barrel when the trigger is down and then latches",
    "latch-autofire#fires its primary action barrel once if pulsed quickly or if not depressed all the way, otherwise does secondary behavior",
    "latch-tether#tethers projectiles if latched long enough, on release the tethered projectile detonates",
    "charge#charges the trigger",
    "latch-zoom#latched; fires its primary action barrel when unzoomed, secondary when zoomed",
    "spew-charge",
    "sword-charge",
};
static s_string_list_definition weapon_trigger_behaviors =
{
    "weapon_trigger_behaviors", NUMBEROF(weapon_trigger_behaviors_strings), weapon_trigger_behaviors_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1135 }
};

static char const * weapon_trigger_autofire_actions_strings[] =
{
    "fire",
    "charge",
    "fire other",
};
static s_string_list_definition weapon_trigger_autofire_actions =
{
    "weapon_trigger_autofire_actions", NUMBEROF(weapon_trigger_autofire_actions_strings), weapon_trigger_autofire_actions_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1147 }
};

static char const * trigger_prediction_type_enum_strings[] =
{
    "none",
    "spew",
    "charge",
};
static s_string_list_definition trigger_prediction_type_enum =
{
    "trigger_prediction_type_enum", NUMBEROF(trigger_prediction_type_enum_strings), trigger_prediction_type_enum_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1154 }
};

static char const * weapon_trigger_definition_flags_strings[] =
{
    "autofire single action only",
};
static s_string_list_definition weapon_trigger_definition_flags =
{
    "weapon_trigger_definition_flags", NUMBEROF(weapon_trigger_definition_flags_strings), weapon_trigger_definition_flags_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1161 }
};

static char const * weapon_trigger_charging_flags_strings[] =
{
    "can fire from partial charge#discharging a partially charged weapon will spew for the charged fraction of the spew time set below",
};
static s_string_list_definition weapon_trigger_charging_flags =
{
    "weapon_trigger_charging_flags", NUMBEROF(weapon_trigger_charging_flags_strings), weapon_trigger_charging_flags_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1183 }
};

static s_tag_struct_legacy_vtable weapon_trigger_autofire_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition weapon_trigger_autofire_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim weapon_trigger_autofire_struct_vtable_shim(
    &weapon_trigger_autofire_struct_legacy_vtable, &weapon_trigger_autofire_struct_manual_fixup);

static s_tag_field weapon_trigger_autofire_struct_fields[] =
{
    { _field_explanation, "AUTOFIRE", "", NULL },
    { _field_real, "autofire time", NULL, NULL },
    { _field_real, "autofire throw", NULL, NULL },
    { _field_enum, "secondary action", &weapon_trigger_autofire_actions, NULL },
    { _field_enum, "primary action", &weapon_trigger_autofire_actions, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition weapon_trigger_autofire_struct =
{
    "weapon_trigger_autofire_struct", "weapon_trigger_autofire_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1166,
    { 0x2E880044, 0x234145A2, 0x803AC387, 0xB24AF26C },
    weapon_trigger_autofire_struct_fields, 12, "sizeof(struct weapon_trigger_definition::s_autofire_fields)", 0,
    'wtas', NONE, NULL, 0, NULL, 0, NULL, false,
    &weapon_trigger_autofire_struct_vtable_shim
};

static s_tag_struct_legacy_vtable weapon_trigger_charging_fire_fraction_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition weapon_trigger_charging_fire_fraction_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim weapon_trigger_charging_fire_fraction_struct_definition_vtable_shim(
    &weapon_trigger_charging_fire_fraction_struct_definition_legacy_vtable, &weapon_trigger_charging_fire_fraction_struct_definition_manual_fixup);

static s_tag_field weapon_trigger_charging_fire_fraction_fields[] =
{
    { _field_real_fraction, "charge fraction^:[0.1]#charging fraction at which the weapon should additionally fire a shot.", NULL, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition weapon_trigger_charging_fire_fraction_struct_definition =
{
    "weapon_trigger_charging_fire_fraction", "weapon_trigger_charging_fire_fraction",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1188,
    { 0x59082A5C, 0x8986456E, 0xBF034B9A, 0x229B0B5E },
    weapon_trigger_charging_fire_fraction_fields, 4, "sizeof(real)", 0,
    NONE, NONE, NULL, 0, NULL, 0, NULL, false,
    &weapon_trigger_charging_fire_fraction_struct_definition_vtable_shim
};

static s_tag_block_definition weapon_trigger_charging_fire_fraction =
{
    "weapon_trigger_charging_fire_fraction", "weapon_trigger_charging_fire_fraction", 16, "MAXIMUM_CHARGING_FIRE_FRACTIONS_PER_TRIGGER", &weapon_trigger_charging_fire_fraction_struct_definition
};

static s_tag_struct_legacy_vtable weapon_trigger_charging_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition weapon_trigger_charging_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim weapon_trigger_charging_struct_vtable_shim(
    &weapon_trigger_charging_struct_legacy_vtable, &weapon_trigger_charging_struct_manual_fixup);

static s_tag_field weapon_trigger_charging_struct_fields[] =
{
    { _field_explanation, "CHARGING", "", NULL },
    { _field_real, "charging time:seconds#the amount of time it takes for this trigger to become fully charged", NULL, NULL },
    { _field_real, "charged time:seconds#the amount of time this trigger can be charged before becoming overcharged", NULL, NULL },
    { _field_char_enum, "overcharged action", &weapon_trigger_overcharged_actions, NULL },
    { _field_byte_flags, "flags", &weapon_trigger_charging_flags, NULL },
    { _field_short_integer, "cancelled trigger throw#96 was the constant in code for the pp", NULL, NULL },
    { _field_real, "charged illumination:[0,1]#the amount of illumination given off when the weapon is fully charged", NULL, NULL },
    { _field_tag_reference, "charging effect#the charging effect is created once when the trigger begins to charge", &weapon_effect_reference, NULL },
    { _field_tag_reference, "charging damage effect#the charging effect is created once when the trigger begins to charge", &global_damage_effect_or_response_definition_reference, NULL },
    { _field_tag_reference, "charging continuous damage response#plays every tick you're charging or charged, scaled to charging fraction", &global_damage_response_definition_reference, NULL },
    { _field_real, "charged drain rate#how much battery to drain per second when charged", NULL, NULL },
    { _field_tag_reference, "discharge effect#the discharging effect is created once when the trigger releases its charge", &weapon_effect_reference, NULL },
    { _field_tag_reference, "discharge damage effect#the discharging effect is created once when the trigger releases its charge", &global_damage_effect_or_response_definition_reference, NULL },
    { _field_block, "fire fractions", &weapon_trigger_charging_fire_fraction, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition weapon_trigger_charging_struct =
{
    "weapon_trigger_charging_struct", "weapon_trigger_charging_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1195,
    { 0x2A90D186, 0xD9FD48DD, 0x879003FA, 0x3B897118 },
    weapon_trigger_charging_struct_fields, 112, "sizeof(struct weapon_trigger_definition::s_charging_fields)", 0,
    'wtcs', NONE, NULL, 0, NULL, 0, NULL, false,
    &weapon_trigger_charging_struct_vtable_shim
};

static s_tag_struct_legacy_vtable weapon_triggers_struct_definition_legacy_vtable =
{
    NULL, NULL, NULL, NULL, NULL, format_trigger_definition, NULL
};
static s_tag_struct_manual_fixup_definition weapon_triggers_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim weapon_triggers_struct_definition_vtable_shim(
    &weapon_triggers_struct_definition_legacy_vtable, &weapon_triggers_struct_definition_manual_fixup);

static s_tag_field weapon_triggers_fields[] =
{
    { _field_long_flags, "flags", &weapon_trigger_definition_flags, NULL },
    { _field_enum, "input", &weapon_trigger_inputs, NULL },
    { _field_enum, "behavior", &weapon_trigger_behaviors, NULL },
    { _field_short_block_index, "primary barrel", &weapon_barrels, NULL },
    { _field_short_block_index, "secondary barrel", &weapon_barrels, NULL },
    { _field_enum, "prediction", &trigger_prediction_type_enum, NULL },
    { _field_pad, "GNFR", (void *)2, NULL },
    { _field_useless_pad, NULL, (void *)28, NULL },
    { _field_struct, "autofire", &weapon_trigger_autofire_struct, NULL },
    { _field_struct, "charging", &weapon_trigger_charging_struct, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition weapon_triggers_struct_definition =
{
    "weapon_triggers", "weapon_triggers",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1216,
    { 0x908CED94, 0x29134ADA, 0x9600E10A, 0x2C4ED066 },
    weapon_triggers_fields, 140, "sizeof(struct weapon_trigger_definition)", 0,
    NONE, NONE, NULL, 0, NULL, 0, NULL, false,
    &weapon_triggers_struct_definition_vtable_shim
};

static s_tag_block_definition weapon_triggers =
{
    "weapon_triggers", "weapon_triggers", 2, "k_weapon_trigger_count", &weapon_triggers_struct_definition
};

static char const * weapon_definition_flags_strings[] =
{
    "vertical heat display",
    "mutually exclusive triggers",
    "attacks automatically on bump",
    "must be readied",
    "doesn't count toward maximum",
    "aim assists only when zoomed",
    "prevents grenade throwing",
    "must be picked up",
    "holds triggers when dropped",
    "prevents melee attack",
    "detonates when dropped",
    "cannot fire at maximum age",
    "secondary trigger overrides grenades",
    "support weapon",
    "enables integrated night vision",
    "AIs use weapon melee damage",
    "allows binoculars",
    "loop fp firing animation",
    "prevents crouching",
    "cannot fire while boosting",
    "use empty melee on empty",
    "uses 3rd person camera",
    "can be dual wielded",
    "can only be dual wielded",
    "melee only",
    "cant fire if parent dead",
    "weapon ages with each kill",
    "allows unaimed lunge",
    "cannot be used by player",
    "hold fp firing animation",
    "strict deviation angle#deviation angle is allowed to be less than primary autoaim angle - for the rocket launcher",
    "notifies target units#aiming this weapon at another player can be important to them - for lock-on weapons",
};
static s_string_list_definition weapon_definition_flags =
{
    "weapon_definition_flags", NUMBEROF(weapon_definition_flags_strings), weapon_definition_flags_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1250 }
};

static char const * weapon_definition_secondary_flags_strings[] =
{
    "magnitizes only when zoomed",
    "force enable equipment tossing",
    "non-lunge melee dash disabled#melee-physics dash is disabled on melees that are not lunges",
    "don't drop on dual wield melee",
    "is equipment special weapon#when checked, this weapon\r\n-is deleted when dropped\r\n-does not count against maximum inventory\r\n-gets deleted on host migrations\r\n-prevents swapping or switching weapons",
    "uses ghost reticle",
    "never overheats",
    "force contrails to come from weapon barrel#setting this forces effects contrails to come from weapon barrel instead of eye point",
    "cannot fire during emp",
    "weapon can headshot",
    "AI cannot fire tracking projectiles#setting this will remove tracking data from AI-fired projectiles",
};
static s_string_list_definition weapon_definition_secondary_flags =
{
    "weapon_definition_secondary_flags", NUMBEROF(weapon_definition_secondary_flags_strings), weapon_definition_secondary_flags_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1286 }
};

static char const * global_weapon_function_string_list_strings[] =
{
    "ready",
    "power",
    "turned_on",
    "heat",
    "overheated",
    "is_venting",
    "venting_time",
    "illumination",
    "primary_ammunition",
    "primary_ammunition_ones",
    "primary_ammunition_tens",
    "secondary_ammunition",
    "primary_ejection_port",
    "secondary_ejection_port",
    "primary_rate_of_fire",
    "secondary_rate_of_fire",
    "primary_firing",
    "secondary_firing",
    "primary_charged",
    "secondary_charged",
    "primary_charged_with_cooldown",
    "secondary_charged_with_cooldown",
    "primary spew",
    "secondary spew",
    "flashlight_intensity",
    "night_vision",
    "age",
    "primary_trigger_down",
    "secondary_trigger_down",
    "barrel_spin",
    "warthog_chaingun_illumination",
    "primary_barrel_firing",
    "primary_barrel_firing_single",
    "primary_barrel_firing_dual_left",
    "primary_barrel_firing_dual_right",
    "secondary_barrel_firing",
    "turning_on",
    "stowed",
    "zoom_level",
    "acceleration_yaw",
    "acceleration_pitch",
    "acceleration_magnitude",
    "tether_state",
    "tether_projectile",
    "tether_distance",
    "tether_exploded",
    "tether_trigger",
    "airstrike_state",
    "airstrike_warmup",
    "airstrike_fire_percentage",
    "airstrike_launch_count_ones",
};
s_string_list_definition global_weapon_function_string_list =
{
    "global_weapon_function_string_list", NUMBEROF(global_weapon_function_string_list_strings), global_weapon_function_string_list_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1356 }
};

static char const * secondary_trigger_modes_strings[] =
{
    "normal",
    "slaved to primary",
    "inhibits primary",
    "loads alterate ammunition",
    "loads multiple primary ammunition",
};
static s_string_list_definition secondary_trigger_modes =
{
    "secondary_trigger_modes", NUMBEROF(secondary_trigger_modes_strings), secondary_trigger_modes_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1358 }
};

static char const * movement_penalty_modes_strings[] =
{
    "always",
    "when zoomed",
    "when zoomed or reloading",
};
static s_string_list_definition movement_penalty_modes =
{
    "movement_penalty_modes", NUMBEROF(movement_penalty_modes_strings), movement_penalty_modes_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1367 }
};

static char const * weapon_types_strings[] =
{
    "undefined",
    "shotgun",
    "needler",
    "plasma pistol",
    "plasma rifle",
    "rocket launcher",
    "energy blade",
    "splaser",
    "shield",
    "scarab gun",
    "wolverine quad",
    "flak cannon",
    "plasma launcher",
};
static s_string_list_definition weapon_types =
{
    "weapon_types", NUMBEROF(weapon_types_strings), weapon_types_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1374 }
};

static char const * weapon_screen_effect_flags_strings[] =
{
    "overrides unit and camera screen effects",
    "unzoomed",
    "zoom level 1",
    "zoom level 2",
};
static s_string_list_definition weapon_screen_effect_flags =
{
    "weapon_screen_effect_flags", NUMBEROF(weapon_screen_effect_flags_strings), weapon_screen_effect_flags_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1539 }
};

static s_tag_reference_definition weapon_model_reference = { 0, 'mode', NULL };

static s_tag_struct_legacy_vtable aim_assist_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition aim_assist_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim aim_assist_struct_vtable_shim(
    &aim_assist_struct_legacy_vtable, &aim_assist_struct_manual_fixup);

static s_tag_field aim_assist_struct_fields[] =
{
    { _field_angle, "autoaim angle:degrees#the maximum angle that autoaim works at full strength", NULL, NULL },
    { _field_real, "autoaim range:world units#the maximum distance that autoaim works at full strength", NULL, NULL },
    { _field_real, "autoaim falloff range:world units#at what point the autoaim starts falling off", NULL, NULL },
    { _field_real, "autoaim near falloff range:world units#at what point the autoaim reaches full power", NULL, NULL },
    { _field_angle, "magnetism angle:degrees#the maximum angle that magnetism works at full strength", NULL, NULL },
    { _field_real, "magnetism range:world units#the maximum distance that magnetism works at full strength", NULL, NULL },
    { _field_real, "magnetism falloff range:world units#at what point magnetism starts falling off", NULL, NULL },
    { _field_real, "magnetism near falloff range:world units#at what point magnetism reaches full power", NULL, NULL },
    { _field_angle, "deviation angle:degrees#the maximum angle that a projectile is allowed to deviate from the gun barrel due to autoaim OR network lead vector reconstruction", NULL, NULL },
    { _field_pad, "ZHV", (void *)4, NULL },
    { _field_pad, "CVYGPMLMX", (void *)16, NULL },
    { _field_pad, "UQXKLVAXI", (void *)4, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition aim_assist_struct =
{
    "aim_assist_struct", "aim_assist_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1408,
    { 0xFD3F0BC9, 0x19DE4608, 0xA91A35B8, 0x0AC45727 },
    aim_assist_struct_fields, 60, "sizeof(struct aim_assist_parameters)", 0,
    'easd', NONE, NULL, 0, NULL, 0, NULL, false,
    &aim_assist_struct_vtable_shim
};

static s_tag_struct_legacy_vtable melee_damage_parameters_block_struct_definition_legacy_vtable =
{
    NULL, melee_damage_parameters_postprocess, NULL, NULL, NULL, format_melee_damage_class_block, NULL
};
static s_tag_struct_manual_fixup_definition melee_damage_parameters_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim melee_damage_parameters_block_struct_definition_vtable_shim(
    &melee_damage_parameters_block_struct_definition_legacy_vtable, &melee_damage_parameters_block_struct_definition_manual_fixup);

static s_tag_field melee_damage_parameters_block_fields[] =
{
    { _field_explanation, "melee damage parameters", "damage pyramid angles: defines the frustum from the camera that the melee-attack uses to find targets\ndamage pyramid depth: how far the melee attack searches for a target", NULL },
    { static_cast<e_tag_field>(27), "damage pyramid angles", NULL, NULL },
    { _field_real, "damage pyramid depth:wu#0 defaults to 0.8f", NULL, NULL },
    { _field_real, "maximum lunge range:wu#0 defaults to 1.22f", NULL, NULL },
    { _field_real, "damage lunge explosive depth:wu#the distance out from the pyramid center to spawn explosive effects.  This value will be clamped to the damage pyramid depth. 0 defaults to the damage pyramid depth", NULL, NULL },
    { _field_real, "runtime damage lunge explosive fraction*!", NULL, NULL },
    { _field_tag_reference, "melee damage", &global_damage_reference, NULL },
    { _field_tag_reference, "melee response", &global_damage_effect_or_response_definition_reference, NULL },
    { _field_tag_reference, "lunge melee damage#this is only important for the energy sword", &global_damage_reference, NULL },
    { _field_tag_reference, "lunge melee response#this is only important for the energy sword", &global_damage_effect_or_response_definition_reference, NULL },
    { _field_tag_reference, "empty melee damage#this is only important for the energy sword", &global_damage_reference, NULL },
    { _field_tag_reference, "empty melee response#this is only important for the energy sword", &global_damage_effect_or_response_definition_reference, NULL },
    { _field_tag_reference, "clang melee damage#this is only important for the energy sword", &global_damage_reference, NULL },
    { _field_tag_reference, "clang melee response#this is only important for the energy sword", &global_damage_effect_or_response_definition_reference, NULL },
    { _field_tag_reference, "clang melee against melee weapon damage#e.g. used by AR to damage sword guy when clanging sword attack", &global_damage_reference, NULL },
    { _field_tag_reference, "clang melee against melee weapon damage response#e.g. used by AR to damage sword guy when clanging sword attack", &global_damage_effect_or_response_definition_reference, NULL },
    { _field_tag_reference, "lunge melee explosive damage", &global_effect_reference, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition melee_damage_parameters_block_struct_definition =
{
    "melee_damage_parameters_block", "melee_damage_parameters_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1453,
    { 0xB9EBA02E, 0xE895A76C, 0xAB8BEA74, 0x409CC1A5 },
    melee_damage_parameters_block_fields, 200, "sizeof(s_melee_damage_parameters)", 0,
    NONE, NONE, NULL, 0, NULL, 0, NULL, false,
    &melee_damage_parameters_block_struct_definition_vtable_shim
};

static s_tag_block_definition melee_damage_parameters_block =
{
    "melee_damage_parameters_block", "melee_damage_parameters_block", 2, "k_melee_damage_class_count", &melee_damage_parameters_block_struct_definition
};

s_tag_field weapon_tracking_fields_v1[] =
{
    { _field_terminator, NULL, NULL, NULL },
};

s_tag_field weapon_tracking_fields_v2[] =
{
    { _field_enum, "tracking type", &weapon_tracking_types, NULL },
    { _field_pad, "F", (void *)2, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition weapon_tracking_struct_field_set[] =
{
    declare_legacy_field_set(weapon_tracking_fields_v1, "weapon_tracking_fields_v1", 0, 0, NONE, NULL),
    declare_legacy_field_set(weapon_tracking_fields_v2, "weapon_tracking_fields_v2", sizeof(long), 0, NONE, NULL),
};

static s_tag_struct_legacy_vtable weapon_tracking_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition weapon_tracking_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim weapon_tracking_struct_vtable_shim(
    &weapon_tracking_struct_legacy_vtable, &weapon_tracking_struct_manual_fixup);

static s_tag_struct_definition weapon_tracking_struct =
{
    "weapon_tracking_struct", "weapon_tracking_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1506,
    { 0x44DEB1AF, 0x7FE1483B, 0xB28A3425, 0xB4E18AE3 },
    weapon_tracking_struct_field_set[NUMBEROF(weapon_tracking_struct_field_set) - 1].fields,
    weapon_tracking_struct_field_set[NUMBEROF(weapon_tracking_struct_field_set) - 1].struct_size,
    weapon_tracking_struct_field_set[NUMBEROF(weapon_tracking_struct_field_set) - 1].size_string,
    weapon_tracking_struct_field_set[NUMBEROF(weapon_tracking_struct_field_set) - 1].alignment_bits,
    'wtsf', NONE, NULL,
    NUMBEROF(weapon_tracking_struct_field_set) - 1,
    weapon_tracking_struct_field_set,
    NUMBEROF(weapon_tracking_struct_field_set),
    NUMBEROF(weapon_tracking_struct_field_set) > 1 ? &weapon_tracking_struct_field_set[NUMBEROF(weapon_tracking_struct_field_set) - 2] : NULL,
    false,
    &weapon_tracking_struct_vtable_shim,
};

static s_tag_struct_legacy_vtable weapon_first_person_interface_block_struct_definition_legacy_vtable =
{
    NULL, NULL, NULL, NULL, NULL, format_player_character_block_names, NULL
};
static s_tag_struct_manual_fixup_definition weapon_first_person_interface_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim weapon_first_person_interface_block_struct_definition_vtable_shim(
    &weapon_first_person_interface_block_struct_definition_legacy_vtable, &weapon_first_person_interface_block_struct_definition_manual_fixup);

static s_tag_field weapon_first_person_interface_block_fields[] =
{
    { _field_tag_reference, "first person model", &weapon_first_person_model_reference, NULL },
    { _field_tag_reference, "first person animations", &weapon_first_person_animation_reference, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition weapon_first_person_interface_block_struct_definition =
{
    "weapon_first_person_interface_block", "weapon_first_person_interface_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1515,
    { 0x3B47D10E, 0xB50C4EC2, 0xA64BEB32, 0x712F5A86 },
    weapon_first_person_interface_block_fields, 32, "sizeof(struct weapon_first_person_interface_definition)", 0,
    NONE, NONE, NULL, 0, NULL, 0, NULL, false,
    &weapon_first_person_interface_block_struct_definition_vtable_shim
};

static s_tag_block_definition weapon_first_person_interface_block =
{
    "weapon_first_person_interface_block", "weapon_first_person_interface_block", 2, "k_first_person_interface_count", &weapon_first_person_interface_block_struct_definition
};

static s_tag_struct_legacy_vtable weapon_shared_interface_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition weapon_shared_interface_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim weapon_shared_interface_struct_vtable_shim(
    &weapon_shared_interface_struct_legacy_vtable, &weapon_shared_interface_struct_manual_fixup);

static s_tag_field weapon_shared_interface_struct_fields[] =
{
    { _field_pad, "PWGUS", (void *)16, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition weapon_shared_interface_struct =
{
    "weapon_shared_interface_struct", "weapon_shared_interface_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1522,
    { 0x96C3519E, 0x13604185, 0x9C8C6C87, 0xE8738BE9 },
    weapon_shared_interface_struct_fields, 16, "sizeof(s_tag_reference)", 0,
    'wSiS', NONE, NULL, 0, NULL, 0, NULL, false,
    &weapon_shared_interface_struct_vtable_shim
};

static s_tag_struct_legacy_vtable weapon_interface_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition weapon_interface_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim weapon_interface_struct_vtable_shim(
    &weapon_interface_struct_legacy_vtable, &weapon_interface_struct_manual_fixup);

static s_tag_field weapon_interface_struct_fields[] =
{
    { _field_explanation, "interface", "", NULL },
    { _field_struct, "shared interface", &weapon_shared_interface_struct, NULL },
    { _field_block, "first person", &weapon_first_person_interface_block, NULL },
    { _field_tag_reference, "chud interface", &global_chud_reference, NULL },
    { _field_tag_reference, "alt state chud interface", &global_chud_reference, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition weapon_interface_struct =
{
    "weapon_interface_struct", "weapon_interface_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1528,
    { 0xE19D1139, 0xDC6246CC, 0x9B9CDBBB, 0x5D685572 },
    weapon_interface_struct_fields, 60, "sizeof(struct weapon_interface_definition_new)", 0,
    'wItS', NONE, NULL, 0, NULL, 0, NULL, false,
    &weapon_interface_struct_vtable_shim
};

static s_tag_struct_legacy_vtable weapon_screen_effect_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition weapon_screen_effect_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim weapon_screen_effect_block_struct_definition_vtable_shim(
    &weapon_screen_effect_block_struct_definition_legacy_vtable, &weapon_screen_effect_block_struct_definition_manual_fixup);

static s_tag_field weapon_screen_effect_block_fields[] =
{
    { _field_byte_flags, "flags", &weapon_screen_effect_flags, NULL },
    { _field_pad, "LKSZJFSE", (void *)3, NULL },
    { _field_tag_reference, "screen effect^", &global_area_screen_effect_reference, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition weapon_screen_effect_block_struct_definition =
{
    "weapon_screen_effect_block", "weapon_screen_effect_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1547,
    { 0x13215947, 0xD5DB4A9C, 0x9D8632E0, 0xFDAF513D },
    weapon_screen_effect_block_fields, 20, "sizeof(s_weapon_screen_effect_definition)", 0,
    NONE, NONE, NULL, 0, NULL, 0, NULL, false,
    &weapon_screen_effect_block_struct_definition_vtable_shim
};

static s_tag_block_definition weapon_screen_effect_block =
{
    "weapon_screen_effect_block", "weapon_screen_effect_block", 4, "4", &weapon_screen_effect_block_struct_definition
};

static s_tag_struct_legacy_vtable weapon_struct_definition_legacy_vtable =
{
    NULL, reinterpret_cast<bool (*)(long, void *, bool)>(weapon_postprocess), NULL, NULL, NULL, NULL, NULL
};
static s_tag_struct_manual_fixup_definition weapon_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim weapon_struct_definition_vtable_shim(
    &weapon_struct_definition_legacy_vtable, &weapon_struct_definition_manual_fixup);

s_tag_reference_definition global_weapon_reference = { 0, 'weap', NULL };

static s_tag_field weapon_struct_definition_fields[] =
{
    { _field_custom, "$$$ WEAPON $$$", NULL, (void *)'fgrb' },
    { _field_explanation, "", "All weapons should have 'primary trigger' and 'secondary trigger' markers as appropriate.\nBlurred permutations are called '$primary-blur' and '$secondary-blur'.", NULL },
    { _field_long_flags, "flags", &weapon_definition_flags, NULL },
    { _field_long_flags, "secondary flags", &weapon_definition_secondary_flags, NULL },
    { _field_old_string_id, "unused label!", NULL, NULL },
    { _field_enum, "secondary trigger mode", &secondary_trigger_modes, NULL },
    { _field_short_integer, "maximum alternate shots loaded#if the second trigger loads alternate ammunition, this is the maximum number of shots that can be loaded at a time", NULL, NULL },
    { _field_real, "turn on time#how long after being readied it takes this weapon to switch its 'turned_on' attachment to 1.0", NULL, NULL },
    { _field_explanation, "old obsolete export to functions", "", NULL },
    { _field_real, "ready time:seconds", NULL, NULL },
    { _field_tag_reference, "ready effect", &weapon_effect_reference, NULL },
    { _field_tag_reference, "ready damage effect", &global_damage_effect_or_response_definition_reference, NULL },
    { _field_explanation, "heat", "", NULL },
    { _field_real_fraction, "heat recovery threshold:[0,1]#the heat value a weapon must return to before leaving the overheated state, once it has become overheated in the first place", NULL, NULL },
    { _field_real_fraction, "overheated threshold:[0,1]#the heat value over which a weapon first becomes overheated (should be greater than the heat recovery threshold)", NULL, NULL },
    { _field_real_fraction, "heat detonation threshold:[0,1]#the heat value above which the weapon has a chance of exploding each time it is fired", NULL, NULL },
    { _field_real_fraction, "heat detonation fraction:[0,1]#the percent chance (between 0.0 and 1.0) the weapon will explode when fired over the heat detonation threshold", NULL, NULL },
    { _field_real_fraction, "heat loss per second:[0,1]#the amount of heat lost each second when the weapon is not being fired", NULL, NULL },
    { _field_string_id, "heat loss#function values sets the current heat loss per second", NULL, NULL },
    { _field_string_id, "heat loss venting#function value sets the heat loss per second while weapon is being vented", NULL, NULL },
    { _field_real, "heat venting time:seconds", NULL, NULL },
    { _field_real_fraction, "heat venting exit heat#heat at which to begin the venting exit animations so that the weapon is just about fully cooled when the exit animation completes.", NULL, NULL },
    { _field_real_fraction, "heat illumination:[0,1]#the amount of illumination given off when the weapon is overheated", NULL, NULL },
    { _field_real_fraction, "heat warning threshold#the amount of heat at which a warning will be displayed on the hud", NULL, NULL },
    { _field_real_fraction, "overheated heat loss per second:[0,1]#the amount of heat lost each second when the weapon is not being fired", NULL, NULL },
    { _field_string_id, "overheated heat loss#function values sets the heat loss per second when weapon is overheated", NULL, NULL },
    { _field_tag_reference, "overheated", &weapon_effect_reference, NULL },
    { _field_tag_reference, "overheated damage effect", &global_damage_effect_or_response_definition_reference, NULL },
    { _field_tag_reference, "detonation", &weapon_effect_reference, NULL },
    { _field_tag_reference, "detonation damage effect", &global_damage_effect_or_response_definition_reference, NULL },
    { _field_block, "melee damage parameters", &melee_damage_parameters_block, NULL },
    { _field_tag_reference, "clang effect#effect that is played in the air between two players that clang with this weapon", &weapon_effect_reference, NULL },
    { _field_char_enum, "melee damage reporting type", &global_damage_reporting_enum_definition, NULL },
    { _field_pad, "FEOROBJE", (void *)1, NULL },
    { _field_explanation, "zoom", "", NULL },
    { _field_short_integer, "magnification levels#the number of magnification levels this weapon allows", NULL, NULL },
    { _field_real_bounds, "magnification range", NULL, NULL },
    { _field_explanation, "weapon aim assist", "", NULL },
    { _field_struct, "weapon aim assist", &aim_assist_struct, NULL },
    { _field_block, "target tracking", &global_target_tracking_parameters_block, NULL },
    { _field_explanation, "ballistics", "", NULL },
    { _field_real_bounds, "ballistic arcing firing bounds:world units#At the min range (or closer), the minimum ballistic arcing is used, at the max (or farther away), the maximum arcing is used", NULL, NULL },
    { _field_real_bounds, "ballistic arcing fraction bounds:[0-1]#Controls speed and degree of arc. 0 = low, fast, 1 = high, slow", NULL, NULL },
    { _field_explanation, "movement", "", NULL },
    { _field_enum, "movement penalized", &movement_penalty_modes, NULL },
    { _field_pad, "GTIXVRPA", (void *)2, NULL },
    { _field_real_fraction, "forward movement penalty#percent slowdown to forward movement for units carrying this weapon", NULL, NULL },
    { _field_real_fraction, "sideways movement penalty#percent slowdown to sideways and backward movement for units carrying this weapon", NULL, NULL },
    { _field_useless_pad, NULL, (void *)4, NULL },
    { _field_explanation, "AI targeting parameters", "", NULL },
    { _field_real, "AI scariness", NULL, NULL },
    { _field_explanation, "miscellaneous", "", NULL },
    { _field_real, "weapon power-on time:seconds", NULL, NULL },
    { _field_real, "weapon power-off time:seconds", NULL, NULL },
    { _field_tag_reference, "weapon power-on effect", &weapon_effect_reference, NULL },
    { _field_tag_reference, "weapon power-off effect", &weapon_effect_reference, NULL },
    { _field_real, "age heat recovery penalty#how much the weapon's heat recovery is penalized as it ages", NULL, NULL },
    { _field_real, "age rate of fire penalty#how much the weapon's rate of fire is penalized as it ages", NULL, NULL },
    { _field_real_fraction, "age misfire start:[0,1]#the age threshold when the weapon begins to misfire", NULL, NULL },
    { _field_real_fraction, "age misfire chance:[0,1]#at age 1.0, the misfire chance per shot", NULL, NULL },
    { _field_tag_reference, "pickup sound", &global_sound_reference, NULL },
    { _field_tag_reference, "zoom-in sound", &global_sound_reference, NULL },
    { _field_tag_reference, "zoom-out sound", &global_sound_reference, NULL },
    { _field_real, "active camo ding#how much to decrease active camo when a round is fired", NULL, NULL },
    { _field_string_id, "handle node#the node that get's attached to the unit's hand", NULL, NULL },
    { _field_explanation, "weapon labels", "", NULL },
    { _field_string_id, "weapon class", NULL, NULL },
    { _field_string_id, "weapon name", NULL, NULL },
    { _field_explanation, "more miscellaneous", "", NULL },
    { _field_enum, "weapon type", &weapon_types, NULL },
    { _field_pad, "MWTP", (void *)2, NULL },
    { _field_struct, "player interface", &weapon_interface_struct, NULL },
    { _field_block, "predicted resources", &g_null_block, NULL },
    { _field_block, "magazines", &magazines, NULL },
    { _field_block, "new triggers", &weapon_triggers, NULL },
    { _field_block, "barrels", &weapon_barrels, NULL },
    { _field_real, "runtime weapon power on velocity!", NULL, NULL },
    { _field_real, "runtime weapon power off velocity!", NULL, NULL },
    { _field_useless_pad, NULL, (void *)16, NULL },
    { _field_explanation, "first-person movement control", "", NULL },
    { _field_real, "max movement acceleration", NULL, NULL },
    { _field_real, "max movement velocity", NULL, NULL },
    { _field_real, "max turning acceleration", NULL, NULL },
    { _field_real, "max turning velocity", NULL, NULL },
    { _field_tag_reference, "deployed vehicle", &weapon_vehicle_reference, NULL },
    { _field_tag_reference, "tossed weapon", &global_weapon_reference, NULL },
    { _field_tag_reference, "age effect", &global_effect_reference, NULL },
    { _field_tag_reference, "aged weapon", &global_weapon_reference, NULL },
    { _field_tag_reference, "aged material effects", &global_material_effects_reference, NULL },
    { _field_real, "external aging amount", NULL, NULL },
    { _field_real, "campaign external aging amount", NULL, NULL },
    { _field_real, "external heat amount", NULL, NULL },
    { _field_real_vector_3d, "first person weapon offset", NULL, NULL },
    { static_cast<e_tag_field>(24), "first person scope size", NULL, NULL },
    { _field_real_bounds, "support third person camera range:degrees#range in degrees. 0 is straight, -90 is down, 90 is up", NULL, NULL },
    { _field_real, "weapon zoom time#seconds", NULL, NULL },
    { _field_real, "weapon ready-for-use time#seconds", NULL, NULL },
    { _field_string_id, "unit stow anchor name", NULL, NULL },
    { _field_block, "screen effects", &weapon_screen_effect_block, NULL },
    { _field_custom, NULL, NULL, (void *)'fgre' },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition weapon_struct_definition =
{
    "weapon_struct_definition", "weapon_struct_definition",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1569,
    { 0xFFC6FB66, 0x88904EC8, 0xB98D9160, 0xFA0A7CDE },
    weapon_struct_definition_fields, 0x2CC, "sizeof(_weapon_definition)", 0,
    NONE, NONE, NULL, 0, NULL, 0, NULL, false,
    &weapon_struct_definition_vtable_shim
};

s_tag_group_legacy_vtable legacy_weapon_vtable = { weapon_tag_postprocess, NULL, NULL, NULL };

s_tag_block_definition weapon_block =
{
    "weapon_block", "weapon_block", 1, "1", &weapon_struct_definition
};

s_tag_group_stream_definition legacy_weapon_stream_definition;
s_tag_group_sync_definition legacy_weapon_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_weapon_vtable_shim(
    &legacy_weapon_vtable, &legacy_weapon_stream_definition, &legacy_weapon_xsync_declaration);

s_tag_group weapon_group =
{
    "weapon", 3, 'weap', 'item', 2, false, &legacy_weapon_vtable_shim, &weapon_block
};

char * format_weapon_barrel_first_person_offset(long tag_index, __int64 offset, s_tag_block * block, long element_index, char * buffer, long buffer_size)
{
    char const * names[] = { "single wield", "dual right", "dual left" };
    assert_tag_debug_untracked_jul_11_2011(312, VALID_INDEX(element_index, k_first_person_weapon_offset_type_count));
    strncpy(buffer, names[element_index], buffer_size);
    return buffer;
}

char * format_melee_damage_class_block(long tag_index, __int64 offset, s_tag_block * block, long melee_damage_class_index, char * buffer, long buffer_size)
{
    vassert_tag_debug_untracked_jul_11_2011(1447, k_melee_damage_class_count == global_melee_class_enum_definition.string_count,
        "k_melee_damage_class_count==global_melee_class_enum_definition.count");
    vassert_tag_debug_untracked_jul_11_2011(1448, VALID_INDEX(melee_damage_class_index, global_melee_class_enum_definition.string_count),
        "VALID_INDEX(melee_damage_class_index, global_melee_class_enum_definition.count)");
    return csstrnzcpy(buffer, global_melee_class_enum_definition.strings[melee_damage_class_index], buffer_size);
}

char * format_trigger_definition(long tag_index, __int64 offset, s_tag_block * block, long trigger_index, char * buffer, long buffer_size)
{
    static char const * names[] = { "primary", "secondary" };
    assert_tag_debug_untracked_jul_11_2011(1832, trigger_index>=0 && trigger_index<k_weapon_trigger_count);
    return csstrnzcpy(buffer, names[trigger_index], buffer_size);
}

char * format_barrel_definition(long tag_index, __int64 offset, s_tag_block * block, long barrel_index, char * buffer, long buffer_size)
{
    static char const * names[] = { "primary", "secondary" };
    assert_tag_debug_untracked_jul_11_2011(1851, barrel_index>=0 && barrel_index<k_weapon_barrel_count);
    return csstrnzcpy(buffer, names[barrel_index], buffer_size);
}

char * format_magazine(long tag_index, __int64 offset, s_tag_block * block, long magazine_index, char * buffer, long buffer_size)
{
    static char const * names[] = { "primary", "secondary" };
    assert_tag_debug_untracked_jul_11_2011(1870, magazine_index>=0 && magazine_index<MAXIMUM_NUMBER_OF_MAGAZINES_PER_WEAPON);
    return csstrnzcpy(buffer, names[magazine_index], buffer_size);
}

bool melee_damage_parameters_postprocess(long tag_index, void * element, bool for_editor)
{
    bool success = true;
    if (!for_editor)
    {
        melee_damage_parameters * parameters = static_cast<melee_damage_parameters *>(element);
        if (parameters->pyramid_depth <= 0.0f)
            parameters->pyramid_depth = 0.8f;
        {
            if (parameters->pyramid_yaw <= 0.0f)
                parameters->pyramid_yaw = arctangent(0.2f, 0.8f);
            float yaw = parameters->pyramid_yaw;
            parameters->pyramid_yaw = tangent(yaw) * parameters->pyramid_depth;
        }
        {
            if (parameters->pyramid_pitch <= 0.0f)
                parameters->pyramid_pitch = arctangent(0.2f, 0.8f);
            if (parameters->maximum_lunge_range <= 0.0f)
                parameters->maximum_lunge_range = 1.22f;
            float pitch = parameters->pyramid_pitch;
            parameters->pyramid_pitch = tangent(pitch) * parameters->pyramid_depth;
        }
        if (parameters->lunge_explosive_depth > 0.0f && parameters->pyramid_depth > 0.0f)
            parameters->lunge_explosive_fraction = parameters->lunge_explosive_depth / parameters->pyramid_depth;
        else
            parameters->lunge_explosive_fraction = 1.0f;
    }
    return success;
}

bool weapon_tag_postprocess(long tag_index, bool for_editor)
{
    weapon_definition * definition = static_cast<weapon_definition *>(tag_get('weap', tag_index));
    if (!for_editor)
    {
        long count = definition->first_person.count;
        long index;
        if (g_strip_unused_first_person_animations && count >= 2)
        {
            weapon_first_person_interface_definition * spartan = static_cast<weapon_first_person_interface_definition *>(
                tag_block_get_element_with_size(&definition->first_person, 0, sizeof(weapon_first_person_interface_definition)));
            weapon_first_person_interface_definition * elite = static_cast<weapon_first_person_interface_definition *>(
                tag_block_get_element_with_size(&definition->first_person, 1, sizeof(weapon_first_person_interface_definition)));
            if (!global_scenario_has_first_person_spartan)
            {
                tag_reference_clear(&spartan->model);
                tag_reference_clear(&spartan->animations);
                generate_event(_event_message, "objects: stripped chief animations out '%s.weapon'", tag_get_name(tag_index));
            }
            if (!global_scenario_has_first_person_elite)
            {
                tag_reference_clear(&elite->model);
                tag_reference_clear(&elite->animations);
                generate_event(_event_message, "objects: stripped dervish animations out '%s.weapon'", tag_get_name(tag_index));
            }
        }
        for (index = 0; index < count; ++index)
        {
            weapon_first_person_interface_definition * interface_definition = static_cast<weapon_first_person_interface_definition *>(
                tag_block_get_element_with_size(&definition->first_person, index, sizeof(weapon_first_person_interface_definition)));
            resolve_tag_reference_tracked(tag_index, &interface_definition->model);
            resolve_tag_reference_tracked(tag_index, &interface_definition->animations);
        }

        {
            c_tag_dependency_suppressor suppressor;
            for (long barrel_index = 0; barrel_index < definition->barrels.count; ++barrel_index)
            {
                weapon_barrel_definition * barrel = static_cast<weapon_barrel_definition *>(
                    tag_block_get_element_with_size(&definition->barrels, barrel_index, sizeof(weapon_barrel_definition)));
                for (long effect_index = 0; effect_index < barrel->firing_effects.count; ++effect_index)
                {
                    barrel_firing_effect * firing_effect = static_cast<barrel_firing_effect *>(
                        tag_block_get_element_with_size(&barrel->firing_effects, effect_index, sizeof(barrel_firing_effect)));
                    for (long i = 0; i < NUMBEROF(firing_effect->effects); ++i)
                    {
                        if (firing_effect->effects[i].index != NONE)
                        {
                            switch (tag_get_group_tag(firing_effect->effects[i].index))
                            {
                            case EFFECT_DEFINITION_TAG:
                                effect_definition const * effect = static_cast<effect_definition const *>(
                                    tag_get(EFFECT_DEFINITION_TAG, firing_effect->effects[i].index));
                                if (effect->definition_flags.test(_effect_definition_flag_12))
                                    barrel->flags.set(_weapon_barrel_firing_effect_flag_17, true);
                                break;
                            }
                        }
                    }
                }
            }
        }
    }

    for (long barrel_index = 0; barrel_index < definition->barrels.count; ++barrel_index)
    {
        weapon_barrel_definition * barrel = static_cast<weapon_barrel_definition *>(
            tag_block_get_element_with_size(&definition->barrels, barrel_index, sizeof(weapon_barrel_definition)));
        if (barrel->rounds_per_second_min > 0.0f && barrel->fire_recovery_time == 0.0f)
            barrel->fire_recovery_time = 1.0f / barrel->rounds_per_second_min;
    }
    return true;
}

bool weapon_postprocess(long tag_index, weapon_definition * definition, bool for_editor)
{
    if (!for_editor)
    {
        for (short magazine_index = 0; magazine_index < definition->magazines.count; ++magazine_index)
        {
            weapon_magazine * magazine = static_cast<weapon_magazine *>(
                tag_block_get_element_with_size(&definition->magazines, magazine_index, sizeof(weapon_magazine)));
            if (magazine->rounds_reloaded < 0)
                magazine->rounds_reloaded = magazine->rounds_loaded_maximum;
            magazine->rounds_loaded_maximum = FLOOR(magazine->rounds_loaded_maximum, 0);
            magazine->rounds_total_maximum = MAX(magazine->rounds_total_maximum, magazine->rounds_loaded_maximum);
            magazine->rounds_inventory_maximum = magazine->rounds_total_maximum - magazine->rounds_loaded_maximum;
            magazine->rounds_total_initial = CEILING(magazine->rounds_total_initial, magazine->rounds_total_maximum);
        }
    }

    if (!for_editor)
    {
        definition->weapon.magnification_levels = PIN(definition->weapon.magnification_levels, 0, 3);
        if (definition->weapon.active_camo_ding == 0.0f)
            definition->weapon.active_camo_ding = 0.1f;
        if (definition->weapon.secondary_flags.test(_weapon_is_equipment_special_weapon))
            definition->weapon.flags.set(_weapon_does_not_count_toward_maximum, true);
        definition->weapon.autoaim_angle = PIN(definition->weapon.autoaim_angle, 0.0f, k_half_pi - k_real_epsilon);
        definition->weapon.magnetism_angle = PIN(definition->weapon.magnetism_angle, 0.0f, k_half_pi - k_real_epsilon);
        if (definition->weapon.heat_warning_threshold == 0.0f)
            definition->weapon.heat_warning_threshold = 1.0f;
        definition->weapon.arcing_firing_min = MIN(definition->weapon.arcing_firing_min, definition->weapon.arcing_firing_max);
        definition->weapon.arcing_firing_max = MAX(definition->weapon.arcing_firing_min, definition->weapon.arcing_firing_max);
        definition->weapon.arcing_fraction_min = MIN(definition->weapon.arcing_fraction_min, definition->weapon.arcing_fraction_max);
        definition->weapon.arcing_fraction_max = MAX(definition->weapon.arcing_fraction_min, definition->weapon.arcing_fraction_max);
        definition->weapon.arcing_fraction_min = PIN(definition->weapon.arcing_fraction_min, 0.0f, 1.0f);
        definition->weapon.arcing_fraction_max = PIN(definition->weapon.arcing_fraction_max, 0.0f, 1.0f);
    }

    if (!for_editor)
    {
        definition->power_on_velocity = definition->weapon.power_on_time != 0.0f ? 1.0f / definition->weapon.power_on_time : 1.0f;
        definition->power_off_velocity = definition->weapon.power_off_time != 0.0f ? 1.0f / definition->weapon.power_off_time : 1.0f;
    }

    if (!for_editor)
    {
        for (short barrel_index = 0; barrel_index < definition->barrels.count; ++barrel_index)
        {
            weapon_barrel_definition * entry = static_cast<weapon_barrel_definition *>(
                tag_block_get_element_with_size(&definition->barrels, barrel_index, sizeof(weapon_barrel_definition)));
            float maximum = 1000.0f;
            if (!VALID_INDEX(entry->magazine, definition->magazines.count))
                entry->magazine = -1;
            if (entry->projectiles_per_shot == 0)
                entry->projectiles_per_shot = 1;
            entry->ejection_port_recovery_rate = entry->ejection_port_recovery_time > k_real_epsilon ? 1.0f / entry->ejection_port_recovery_time : maximum;
            entry->illumination_recovery_rate = entry->illumination_recovery_time > k_real_epsilon ? 1.0f / entry->illumination_recovery_time : maximum;
            entry->acceleration_rate = entry->acceleration_time > k_real_epsilon ? 1.0f / entry->acceleration_time : maximum;
            entry->deceleration_rate = entry->deceleration_time > k_real_epsilon ? 1.0f / entry->deceleration_time : maximum;
            entry->error_deceleration_rate = entry->error_deceleration_time > k_real_epsilon ? 1.0f / entry->error_deceleration_time : maximum;
        }
    }
    return true;
}

float weapon_definition_get_damage_potential(long tag_index, float * rounds_per_second)
{
    weapon_definition const * definition = static_cast<weapon_definition const *>(tag_get('weap', tag_index));
    weapon_barrel_definition const * data = static_cast<weapon_barrel_definition const *>(
        tag_block_get_element_with_size(&definition->barrels, 0, sizeof(weapon_barrel_definition)));
    float result = 0.0f;
    if (rounds_per_second)
        *rounds_per_second = data->rounds_per_second_max;
    if (data->projectile.index != NONE)
    {
        projectile_definition const * projectile = static_cast<projectile_definition const *>(tag_get('proj', data->projectile.index));
        if (projectile->impact_damage.index != NONE)
        {
            s_damage_effect_definition const * effect = static_cast<s_damage_effect_definition const *>(
                tag_get(DAMAGE_EFFECT_DEFINITION_TAG, projectile->impact_damage.index));
            result += (effect->damage.damage_upper_bound_min + effect->damage.damage_upper_bound_max) / 2.0f;
        }
        if (projectile->detonation_damage.index != NONE)
        {
            s_damage_effect_definition const * effect = static_cast<s_damage_effect_definition const *>(
                tag_get(DAMAGE_EFFECT_DEFINITION_TAG, projectile->detonation_damage.index));
            result += (effect->damage.damage_upper_bound_min + effect->damage.damage_upper_bound_max) / 2.0f;
        }
    }
    return result;
}

bool weapon_definition_fires_fully_networked_projectiles(long tag_index, long barrel_index)
{
    weapon_definition const * definition = static_cast<weapon_definition const *>(tag_get('weap', tag_index));
    weapon_barrel_definition const * data = static_cast<weapon_barrel_definition const *>(
        tag_block_get_element_with_size(&definition->barrels, barrel_index, sizeof(weapon_barrel_definition)));
    return data->prediction_type == 0;
}

weapon_first_person_interface_definition const * weapon_definition_get_first_person_interface_by_character(
    weapon_definition const * definition, e_player_character_type character_type)
{
    weapon_first_person_interface_definition const * result = NULL;
    long block_index = 0;
    if (player_character_type_is_spartan(character_type))
        block_index = 0;
    else if (player_character_type_is_elite(character_type))
        block_index = 1;
    if (VALID_INDEX(block_index, definition->first_person.count))
        result = static_cast<weapon_first_person_interface_definition const *>(
            tag_block_get_element_with_size(&definition->first_person, block_index, sizeof(weapon_first_person_interface_definition)));
    else if (definition->first_person.count > 0)
        result = static_cast<weapon_first_person_interface_definition const *>(
            tag_block_get_element_with_size(&definition->first_person, 0, sizeof(weapon_first_person_interface_definition)));
    return result;
}

bool weapon_ammunition_object_conversion_func(
    unsigned long struct_tag, s_tag_field const * old_fields, long old_count, long old_size, void * old_elements,
    s_tag_field const * new_fields, long new_count, long new_size, void * new_elements)
{
    weapon_ammunition_object_v1 * input = static_cast<weapon_ammunition_object_v1 *>(old_elements);
    weapon_ammunition_object * destination = static_cast<weapon_ammunition_object *>(new_elements);
    destination->rounds = input->rounds;
    reassign_tag_reference_and_memory(&destination->equipment, &input->equipment);
    return true;
}

bool weapon_magazine_conversion_func(
    unsigned long struct_tag, s_tag_field const * old_fields, long old_count, long old_size, void * old_elements,
    s_tag_field const * new_fields, long new_count, long new_size, void * new_elements)
{
    weapon_magazine_v1 * input = static_cast<weapon_magazine_v1 *>(old_elements);
    weapon_magazine * destination = static_cast<weapon_magazine *>(new_elements);
    destination->flags = input->flags;
    destination->rounds_recharged = input->rounds_recharged;
    destination->rounds_total_initial = input->rounds_total_initial;
    destination->rounds_total_maximum = input->rounds_total_maximum;
    destination->rounds_loaded_maximum = input->rounds_loaded_maximum;
    destination->rounds_reloaded = input->rounds_reloaded;
    destination->chamber_time = input->chamber_time;
    destination->reserved = input->reserved;
    reassign_tag_reference_and_memory(&destination->reloading_effect, &input->reloading_effect);
    reassign_tag_reference_and_memory(&destination->chambering_effect, &input->chambering_effect);
    reassign_tag_block_and_memory(&destination->magazines, &input->magazines);
    return true;
}

bool barrel_firing_effect_conversion_func(
    unsigned long struct_tag, s_tag_field const * old_fields, long old_count, long old_size, void * old_elements,
    s_tag_field const * new_fields, long new_count, long new_size, void * new_elements)
{
    barrel_firing_effect_v1 * input = static_cast<barrel_firing_effect_v1 *>(old_elements);
    barrel_firing_effect * destination = static_cast<barrel_firing_effect *>(new_elements);
    destination->shot_count_lower = input->shot_count_lower;
    destination->shot_count_upper = input->shot_count_upper;
    reassign_tag_reference_and_memory(&destination->effects[0], &input->effects[0]);
    reassign_tag_reference_and_memory(&destination->effects[1], &input->effects[1]);
    reassign_tag_reference_and_memory(&destination->effects[2], &input->effects[2]);
    reassign_tag_reference_and_memory(&destination->damage[0], &input->damage[0]);
    reassign_tag_reference_and_memory(&destination->damage[1], &input->damage[1]);
    reassign_tag_reference_and_memory(&destination->damage[2], &input->damage[2]);
    return true;
}

bool weapon_barrel_definition_conversion_func_v1(
    unsigned long struct_tag, s_tag_field const * old_fields, long old_count, long old_size, void * old_elements,
    s_tag_field const * new_fields, long new_count, long new_size, void * new_elements)
{
    weapon_barrel_definition_v1 * input = static_cast<weapon_barrel_definition_v1 *>(old_elements);
    weapon_barrel_definition * destination = static_cast<weapon_barrel_definition *>(new_elements);
    destination->flags = input->flags;
    destination->rounds_per_second_min = input->rounds_per_second_min;
    destination->rounds_per_second_max = input->rounds_per_second_max;
    destination->acceleration_time = input->acceleration_time;
    destination->deceleration_time = input->deceleration_time;
    destination->spin_scale = 0.0f;
    destination->blurred_rate_of_fire = input->blurred_rate_of_fire;
    destination->shots_per_fire_min = input->shots_per_fire_min;
    destination->shots_per_fire_max = input->shots_per_fire_max;
    destination->fire_recovery_time = input->fire_recovery_time;
    destination->soft_recovery_fraction = input->soft_recovery_fraction;
    destination->magazine = input->magazine;
    destination->rounds_per_shot = input->rounds_per_shot;
    destination->minimum_rounds_loaded = input->minimum_rounds_loaded;
    destination->rounds_between_tracers = input->rounds_between_tracers;
    destination->barrel_marker_name = input->barrel_marker_name;
    destination->prediction_type = input->prediction_type;
    destination->firing_noise = input->firing_noise;
    destination->error_deceleration_time = input->error_deceleration_time;
    destination->damage_error_min = input->damage_error_min;
    destination->damage_error_max = input->damage_error_max;
    destination->distribution_function = input->distribution_function;
    destination->projectiles_per_shot = input->projectiles_per_shot;
    destination->distribution_angle = input->distribution_angle;
    destination->minimum_error = input->minimum_error;
    destination->error_angle_min = input->error_angle_min;
    destination->error_angle_max = input->error_angle_max;
    destination->damage_reporting_type = static_cast<e_damage_reporting_type>(input->damage_reporting_type);
    reassign_tag_reference_and_memory(&destination->projectile, &input->projectile);
    reassign_tag_reference_and_memory(&destination->damage_effect, &input->damage_effect);
    destination->ejection_port_recovery_time = input->ejection_port_recovery_time;
    destination->illumination_recovery_time = input->illumination_recovery_time;
    destination->heat_per_round = input->heat_per_round;
    destination->age_per_round = input->age_per_round;
    destination->overload_time = input->overload_time;
    reassign_tag_block_and_memory(&destination->firing_effects, &input->firing_effects);
    return true;
}

bool weapon_barrel_definition_conversion_func_v2(
    unsigned long struct_tag, s_tag_field const * old_fields, long old_count, long old_size, void * old_elements,
    s_tag_field const * new_fields, long new_count, long new_size, void * new_elements)
{
    weapon_barrel_definition_v2 * input = static_cast<weapon_barrel_definition_v2 *>(old_elements);
    weapon_barrel_definition * destination = static_cast<weapon_barrel_definition *>(new_elements);
    destination->flags = input->flags;
    destination->rounds_per_second_min = input->rounds_per_second_min;
    destination->rounds_per_second_max = input->rounds_per_second_max;
    destination->acceleration_time = input->acceleration_time;
    destination->deceleration_time = input->deceleration_time;
    destination->spin_scale = 0.0f;
    destination->blurred_rate_of_fire = input->blurred_rate_of_fire;
    destination->shots_per_fire_min = input->shots_per_fire_min;
    destination->shots_per_fire_max = input->shots_per_fire_max;
    destination->fire_recovery_time = input->fire_recovery_time;
    destination->soft_recovery_fraction = input->soft_recovery_fraction;
    destination->magazine = input->magazine;
    destination->rounds_per_shot = input->rounds_per_shot;
    destination->minimum_rounds_loaded = input->minimum_rounds_loaded;
    destination->rounds_between_tracers = input->rounds_between_tracers;
    destination->barrel_marker_name = input->barrel_marker_name;
    destination->prediction_type = input->prediction_type;
    destination->firing_noise = input->firing_noise;
    destination->error_deceleration_time = input->error_deceleration_time;
    destination->damage_error_min = input->damage_error_min;
    destination->damage_error_max = input->damage_error_max;
    destination->distribution_function = input->distribution_function;
    destination->projectiles_per_shot = input->projectiles_per_shot;
    destination->distribution_angle = input->distribution_angle;
    destination->minimum_error = input->minimum_error;
    destination->error_angle_min = input->error_angle_min;
    destination->error_angle_max = input->error_angle_max;
    destination->damage_reporting_type = static_cast<e_damage_reporting_type>(input->damage_reporting_type);
    reassign_tag_reference_and_memory(&destination->projectile, &input->projectile);
    reassign_tag_reference_and_memory(&destination->damage_effect, &input->damage_effect);
    destination->ejection_port_recovery_time = input->ejection_port_recovery_time;
    destination->illumination_recovery_time = input->illumination_recovery_time;
    destination->heat_per_round = input->heat_per_round;
    destination->age_per_round = input->age_per_round;
    destination->overload_time = input->overload_time;
    reassign_tag_block_and_memory(&destination->firing_effects, &input->firing_effects);
    return true;
}
