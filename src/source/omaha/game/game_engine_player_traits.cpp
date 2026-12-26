/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_engine_player_traits.cpp"

#include "omaha\game\game_engine_player_traits.h"
#include "omaha\memory\wrapped_arrays.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine_default.h"
#include "omaha\game\game_engine_player_traits_structures.h"
#include "omaha\game\game_engine_util.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\game_powerups.h"
#include "omaha\game\game_time.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\items\equipment.h"
#include "omaha\networking\network_game_definitions.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\scenario\scenario.h"
#include "omaha\simulation\game_interface\simulation_game_action.h"
#include "omaha\simulation\game_interface\simulation_game_engine_player.h"
#include "omaha\sound\game_sound.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

static void game_engine_apply_global_traits(long player_index, c_player_traits * traits);
static void game_engine_apply_baseline_traits(long player_index, c_player_traits * traits);
static void game_engine_apply_game_engine_traits(long player_index, c_player_traits * traits);
static void game_engine_apply_powerup_traits(long player_index, c_player_traits * traits);
static void game_engine_apply_respawn_traits(long player_index, c_player_traits * traits);
static void game_engine_apply_player_traits(long player_index, c_player_traits const * traits);
static void game_engine_apply_shield_vitality_traits(long player_index, c_player_trait_shield_vitality const * traits);
static void game_engine_apply_weapons_traits(long player_index, c_player_trait_weapons const * traits);
static void game_engine_apply_movement_traits(long player_index, c_player_trait_movement const * traits);
static void game_engine_apply_appearance_traits(long player_index, c_player_trait_appearance const * traits);
static void game_engine_apply_sensor_traits(long player_index, c_player_trait_sensors const * traits);

/* ---------- globals */

/* ---------- public code */

void c_player_trait_weapons::set(s_player_trait_weapons const * traits, bool force)
{
    assert_tag_debug_untracked_jul_11_2011(58, traits!=NULL);
    set_damage_modifier_percentage_setting(traits->m_damage_modifier.get_value_direct(), force);
    set_melee_damage_modifier_percentage_setting(traits->m_melee_damage_modifier.get_value_direct(), force);
    set_initial_primary_weapon_absolute_index(static_cast<char>(game_engine_get_multiplayer_weapon_selection_absolute_index(traits->m_initial_primary_weapon)), force);
    set_initial_secondary_weapon_absolute_index(static_cast<char>(game_engine_get_multiplayer_weapon_selection_absolute_index(traits->m_initial_secondary_weapon)), force);
    set_initial_equipment_absolute_index(static_cast<char>(game_engine_get_multiplayer_equipment_selection_absolute_index(traits->m_initial_equipment)), force);
    set_initial_grenade_count_setting(traits->m_initial_grenade_count_setting, force);
    set_infinite_ammo_setting(traits->m_infinite_ammo_setting, force);
    set_equipment_usage_setting(traits->m_equipment_usage_setting, force);
    set_equipment_drop_setting(traits->m_equipment_drop_setting, force);
    set_infinite_equipment_setting(traits->m_infinite_equipment_setting, force);
    set_recharging_grenades_setting(traits->m_recharging_grenades_setting, force);
    set_weapon_pickup_allowed_setting(traits->m_weapon_pickup_setting, force);
}

long c_player_trait_weapons::get_initial_primary_weapon(void) const
{
    return game_engine_get_multiplayer_weapon_selection_name(get_initial_primary_weapon_absolute_index());
}

void c_player_trait_weapons::set_initial_primary_weapon(long primary_weapon, bool force)
{
    short absolute_index = static_cast<short>(game_engine_get_multiplayer_weapon_selection_absolute_index(primary_weapon));
    set_initial_primary_weapon_absolute_index(static_cast<char>(absolute_index), force);
}

long c_player_trait_weapons::get_initial_secondary_weapon(void) const
{
    return game_engine_get_multiplayer_weapon_selection_name(get_initial_secondary_weapon_absolute_index());
}

void c_player_trait_weapons::set_initial_secondary_weapon(long secondary_weapon, bool force)
{
    short absolute_index = static_cast<short>(game_engine_get_multiplayer_weapon_selection_absolute_index(secondary_weapon));
    set_initial_secondary_weapon_absolute_index(static_cast<char>(absolute_index), force);
}

long c_player_trait_weapons::get_initial_equipment(void) const
{
    return game_engine_get_multiplayer_equipment_selection_name(get_initial_equipment_absolute_index());
}

void c_player_trait_weapons::set_initial_equipment(long equipment, bool force)
{
    long absolute_index = game_engine_get_multiplayer_equipment_selection_absolute_index(equipment);
    set_initial_equipment_absolute_index(static_cast<char>(absolute_index), force);
}

void game_engine_assemble_player_traits(long player_index)
{
    c_player_traits traits;
    if (game_is_authoritative() && current_game_engine() && current_game_variant())
    {
        traits.set_defaults();
        game_engine_apply_global_traits(player_index, &traits);
        game_engine_apply_baseline_traits(player_index, &traits);
        game_engine_apply_game_engine_traits(player_index, &traits);
        game_engine_apply_powerup_traits(player_index, &traits);
        game_engine_apply_respawn_traits(player_index, &traits);
        equipment_apply_player_traits(player_index, &traits);
        game_engine_apply_player_traits(player_index, &traits);
    }
}

/* ---------- private code */

static void game_engine_apply_global_traits(long player_index, c_player_traits * traits)
{
    s_game_globals const * game_globals = scenario_get_game_globals();
    if (game_globals && game_globals->default_player_traits.count != 0)
    {
        traits->set(static_cast<s_game_engine_player_traits const *>(game_globals->default_player_traits.address), false);
    }
}

static void game_engine_apply_baseline_traits(long player_index, c_player_traits * traits)
{
    current_game_engine()->apply_baseline_traits_for_player(player_index, traits);
}

static void game_engine_apply_game_engine_traits(long player_index, c_player_traits * traits)
{
    current_game_engine()->apply_game_engine_traits_for_player(player_index, traits);
}

static void game_engine_apply_powerup_traits(long player_index, c_player_traits * traits)
{
    player_datum const * player = DATUM_GET(player_data, player_datum, player_index);
    long newest_powerup_time = 0;
    e_multiplayer_powerup_flavor use_powerup_flavor = _powerup_flavor_none;
    for (e_multiplayer_powerup_flavor powerup_flavor = _powerup_flavor_red; powerup_flavor < k_multiplayer_powerup_flavor_count; powerup_flavor++)
    {
        if (player->powerup_pickup_time[powerup_flavor] > newest_powerup_time)
        {
            newest_powerup_time = player->powerup_pickup_time[powerup_flavor];
            use_powerup_flavor = powerup_flavor;
        }
    }
    if (VALID_INDEX(use_powerup_flavor, k_multiplayer_powerup_flavor_count))
    {
        long now = game_time_get();
        float seconds_since_pickup = game_ticks_to_seconds(static_cast<float>(now - player->powerup_pickup_time[use_powerup_flavor]));
        float powerup_duration = game_get_powerup_duration_seconds(use_powerup_flavor);
        if (seconds_since_pickup <= powerup_duration)
        {
            c_player_traits powerup_traits;
            game_get_powerup_traits(use_powerup_flavor, &powerup_traits);
            traits->set(&powerup_traits, false);
        }
    }
}

static void game_engine_apply_respawn_traits(long player_index, c_player_traits * traits)
{
    player_datum const * player = DATUM_GET(player_data, player_datum, player_index);
    if (game_get_recently_spawned_grace_period_seconds(player_get_multiplayer_team(player_index)) > 0 &&
        player->recently_spawned_timer > 0 &&
        !player->recently_spawned_timer_is_initial_spawn &&
        !player->flags.test(_player_flag_3) &&
        current_game_variant())
    {
        c_player_traits const * respawn_traits = current_game_variant()->get_active_variant()->get_team_respawn_options(player_get_multiplayer_team(player_index))->get_respawn_player_traits();
        bool const force = false;
        traits->set(respawn_traits, force);
    }
}

static void game_engine_apply_player_traits(long player_index, c_player_traits const * traits)
{
    game_engine_apply_shield_vitality_traits(player_index, traits->get_shield_vitality_traits());
    game_engine_apply_weapons_traits(player_index, traits->get_weapons_traits());
    game_engine_apply_movement_traits(player_index, traits->get_movement_traits());
    game_engine_apply_appearance_traits(player_index, traits->get_appearance_traits());
    game_engine_apply_sensor_traits(player_index, traits->get_sensor_traits());
}

static void game_engine_apply_shield_vitality_traits(long player_index, c_player_trait_shield_vitality const * traits)
{
    player_datum * player = DATUM_GET(player_data, player_datum, player_index);
    bool const force = false;
    bool dirty = false;
    if (player->player_traits.get_const()->get_shield_vitality_traits()->get_damage_resistance_percentage_setting() != traits->get_damage_resistance_percentage_setting())
    {
        player->player_traits.get()->get_shield_vitality_traits_writeable()->set_damage_resistance_percentage_setting(traits->get_damage_resistance_percentage_setting(), force);
        dirty = true;
    }
    if (player->player_traits.get_const()->get_shield_vitality_traits()->get_body_recharge_rate_percentage_setting() != traits->get_body_recharge_rate_percentage_setting())
    {
        player->player_traits.get()->get_shield_vitality_traits_writeable()->set_body_recharge_rate_percentage_setting(traits->get_body_recharge_rate_percentage_setting(), force);
        dirty = true;
    }
    if (player->player_traits.get_const()->get_shield_vitality_traits()->get_shield_recharge_rate_percentage_setting() != traits->get_shield_recharge_rate_percentage_setting())
    {
        player->player_traits.get()->get_shield_vitality_traits_writeable()->set_shield_recharge_rate_percentage_setting(traits->get_shield_recharge_rate_percentage_setting(), force);
        dirty = true;
    }
    if (player->player_traits.get_const()->get_shield_vitality_traits()->get_overshield_recharge_rate_percentage_setting() != traits->get_overshield_recharge_rate_percentage_setting())
    {
        player->player_traits.get()->get_shield_vitality_traits_writeable()->set_overshield_recharge_rate_percentage_setting(traits->get_overshield_recharge_rate_percentage_setting(), force);
        dirty = true;
    }
    if (player->player_traits.get_const()->get_shield_vitality_traits()->get_vampirism_percentage_setting() != traits->get_vampirism_percentage_setting())
    {
        player->player_traits.get()->get_shield_vitality_traits_writeable()->set_vampirism_percentage_setting(traits->get_vampirism_percentage_setting(), force);
        dirty = true;
    }
    if (player->player_traits.get_const()->get_shield_vitality_traits()->get_headshot_immunity_setting() != traits->get_headshot_immunity_setting())
    {
        player->player_traits.get()->get_shield_vitality_traits_writeable()->set_headshot_immunity_setting(traits->get_headshot_immunity_setting(), force);
        dirty = true;
    }
    if (player->player_traits.get_const()->get_shield_vitality_traits()->get_body_multiplier_setting() != traits->get_body_multiplier_setting())
    {
        player->player_traits.get()->get_shield_vitality_traits_writeable()->set_body_multiplier_setting(traits->get_body_multiplier_setting(), force);
        dirty = true;
    }
    if (player->player_traits.get_const()->get_shield_vitality_traits()->get_shield_multiplier_setting() != traits->get_shield_multiplier_setting())
    {
        player->player_traits.get()->get_shield_vitality_traits_writeable()->set_shield_multiplier_setting(traits->get_shield_multiplier_setting(), force);
        dirty = true;
    }
    if (player->player_traits.get_const()->get_shield_vitality_traits()->get_assassination_immunity_setting() != traits->get_assassination_immunity_setting())
    {
        player->player_traits.get()->get_shield_vitality_traits_writeable()->set_assassination_immunity_setting(traits->get_assassination_immunity_setting(), force);
        dirty = true;
    }
    if (player->player_traits.get_const()->get_shield_vitality_traits()->get_deathless_setting() != traits->get_deathless_setting())
    {
        player->player_traits.get()->get_shield_vitality_traits_writeable()->set_deathless_setting(traits->get_deathless_setting(), force);
        dirty = true;
    }
    if (dirty)
    {
        long absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
        simulation_action_game_engine_player_update(static_cast<short>(absolute_player_index), c_flags<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_player_update_shield_vitality_traits_bit));
    }
}

static void game_engine_apply_weapons_traits(long player_index, c_player_trait_weapons const * traits)
{
    player_datum * player = DATUM_GET(player_data, player_datum, player_index);
    bool const force = false;
    bool dirty = !player->player_traits.get_const()->get_weapons_traits()->equivalent(traits);
    if (dirty)
    {
        player->player_traits.get()->get_weapons_traits_writeable()->set(traits, force);
        long absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
        simulation_action_game_engine_player_update(static_cast<short>(absolute_player_index), c_flags<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_player_update_weapons_traits_bit));
    }
}

static void game_engine_apply_movement_traits(long player_index, c_player_trait_movement const * traits)
{
    player_datum * player = DATUM_GET(player_data, player_datum, player_index);
    bool const force = false;
    bool dirty = false;
    dirty = !player->player_traits.get_const()->get_movement_traits()->equivalent(traits);
    player->player_traits.get()->get_movement_traits_writeable()->set(traits, force);
    if (dirty)
    {
        long absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
        simulation_action_game_engine_player_update(static_cast<short>(absolute_player_index), c_flags<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_player_update_movement_traits_bit));
    }
}

static void game_engine_apply_appearance_traits(long player_index, c_player_trait_appearance const * traits)
{
    player_datum * player = DATUM_GET(player_data, player_datum, player_index);
    bool const force = false;
    bool dirty = false;
    bool update_active_camo = false; // set below, but nothing reads it
    if (player->player_traits.get_const()->get_appearance_traits()->get_active_camo_setting() != traits->get_active_camo_setting())
    {
        player->player_traits.get()->get_appearance_traits_writeable()->set_active_camo_setting(traits->get_active_camo_setting(), force);
        dirty = true;
        update_active_camo = game_is_authoritative();
    }
    if (player->player_traits.get_const()->get_appearance_traits()->get_waypoint_setting() != traits->get_waypoint_setting())
    {
        player->player_traits.get()->get_appearance_traits_writeable()->set_waypoint_setting(traits->get_waypoint_setting(), force);
        dirty = true;
    }
    if (player->player_traits.get_const()->get_appearance_traits()->get_gamertag_setting() != traits->get_gamertag_setting())
    {
        player->player_traits.get()->get_appearance_traits_writeable()->set_gamertag_setting(traits->get_gamertag_setting(), force);
        dirty = true;
    }
    if (player->player_traits.get_const()->get_appearance_traits()->get_aura_setting() != traits->get_aura_setting())
    {
        player->player_traits.get()->get_appearance_traits_writeable()->set_aura_setting(traits->get_aura_setting(), force);
        dirty = true;
    }
    if (player->player_traits.get_const()->get_appearance_traits()->get_forced_change_color_setting() != traits->get_forced_change_color_setting())
    {
        player->player_traits.get()->get_appearance_traits_writeable()->set_forced_change_color_setting(traits->get_forced_change_color_setting(), force);
        dirty = true;
    }
    if (dirty)
    {
        long absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
        simulation_action_game_engine_player_update(static_cast<short>(absolute_player_index), c_flags<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_player_update_appearance_traits_bit));
    }
}

static void game_engine_apply_sensor_traits(long player_index, c_player_trait_sensors const * traits)
{
    player_datum * player = DATUM_GET(player_data, player_datum, player_index);
    bool const force = false;
    bool dirty = false;
    if (player->player_traits.get_const()->get_sensor_traits()->get_motion_tracker_setting() != traits->get_motion_tracker_setting())
    {
        player->player_traits.get()->get_sensor_traits_writeable()->set_motion_tracker_setting(traits->get_motion_tracker_setting(), force);
        dirty = true;
    }
    if (player->player_traits.get_const()->get_sensor_traits()->get_motion_tracker_range_setting() != traits->get_motion_tracker_range_setting())
    {
        player->player_traits.get()->get_sensor_traits_writeable()->set_motion_tracker_range_setting(traits->get_motion_tracker_range_setting(), force);
        dirty = true;
    }
    if (dirty)
    {
        long absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
        simulation_action_game_engine_player_update(static_cast<short>(absolute_player_index), c_flags<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_player_update_sensor_traits_bit));
    }
}
