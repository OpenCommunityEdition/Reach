#pragma once
#ifndef __GAME_ENGINE_TRAITS_STRUCTURES_H__
#define __GAME_ENGINE_TRAITS_STRUCTURES_H__

/* ---------- headers */

#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_constants.h"
#include "omaha\game\game_engine_list.h"
#include "omaha\game\game_engine_loadout_traits.h"
#include "omaha\game\game_engine_option.h"
#include "omaha\game\game_engine_player_traits_structures.h"
#include "omaha\game\megalogamengine\string_table.h"
#include "omaha\game\player_appearance.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\saved_games\content\content_item_metadata.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

bool const k_default_game_engine_teams_enabled = false;
bool const k_default_game_engine_round_reset_players = false;
bool const k_default_game_engine_round_reset_map = true;
bool const k_default_game_engine_perfection_enabled = false;
unsigned char const k_minimum_game_engine_round_time_limit_minutes = 0;
unsigned char const k_default_game_engine_round_time_limit_minutes = 8;
unsigned char const k_maximum_game_engine_round_time_limit_minutes = 60;
long const k_game_engine_round_time_limit_minutes_bit_count = 8;
unsigned char const k_minimum_game_engine_round_limit = 0;
unsigned char const k_default_game_engine_round_limit = 1;
unsigned char const k_maximum_game_engine_round_limit = 31;
long const k_game_engine_round_limit_bit_count = 5;
unsigned char const k_minimum_game_engine_early_victory_win_count = 0;
unsigned char const k_default_game_engine_early_victory_win_count = 2;
unsigned char const k_maximum_game_engine_early_victory_win_count = 5;
long const k_game_engine_early_victory_win_count_bit_count = 4;

bool const k_default_game_engine_respawn_time_inherited = false;
bool const k_default_game_engine_respawn_with_teammate = false;
bool const k_default_game_engine_respawn_at_location = false;
bool const k_default_game_engine_respawn_on_kills = false;
unsigned char const k_minimum_game_engine_lives_per_round = 0;
unsigned char const k_default_game_engine_lives_per_round = 0;
unsigned char const k_maximum_game_engine_lives_per_round = 50;
long const k_game_engine_lives_per_round_bit_count = 6;
unsigned char const k_minimum_game_engine_team_lives_per_round = 0;
unsigned char const k_default_game_engine_team_lives_per_round = 0;
unsigned char const k_maximum_game_engine_team_lives_per_round = 100;
long const k_game_engine_team_lives_per_round_bit_count = 7;
unsigned char const k_minimum_game_engine_respawn_time_seconds = 0;
unsigned char const k_default_game_engine_respawn_time_seconds = 5;
unsigned char const k_maximum_game_engine_respawn_time_seconds = 255;
unsigned char const k_game_engine_respawn_only_on_wave_complete = 255;
long const k_game_engine_respawn_time_seconds_bit_count = 8;
unsigned char const k_minimum_game_engine_suicide_penalty_seconds = 0;
unsigned char const k_default_game_engine_suicide_penalty_seconds = 5;
unsigned char const k_maximum_game_engine_suicide_penalty_seconds = 240;
long const k_game_engine_suicide_penalty_seconds_bit_count = 8;
unsigned char const k_minimum_game_engine_betrayal_penalty_seconds = 0;
unsigned char const k_default_game_engine_betrayal_penalty_seconds = 5;
unsigned char const k_maximum_game_engine_betrayal_penalty_seconds = 240;
long const k_game_engine_betrayal_penalty_seconds_bit_count = 8;
unsigned char const k_minimum_game_engine_respawn_growth_seconds = 0;
unsigned char const k_default_game_engine_respawn_growth_seconds = 0;
unsigned char const k_maximum_game_engine_respawn_growth_seconds = 15;
long const k_game_engine_respawn_growth_seconds_bit_count = 4;
unsigned char const k_minimum_game_engine_initial_loadout_selection_time_seconds = 0;
unsigned char const k_default_game_engine_initial_loadout_selection_time_seconds = 10;
unsigned char const k_maximum_game_engine_initial_loadout_selection_time_seconds = 15;
long const k_game_engine_initial_loadout_selection_time_seconds_bit_count = 4;
unsigned char const k_minimum_game_engine_respawn_player_traits_duration_seconds = 0;
unsigned char const k_default_game_engine_respawn_player_traits_duration_seconds = 5;
unsigned char const k_maximum_game_engine_respawn_player_traits_duration_seconds = 60;
long const k_game_engine_respawn_player_traits_duration_seconds_bit_count = 6;

bool const k_default_game_engine_friendly_fire_enabled = true;
bool const k_default_game_engine_betrayal_booting_enabled = true;
bool const k_default_game_engine_enemy_voice_enabled = true;
bool const k_default_game_engine_open_channel_voice_enabled = false;
bool const k_default_game_engine_dead_player_voice_enabled = false;

bool const k_default_game_engine_grenades_on_map = true;
bool const k_default_game_engine_shortcuts_on_map = true;
bool const k_default_game_engine_equipment_on_map = true;
bool const k_default_game_engine_powerups_on_map = true;
bool const k_default_game_engine_turrets_on_map = true;
bool const k_default_game_engine_indestructible_vehicles = false;
short const k_default_game_engine_weapon_set = -2;
long const k_game_engine_weapon_set_bit_count = 8;
short const k_default_game_engine_vehicle_set = -2;
long const k_game_engine_vehicle_set_bit_count = 8;
unsigned char const k_default_red_powerup_duration_seconds = 5;
unsigned char const k_default_blue_powerup_duration_seconds = 30;
unsigned char const k_default_yellow_powerup_duration_seconds = 30;
unsigned char const k_permanent_powerup_duration_seconds = 0;
unsigned char const k_minimum_powerup_duration_seconds = 0;
unsigned char const k_maximum_powerup_duration_seconds = 120;
long const k_powerup_duration_seconds_bit_count = 7;

long const k_team_changing_setting_bit_count = 2;
long const k_team_scoring_method_bit_count = 3;
long const k_team_color_override_bit_count = 32;
long const k_team_fireteam_count_bit_count = 5;

enum
{
    k_maximum_game_engine_teams = 8,
};

enum e_team_changing_type
{
    _team_changing_none = 0,
    _team_changing_enabled = 1,
    _team_changing_balancing_only = 2,
    k_number_of_team_changing_type_settings = 3,
    k_default_team_changing_setting = _team_changing_enabled
};

enum e_team_scoring_method
{
    _team_scoring_method_first = 0,
    _team_scoring_method_sum = _team_scoring_method_first,
    _team_scoring_method_minimum,
    _team_scoring_method_maximum,
    _team_scoring_method_custom,
    k_number_of_team_scoring_methods,
    _team_scoring_method_last = k_number_of_team_scoring_methods - 1,
    _team_scoring_method_default = _team_scoring_method_sum
};

enum e_base_variant_flags
{
    _built_in_variant_bit = 0,
    k_number_of_base_variant_flags
};

enum e_game_engine_miscellaneous_option_flags
{
    _teams_enabled_bit = 0,
    _round_reset_players_bit,
    _round_reset_map_bit,
    _perfection_enabled_bit,
    k_number_of_game_engine_miscellaneous_option_flags
};

enum e_map_override_option_flags
{
    _grenades_on_map_bit = 0,
    _shortcuts_on_map_bit,
    _equipment_on_map_bit,
    _powerups_on_map_bit,
    _turrets_on_map_bit,
    _indestructible_vehicles_bit,
    k_number_of_map_override_option_flags
};

enum e_game_engine_team_options_team_flags
{
    _game_engine_team_options_team_enabled_bit = 0,
    _game_engine_team_options_team_override_color_bit,
    _game_engine_team_options_team_override_ui_text_tint_color_bit,
    _game_engine_team_options_team_override_ui_bitmap_tint_color_bit,
    k_number_of_game_engine_team_options_team_flags
};

enum e_game_engine_team_options_model_override_type
{
    _game_engine_team_options_model_override_none = 0,
    _game_engine_team_options_model_override_force_spartan,
    _game_engine_team_options_model_override_force_elite,
    _game_engine_team_options_model_override_set_by_team,
    _game_engine_team_options_model_override_set_by_designator,
    k_number_of_game_engine_team_options_model_override_types
};

enum e_game_engine_team_options_designator_switch_type
{
    _game_engine_team_options_designator_switch_none = 0,
    _game_engine_team_options_designator_switch_random,
    _game_engine_team_options_designator_switch_rotate,
    k_number_of_game_engine_team_options_designator_switch_types
};

/* ---------- definitions */

class c_bitstream;
enum e_language;
enum e_multiplayer_team;
template<long k_maximum_count>
class c_static_wchar_string;

struct s_game_engine_map_override_options_definition;
struct s_game_engine_respawn_options_definition;
struct s_game_engine_social_options_definition;
struct s_game_engine_team_options_definition;
struct s_game_engine_team_options_team_definition;

struct s_map_override_option_string_resolver
{
    static void to_string(e_map_override_option_flags value, c_static_string<64> * buffer);
};

struct s_game_engine_sudden_death_time_limit_metadata
{
    typedef short t_storage_type;
    typedef short t_return_type;

    enum
    {
        k_minimum_value = -1,
        k_maximum_value = 120,
        k_default_value = 0
    };

    static char const * get_name(void)
    {
        return "sudden-death-time-limit";
    }
};

struct s_game_engine_grace_period_metadata
{
    typedef short t_storage_type;
    typedef short t_return_type;

    enum
    {
        k_minimum_value = 0,
        k_maximum_value = 30,
        k_default_value = 0
    };

    static char const * get_name(void)
    {
        return "grace-period";
    }
};

struct s_game_engine_miscellaneous_options_definition
{
    c_flags_no_init<e_game_engine_miscellaneous_option_flags, unsigned char, k_number_of_game_engine_miscellaneous_option_flags, s_default_enum_string_resolver> flags; // 0x0
    unsigned char early_victory_win_count; // 0x1
    unsigned char round_time_limit_minutes; // 0x2
    unsigned char round_limit; // 0x3
    c_game_engine_option<s_game_engine_sudden_death_time_limit_metadata> sudden_death_time_limit; // 0x4
    c_game_engine_option<s_game_engine_grace_period_metadata> grace_period_time_limit; // 0x6
};

class c_game_engine_miscellaneous_options :
    private s_game_engine_miscellaneous_options_definition
{
public:
    enum e_round_reset
    {
        _reset_nothing = 0,
        _reset_players_only,
        _reset_everything,
        k_number_of_round_reset_options
    };

    void initialize(void);
    void set(c_game_engine_miscellaneous_options const * options);
    void set(s_game_engine_miscellaneous_options_definition const * definition);

    bool get_teams_enabled(void) const
    {
        return flags.test(_teams_enabled_bit);
    }

    void set_teams_enabled(bool enabled);

    bool get_perfection_enabled(void) const
    {
        return flags.test(_perfection_enabled_bit);
    }

    void set_perfection_enabled(bool enabled);
    bool get_round_reset_players(void) const;
    void set_round_reset_players(bool enable);
    bool get_round_reset_map(void) const;
    void set_round_reset_map(bool enable);
    e_round_reset get_round_reset_setting(void) const;
    void set_round_reset_setting(e_round_reset setting);

    unsigned char get_round_time_limit_minutes(void) const
    {
        return round_time_limit_minutes;
    }

    long get_round_time_limit_seconds(void) const
    {
        return get_round_time_limit_minutes() * 60;
    }

    void set_round_time_limit_minutes(unsigned char value);

    unsigned char get_round_limit(void) const
    {
        return round_limit;
    }

    void set_round_limit(unsigned char value);

    unsigned char get_early_victory_win_count(void) const
    {
        return early_victory_win_count;
    }

    void set_early_victory_win_count(unsigned char value);

    c_game_engine_option<s_game_engine_sudden_death_time_limit_metadata> const * get_sudden_death_time_limit_option(void) const
    {
        return &sudden_death_time_limit;
    }

    void set_sudden_death_time_limit(long value)
    {
        sudden_death_time_limit.set_value(static_cast<short>(value));
    }

    c_game_engine_option<s_game_engine_grace_period_metadata> const * get_grace_period_time_limit_option(void) const
    {
        return &grace_period_time_limit;
    }

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
};

class c_game_engine_respawn_options
{
public:
    enum e_game_engine_respawn_option_flags
    {
        _inherit_respawn_time_bit = 0,
        _respawn_with_teammate_bit,
        _respawn_at_location_bit,
        _respawn_on_kills_bit,
        k_number_of_game_engine_respawn_option_flags
    };

    void initialize(void);
    void set(c_game_engine_respawn_options const * options);
    void set(s_game_engine_respawn_options_definition const * definition);

    bool get_inherit_respawn_time_enabled(void) const
    {
        return m_flags.test(_inherit_respawn_time_bit);
    }

    void set_inherit_respawn_time_enabled(bool value);
    bool get_respawn_with_teammate_enabled(void) const;
    void set_respawn_with_teammate_enabled(bool value);
    bool get_respawn_at_location_enabled(void) const;
    void set_respawn_at_location_enabled(bool value);
    bool get_respawn_on_kills_enabled(void) const;
    void set_respawn_on_kills_enabled(bool value);

    unsigned char get_lives_per_round(void) const
    {
        return m_lives_per_round;
    }

    void set_lives_per_round(unsigned char value);

    unsigned char get_team_lives_per_round(void) const
    {
        return m_team_lives_per_round;
    }

    void set_team_lives_per_round(unsigned char value);

    unsigned char get_respawn_time_seconds_setting(void) const
    {
        return m_respawn_time_seconds;
    }

    bool get_respawn_only_on_wave_complete(void) const
    {
        return get_respawn_time_seconds_setting() == k_game_engine_respawn_only_on_wave_complete;
    }

    unsigned char get_respawn_time_seconds(void) const
    {
        return get_respawn_only_on_wave_complete() ? 0 : m_respawn_time_seconds;
    }

    void set_respawn_time_seconds(unsigned char value);

    unsigned char get_suicide_penalty_seconds(void) const
    {
        return m_suicide_penalty_seconds;
    }

    void set_suicide_penalty_seconds(unsigned char value);

    unsigned char get_betrayal_penalty_seconds(void) const
    {
        return m_betrayal_penalty_seconds;
    }

    void set_betrayal_penalty_seconds(unsigned char value);

    unsigned char get_respawn_growth_seconds(void) const
    {
        return m_respawn_growth_seconds;
    }

    void set_respawn_growth_seconds(unsigned char value);

    unsigned char get_initial_loadout_selection_time_seconds(void) const
    {
        return m_initial_loadout_selection_time_seconds;
    }

    void set_initial_loadout_selection_time_seconds(unsigned char value);

    unsigned char get_respawn_player_traits_duration_seconds(void) const
    {
        return m_respawn_player_traits_duration_seconds;
    }

    void set_respawn_player_traits_duration_seconds(unsigned char value);
    c_player_traits const * get_respawn_player_traits(void) const;

    c_player_traits * get_respawn_player_traits_writeable(void)
    {
        return &m_respawn_player_traits;
    }

    void set_respawn_player_traits(c_player_traits const * traits);
    void set_respawn_player_traits(s_game_engine_player_traits const * traits);
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

private:
    c_flags_no_init<e_game_engine_respawn_option_flags, unsigned char, k_number_of_game_engine_respawn_option_flags, s_default_enum_string_resolver> m_flags; // 0x0
    unsigned char m_lives_per_round; // 0x1
    unsigned char m_team_lives_per_round; // 0x2
    unsigned char m_respawn_time_seconds; // 0x3
    unsigned char m_suicide_penalty_seconds; // 0x4
    unsigned char m_betrayal_penalty_seconds; // 0x5
    unsigned char m_respawn_growth_seconds; // 0x6
    unsigned char m_initial_loadout_selection_time_seconds; // 0x7
    unsigned char m_respawn_player_traits_duration_seconds; // 0x8
    c_player_traits m_respawn_player_traits; // 0xC
};

class c_game_engine_social_options
{
public:
    enum e_game_engine_social_options_flags
    {
        _game_engine_social_options_friendly_fire_enabled_bit = 0,
        _game_engine_social_options_betrayal_booting_enabled_bit,
        _game_engine_social_options_enemy_voice_enabled_bit,
        _game_engine_social_options_open_channel_voice_enabled_bit,
        _game_engine_social_options_dead_player_voice_enabled_bit,
        k_game_engine_social_options_flag_count
    };

    void initialize(void);
    void set(c_game_engine_social_options const * options);
    void set(s_game_engine_social_options_definition const * definition);

    bool get_observers_enabled(void) const
    {
        return false;
    }

    void set_observers_enabled(bool enabled);

    e_team_changing_type get_team_changing_setting(void) const
    {
        return m_team_change_setting;
    }

    void set_team_changing_setting(e_team_changing_type setting);

    bool get_friendly_fire_enabled(void) const
    {
        return m_flags.test(_game_engine_social_options_friendly_fire_enabled_bit);
    }

    void set_friendly_fire_enabled(bool enabled);

    bool get_betrayal_booting_enabled(void) const
    {
        return m_flags.test(_game_engine_social_options_betrayal_booting_enabled_bit);
    }

    void set_betrayal_booting_enabled(bool enabled);
    bool get_enemy_voice_enabled(void) const;
    void set_enemy_voice_enabled(bool enabled);
    bool get_open_channel_voice_enabled(void) const;
    void set_open_channel_voice_enabled(bool enabled);
    bool get_dead_player_voice_enabled(void) const;
    void set_dead_player_voice_enabled(bool enabled);

private:
    c_flags_no_init<e_game_engine_social_options_flags, short, k_game_engine_social_options_flag_count, s_default_enum_string_resolver> m_flags; // 0x0
    c_enum<e_team_changing_type, short, _team_changing_none, k_number_of_team_changing_type_settings, s_default_enum_string_resolver> m_team_change_setting; // 0x2
};

class c_game_engine_map_override_options
{
public:
    void initialize(void);
    void set(c_game_engine_map_override_options const * options);
    void set(s_game_engine_map_override_options_definition const * definition);

    bool get_grenades_on_map_enabled(void) const
    {
        return m_flags.test(_grenades_on_map_bit);
    }

    void set_grenades_on_map_enabled(bool enabled)
    {
        m_flags.set(_grenades_on_map_bit, enabled);
    }

    bool get_shortcuts_on_map_enabled(void) const
    {
        return m_flags.test(_shortcuts_on_map_bit);
    }

    void set_shortcuts_on_map_enabled(bool enabled)
    {
        m_flags.set(_shortcuts_on_map_bit, enabled);
    }

    bool get_equipment_on_map_enabled(void) const
    {
        return m_flags.test(_equipment_on_map_bit);
    }

    void set_equipment_on_map_enabled(bool enabled)
    {
        m_flags.set(_equipment_on_map_bit, enabled);
    }

    bool get_powerups_on_map_enabled(void) const
    {
        return m_flags.test(_powerups_on_map_bit);
    }

    void set_powerups_on_map_enabled(bool enabled)
    {
        m_flags.set(_powerups_on_map_bit, enabled);
    }

    bool get_turrets_on_map_enabled(void) const
    {
        return m_flags.test(_turrets_on_map_bit);
    }

    void set_turrets_on_map_enabled(bool enabled)
    {
        m_flags.set(_turrets_on_map_bit, enabled);
    }

    bool get_indestructible_vehicles_enabled(void) const
    {
        return m_flags.test(_indestructible_vehicles_bit);
    }

    void set_indestructible_vehicles_enabled(bool enabled)
    {
        m_flags.set(_indestructible_vehicles_bit, enabled);
    }

    c_player_traits const * get_base_player_traits(void) const
    {
        return &m_base_player_traits;
    }

    c_player_traits * get_base_player_traits_writeable(void);
    void set_base_player_traits(c_player_traits const * traits);
    void set_base_player_traits(s_game_engine_player_traits const * traits);

    short get_weapon_set_absolute_index(void) const
    {
        return m_weapon_set_absolute_index;
    }

    void set_weapon_set_absolute_index(short absolute_index);
    long get_weapon_set(void) const;
    void set_weapon_set(long weapon_set);

    short get_vehicle_set_absolute_index(void) const
    {
        return m_vehicle_set_absolute_index;
    }

    void set_vehicle_set_absolute_index(short absolute_index);
    long get_vehicle_set(void) const;
    void set_vehicle_set(long vehicle_set);
    c_player_traits const * get_red_powerup_traits(void) const;
    c_player_traits * get_red_powerup_traits_writeable(void);
    void set_red_powerup_traits(c_player_traits const * traits);
    void set_red_powerup_traits(s_game_engine_player_traits const * traits);
    c_player_traits const * get_blue_powerup_traits(void) const;
    c_player_traits * get_blue_powerup_traits_writeable(void);
    void set_blue_powerup_traits(c_player_traits const * traits);
    void set_blue_powerup_traits(s_game_engine_player_traits const * traits);
    c_player_traits const * get_yellow_powerup_traits(void) const;
    c_player_traits * get_yellow_powerup_traits_writeable(void);
    void set_yellow_powerup_traits(c_player_traits const * traits);
    void set_yellow_powerup_traits(s_game_engine_player_traits const * traits);
    unsigned char get_red_powerup_duration_seconds(void) const;
    void set_red_powerup_duration_seconds(unsigned char seconds);
    unsigned char get_blue_powerup_duration_seconds(void) const;
    void set_blue_powerup_duration_seconds(unsigned char seconds);
    unsigned char get_yellow_powerup_duration_seconds(void) const;
    void set_yellow_powerup_duration_seconds(unsigned char seconds);
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

private:
    c_flags_no_init<e_map_override_option_flags, unsigned char, k_number_of_map_override_option_flags, s_map_override_option_string_resolver> m_flags; // 0x0
    c_player_traits m_base_player_traits; // 0x4
    short m_weapon_set_absolute_index; // 0x30
    short m_vehicle_set_absolute_index; // 0x32
    c_player_traits m_red_powerup_traits; // 0x34
    c_player_traits m_blue_powerup_traits; // 0x60
    c_player_traits m_yellow_powerup_traits; // 0x8C
    unsigned char m_red_powerup_duration_seconds; // 0xB8
    unsigned char m_blue_powerup_duration_seconds; // 0xB9
    unsigned char m_yellow_powerup_duration_seconds; // 0xBA
    unsigned char m_pad; // 0xBB
};

class c_game_engine_team_options_team
{
public:
    void initialize(long team_index);
    void set(c_game_engine_team_options_team const * options);
    void set(s_game_engine_team_options_team_definition const * definition);
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

    c_flags_no_init<e_game_engine_team_options_team_flags, unsigned char, k_number_of_game_engine_team_options_team_flags, s_default_enum_string_resolver> m_flags; // 0x0
    c_string_table<1, 32> m_name; // 0x4
    c_enum<e_multiplayer_team_designator, char, _multiplayer_team_designator_none, k_multiplayer_team_designator_count, s_multiplayer_team_designator_string_resolver> m_initial_designator; // 0x44
    c_enum_no_init<e_player_model_choice, char, _player_model_choice_spartan, k_player_model_choice_count, s_default_enum_string_resolver> m_model_override; // 0x45
    unsigned long m_color_override; // 0x48
    unsigned long m_ui_text_tint_color_override; // 0x4C
    unsigned long m_ui_bitmap_tint_color_override; // 0x50
    short m_fireteam_count; // 0x54
};

class c_game_engine_team_options
{
public:
    void initialize(void);
    void set(c_game_engine_team_options const * options);
    void set(s_game_engine_team_options_definition const * definition);
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

    c_enum<e_game_engine_team_options_model_override_type, unsigned char, _game_engine_team_options_model_override_none, k_number_of_game_engine_team_options_model_override_types, s_default_enum_string_resolver> m_model_override; // 0x0
    c_enum<e_game_engine_team_options_designator_switch_type, unsigned char, _game_engine_team_options_designator_switch_none, k_number_of_game_engine_team_options_designator_switch_types, s_default_enum_string_resolver> m_designator_switch_type; // 0x1
    s_static_array<c_game_engine_team_options_team, k_maximum_game_engine_teams> m_teams; // 0x4
};

struct s_game_engine_base_variant_definition
{
    long name; // 0x0
    long description; // 0x4
    s_tag_block miscellaneous_options; // 0x8
    s_tag_block respawn_options; // 0x14
    s_tag_block social_options; // 0x20
    s_tag_block map_override_options; // 0x2C
    s_tag_block team_options; // 0x38
    s_tag_block loadout_traits; // 0x44
};

class c_game_engine_base_variant
{
protected:
    virtual long get_game_engine_name_string_id(void) const
    {
        return NONE;
    }

    virtual long get_game_engine_default_description_string_id(void) const
    {
        return NONE;
    }

public:
    virtual void initialize(void);
    virtual void validate(void);
    virtual void encode(c_bitstream * packet) const;
    virtual void decode(c_bitstream * packet);
    virtual bool lossy_compare(c_game_engine_base_variant * other);
    virtual bool can_add_to_recent_list(void) const;

    virtual bool fire_teams_enabled(void) const
    {
        return false;
    }

    virtual long get_score_to_win_round(void) const;
    virtual void set_score_to_win_round(long score_to_win_round);

    virtual bool get_rules_are_symmetric(void) const
    {
        return true;
    }

    virtual bool can_be_cast_to(e_game_engine_type type, void const ** pointer) const;
    virtual void custom_team_score_stats(e_multiplayer_team team_index, long old_score, long new_score) const;

    virtual c_game_engine_respawn_options const * get_team_respawn_options(e_multiplayer_team team_index) const
    {
        return &m_respawn_options;
    }

    virtual long game_statistics_count(void) const
    {
        return 0;
    }

    // the bodies of the next five statistic functions are in game_engine_traits.h
    virtual long get_game_statistic_name_string_offset(e_language language, long statistic_index) const;
    virtual utf8 const * get_game_statistic_name_string(e_language language, long statistic_index) const;
    virtual void format_game_statistic_value_for_display(long statistic_index, long value, c_static_wchar_string<1024> * buffer) const;
    virtual long compare_players_by_statistic(long statistic_index, long player0_index, long player1_index) const;
    virtual long compare_teams_by_statistic(long statistic_index, long team0_index, long team1_index) const;
    virtual char get_betrayal_points(void) const;
    virtual bool scoreboard_should_show_player_rating(void) const;

    void get_game_engine_name(c_static_wchar_string<1024> * buffer) const;
    void get_game_engine_description(c_static_wchar_string<1024> * buffer) const;
    void set(c_game_engine_base_variant const * variant);
    void set(s_game_engine_base_variant_definition const * definition, e_game_engine_type game_engine_index);

    s_content_item_metadata const * get_metadata(void) const
    {
        return &m_metadata;
    }

    s_content_item_metadata * get_metadata(void)
    {
        return &m_metadata;
    }

    void set_metadata(s_content_item_metadata const * metadata);

    wchar_t const * get_name(void) const
    {
        return m_metadata.display.name;
    }

    void set_name(wchar_t const * name);

    wchar_t const * get_description(void) const
    {
        return m_metadata.display.description;
    }

    void set_description(wchar_t const * description);
    bool get_built_in(void) const;
    void set_built_in(bool built_in);

    c_game_engine_miscellaneous_options const * get_miscellaneous_options(void) const
    {
        return &m_miscellaneous_options;
    }

    c_game_engine_miscellaneous_options * get_miscellaneous_options_writeable(void)
    {
        return &m_miscellaneous_options;
    }

    c_game_engine_respawn_options const * get_respawn_options(void) const
    {
        return &m_respawn_options;
    }

    c_game_engine_respawn_options * get_respawn_options_writeable(void)
    {
        return &m_respawn_options;
    }

    c_game_engine_social_options const * get_social_options(void) const
    {
        return &m_social_options;
    }

    c_game_engine_social_options * get_social_options_writeable(void)
    {
        return &m_social_options;
    }

    c_game_engine_map_override_options const * get_map_override_options(void) const
    {
        return &m_map_override_options;
    }

    c_game_engine_map_override_options * get_map_override_options_writeable(void);

    c_game_engine_team_options const * get_team_options(void) const
    {
        return &m_team_options;
    }

    c_game_engine_loadout_traits const * get_loadout_traits(void) const
    {
        return &m_loadout_traits;
    }

    c_game_engine_loadout_traits * get_loadout_traits_writeable(void)
    {
        return &m_loadout_traits;
    }

    e_team_scoring_method get_team_scoring_method(void) const
    {
        return m_team_scoring_method;
    }

    void set_team_scoring_method(e_team_scoring_method method);

protected:
    s_content_item_metadata m_metadata; // 0x4
    c_game_engine_miscellaneous_options m_miscellaneous_options; // 0x2B4
    c_game_engine_respawn_options m_respawn_options; // 0x2BC
    c_game_engine_social_options m_social_options; // 0x2F4
    c_game_engine_map_override_options m_map_override_options; // 0x2F8
    c_game_engine_team_options m_team_options; // 0x3B4
    c_game_engine_loadout_traits m_loadout_traits; // 0x678
    c_flags<e_base_variant_flags, unsigned short, k_number_of_base_variant_flags, s_default_enum_string_resolver> m_base_flags; // 0x72E
    c_enum<e_team_scoring_method, short, _team_scoring_method_first, k_number_of_team_scoring_methods, s_default_enum_string_resolver> m_team_scoring_method; // 0x730
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_ENGINE_TRAITS_STRUCTURES_H__
