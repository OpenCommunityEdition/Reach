#pragma once
#ifndef __PLAYERS_H__
#define __PLAYERS_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\game\game_allegiance.h"
#include "omaha\game\game_engine_loadout_traits.h"
#include "omaha\game\game_engine_timer.h"
#include "omaha\game\player_configuration.h"
#include "omaha\input\controllers.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\objects\damage_reporting.h"

/* ---------- constants */

enum
{
    k_maximum_machines = 16,
    k_network_maximum_machines_per_session = 16,
    k_network_maximum_players_per_session = 16,
    k_maximum_player_fireteams = 17,
};

enum e_output_user_index
{
    k_output_user_none = -1,
    _output_user_0 = 0,
    k_number_of_output_users = 4
};

enum e_player_flags
{
    _player_active_in_game_bit = 0,
    _player_left_game_bit = 1,
    _player_blocking_teleporter_bit = 2,
    _player_flag_3 = 3,
    _player_initial_spawn_bit = 3,
    _player_vehicle_entrance_ban_bit = 10,
    _player_sitting_out_bit = 12,
    _player_flag_14 = 14,
    _player_flag_15 = 15,
    _player_close_call_pending_bit = 17,
    _player_revenge_kill_submitted_bit = 18,
    k_player_flag_count = 20
};

e_none_sentinel const k_player_index_none = NONE;

#ifndef __E_PLAYER_CHARACTER_TYPE_DEFINED__
#define __E_PLAYER_CHARACTER_TYPE_DEFINED__
enum e_player_character_type
{
    _player_character_type_spartan = 0,
    _player_character_type_elite,
    _player_character_type_monitor,
    k_player_character_type_count
};
#endif

enum e_player_respawn_failure
{
    _player_respawn_failure_none = 0,
    _player_respawn_failure_waiting_on_respawn_timer,
    _player_respawn_failure_unsafe_area,
    _player_respawn_failure_recently_damaged,
    _player_respawn_failure_nearby_enemies,
    _player_respawn_failure_near_projectiles,
    k_multiplayer_respawn_failure_count,
    _player_respawn_failure_in_editor = 6,
    k_player_respawn_failure_count = 15
};

enum
{
    k_shot_entries_per_player = 8
};

/* ---------- definitions */

class c_controller_input_message;

class c_player_loadout_menu
{
public:
    static bool is_showing_loadout_menu(e_controller_index controller_index);
    static bool show_loadout_menu(e_controller_index controller_index);
    static void hide_loadout_menu(e_controller_index controller_index);
    static bool handle_controller_input(c_controller_input_message const * message);
};

class c_player_traits;

struct game_player_options;
struct s_player_configuration;

struct s_player_identifier
{
    bool is_empty(void) const;
    bool is_equal(s_player_identifier const * other) const;

    unsigned char data[8];
};

struct s_machine_identifier
{
    unsigned char data[6];
};

struct s_player_map_editor_data
{
    bool player_locked_for_manipulation; // 0x0
    float distance_amount; // 0x4
    float roll_amount; // 0x8
    float yaw; // 0xC
    float pitch; // 0x10
};

struct s_player_shot_info
{
    short shot_id; // 0x0
    s_damage_reporting_info damage_reporting_info; // 0x2
    unsigned char pad_04[0x8 - 0x4];
    long game_time; // 0x8
};

struct s_last_controlled_unit_data
{
    bool valid;
    unsigned char pad_01[0x07];
    real_point3d position;
    vector3d forward;
};

struct player_datum
{
    union
    {
        struct
        {
            unsigned char pad_to_last_controlled_unit_data[0x30];
            s_last_controlled_unit_data last_controlled_unit_data;
        };
        struct
        {
    long m_identifier;
    c_flags_no_init<e_player_flags, unsigned long, k_player_flag_count> flags;
    s_player_identifier player_identifier;
    long left_game_time;
    s_machine_identifier machine_identifier;
    short machine_index;
    e_input_user_index machine_input_user_index;
    e_controller_index machine_controller_index;
    unsigned char pad_24[0x04];
    long unit_index;
    long dead_unit_index; // 0x2C
    union
    {
    unsigned char pad_30[0x98 - 0x30];
        struct
        {
            unsigned char pad_30_to_88[0x88 - 0x30];
            signed char grenade_suppression_timer; // 0x88
        };
    };
    vector3d soft_ceiling_normal; // 0x98
    c_game_engine_timer soft_kill_timer; // 0xA4
    unsigned char pad_A8[0xAC - 0xA8];
    c_game_team team;
    unsigned char pad_AE[0xB0 - 0xAE];
    s_player_configuration current_configuration; // 0xB0
    s_player_configuration configuration;
    unsigned char pad_280[0x284 - 0x280];
    long single_player_respawn_timer; // 0x284
    unsigned char pad_288[0x28C - 0x288];
    long m_unknown_28C;
    long respawn_penalty; // 0x290
    long telefrag_timer; // 0x294
    long respawn_timer_seconds; // 0x298
    long dead_timer; // 0x29C
    long m_unknown_2A0;
    long unsafe_respawn_timer; // 0x2A4
    bool m_unknown_2A8;
    unsigned char pad_2A9[0x2AC - 0x2A9];
    long grenade_recharge_timer; // 0x2AC
    long aim_assist_object_index; // 0x2B0
    unsigned char pad_2B4[0x3AC - 0x2B4];
    short recently_spawned_timer; // 0x3AC
    bool recently_spawned_timer_is_initial_spawn; // 0x3AE
    unsigned char pad_3AF[0x3B9 - 0x3AF];
    bool was_crouched; // 0x3B9
    bool is_crouched; // 0x3BA
    unsigned char pad_3BB[0x3BE - 0x3BB];
    short remaining_lives;
    long last_betrayer_player_index; // 0x3C0
    bool last_death_was_friendly_fire; // 0x3C4
    unsigned char pad_3C5[0x3C8 - 0x3C5];
    long powerup_pickup_time[3]; // 0x3C8, by e_multiplayer_powerup_flavor
    unsigned char pad_3D4[0x3D8 - 0x3D4];
    s_player_map_editor_data map_editor_data; // 0x3D8
#ifdef __WRAPPED_ARRAYS_H__
    c_opaque_data<c_player_traits, 0x40, 4> player_traits; // 0x3EC
#else
    unsigned char player_traits[0x40]; // 0x3EC, typed for units that include wrapped_arrays.h before this header
#endif
    s_player_shot_info shot_info[k_shot_entries_per_player]; // 0x42C
    unsigned char pad_48C[0x490 - 0x48C];
    long last_killed_by_player_index; // 0x490
    e_player_model_choice player_model_choice; // 0x494
    long account_balance; // 0x498
    long recent_credit_amount; // 0x49C
    unsigned long recent_credit_time; // 0x4A0
    long recent_debit_amount; // 0x4A4
    long recent_debit_time; // 0x4A8
    unsigned char pad_4AC[0x4C4 - 0x4AC];
    c_enum<e_loadout_palette_type, char, _loadout_palette_type_none, k_loadout_palette_type_count> loadout_palette_type; // 0x4C4
    unsigned char pad_4C5[0x4C8 - 0x4C5];
    long loadout_index; // 0x4C8
    c_enum<e_loadout_palette_type, char, _loadout_palette_type_none, k_loadout_palette_type_count> last_loadout_palette_type; // 0x4CC
    unsigned char pad_4CD[0x4D0 - 0x4CD];
    long last_loadout_index; // 0x4D0
    real_point3d desired_respawn_position;
    vector3d desired_respawn_facing;
    float objective_respawn_time_seconds; // 0x4EC
    c_enum<e_player_respawn_failure, unsigned char, 0, k_player_respawn_failure_count> respawn_safety_status; // 0x4F0
    unsigned char pad_4F1[0x4F4 - 0x4F1];
    long respawn_target_player_index;
    bool has_desired_respawn_transform;
    unsigned char pad_4F9[0x4FC - 0x4F9];
    long primary_respawn_object_index; // 0x4FC
    long assassination_partner_unit_index; // 0x500
    union
    {
        struct
        {
    bool is_assassination_victim; // 0x504
    unsigned char pad_505[0x574 - 0x505];
        };
        struct
        {
            unsigned char pad_504[0x570 - 0x504];
            long armor_lock_warmup_ticks; // 0x570
        };
    };
    long fireteam_index; // 0x574
        };
    };
};

class c_player_in_game_iterator
{
public:
    void begin(void);
    bool next(void);
    player_datum * get_datum(void);
    long get_index(void) const;
    short get_absolute_index(void) const;

private:
    c_data_iterator<player_datum> m_iterator;
};

class c_player_with_unit_iterator
{
public:
    void begin(void);
    bool next(void);
    player_datum * get_datum(void);
    long get_index(void) const;
    short get_absolute_index(void) const;

private:
    c_data_iterator<player_datum> m_iterator;
};

/* ---------- prototypes */

extern bool loadout_player_loadout_menu_is_available(long player_index);

extern bool player_get_female_voice(long player_index);
extern e_player_character_type player_get_character_type(long player_index);
extern bool player_character_type_is_spartan(e_player_character_type character_type);
extern bool player_character_type_is_elite(e_player_character_type character_type);
extern bool player_must_drop_weapon_if_evade_or_armor_lock_active(long player_index, long weapon_index);
extern bool player_is_elite(long player_index);
extern bool player_is_local(long player_index);
extern bool player_is_active_and_in_game(long player_index);
extern e_multiplayer_team player_get_multiplayer_team(long player_index);
extern void players_validate_configuration(void);
extern long player_index_from_unit_index(long unit_index);

extern long player_index_from_absolute_player_index(long absolute_player_index);
extern long player_try_and_get_player_index_from_absolute_player_index(long absolute_player_index);
extern void player_copy_object_appearance(long player_index, long object_index);
extern long player_get_unit_index_even_if_dead(long player_index);
extern bool player_identifier_is_valid(s_player_identifier const * player_identifier);
extern bool player_identifier_compare(s_player_identifier const * a, s_player_identifier const * b);
extern long players_find_by_player_xuid(unsigned __int64 * player_xuid);
extern bool game_engine_boot_player_safe(long booting_player_index, long booted_player_index);
extern void game_engine_player_activated(long player_index);
extern char const * player_identifier_get_string(s_player_identifier const * player_identifier);
extern long player_new(long absolute_player_index, game_player_options const * options, bool joined_in_progress);
extern void player_rejoined_game(long player_index, game_player_options const * options, bool joined_in_progress);
extern void player_left_game(long player_index);
extern void player_delete(long player_index);
extern void player_swap(long player1_index, long player2_index);
extern void player_set_configuration(long player_index, s_player_configuration const * configuration);
extern void players_get_machines(unsigned long * out_machine_valid_mask, s_machine_identifier * out_machine_identifiers);
extern s_machine_identifier const * players_get_machine_identifier(long machine_index);
extern bool players_get_local_machine(s_machine_identifier * out_machine_identifier);
extern void players_set_local_machine(s_machine_identifier const * machine_identifier);
extern void players_set_machines(unsigned long machine_valid_mask, s_machine_identifier const * machine_identifiers);
extern void players_initialize_for_saved_game(long game_state_proc_flags);
extern long players_get_active_and_in_game_count(bool include_joined_in_progress);
extern long get_player_action_control_context_identifier_bits(void);
extern long player_index_from_unit_index(long unit_index);
extern long player_try_and_get_player_index_from_absolute_player_index(long absolute_player_index);
extern void player_increment_control_context(long player_index);
extern void player_died(long player_index);
extern bool player_spawn(long player_index, real_point3d const * position, float const * facing);
extern bool player_is_local(long player_index);
extern void player_set_facing(long player_index, vector3d const * facing);
extern void player_set_unit_index(long player_index, long unit_index);
extern long player_get_fireteam_index(long player_index);
extern void player_set_fireteam_index(long player_index, long fireteam_index);
extern void player_set_primary_respawn_object_index(long player_index, long object_index);
extern bool player_force_enter_vehicle(long player_index, long vehicle_index);
extern long players_get_alive_count(void);
extern void player_find_player_character_unit_and_variant_info(long player_index, long * out_biped_definition_index, long * out_variant_index);
extern long dead_or_alive_unit_from_output_user(e_output_user_index output_user_index);

extern bool players_any_are_dead(void);
extern bool players_any_are_in_the_air(long * out_object_index);
extern bool players_any_are_near_death(long * out_object_index);
extern bool players_any_are_in_the_soft_kill_volume(void);

/* ---------- globals */

extern __declspec(thread) s_data_array * player_data;

#define player_get(player_index) DATUM_GET(player_data, player_datum, player_index)
#define player_try_and_get(player_index) static_cast<player_datum *>(datum_try_and_get(player_data, player_index))
#define player_try_and_get_absolute(player_absolute_index) datum_try_and_get_absolute(player_data, player_absolute_index)

extern bool g_player_can_buy_while_dead;
extern bool g_persistent_respawn_equipment;
extern float g_objective_dead_cam_respawning_respawn_time_on_player_seconds;

/* ---------- public code */

extern void game_engine_boot_player(long booted_player_index, long booting_player_index);

struct s_game_globals_player_information;
extern s_game_globals_player_information const * player_get_global_player_information(long player_index);

#endif // __PLAYERS_H__
