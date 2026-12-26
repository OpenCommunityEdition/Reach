/* ---------- headers */

#include "omaha\models\damage_info_definitions.h"

#include "core\corelib\cseries\cseries_string.h"
#include "omaha\effects\effect_definitions.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- globals */

long damage_part_string_id_list[] =
{
    192, 193, 194, -1, 196, 198, 199, -1, 200, 202, 203
};

static s_tag_struct_legacy_vtable damage_body_parameters_struct_vtable = {};
static s_tag_struct_manual_fixup_definition damage_body_parameters_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim damage_body_parameters_struct_vtable_shim(
    &damage_body_parameters_struct_vtable,
    &damage_body_parameters_struct_manual_fixup);

/* ---------- public code */

char * damage_section_recharge_fraction_format_proc(
    long tag_index,
    __int64 locator,
    s_tag_block * block,
    long element_index,
    char * buffer,
    long buffer_size)
{
    float const * fraction = static_cast<float const *>(block->address) + element_index;
    csnzprintf(buffer, buffer_size, "%.3f", *fraction);
    return buffer;
}

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\models\\damage_info_definitions.cpp"

extern s_tag_reference_definition global_damage_reference;

s_tag_field instantaneous_response_damage_effect_fields_v1[] =
{
    { _field_terminator }
};

s_tag_field instantaneous_response_damage_effect_fields_v2[] =
{
    { _field_tag_reference, "transition damage effect", &global_damage_reference },
    { _field_terminator }
};

static s_tag_struct_definition instantaneous_response_damage_effect_field_set[] =
{
    declare_legacy_field_set(instantaneous_response_damage_effect_fields_v1, "instantaneous_response_damage_effect_fields_v1", 0, 0, -1, NULL),
    declare_legacy_field_set(instantaneous_response_damage_effect_fields_v2, "instantaneous_response_damage_effect_fields_v2", sizeof(s_tag_reference), 0, -1, NULL)
};

static s_tag_struct_legacy_vtable instantaneous_response_damage_effect_struct_vtable = {};
static s_tag_struct_manual_fixup_definition instantaneous_response_damage_effect_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim instantaneous_response_damage_effect_struct_vtable_shim(
    &instantaneous_response_damage_effect_struct_vtable,
    &instantaneous_response_damage_effect_struct_manual_fixup);

static s_tag_struct_definition instantaneous_response_damage_effect_struct =
{
    "instantaneous_response_damage_effect_struct", "instantaneous_response_damage_effect_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 523, { { 0x16BAF761, 0x451A4914, 0xB508138C, 0x7244DA1E } },
    instantaneous_response_damage_effect_field_set[1].fields,
    instantaneous_response_damage_effect_field_set[1].struct_size,
    instantaneous_response_damage_effect_field_set[1].size_string,
    instantaneous_response_damage_effect_field_set[1].alignment_bits,
    'ires', -1, NULL, 1, instantaneous_response_damage_effect_field_set, 2,
    1 < sizeof(instantaneous_response_damage_effect_field_set) / sizeof(s_tag_struct_definition)
        ? &instantaneous_response_damage_effect_field_set[0] : NULL,
    false, &instantaneous_response_damage_effect_struct_vtable_shim
};

s_tag_field instantaneous_response_damage_effect_marker_fields_v1[] =
{
    { _field_terminator }
};

s_tag_field instantaneous_response_damage_effect_marker_fields_v2[] =
{
    { _field_string_id, "damage effect marker name" },
    { _field_terminator }
};

static s_tag_struct_definition instantaneous_response_damage_effect_marker_field_set[] =
{
    declare_legacy_field_set(instantaneous_response_damage_effect_marker_fields_v1, "instantaneous_response_damage_effect_marker_fields_v1", 0, 0, -1, NULL),
    declare_legacy_field_set(instantaneous_response_damage_effect_marker_fields_v2, "instantaneous_response_damage_effect_marker_fields_v2", sizeof(long), 0, -1, NULL)
};

static s_tag_struct_legacy_vtable instantaneous_response_damage_effect_marker_struct_vtable = {};
static s_tag_struct_manual_fixup_definition instantaneous_response_damage_effect_marker_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim instantaneous_response_damage_effect_marker_struct_vtable_shim(
    &instantaneous_response_damage_effect_marker_struct_vtable,
    &instantaneous_response_damage_effect_marker_struct_manual_fixup);

static s_tag_struct_definition instantaneous_response_damage_effect_marker_struct =
{
    "instantaneous_response_damage_effect_marker_struct", "instantaneous_response_damage_effect_marker_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 541, { { 0x6272DDC9, 0xC8664D2F, 0xB77E21BC, 0xB0C9B9DF } },
    instantaneous_response_damage_effect_marker_field_set[1].fields,
    instantaneous_response_damage_effect_marker_field_set[1].struct_size,
    instantaneous_response_damage_effect_marker_field_set[1].size_string,
    instantaneous_response_damage_effect_marker_field_set[1].alignment_bits,
    'irem', -1, NULL, 1, instantaneous_response_damage_effect_marker_field_set, 2,
    1 < sizeof(instantaneous_response_damage_effect_marker_field_set) / sizeof(s_tag_struct_definition)
        ? &instantaneous_response_damage_effect_marker_field_set[0] : NULL,
    false, &instantaneous_response_damage_effect_marker_struct_vtable_shim
};

/* ---------- legacy damage callbacks */

extern char * instantaneous_damage_repsonse_format_block_proc(long, __int64, s_tag_block *, long, char *, long);
extern char * new_instantaneous_damage_response_format_block_proc(long, __int64, s_tag_block *, long, char *, long);
extern char * damage_transfer_format_block_proc(long, __int64, s_tag_block *, long, char *, long);
extern char * damage_response_region_transition_format_proc(long, __int64, s_tag_block *, long, char *, long);
extern bool damage_section_recharge_speed_multiplier_on_new_proc(void *);

#define DEFINE_DAMAGE_VTABLE(NAME, ON_NEW, FORMAT) \
    static s_tag_struct_legacy_vtable NAME##_vtable = { NULL, NULL, ON_NEW, NULL, NULL, FORMAT, NULL }; \
    static s_tag_struct_manual_fixup_definition NAME##_manual_fixup = {}; \
    static c_legacy_tag_struct_vtable_shim NAME##_vtable_shim(&NAME##_vtable, &NAME##_manual_fixup)

DEFINE_DAMAGE_VTABLE(damage_shield_parameters_struct, NULL, NULL);
DEFINE_DAMAGE_VTABLE(global_damage_info_block_struct_definition, NULL, NULL);
DEFINE_DAMAGE_VTABLE(global_damage_section_block_struct_definition, NULL, NULL);
DEFINE_DAMAGE_VTABLE(instantaneous_damage_repsonse_block_struct_definition, NULL, instantaneous_damage_repsonse_format_block_proc);
DEFINE_DAMAGE_VTABLE(continuous_damage_repsonse_block_struct_definition, NULL, NULL);
DEFINE_DAMAGE_VTABLE(damage_seat_region_setting_block_struct_definition, NULL, NULL);
DEFINE_DAMAGE_VTABLE(damage_seat_info_block_struct_definition, NULL, NULL);
DEFINE_DAMAGE_VTABLE(damage_constraint_info_block_struct_definition, NULL, NULL);
DEFINE_DAMAGE_VTABLE(global_damage_nodes_block_struct_definition, NULL, NULL);
DEFINE_DAMAGE_VTABLE(model_damage_info_struct, NULL, NULL);
DEFINE_DAMAGE_VTABLE(damage_section_segmented_recharge_fraction_struct_definition, NULL, damage_section_recharge_fraction_format_proc);
DEFINE_DAMAGE_VTABLE(damage_section_recharge_speed_curve_block_struct_definition, damage_section_recharge_speed_multiplier_on_new_proc, NULL);
DEFINE_DAMAGE_VTABLE(damage_section_rendering_paramters_struct_definition, NULL, NULL);
DEFINE_DAMAGE_VTABLE(new_global_damage_section_block_struct_definition, NULL, NULL);
DEFINE_DAMAGE_VTABLE(damage_response_region_transition_block_struct_definition, NULL, damage_response_region_transition_format_proc);
DEFINE_DAMAGE_VTABLE(seat_ejection_block_struct_definition, NULL, NULL);
DEFINE_DAMAGE_VTABLE(new_instantaneous_damage_response_block_struct_definition, NULL, new_instantaneous_damage_response_format_block_proc);
DEFINE_DAMAGE_VTABLE(damage_transfer_block_struct_definition, NULL, damage_transfer_format_block_proc);

#undef DEFINE_DAMAGE_VTABLE

#include <string.h>

short damage_part_name_match(char const * name)
{
    static char const * damage_part_names[][8] =
    {
        { "spine", "pelvis" },
        { "spine1" },
        { "head", "neck" },
        { "l_clavicle", "l_upperarm" },
        { "l_forearm", "l_hand" },
        { "l_thigh" },
        { "l_thigh", "l_horselink", "l_calf", "l_foot" },
        { "r_clavicle", "r_upperarm" },
        { "r_forearm", "r_hand" },
        { "r_thigh" },
        { "r_thigh", "r_horselink", "r_calf", "r_foot", "tail" }
    };

    for (short part = sizeof(damage_part_names) / sizeof(damage_part_names[0]) - 1; part >= 0; --part)
    {
        for (short index = 0; index < 8; ++index)
        {
            if (damage_part_names[part][index] && strstr(name, damage_part_names[part][index]))
                return part;
        }
    }

    return -1;
}

#include "omaha\models\damage_info_legacy.h"
#include "omaha\tag_files\string_ids.h"

char const * model_state_enum_definition_strings[] =
{
    "default", "minor damage", "medium damage", "major damage", "destroyed"
};

char * instantaneous_damage_repsonse_format_block_proc(
    long tag_index, __int64 locator, s_tag_block * block, long element_index,
    char * buffer, long buffer_size)
{
    s_instantaneous_damage_response const * response =
        static_cast<s_instantaneous_damage_response const *>(block->address) + element_index;
    csnzprintf(buffer, buffer_size, "%.3f : %s -> %s", response->damage_threshold,
        string_id_get_string_const(response->primary_region.region),
        model_state_enum_definition_strings[response->primary_region.new_state]);
    return buffer;
}

char * damage_response_region_transition_format_proc(
    long tag_index, __int64 locator, s_tag_block * block, long element_index,
    char * buffer, long buffer_size)
{
    s_damage_response_region_transition const * transition =
        static_cast<s_damage_response_region_transition const *>(block->address) + element_index;
    csnzprintf(buffer, buffer_size, "%s -> %s",
        string_id_get_string_const(transition->region),
        model_state_enum_definition_strings[transition->new_state]);
    return buffer;
}

bool damage_info_conversion_func(
    unsigned long struct_tag, s_tag_field const * old_fields,
    long old_count, long old_size, void * old_elements,
    s_tag_field const * new_fields, long new_count, long new_size, void * new_elements)
{
    s_global_damage_info_v1 * old_info = static_cast<s_global_damage_info_v1 *>(old_elements);
    s_global_damage_info * new_info = static_cast<s_global_damage_info *>(new_elements);

    new_info->flags = old_info->flags;
    new_info->global_indirect_material_name = old_info->global_indirect_material_name;
    new_info->body.maximum_vitality = old_info->maximum_vitality;
    new_info->shield.maximum_vitality = old_info->maximum_shield_vitality;
    new_info->shield.global_material_name = old_info->global_shield_material_name;
    new_info->shield.minimum_stun_damage = old_info->minimum_stun_damage;
    new_info->shield.stun_time = old_info->stun_time;
    new_info->shield.recharge_time = old_info->recharge_time;
    new_info->shield.damaged_threshold = old_info->shield_damaged_threshold;
    new_info->shield.damaged_effect = old_info->shield_damaged_effect;
    new_info->shield.depleted_effect = old_info->shield_depleted_effect;
    new_info->shield.recharging_effect = old_info->shield_recharging_effect;
    new_info->runtime_shield_material_type = old_info->runtime_shield_material_type;
    new_info->runtime_indirect_material_type = old_info->runtime_indirect_material_type;
    new_info->runtime_shield_recharge_velocity = old_info->runtime_shield_recharge_velocity;
    reassign_tag_block_and_memory(&new_info->damage_sections, &old_info->damage_sections);
    reassign_tag_block_and_memory(&new_info->nodes, &old_info->nodes);
    return true;
}

/* ---------- damage tag definitions */

e_tag_field const k_field_long_flags = static_cast<e_tag_field>(13);
e_tag_field const k_field_short_block_index = static_cast<e_tag_field>(46);
e_tag_field const k_field_short_block_index_custom_search = static_cast<e_tag_field>(47);

extern s_tag_reference_definition global_effect_reference;
extern s_tag_reference_definition global_shield_parameters_reference;
extern s_tag_struct_definition mapping_function;
extern s_tag_block_definition global_model_instance_group_block;
extern s_tag_block_definition g_null_block;
extern s_string_list_definition global_damage_reporting_enum_definition;
extern s_block_index_custom_search_definition damage_section_search_definition;

s_string_list_definition model_state_enum_definition =
{
    "model_state_enum_definition", 5, model_state_enum_definition_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 64 }
};

char const * g_global_damage_aftermath_special_damage_type_enum_strings[] =
{
    "none",
    "headshot",
    "melee",
    "collision",
    "assassination",
};

s_string_list_definition object_damage_aftermath_special_damage_type_enum =
{
    "object_damage_aftermath_special_damage_type_enum", 5, g_global_damage_aftermath_special_damage_type_enum_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 142 }
};

static char const * model_damage_info_flags_definition_strings[] =
{
    "takes shield damage for children",
    "takes body damage for children",
    "always shields friendly damage",
    "passes area damage to children",
    "parent never takes body damage for us",
    "only damaged by explosives",
    "parent never takes shield damage for us",
    "cannot die from damage",
    "passes attached damage to riders",
    "shield depletion is permanent",
    "shield depletion force hard ping",
    "AI do not damage without player",
    "health regrows while dead",
    "shield recharge plays only when empty",
    "IGNORE force minimum transfer",
    "orphan from postprocess autogen#check this to take control of the new damage info tag block",
};

static s_string_list_definition model_damage_info_flags_definition =
{
    "model_damage_info_flags_definition", 16, model_damage_info_flags_definition_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 144 }
};

static char const * damage_section_flags_definition_strings[] =
{
    "absorbs body damage",
    "takes full dmg when object dies",
    "cannot die with riders",
    "takes full dmg when obj dstryd",
    "restored on ressurection",
    "unused0!",
    "unused1!",
    "heatshottable",
    "ignores shields",
    "takes full dmg when shield depl",
    "networked (e.g. armor lock)",
};

static s_string_list_definition damage_section_flags_definition =
{
    "damage_section_flags_definition", 11, damage_section_flags_definition_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 393 }
};

static char const * damage_response_type_enum_definition_strings[] =
{
    "receives all damage",
    "receives area effect damage",
    "receives local damage",
};

static s_string_list_definition damage_response_type_enum_definition =
{
    "damage_response_type_enum_definition", 3, damage_response_type_enum_definition_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 448 }
};

static char const * damage_response_constraint_damage_type_enum_definition_strings[] =
{
    "none",
    "destroy one of group#sets the attached body of this constraint free",
    "destroy entire group#sets the attached body of all constraints free",
    "loosen one of group#takes this constraint out of the rigid state - activates it",
    "loosen entire group#takes all constraints out of the rigid state - activates them",
};

static s_string_list_definition damage_response_constraint_damage_type_enum_definition =
{
    "damage_response_constraint_damage_type_enum_definition", 5, damage_response_constraint_damage_type_enum_definition_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 543 }
};

static char const * damage_response_flags_definition_strings[] =
{
    "kills object#when the response fires the object dies regardless of its current health",
    "inhibits melee attack#from halo 1 - disallows melee for a unit",
    "inhibits weapon attack#from halo 1 - disallows weapon fire for a unit",
    "inhibits walking#from halo 1 - disallows walking for a unit",
    "forces drop weapon#from halo 1 - makes the unit drop its current weapon",
    "kills weapon primary trigger",
    "kills weapon secondary trigger",
    "destroys object#when the response fires the object is destroyed",
    "damages weapon primary trigger#destroys the primary trigger on the unit's current weapon",
    "damages weapon secondary trigger#destroys the secondary trigger on the unit's current weapon",
    "light damage left turn",
    "major damage left turn",
    "light damage right turn",
    "major damage right turn",
    "light damage engine",
    "major damage engine",
    "kills object (no player solo)",
    "causes detonation",
    "fires on creation",
    "kills variant objects",
    "force unattached effects",
    "fires under threshold",
    "triggers special death",
    "only on special death",
    "only NOT on special death",
    "buckles giants",
    "causes sp detonation",
    "skip sounds on generic effect",
    "kills giants",
    "skip sounds on special death",
};

static s_string_list_definition damage_response_flags_definition =
{
    "damage_response_flags_definition", 30, damage_response_flags_definition_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 455 }
};

static char const * damage_response_body_threshold_flags_definition_strings[] =
{
    "body threshold active#this resoponse fires when the body healh fraction crosses this boundary",
};

static s_string_list_definition damage_response_body_threshold_flags_definition =
{
    "damage_response_body_threshold_flags_definition", 1, damage_response_body_threshold_flags_definition_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 489 }
};

static char const * damage_response_custom_response_behavior_enum_definition_strings[] =
{
    "plays always",
    "plays if labels match",
    "plays if labels differ",
};

static s_string_list_definition damage_response_custom_response_behavior_enum_definition =
{
    "damage_response_custom_response_behavior_enum_definition", 3, damage_response_custom_response_behavior_enum_definition_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 552 }
};

static char const * continuous_damage_response_flags_definition_strings[] =
{
    "effect stops upon object death",
    "effect stops upon section death",
    "effect stops upon section transition",
};

static s_string_list_definition continuous_damage_response_flags_definition =
{
    "continuous_damage_response_flags_definition", 3, continuous_damage_response_flags_definition_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 664 }
};

static char const * new_model_damage_info_flags_definition_strings[] =
{
    "takes damage for children#useful for bipeds shielding/taking damage for weapons",
    "parent never takes damage for us#useful for attached shields",
    "cannot die from damage",
    "dies with riders",
    "passes area damage to children",
};

static s_string_list_definition new_model_damage_info_flags_definition =
{
    "new_model_damage_info_flags_definition", 5, new_model_damage_info_flags_definition_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 772 }
};

static char const * new_damage_section_flags_definition_strings[] =
{
    "starts inactive#this section will be initialized with zero health and will be stunned indefinitely",
    "takes full dmg when object dies",
    "takes full dmg when obj dstryd",
    "restored on ressurection",
    "headshot#takes extra headshot damage when shot",
    "depletion is permanent",
    "recharges while dead",
    "play recharge effect only when empty",
    "networked (note that primary body & shield are always networked)",
    "can recharge independently#always a shield layer to recharge even if there is an inner shield layer that is stunned",
};

static s_string_list_definition new_damage_section_flags_definition =
{
    "new_damage_section_flags_definition", 10, new_damage_section_flags_definition_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 883 }
};

static char const * new_damage_response_flags_definition_strings[] =
{
    "kills object#when the response fires the object dies regardless of its current health",
    "inhibits melee attack#from halo 1 - disallows melee for a unit",
    "inhibits weapon attack#from halo 1 - disallows weapon fire for a unit",
    "inhibits walking#from halo 1 - disallows walking for a unit",
    "forces drop weapon#from halo 1 - makes the unit drop its current weapon",
    "kills weapon primary trigger",
    "kills weapon secondary trigger",
    "destroys object#when the response fires the object is destroyed",
    "damages weapon primary trigger#destroys the primary trigger on the unit's current weapon",
    "damages weapon secondary trigger#destroys the secondary trigger on the unit's current weapon",
    "kills object (no player solo)",
    "causes detonation",
    "kills variant objects",
    "force unattached effects",
    "fires under threshold",
    "triggers special death",
    "only on special death",
    "only NOT on special death",
    "buckles giants",
    "causes sp detonation",
    "skip sounds on generic effect",
    "kills giants",
    "skip sounds on special death",
    "force hard ping",
    "can refire#can fire again if the section ever recharges past its threshold",
    "can skip transition effects#will not spawn effects if previous response also fired",
};

static s_string_list_definition new_damage_response_flags_definition =
{
    "new_damage_response_flags_definition", 26, new_damage_response_flags_definition_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1009 }
};

static char const * damage_transfer_flags_definition_strings[] =
{
    "transfer damage to damage section",
    "transfer damage to parent",
    "transfer damage to children",
    "transfer damage to seats",
    "transfer direct damage",
    "transfer AOE exposed damage",
    "transfer AOE obstructed damage",
};

static s_string_list_definition damage_transfer_flags_definition =
{
    "damage_transfer_flags_definition", 7, damage_transfer_flags_definition_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1120 }
};

static char const * damage_transfer_function_enum_definition_strings[] =
{
    "percent",
    "points",
    "ceiling",
};

static s_string_list_definition damage_transfer_function_enum_definition =
{
    "damage_transfer_function_enum_definition", 3, damage_transfer_function_enum_definition_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1113 }
};

extern s_tag_block_definition new_global_damage_section_block;

static s_tag_field instantaneous_damage_repsonse_block_fields[] =
{
    { _field_enum, "response type", &damage_response_type_enum_definition },
    { _field_explanation, "Constraint damage type", "* if you specify a constraint group name (see lower section of this block)\n  you can specify a constraint damage\n* loosening a constraint takes it out of the rigid state - activates it\n* destroying a constraint sets the attached body free" },
    { _field_enum, "constraint damage type", &damage_response_constraint_damage_type_enum_definition },
    { _field_explanation, "Constraint destruction", "- a response can destroy a single constraint by naming it explicitly.\n- alternatively it can randomly destroy a single constraint from a specified group if the \"destroy one group constraint\" flag is set\n- also it can destroy all constraints in a specified group if the \"destroy all group constraints\" flag is set\n" },
    { _field_string_id, "constraint/group name" },
    { _field_explanation, "Damage response flags", "* kills object: when the response fires the object dies regardless of its current health\n* inhibits <x>: from halo 1 - disallows basic behaviors for a unit\n* forces drop weapon: from halo 1 - makes the unit drop its current weapon\n* kills weapon <x> trigger: destroys the <x> trigger on the unit's current weapon\n* destroys object: when the response fires the object is destroyed" },
    { k_field_long_flags, "flags", &damage_response_flags_definition },
    { _field_real_fraction, "damage threshold#response fires after crossing this threshold.  1=full health" },
    { k_field_long_flags, "body threshold flags", &damage_response_body_threshold_flags_definition },
    { _field_real, "body damage threshold#response fires after object body damage crosses this threshold, numbers can be negative.  You need to set the flag \"body threshold active\" for this number to be used. 1=full health" },
    { _field_tag_reference, "transition effect (generic){transition effect}", &global_effect_reference },
    { _field_tag_reference, "transition effect (specific)", &global_effect_reference },
    { _field_struct, "damage effect", &instantaneous_response_damage_effect_struct },
    { _field_string_id, "region" },
    { _field_enum, "new state", &model_state_enum_definition },
    { _field_short_integer, "runtime region index!*" },
    { _field_string_id, "region (secondary)" },
    { _field_enum, "new state (secondary)", &model_state_enum_definition },
    { _field_short_integer, "runtime region index (secondary)!*" },
    { k_field_short_block_index, "destroy instance group#all possible instances from this group will be destroyed", &global_model_instance_group_block },
    { _field_enum, "custom response behavior", &damage_response_custom_response_behavior_enum_definition },
    { _field_string_id, "custom response label" },
    { _field_string_id, "effect marker name" },
    { _field_struct, "damage effect marker", &instantaneous_response_damage_effect_marker_struct },
    { _field_explanation, "Response delay", "If desired, you can specify a delay until the response fires.This delay is pre-empted if another timed response for the same section fires.The delay effect plays while the timer is counting down" },
    { _field_real, "response delay#in seconds" },
    { _field_tag_reference, "delay effect", &global_effect_reference },
    { _field_string_id, "delay effect marker name" },
    { _field_explanation, "seat ejaculation", "" },
    { _field_string_id, "ejecting seat label" },
    { _field_explanation, "skip fraction", "0.0 always fires, 1.0 never fires" },
    { _field_real_fraction, "skip fraction" },
    { _field_explanation, "destroyed child object marker name", "when this response fires, any children objects created at the supplied marker name will be destroyed" },
    { _field_string_id, "destroyed child object marker name" },
    { _field_explanation, "total damage threshold", "scale on total damage section vitality" },
    { _field_real_fraction, "total damage threshold" },
    { _field_terminator },
};

static s_tag_struct_definition instantaneous_damage_repsonse_block_struct_definition =
{
    "instantaneous_damage_repsonse_block", "instantaneous_damage_repsonse_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 560,
    { { 0x2A8C9E6B, 0x10DE4CDB, 0x9C2F98C4, 0xBB69FEED } },
    instantaneous_damage_repsonse_block_fields, 144, "sizeof(s_instantaneous_damage_response)", 0, -1, -1,
    NULL, 0, NULL, 0, NULL, false, &instantaneous_damage_repsonse_block_struct_definition_vtable_shim
};

static s_tag_block_definition instantaneous_damage_repsonse_block =
{
    "instantaneous_damage_repsonse_block", "instantaneous_damage_repsonse_block", 16, "MAXIMUM_RESPONSES_PER_DAMAGE_SECTION", &instantaneous_damage_repsonse_block_struct_definition
};

static s_tag_field global_damage_section_block_fields[] =
{
    { _field_string_id, "name^" },
    { _field_explanation, "damage section flags", "* absorbs body damage: damage to this section does not count against body vitality\n* headshottable: takes extra headshot damage when shot\n* ignores shields: damage to this section bypasses shields" },
    { k_field_long_flags, "flags", &damage_section_flags_definition },
    { _field_real_fraction, "vitality percentage:[0.1]#percentage of total object vitality" },
    { _field_block, "instant responses", &instantaneous_damage_repsonse_block },
    { _field_block, "unused0", &g_null_block },
    { _field_block, "unused1", &g_null_block },
    { _field_real, "stun time:seconds" },
    { _field_real, "recharge time:seconds" },
    { _field_real, "runtime recharge velocity!*" },
    { _field_string_id, "resurrection restored region name" },
    { _field_short_integer, "runtime resurrection restored region index!*" },
    { _field_pad, "AG", reinterpret_cast<void const *>(2) },
    { _field_terminator },
};

s_tag_struct_definition global_damage_section_block_struct_definition =
{
    "global_damage_section_block", "global_damage_section_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 408,
    { { 0x62D3077B, 0xC6584BCA, 0x9A4E7C7A, 0x989EB4F1 } },
    global_damage_section_block_fields, 68, "sizeof(s_model_damage_section)", 0, -1, -1,
    NULL, 0, NULL, 0, NULL, false, &global_damage_section_block_struct_definition_vtable_shim
};

s_tag_block_definition global_damage_section_block =
{
    "global_damage_section_block", "global_damage_section_block", 16, "MAXIMUM_DAMAGE_SECTIONS_PER_MODEL", &global_damage_section_block_struct_definition
};

static s_tag_field global_damage_nodes_block_fields[] =
{
    { _field_short_integer, "runtime damage part!*" },
    { _field_pad, "EOT", reinterpret_cast<void const *>(2) },
    { _field_pad, "SBFL", reinterpret_cast<void const *>(12) },
    { _field_terminator },
};

s_tag_struct_definition global_damage_nodes_block_struct_definition =
{
    "global_damage_nodes_block", "global_damage_nodes_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 754,
    { { 0x3736D0B4, 0x7C0A40E1, 0xA4811152, 0x22F811F0 } },
    global_damage_nodes_block_fields, 16, "sizeof(s_damage_node)", 0, -1, -1,
    NULL, 0, NULL, 0, NULL, false, &global_damage_nodes_block_struct_definition_vtable_shim
};

s_tag_block_definition global_damage_nodes_block =
{
    "global_damage_nodes_block", "global_damage_nodes_block", 255, "MAXIMUM_NODES_PER_MODEL", &global_damage_nodes_block_struct_definition
};

static s_tag_field damage_body_parameters_struct_fields[] =
{
    { _field_real, "maximum vitality" },
    { _field_real, "minimum stun damage#the minimum damage required to stun this object's health" },
    { _field_real, "stun time:seconds#the length of time the health stay stunned (do not recharge) after taking damage" },
    { _field_real, "recharge time:seconds#the length of time it would take for the shields to fully recharge after being completely depleted" },
    { _field_real_fraction, "recharge fraction#0 defaults to 1 - to what maximum level the body health will be allowed to recharge" },
    { _field_terminator },
};

static s_tag_struct_definition damage_body_parameters_struct =
{
    "damage_body_parameters_struct", "damage_body_parameters_struct", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 196,
    { { 0x33ECAC95, 0x9A4245E7, 0x8F244955, 0x413516E8 } },
    damage_body_parameters_struct_fields, 20, "sizeof(real)*5", 0, 'dbps', 20,
    NULL, 0, NULL, 0, NULL, false, &damage_body_parameters_struct_vtable_shim
};

static s_tag_field damage_shield_parameters_struct_fields[] =
{
    { _field_real, "maximum shield vitality#the default initial and maximum shield vitality of this object" },
    { _field_string_id, "global shield material name" },
    { _field_real, "minimum stun damage#the minimum damage required to stun this object's shields" },
    { _field_real, "stun time:seconds#the length of time the shields stay stunned (do not recharge) after taking damage" },
    { _field_real, "recharge time:seconds#the length of time it would take for the shields to fully recharge after being completely depleted" },
    { _field_real, "shield overcharge fraction#fraction to which shields will automatically overcharge, values <= 1.0 are ignored" },
    { _field_real, "shield overcharge time#time it takes to reach full \"shield overcharge fraction\"" },
    { _field_real, "shield damaged threshold" },
    { _field_tag_reference, "shield damaged effect", &global_effect_reference },
    { _field_tag_reference, "shield depleted effect", &global_effect_reference },
    { _field_tag_reference, "shield recharging effect", &global_effect_reference },
    { _field_terminator },
};

static s_tag_struct_definition damage_shield_parameters_struct =
{
    "damage_shield_parameters_struct", "damage_shield_parameters_struct", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 216,
    { { 0xD30C88AC, 0xF030462C, 0x9536E894, 0xA6F752C1 } },
    damage_shield_parameters_struct_fields, 80, "k_damage_shield_parameters_size", 0, 'dsps', 80,
    NULL, 0, NULL, 0, NULL, false, &damage_shield_parameters_struct_vtable_shim
};

static s_tag_field damage_seat_region_setting_block_fields[] =
{
    { _field_explanation, "region-state-specific-damage", "for fields below, 0.0==inherit from damage seat" },
    { _field_string_id, "damage region name" },
    { _field_short_integer, "runtime damage region index!*" },
    { _field_pad, "EOQ", reinterpret_cast<void const *>(2) },
    { _field_real, "direct damage scale (minor)" },
    { _field_real, "Max. transfer scale (minor)" },
    { _field_real, "min. transfer scale (minor)" },
    { _field_real, "direct damage scale (medium)" },
    { _field_real, "Max. transfer scale (medium)" },
    { _field_real, "min. transfer scale (medium)" },
    { _field_real, "direct damage scale (major)" },
    { _field_real, "Max. transfer scale (major)" },
    { _field_real, "min. transfer scale (major)" },
    { _field_terminator },
};

static s_tag_struct_definition damage_seat_region_setting_block_struct_definition =
{
    "damage_seat_region_setting_block", "damage_seat_region_setting_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 691,
    { { 0x11C1834D, 0xC1A14C1E, 0x9BB6EFBD, 0x8A649453 } },
    damage_seat_region_setting_block_fields, 44, "sizeof(s_damage_seat_region_setting)", 0, -1, -1,
    NULL, 0, NULL, 0, NULL, false, &damage_seat_region_setting_block_struct_definition_vtable_shim
};

static s_tag_block_definition damage_seat_region_setting_block =
{
    "damage_seat_region_setting_block", "damage_seat_region_setting_block", 1, "1", &damage_seat_region_setting_block_struct_definition
};

static s_tag_field damage_seat_info_block_fields[] =
{
    { _field_string_id, "seat label^" },
    { _field_real_fraction, "direct damage scale#0==no damage, 1==full damage" },
    { _field_real, "damage transfer fall-off radius" },
    { _field_real, "maximum transfer damage scale" },
    { _field_real, "minimum transfer damage scale" },
    { _field_block, "region-specific-damage", &damage_seat_region_setting_block },
    { _field_terminator },
};

static s_tag_struct_definition damage_seat_info_block_struct_definition =
{
    "damage_seat_info_block", "damage_seat_info_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 717,
    { { 0xF8A6BCA3, 0xCAA541C0, 0xA3EBD6F5, 0xFED5C84D } },
    damage_seat_info_block_fields, 32, "sizeof(s_damage_seat_info)", 0, -1, -1,
    NULL, 0, NULL, 0, NULL, false, &damage_seat_info_block_struct_definition_vtable_shim
};

static s_tag_block_definition damage_seat_info_block =
{
    "damage_seat_info_block", "damage_seat_info_block", 16, "MAXIMUM_DAMAGE_SEAT_INFOS_PER_MODEL", &damage_seat_info_block_struct_definition
};

static s_tag_field damage_constraint_info_block_fields[] =
{
    { _field_string_id, "physics model constraint name" },
    { _field_string_id, "damage constraint name" },
    { _field_string_id, "damage constraint group name" },
    { _field_real, "group probability scale" },
    { _field_short_integer, "runtime constraint type!*" },
    { _field_short_integer, "runtime constraint index!*" },
    { _field_terminator },
};

s_tag_struct_definition damage_constraint_info_block_struct_definition =
{
    "damage_constraint_info_block", "damage_constraint_info_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 736,
    { { 0xB2695CA4, 0x6DBB4594, 0x8CD7C095, 0x292B2763 } },
    damage_constraint_info_block_fields, 20, "sizeof(s_damage_constraint_info)", 0, -1, -1,
    NULL, 0, NULL, 0, NULL, false, &damage_constraint_info_block_struct_definition_vtable_shim
};

s_tag_block_definition damage_constraint_info_block =
{
    "damage_constraint_info_block", "damage_constraint_info_block", 16, "MAXIMUM_DAMAGE_CONSTRAINT_INFOS_PER_MODEL", &damage_constraint_info_block_struct_definition
};

static s_tag_field continuous_damage_repsonse_block_fields[] =
{
    { _field_enum, "response type^", &damage_response_type_enum_definition },
    { _field_word_flags, "effect flags", &continuous_damage_response_flags_definition },
    { k_field_long_flags, "response flags", &damage_response_flags_definition },
    { _field_pad, "PRT", reinterpret_cast<void const *>(20) },
    { _field_tag_reference, "effect", &global_effect_reference },
    { _field_terminator },
};

static s_tag_struct_definition continuous_damage_repsonse_block_struct_definition =
{
    "continuous_damage_repsonse_block", "continuous_damage_repsonse_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 674,
    { { 0xF5C4EA56, 0x96A74482, 0x92C5F6D0, 0xB2D55E7A } },
    continuous_damage_repsonse_block_fields, 44, "sizeof(s_continuous_damage_response)", 0, -1, -1,
    NULL, 0, NULL, 0, NULL, false, &continuous_damage_repsonse_block_struct_definition_vtable_shim
};

static s_tag_block_definition continuous_damage_repsonse_block =
{
    "continuous_damage_repsonse_block", "continuous_damage_repsonse_block", 16, "MAXIMUM_RESPONSES_PER_DAMAGE_SECTION", &continuous_damage_repsonse_block_struct_definition
};

static s_tag_field damage_section_recharge_speed_curve_block_fields[] =
{
    { _field_custom, NULL, NULL, reinterpret_cast<void const *>(-1) },
    { _field_struct, "Mapping", &mapping_function },
    { _field_terminator },
};

static s_tag_struct_definition damage_section_recharge_speed_curve_block_struct_definition =
{
    "damage_section_recharge_speed_curve_block", "damage_section_recharge_speed_curve_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 866,
    { { 0x93ADFC14, 0xDC9D498C, 0xAF3BA884, 0x17FF6AD8 } },
    damage_section_recharge_speed_curve_block_fields, 20, "sizeof(s_damage_section_recharge_speed_multiplier_curve)", 0, -1, -1,
    NULL, 0, NULL, 0, NULL, false, &damage_section_recharge_speed_curve_block_struct_definition_vtable_shim
};

static s_tag_block_definition damage_section_recharge_speed_curve_block =
{
    "damage_section_recharge_speed_curve_block", "damage_section_recharge_speed_curve_block", 1, "1", &damage_section_recharge_speed_curve_block_struct_definition
};

static s_tag_field damage_section_segmented_recharge_fraction_fields[] =
{
    { _field_real_fraction, "vitality percentage:[0.1]#recharge will stop once this percentage of vitality is reached." },
    { _field_terminator },
};

static s_tag_struct_definition damage_section_segmented_recharge_fraction_struct_definition =
{
    "damage_section_segmented_recharge_fraction", "damage_section_segmented_recharge_fraction", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 842,
    { { 0x974937E7, 0x69D54EC5, 0xB34261A9, 0x53C817CE } },
    damage_section_segmented_recharge_fraction_fields, 4, "sizeof(real)", 0, -1, -1,
    NULL, 0, NULL, 0, NULL, false, &damage_section_segmented_recharge_fraction_struct_definition_vtable_shim
};

static s_tag_block_definition damage_section_segmented_recharge_fraction =
{
    "damage_section_segmented_recharge_fraction", "damage_section_segmented_recharge_fraction", 16, "16", &damage_section_segmented_recharge_fraction_struct_definition
};

static s_tag_field damage_response_region_transition_block_fields[] =
{
    { _field_string_id, "region" },
    { _field_enum, "new state", &model_state_enum_definition },
    { _field_short_integer, "runtime region index!*" },
    { _field_terminator },
};

static s_tag_struct_definition damage_response_region_transition_block_struct_definition =
{
    "damage_response_region_transition_block", "damage_response_region_transition_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 988,
    { { 0xAB37ECDD, 0x2463448A, 0xA416FEB5, 0x6A0B2580 } },
    damage_response_region_transition_block_fields, 8, "sizeof(s_region_transition)", 0, -1, -1,
    NULL, 0, NULL, 0, NULL, false, &damage_response_region_transition_block_struct_definition_vtable_shim
};

static s_tag_block_definition damage_response_region_transition_block =
{
    "damage_response_region_transition_block", "damage_response_region_transition_block", 16, "16", &damage_response_region_transition_block_struct_definition
};

static s_tag_field damage_transfer_block_fields[] =
{
    { k_field_long_flags, "flags", &damage_transfer_flags_definition },
    { _field_real, "transfer amount" },
    { _field_enum, "transfer function", &damage_transfer_function_enum_definition },
    { k_field_short_block_index, "damage section", &new_global_damage_section_block },
    { _field_string_id, "seat label" },
    { _field_terminator },
};

s_tag_struct_definition damage_transfer_block_struct_definition =
{
    "damage_transfer_block", "damage_transfer_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1133,
    { { 0xD77922D6, 0x7BE043FA, 0xB5E62CE4, 0x60490EB9 } },
    damage_transfer_block_fields, 16, "sizeof(s_damage_transfer)", 0, -1, -1,
    NULL, 0, NULL, 0, NULL, false, &damage_transfer_block_struct_definition_vtable_shim
};

s_tag_block_definition damage_transfer_block =
{
    "damage_transfer_block", "damage_transfer_block", 32, "MAXIMUM_DAMAGE_TRANSFERS_PER_MODEL", &damage_transfer_block_struct_definition
};

static s_tag_field seat_ejection_block_fields[] =
{
    { _field_string_id, "seat label^" },
    { _field_terminator },
};

static s_tag_struct_definition seat_ejection_block_struct_definition =
{
    "seat_ejection_block", "seat_ejection_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1002,
    { { 0x6CB868BB, 0x2CBA40A2, 0xAEB08A95, 0xCA96880D } },
    seat_ejection_block_fields, 4, "sizeof(string_id)", 0, -1, -1,
    NULL, 0, NULL, 0, NULL, false, &seat_ejection_block_struct_definition_vtable_shim
};

static s_tag_block_definition seat_ejection_block =
{
    "seat_ejection_block", "seat_ejection_block", 8, "8", &seat_ejection_block_struct_definition
};

static s_tag_field new_instantaneous_damage_response_block_fields[] =
{
    { k_field_long_flags, "flags", &new_damage_response_flags_definition },
    { _field_string_id, "label" },
    { _field_real_fraction, "damage threshold#response fires after crossing this threshold.  1=full health" },
    { _field_tag_reference, "transition effect (generic){transition effect}", &global_effect_reference },
    { _field_string_id, "generic effect marker{effect marker name}" },
    { _field_tag_reference, "transition effect (specific)", &global_effect_reference },
    { _field_string_id, "specific effect marker" },
    { _field_struct, "damage effect", &instantaneous_response_damage_effect_struct },
    { _field_struct, "damage effect marker", &instantaneous_response_damage_effect_marker_struct },
    { _field_tag_reference, "looping effect#will play until the next response is triggered.", &global_effect_reference },
    { _field_block, "region_transitions", &damage_response_region_transition_block },
    { _field_block, "response damage transfers", &damage_transfer_block },
    { k_field_short_block_index, "destroy instance group#all possible instances from this group will be destroyed", &global_model_instance_group_block },
    { _field_enum, "custom response behavior", &damage_response_custom_response_behavior_enum_definition },
    { _field_string_id, "custom response label" },
    { _field_real, "response delay:seconds#time to wait until firing the response. This delay is pre-empted if another timed response for the same section fires." },
    { _field_tag_reference, "delay effect#plays while the timer is counting down", &global_effect_reference },
    { _field_string_id, "delay effect marker name" },
    { _field_block, "seat eject", &seat_ejection_block },
    { _field_real_fraction, "skip fraction#0.0 always fires, 1.0 never fires" },
    { _field_string_id, "destroyed child object marker name#when this response fires, any children objects created at the supplied marker name will be destroyed" },
    { _field_real_fraction, "total damage threshold#scale on total damage section vitality" },
    { _field_string_id, "constraint/group name#can specify a randomly-selected single constraint or the entire group of named constraints" },
    { _field_enum, "constraint damage type", &damage_response_constraint_damage_type_enum_definition },
    { _field_pad, "IDRBCDT", reinterpret_cast<void const *>(2) },
    { _field_terminator },
};

static s_tag_struct_definition new_instantaneous_damage_response_block_struct_definition =
{
    "new_instantaneous_damage_response_block", "new_instantaneous_damage_response_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1041,
    { { 0x559D19CA, 0xE3724DAB, 0xB0CCAE0B, 0xFF415CD4 } },
    new_instantaneous_damage_response_block_fields, 176, "sizeof(s_new_instantaneous_damage_response)", 0, -1, -1,
    NULL, 0, NULL, 0, NULL, false, &new_instantaneous_damage_response_block_struct_definition_vtable_shim
};

static s_tag_block_definition new_instantaneous_damage_response_block =
{
    "new_instantaneous_damage_response_block", "new_instantaneous_damage_response_block", 16, "MAXIMUM_RESPONSES_PER_DAMAGE_SECTION", &new_instantaneous_damage_response_block_struct_definition
};

static s_tag_field damage_section_rendering_paramters_fields[] =
{
    { _field_tag_reference, "3rd person impact parameters", &global_shield_parameters_reference },
    { _field_tag_reference, "1st person impact parameters", &global_shield_parameters_reference },
    { _field_terminator },
};

static s_tag_struct_definition damage_section_rendering_paramters_struct_definition =
{
    "damage_section_rendering_paramters", "damage_section_rendering_paramters", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 875,
    { { 0x54A5FE0B, 0xE53A4277, 0x95555319, 0x9F924131 } },
    damage_section_rendering_paramters_fields, 32, "sizeof(s_damage_section_rendering_parameters)", 0, -1, -1,
    NULL, 0, NULL, 0, NULL, false, &damage_section_rendering_paramters_struct_definition_vtable_shim
};

static s_tag_block_definition damage_section_rendering_paramters =
{
    "damage_section_rendering_paramters", "damage_section_rendering_paramters", 1, "1", &damage_section_rendering_paramters_struct_definition
};

static s_tag_field new_global_damage_section_block_fields[] =
{
    { _field_string_id, "name^" },
    { k_field_long_flags, "flags", &new_damage_section_flags_definition },
    { _field_real_fraction, "vitality percentage:[0.1]#percentage of total object vitality" },
    { _field_string_id, "shield material name#set this to make this damage section a shield" },
    { _field_explanation, "stun", "" },
    { _field_real, "stun time:seconds" },
    { _field_real, "minimum stun damage#the minimum damage required to stun this object's health" },
    { _field_explanation, "recharge", "" },
    { _field_real, "recharge time:seconds" },
    { _field_block, "recharge speed curve", &damage_section_recharge_speed_curve_block },
    { _field_block, "recharge fractions", &damage_section_segmented_recharge_fraction },
    { _field_tag_reference, "recharging effect", &global_effect_reference },
    { _field_real, "pre recharge effect warn time:seconds#(main shield only) how long before the recharge begins the pre-recharge effect fires" },
    { _field_tag_reference, "pre recharge effect#(main shield only)", &global_effect_reference },
    { _field_string_id, "pre recharge effect marker#(main shield only)" },
    { _field_tag_reference, "pre recharge abort effect#(main shield only) if the pre-recharge effect is aborted before the actual recharge starts, this effect plays", &global_effect_reference },
    { _field_string_id, "pre recharge abort effect marker#(main shield only)" },
    { _field_explanation, "overcharge", "" },
    { _field_real, "overcharge time:seconds#time it takes to reach full \"overcharge fraction\"" },
    { _field_real, "overcharge fraction#fraction to which shields will automatically overcharge, values <= 1.0 are ignored" },
    { _field_explanation, "decay", "" },
    { _field_real, "pre decay time:seconds#time for this section to be active before it will start to decay" },
    { _field_real, "decay time:seconds#time for need for this section to fully decay with full health." },
    { _field_explanation, "resurrection", "" },
    { _field_string_id, "resurrection restored region name" },
    { _field_block, "instant responses", &new_instantaneous_damage_response_block },
    { _field_block, "section damage transfers", &damage_transfer_block },
    { _field_block, "rendering", &damage_section_rendering_paramters },
    { _field_real, "runtime recharge velocity!*" },
    { _field_real, "runtime overcharge velocity!*" },
    { _field_short_integer, "runtime resurrection restored region index!*" },
    { _field_short_integer, "runtime global shield material type!*" },
    { _field_terminator },
};

s_tag_struct_definition new_global_damage_section_block_struct_definition =
{
    "new_global_damage_section_block", "new_global_damage_section_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 897,
    { { 0xB8F6D2FD, 0xEE1D49A5, 0xA82B01A4, 0xFE09380E } },
    new_global_damage_section_block_fields, 180, "sizeof(s_new_model_damage_section)", 0, -1, -1,
    NULL, 0, NULL, 0, NULL, false, &new_global_damage_section_block_struct_definition_vtable_shim
};

s_tag_block_definition new_global_damage_section_block =
{
    "new_global_damage_section_block", "new_global_damage_section_block", 16, "MAXIMUM_DAMAGE_SECTIONS_PER_MODEL", &new_global_damage_section_block_struct_definition
};

static s_tag_field model_damage_info_struct_fields[] =
{
    { _field_explanation, "Damage Info", "" },
    { k_field_long_flags, "flags", &new_model_damage_info_flags_definition },
    { _field_real, "maximum vitality" },
    { _field_string_id, "indirect material name#absorbes AOE or child damage" },
    { k_field_short_block_index, "indirect damage section#absorbes AOE or child damage", &new_global_damage_section_block },
    { k_field_short_block_index, "shielded state damage section#the model's shielded/unshielded state reflects the depletion of this damage section", &new_global_damage_section_block },
    { _field_char_enum, "collision damage reporting type", &global_damage_reporting_enum_definition },
    { _field_char_enum, "response damage reporting type", &global_damage_reporting_enum_definition },
    { _field_pad, "MDIBP0", reinterpret_cast<void const *>(2) },
    { _field_block, "damage sections", &new_global_damage_section_block },
    { _field_block, "damage constraints", &damage_constraint_info_block },
    { _field_block, "nodes*", &global_damage_nodes_block },
    { _field_short_integer, "runtime indirect material type!*" },
    { _field_pad, "MDIBP1", reinterpret_cast<void const *>(2) },
    { _field_terminator },
};

s_tag_struct_definition model_damage_info_struct =
{
    "model_damage_info_struct", "model_damage_info_struct", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 781,
    { { 0xDF8AD947, 0xD85A4A9F, 0xA4D8F89C, 0xD3E30B24 } },
    model_damage_info_struct_fields, 60, "sizeof(s_new_model_damage_info)", 0, 'mdis', -1,
    NULL, 0, NULL, 0, NULL, false, &model_damage_info_struct_vtable_shim
};

static s_tag_field global_damage_info_block_fields_v1[] =
{
    { k_field_long_flags, "flags", &model_damage_info_flags_definition },
    { _field_string_id, "global indirect material name#absorbes AOE or child damage" },
    { _field_real, "maximum vitality" },
    { _field_real, "body system shock#anything that kills us (body depleted) doing more than this amount of damage also destroys us" },
    { _field_real_fraction, "friendly damage resistance:[0,1]#the fraction of damage caused by friendly units ignored by this object (zero means full damage)" },
    { _field_tag_reference, "localized damage effect", &global_effect_reference },
    { _field_real, "area damage effect threshold:[0,1]" },
    { _field_tag_reference, "area damage effect", &global_effect_reference },
    { _field_real, "body damaged threshold#when passing this vitality the 'body damaged' effect, below, is created" },
    { _field_tag_reference, "body damaged effect", &global_effect_reference },
    { _field_tag_reference, "body depleted effect", &global_effect_reference },
    { _field_real, "body destroyed threshold#when passing this vitality (usually negative) the object is deleted" },
    { _field_tag_reference, "body destroyed effect", &global_effect_reference },
    { _field_real, "maximum shield vitality#the default initial and maximum shield vitality of this object" },
    { _field_string_id, "global shield material name" },
    { _field_real, "minimum stun damage#the minimum damage required to stun this object's shields" },
    { _field_real, "stun time:seconds#the length of time the shields stay stunned (do not recharge) after taking damage" },
    { _field_real, "recharge time:seconds#the length of time it would take for the shields to fully recharge after being completely depleted" },
    { _field_real, "shield damaged threshold" },
    { _field_tag_reference, "shield damaged effect", &global_effect_reference },
    { _field_tag_reference, "shield depleted effect", &global_effect_reference },
    { _field_tag_reference, "shield recharging effect", &global_effect_reference },
    { _field_block, "damage sections", &global_damage_section_block },
    { _field_block, "nodes*", &global_damage_nodes_block },
    { _field_pad, "FJQBU", reinterpret_cast<void const *>(2) },
    { _field_pad, "MC", reinterpret_cast<void const *>(2) },
    { _field_pad, "MXET", reinterpret_cast<void const *>(4) },
    { _field_terminator },
};

static s_tag_field global_damage_info_block_fields_v2[] =
{
    { k_field_long_flags, "flags", &model_damage_info_flags_definition },
    { _field_string_id, "global indirect material name#absorbes AOE or child damage" },
    { k_field_short_block_index_custom_search, "indirect damage section#absorbes AOE or child damage", &damage_section_search_definition },
    { _field_pad, "XN", reinterpret_cast<void const *>(2) },
    { _field_pad, "LPVYKO", reinterpret_cast<void const *>(4) },
    { _field_char_enum, "collision damage reporting type", &global_damage_reporting_enum_definition },
    { _field_char_enum, "response damage reporting type", &global_damage_reporting_enum_definition },
    { _field_pad, "MQ", reinterpret_cast<void const *>(2) },
    { _field_pad, "MYON", reinterpret_cast<void const *>(20) },
    { _field_explanation, "body", "" },
    { _field_struct, "body", &damage_body_parameters_struct },
    { _field_pad, "IKEIDYSCX", reinterpret_cast<void const *>(64) },
    { _field_explanation, "shield", "" },
    { _field_struct, "shield", &damage_shield_parameters_struct },
    { _field_block, "damage sections", &global_damage_section_block },
    { _field_block, "nodes*", &global_damage_nodes_block },
    { _field_short_integer, "runtime shield material type!*" },
    { _field_short_integer, "runtime indirect material type!*" },
    { _field_real, "runtime shield recharge velocity!*" },
    { _field_real, "runtime overcharge velocity!*" },
    { _field_real, "runtime health recharge velocity!*" },
    { _field_block, "damage seats", &damage_seat_info_block },
    { _field_block, "damage constraints", &damage_constraint_info_block },
    { _field_explanation, "overshield", "" },
    { _field_terminator },
};

static s_tag_struct_definition damage_info_field_set[] =
{
    declare_legacy_field_set(global_damage_info_block_fields_v1, "global_damage_info_block_fields_v1", sizeof(s_global_damage_info_v1), 0, -1, damage_info_conversion_func),
    declare_legacy_field_set(global_damage_info_block_fields_v2, "global_damage_info_block_fields_v2", sizeof(s_global_damage_info), 0, -1, NULL)
};

s_tag_struct_definition global_damage_info_block_struct_definition =
{
    "global_damage_info_block", "global_damage_info_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 390, { { 0xF8EA703F, 0x560E438E, 0x903E0A00, 0x1C77B3F2 } },
    damage_info_field_set[1].fields,
    damage_info_field_set[1].struct_size,
    damage_info_field_set[1].size_string,
    damage_info_field_set[1].alignment_bits,
    -1, -1, NULL, 1, damage_info_field_set, 2,
    1 < sizeof(damage_info_field_set) / sizeof(s_tag_struct_definition)
        ? &damage_info_field_set[0] : NULL,
    false, &global_damage_info_block_struct_definition_vtable_shim
};

s_tag_block_definition global_damage_info_block =
{
    "global_damage_info_block", "global_damage_info_block", 1, "1", &global_damage_info_block_struct_definition
};

#include "omaha\math\function_definitions.h"
#include "omaha\models\damage_info_nodes.h"

bool damage_section_recharge_speed_multiplier_on_new_proc(void * element)
{
    c_function_definition * function = static_cast<c_function_definition *>(element);
    c_function_definition_editor function_editor(function);
    function_editor.set_color_graph_type(c_function_definition::_color_graph_type_scalar);
    function_editor.set_function_type(c_function_definition::_function_type_linear);
    function_editor.calc_default_values();
    function_editor.set_control_point_y(0, 0, 0.5f);
    function_editor.set_control_point_y(0, 1, 0.5f);
    function_editor.set_clamp_range_min(0.0f);
    function_editor.set_clamp_range_max(2.0f);
    return true;
}

short get_damage_part_for_node_usage_flag(e_animation_node_usage usage)
{
    short part = NONE;
    switch (usage)
    {
    case _animation_node_usage_damage_root_gut:
        part = _damage_part_gut;
        break;
    case _animation_node_usage_damage_root_chest:
        part = _damage_part_chest;
        break;
    case _animation_node_usage_damage_root_head:
        part = _damage_part_head;
        break;
    case _animation_node_usage_damage_root_left_shoulder:
        part = _damage_part_left_shoulder;
        break;
    case _animation_node_usage_damage_root_left_arm:
        part = _damage_part_left_arm;
        break;
    case _animation_node_usage_damage_root_left_leg:
        part = _damage_part_left_leg;
        break;
    case _animation_node_usage_damage_root_left_foot:
        part = _damage_part_left_foot;
        break;
    case _animation_node_usage_damage_root_right_shoulder:
        part = _damage_part_right_shoulder;
        break;
    case _animation_node_usage_damage_root_right_arm:
        part = _damage_part_right_arm;
        break;
    case _animation_node_usage_damage_root_right_leg:
        part = _damage_part_right_leg;
        break;
    case _animation_node_usage_damage_root_right_foot:
        part = _damage_part_right_foot;
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(1256, "unreachable");
    }

    return part;
}

bool damage_info_build_nodes(s_model_definition const * model, s_tag_block * nodes)
{
    short damage_part_map[MAXIMUM_NODES_PER_MODEL];
    bool success = true;

    build_damage_root_node_map(model, damage_part_map);
    if (tag_block_resize(nodes, model->runtime_nodes.count))
    {
        for (short node_index = 0; node_index < nodes->count; ++node_index)
        {
            s_damage_node * damage_node = static_cast<s_damage_node *>(
                tag_block_get_element_with_size(nodes, node_index, sizeof(s_damage_node)));
            short current_index = node_index;
            short damage_part = NONE;
            damage_part = damage_part_map[node_index];
            if (damage_part == NONE)
            {
                do
                {
                    s_model_node const * node = static_cast<s_model_node const *>(
                        tag_block_get_element_with_size(&model->runtime_nodes, current_index, sizeof(s_model_node)));
                    damage_part = damage_part_name_match(string_id_get_string_const(node->name));
                    if (damage_part != NONE)
                        break;
                    current_index = node->parent_node_index;
                }
                while (current_index != NONE);
            }
            damage_node->runtime_damage_part = damage_part;
        }
    }
    else
    {
        generate_event(_event_error, "damage_resistance_build_nodes: can't resize nodes block");
        success = false;
    }

    return success;
}
