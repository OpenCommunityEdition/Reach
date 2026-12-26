/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_engine_player_traits_definitions.cpp"

#include "omaha\game\game_engine_player_traits_definitions.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_engine_player_traits_structures.h"
#include "omaha\game\game_engine_util.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\math\real_math.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- constants */

static float const k_invulnerable_damage_resistance = 1000.0f;
static float const k_fatality_damage_modifier = 1000.0f;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

float const s_shield_multiplier_option_metadata::values[] =
{
    -1.0f,
    0.0f,
    1.0f,
    1.5f,
    2.0f,
    3.0f,
    4.0f,
};

float const s_shield_recharge_rate_option_metadata::values[] =
{
    -1.0f,
    -0.25f,
    -0.1f,
    -0.05f,
    0.0f,
    0.1f,
    0.25f,
    0.5f,
    0.75f,
    0.9f,
    1.0f,
    1.1f,
    1.25f,
    1.5f,
    2.0f,
};

float const s_body_recharge_rate_option_metadata::values[] =
{
    -1.0f,
    -0.25f,
    -0.1f,
    -0.05f,
    0.0f,
    0.1f,
    0.25f,
    0.5f,
    0.75f,
    0.9f,
    1.0f,
    1.1f,
    1.25f,
    1.5f,
    2.0f,
};

float const s_vampirism_option_metadata::values[] =
{
    -1.0f,
    0.0f,
    0.1f,
    0.25f,
    0.5f,
    1.0f,
};

float const s_player_speed_option_metadata::values[] =
{
    -1.0f,
    0.0f,
    0.25f,
    0.5f,
    0.75f,
    0.9f,
    1.0f,
    1.1f,
    1.2f,
    1.3f,
    1.4f,
    1.5f,
    1.6f,
    1.7f,
    1.8f,
    1.9f,
    2.0f,
    3.0f,
};

float const s_player_gravity_option_metadata::values[] =
{
    -1.0f,
    0.5f,
    0.75f,
    1.0f,
    1.1f,
    1.2f,
    1.3f,
    1.4f,
    1.5f,
    1.6f,
    1.7f,
    1.8f,
    1.9f,
    2.0f,
};

float const s_motion_tracker_range_option_metadata::values[] =
{
    -1.0f,
    10.0f,
    15.0f,
    25.0f,
    50.0f,
    75.0f,
    100.0f,
    150.0f,
};

float const s_damage_resistance_option_metadata::values[] =
{
    -1.0f,
    0.1f,
    0.5f,
    0.9f,
    1.0f,
    1.1f,
    1.5f,
    2.0f,
    3.0f,
    5.0f,
    10.0f,
    20.0f,
    k_invulnerable_damage_resistance,
};

float const s_body_multiplier_option_metadata::values[] =
{
    -1.0f,
    k_real_epsilon,
    1.0f,
    1.5f,
    2.0f,
    3.0f,
    4.0f,
};

float const s_damage_modifier_option_metadata::values[] =
{
    -1.0f,
    0.0f,
    0.25f,
    0.5f,
    0.75f,
    0.9f,
    1.0f,
    1.1f,
    1.25f,
    1.5f,
    2.0f,
    3.0f,
    k_fatality_damage_modifier,
};

static s_tag_struct_legacy_vtable player_trait_shield_vitality_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition player_trait_shield_vitality_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim player_trait_shield_vitality_block_struct_definition_vtable_shim(&player_trait_shield_vitality_block_struct_definition_legacy_vtable, &player_trait_shield_vitality_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable player_trait_weapons_block_struct_definition_legacy_vtable = { NULL, postprocess_player_trait_weapons_block };
static s_tag_struct_manual_fixup_definition player_trait_weapons_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim player_trait_weapons_block_struct_definition_vtable_shim(&player_trait_weapons_block_struct_definition_legacy_vtable, &player_trait_weapons_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable player_trait_movement_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition player_trait_movement_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim player_trait_movement_block_struct_definition_vtable_shim(&player_trait_movement_block_struct_definition_legacy_vtable, &player_trait_movement_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable player_trait_sensors_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition player_trait_sensors_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim player_trait_sensors_block_struct_definition_vtable_shim(&player_trait_sensors_block_struct_definition_legacy_vtable, &player_trait_sensors_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable player_trait_appearance_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition player_trait_appearance_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim player_trait_appearance_block_struct_definition_vtable_shim(&player_trait_appearance_block_struct_definition_legacy_vtable, &player_trait_appearance_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable game_engine_player_traits_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition game_engine_player_traits_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim game_engine_player_traits_block_struct_definition_vtable_shim(&game_engine_player_traits_block_struct_definition_legacy_vtable, &game_engine_player_traits_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable game_engine_player_traits_list_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition game_engine_player_traits_list_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim game_engine_player_traits_list_block_struct_definition_vtable_shim(&game_engine_player_traits_list_block_struct_definition_legacy_vtable, &game_engine_player_traits_list_block_struct_definition_manual_fixup);

/* ---------- public code */

bool postprocess_player_trait_weapons_block(long tag_index, void * data, bool for_editor)
{
    s_player_trait_weapons const * weapon_traits = static_cast<s_player_trait_weapons const *>(data);
    if (!for_editor)
    {
        long primary_weapon_absolute_index = game_engine_get_multiplayer_weapon_selection_absolute_index(weapon_traits->m_initial_primary_weapon);
        long secondary_weapon_absolute_index = game_engine_get_multiplayer_weapon_selection_absolute_index(weapon_traits->m_initial_secondary_weapon);
        long equipment_absolute_index = game_engine_get_multiplayer_equipment_selection_absolute_index(weapon_traits->m_initial_equipment);
        if (primary_weapon_absolute_index == NONE && weapon_traits->m_initial_primary_weapon != _multiplayer_object_selection_string_id_none)
        {
            generate_event(_event_warning, "multiplayer:player_traits:failed to find initial primary weapon %s in the global multiplayer weapon list", string_id_get_string_const(weapon_traits->m_initial_primary_weapon));
        }
        if (secondary_weapon_absolute_index == NONE && weapon_traits->m_initial_secondary_weapon != _multiplayer_object_selection_string_id_none)
        {
            generate_event(_event_warning, "multiplayer:player_traits:failed to find initial secondary weapon %s in the global multiplayer weapon list", string_id_get_string_const(weapon_traits->m_initial_secondary_weapon));
        }
        if (equipment_absolute_index == NONE && weapon_traits->m_initial_equipment != _multiplayer_object_selection_string_id_none)
        {
            generate_event(_event_warning, "multiplayer:player_traits:failed to find initial equipment %s in the global multiplayer equipment list", string_id_get_string_const(weapon_traits->m_initial_equipment));
        }
    }
    return true;
}

/* ---------- private code */

/* ---------- reverse engineering */

// char const **player_trait_boolean_strings; // "?player_trait_boolean_strings@@3PAPBDA"
// struct s_string_list_definition player_trait_boolean; // "?player_trait_boolean@@3Us_string_list_definition@@A"
// char const **player_trait_damage_resistance_strings; // "?player_trait_damage_resistance_strings@@3PAPBDA"
// struct s_string_list_definition player_trait_damage_resistance; // "?player_trait_damage_resistance@@3Us_string_list_definition@@A"
// char const **player_trait_damage_modifier_strings; // "?player_trait_damage_modifier_strings@@3PAPBDA"
// struct s_string_list_definition player_trait_damage_modifier; // "?player_trait_damage_modifier@@3Us_string_list_definition@@A"
// char const **player_trait_grenade_count_setting_strings; // "?player_trait_grenade_count_setting_strings@@3PAPBDA"
// struct s_string_list_definition player_trait_grenade_count_setting; // "?player_trait_grenade_count_setting@@3Us_string_list_definition@@A"
// struct s_tag_block_definition game_engine_player_traits_block; // "?game_engine_player_traits_block@@3Us_tag_block_definition@@A"
// struct s_tag_struct_definition game_engine_player_traits_block_struct_definition; // "?game_engine_player_traits_block_struct_definition@@3Us_tag_struct_definition@@A"
// struct s_tag_struct_definition game_engine_player_traits_list_block_struct_definition; // "?game_engine_player_traits_list_block_struct_definition@@3Us_tag_struct_definition@@A"
// struct s_tag_block_definition game_engine_player_traits_list_block; // "?game_engine_player_traits_list_block@@3Us_tag_block_definition@@A"
