#pragma once
#ifndef __GAME_ENGINE_SURVIVAL_H__
#define __GAME_ENGINE_SURVIVAL_H__

/* ---------- headers */

#include "blamlib\game_variant_macro_hell.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\game\game_allegiance.h"
#include "omaha\game\game_constants.h"
#include "omaha\game\game_engine_default.h"
#include "omaha\game\game_options.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum
{
    k_survival_waves_per_set = 16,
    k_survival_license_plate_count = 2,
    k_survival_infinite_lives = -1,

    _survival_wave_round_1_initial = 0,
    _survival_wave_round_1_boss = 4,
    _survival_wave_round_2_initial = 5,
    _survival_wave_round_2_boss = 9,
    _survival_wave_round_3_initial = 10,
    _survival_wave_round_3_boss = 14,
    _survival_wave_bonus = 15
};

/* ---------- definitions */

struct s_game_engine_event_data;
struct s_survival_mode_wave_template_definition;

struct s_survival_accumulator_player_satastics
{
    long death_count; // 0x0
};

struct s_survival_accumulator_statistics
{
    s_static_array<s_survival_accumulator_player_satastics, k_maximum_players> players; // 0x0
};

struct s_survival_license_plate
{
    long update_time; // 0x0
    char primary_count; // 0x4
    char secondary_count; // 0x5
    long title_text; // 0x8
    long primary_text; // 0xC
    long secondary_text; // 0x10
};

struct s_survival_persistent_statistics
{
    long sets_completed; // 0x0
    long full_rounds_completed; // 0x4
    long waves_completed; // 0x8
    c_flags<e_game_skulls, unsigned long, k_game_skulls_count> highest_skull_combo; // 0xC
};

struct s_survival_globals
{
    s_static_array<long, k_campaign_team_count> lives; // 0x0
    long set_index; // 0x20
    long wave_in_set_index; // 0x24
    long wave_squad_types[k_survival_waves_per_set]; // 0x28
    float set_multiplier; // 0x68
    float bonus_multiplier; // 0x6C
    s_static_array<long, k_maximum_players> enemy_player_kills; // 0x70
    s_survival_accumulator_statistics wave_statistics; // 0xB0
    s_survival_accumulator_statistics round_statistics; // 0xF0
    s_survival_accumulator_statistics set_statistics; // 0x130
    s_static_array<s_survival_license_plate, k_survival_license_plate_count> license_plates; // 0x170
    s_survival_persistent_statistics persistent_statistics; // 0x198
}; // 0x1A8

class c_survival_engine :
    public c_game_engine
{
public:
    c_survival_engine(void)
    {
    }

    virtual e_game_engine_type get_type(void) const;
    virtual void get_hud_interface_state(long player_index, game_engine_interface_state * interface_state) const;
    virtual bool initialize_for_new_map(void) const;
    virtual void dispose_from_old_map(void) const;
    virtual void initialize_for_new_round(void) const;
    virtual void stats_reset_for_round_switch(void) const;
    virtual void player_update(long player_index) const;
    virtual void apply_game_engine_traits_for_player(long player_index, c_player_traits * traits) const;
    virtual void apply_ai_traits(c_ai_traits * traits) const;
    virtual e_multiplayer_team_designator get_player_team_designator(long player_index) const;
    virtual void handle_incident(long incident_index, long cause_player_index, long effect_player_index, s_damage_reporting_info const & damage_reporting_info) const;
    virtual void prepare_for_new_state(long new_state) const;
    virtual e_game_engine_status get_player_state_index(long player_index, bool * state_is_overridable) const;
    virtual e_network_game_simulation_protocol get_simulation_protocol(void) const;
    virtual bool requires_valid_multiplayer_globals_in_scenario(void) const;
    virtual bool desires_round_based_fading(void) const;
    virtual bool competitive_game_in_progress(void) const;
    virtual bool desires_garbage_collection(void) const;
    virtual bool desires_influence_based_spawning(void) const;

    virtual bool desires_teleporters(void) const
    {
        return false;
    }

private:
    void reset_globals(bool reset_persistent_statistics) const;
};

/* ---------- prototypes */

extern void survival_mode_sudden_death(bool enabled);
extern short hs_survival_get_time_limit(void);
extern unsigned char hs_survival_get_set_count(void);
extern char hs_survival_get_bonus_lives_awarded(void);
extern short hs_survival_get_bonus_lives_on_elite_player_death(void);
extern short hs_survival_get_bonus_target(void);
extern short hs_survival_get_shared_team_life_count(void);
extern short hs_survival_get_elite_life_count(void);
extern short hs_survival_get_max_lives(void);
extern short hs_survival_get_generator_count(void);
extern bool hs_survival_get_enable_scenario_hazards(void);
extern bool hs_survival_get_enable_weapon_drops(void);
extern bool hs_survival_get_enable_ammo_crates(void);
extern bool hs_survival_get_generator_defend_all(void);
extern bool hs_survival_get_generator_random_spawn(void);
extern long hs_survival_get_respawn_time_seconds(e_multiplayer_team team);
extern bool hs_survival_get_team_respawns_on_wave(e_campaign_team campaign_team);
extern bool survival_current_wave_is_bonus(void);
extern bool survival_current_wave_is_initial(void);
extern bool survival_current_wave_is_boss(void);
extern bool survival_current_wave_is_last_in_set(void);
extern void survival_mode_update_skulls(void);
extern void survival_accumulator_reset(s_survival_accumulator_statistics * statistics);
extern void survival_accumulator_submit_deathless_incidents(long incident_name, long deathless_incident_name, s_survival_accumulator_statistics const & statistics);
extern void submit_wave_incidents(void);
extern void survival_mode_begin_new_set(void);
extern void survival_mode_end_set(void);
extern void survival_mode_begin_new_wave(void);
extern void survival_mode_end_wave(void);
extern void survival_mode_award_hero_medal(void);
extern void survival_mode_respawn_dead_players(void);
extern void survival_mode_send_event(s_game_engine_event_data * event_data);
extern void survival_mode_incident_new(long incident_name);
extern void survival_mode_debug_render(void);
extern bool survival_mode_disables_respawning(e_campaign_team campaign_team);
extern bool survival_mode_has_infinite_lives(e_campaign_team campaign_team);
extern bool survival_mode_has_lives(e_campaign_team campaign_team);
extern long survival_mode_get_lives(e_campaign_team campaign_team);
extern void survival_mode_increment_lives(e_campaign_team campaign_team, long life_count);
extern void survival_mode_decrement_lives(e_campaign_team campaign_team, long life_count);
extern void survival_mode_set_lives(e_campaign_team campaign_team, long life_count);
extern short survival_mode_get_set_index(void);
extern short survival_mode_get_round_index(void);
extern short survival_mode_get_wave_index(void);
extern float survival_mode_get_set_multiplier(void);
extern void survival_mode_set_set_multiplier(float multiplier);
extern float survival_mode_get_bonus_multiplier(void);
extern void survival_mode_set_bonus_multiplier(float multiplier);
extern short survival_mode_get_waves_per_round(void);
extern bool survival_mode_get_bonus_round_active(void);
extern short survival_mode_get_rounds_per_set(void);
extern long survival_mode_get_wave_squad_type(void);
extern bool survival_mode_current_wave_uses_dropship(void);
extern short survival_mode_get_current_wave_time_limit(void);
extern void survival_mode_increment_human_score(long player_index);
extern void survival_mode_increment_elite_score(long player_index);
extern long survival_mode_find_wave_template_definition_by_name(long name);
extern s_survival_mode_wave_template_definition const * survival_mode_get_wave_template_definition(long wave_template_index);
extern long survival_mode_get_wave_template_definition_name(long wave_template_index);
extern bool survival_mode_in_range(short minimum_round, short maximum_round, short minimum_set, short maximum_set);
extern long survival_mode_player_count_by_team(e_campaign_team campaign_team);
extern long survival_players_by_team(e_campaign_team campaign_team);
extern long survival_mode_get_enemy_player_kills(long player_index);
extern c_ai_traits const * survival_mode_get_ai_traits(void);
extern void survival_mode_set_spartan_license_plate(long primary_count, long secondary_count, long title_text, long primary_text, long secondary_text);
extern void survival_mode_set_elite_license_plate(long primary_count, long secondary_count, long title_text, long primary_text, long secondary_text);
extern c_flags<e_game_skulls, unsigned long, k_game_skulls_count> survival_mode_get_highest_skull_combo(void);
extern long survival_mode_get_waves_completed(void);
extern long survival_mode_get_full_rounds_completed(void);
extern long survival_mode_get_sets_completed(void);
extern s_survival_globals * get_survival_globals(void);

/* ---------- globals */

extern bool g_debug_survival_mode;
extern bool g_survival_performance_mode;

/* ---------- public code */

#endif // __GAME_ENGINE_SURVIVAL_H__

