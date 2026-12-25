#ifndef __GAME_ENGINE_TRAITS_H__
#define __GAME_ENGINE_TRAITS_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cache\security_functions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\megalogamengine\string_table.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum e_game_engine_type
{
    _game_engine_type_none = 0,
    _game_engine_type_campaign = 1,
    _game_engine_type_forge = 2,
    _game_engine_type_megalo = 3,
    _game_engine_type_survival = 4,
    _game_engine_type_5 = 5,
    k_game_engine_type_count = 6
};

enum e_team_changing_type
{
    _team_changing_none = 0,
    _team_changing_enabled = 1,
    _team_changing_balancing_only = 2,
    k_number_of_team_changing_type_settings = 3
};

enum e_team_scoring_method
{
    _team_scoring_method_default = 0,
};

enum e_multiplayer_team_designator
{
    _multiplayer_team_designator_none = -1,
    k_multiplayer_team_designator_count = 9
};

enum e_game_engine_respawn_options_definition_flags
{
    _game_engine_respawn_options_inherit_respawn_time_bit = 0,
    _game_engine_respawn_options_respawn_with_teammate_bit = 1,
    _game_engine_respawn_options_respawn_at_location_bit = 2,
    _game_engine_respawn_options_respawn_on_kills_bit = 3,
};

enum e_game_engine_social_options_definition_flags
{
    _game_engine_social_options_definition_team_changing_enabled_bit = 1,
    _game_engine_social_options_definition_team_changing_balancing_only_bit = 2,
    _game_engine_social_options_definition_friendly_fire_enabled_bit = 3,
    _game_engine_social_options_definition_betrayal_booting_enabled_bit = 4,
    _game_engine_social_options_definition_enemy_voice_enabled_bit = 5,
    _game_engine_social_options_definition_open_channel_voice_enabled_bit = 6,
    _game_engine_social_options_definition_dead_player_voice_enabled_bit = 7,
};

enum e_game_engine_team_options_team_flags
{
    _game_engine_team_options_team_override_name_bit = 0,
};

/* ---------- definitions */

struct s_multiplayer_team_designator_string_resolver;

template<long k_maximum_count>
class c_static_wchar_string
{
public:
    c_static_wchar_string(void);
    void clear(void);
    wchar_t const * get_string(void) const;
    operator wchar_t const *(void) const;

private:
    wchar_t m_string[k_maximum_count];
};

struct s_content_item_metadata
{
    unsigned char m_data[0x2b0];
};

struct s_game_engine_player_traits;

class c_player_traits
{
public:
    void set(s_game_engine_player_traits const * traits, bool force);

private:
    unsigned char m_data[0x2c];
};

struct s_game_engine_miscellaneous_options_definition
{
    unsigned char m_data[0x08];
};

class c_game_engine_miscellaneous_options
{
public:
    void initialize(void);
    void set(s_game_engine_miscellaneous_options_definition const * definition);

private:
    unsigned char m_data[0x08];
};

struct s_game_engine_respawn_options_definition
{
    unsigned short flags;
    unsigned char lives_per_round;
    unsigned char team_lives_per_round;
    unsigned char respawn_time_seconds;
    unsigned char suicide_penalty_seconds;
    unsigned char betrayal_penalty_seconds;
    unsigned char respawn_growth_seconds;
    long respawn_player_traits_name;
    unsigned char initial_loadout_selection_time_seconds;
    unsigned char respawn_player_traits_duration_seconds;
    unsigned char pad[2];
};

class c_game_engine_respawn_options
{
public:
    void initialize(void);
    void set(s_game_engine_respawn_options_definition const * definition);
    void set_inherit_respawn_time_enabled(bool value);
    void set_respawn_with_teammate_enabled(bool value);
    void set_respawn_at_location_enabled(bool value);
    void set_respawn_on_kills_enabled(bool value);
    void set_lives_per_round(unsigned char value);
    void set_team_lives_per_round(unsigned char value);
    void set_respawn_time_seconds(unsigned char value);
    void set_suicide_penalty_seconds(unsigned char value);
    void set_betrayal_penalty_seconds(unsigned char value);
    void set_respawn_growth_seconds(unsigned char value);
    void set_initial_loadout_selection_time_seconds(unsigned char value);
    void set_respawn_player_traits_duration_seconds(unsigned char value);
    void set_respawn_player_traits(s_game_engine_player_traits const * traits);

private:
    unsigned char m_data[0x0c];
    c_player_traits m_respawn_player_traits;
};

struct s_game_engine_social_options_definition
{
    long flags;
};

class c_game_engine_social_options
{
public:
    enum e_game_engine_social_options_flags
    {
        _game_engine_social_options_friendly_fire_enabled_bit = 0,
        _game_engine_social_options_betrayal_booting_enabled_bit = 1,
        _game_engine_social_options_enemy_voice_enabled_bit = 2,
        _game_engine_social_options_open_channel_voice_enabled_bit = 3,
        _game_engine_social_options_dead_player_voice_enabled_bit = 4,
        k_game_engine_social_options_flag_count = 5,
    };

    void initialize(void);
    void set(s_game_engine_social_options_definition const * definition);
    void set_team_changing_setting(e_team_changing_type setting);

private:
    c_flags_no_init<e_game_engine_social_options_flags, short, k_game_engine_social_options_flag_count, s_default_enum_string_resolver> m_flags;
    unsigned char m_team_change_setting;
    unsigned char m_pad;
};

struct s_game_engine_map_override_options_definition
{
    long player_traits;
    long weapon_set;
    long vehicle_set;
    long red_powerup_traits;
    long blue_powerup_traits;
    long yellow_powerup_traits;
    unsigned char red_powerup_duration_seconds;
    unsigned char blue_powerup_duration_seconds;
    unsigned char yellow_powerup_duration_seconds;
    unsigned char flags;
};

class c_game_engine_map_override_options
{
public:
    void initialize(void);
    void set(s_game_engine_map_override_options_definition const * definition);
    void set_base_player_traits(s_game_engine_player_traits const * traits);
    void set_red_powerup_traits(s_game_engine_player_traits const * traits);
    void set_blue_powerup_traits(s_game_engine_player_traits const * traits);
    void set_yellow_powerup_traits(s_game_engine_player_traits const * traits);
    short get_weapon_set_absolute_index(void) const;
    void set_weapon_set_absolute_index(short absolute_index);
    long get_weapon_set(void) const;
    void set_weapon_set(long weapon_set);
    short get_vehicle_set_absolute_index(void) const;
    void set_vehicle_set_absolute_index(short absolute_index);
    long get_vehicle_set(void) const;
    void set_vehicle_set(long vehicle_set);
    void set_red_powerup_duration_seconds(unsigned char seconds);
    void set_blue_powerup_duration_seconds(unsigned char seconds);
    void set_yellow_powerup_duration_seconds(unsigned char seconds);

private:
    unsigned char m_flags;
    unsigned char m_pad_flags[3];
    c_player_traits m_base_player_traits;
    short m_weapon_set_absolute_index;
    short m_vehicle_set_absolute_index;
    c_player_traits m_red_powerup_traits;
    c_player_traits m_blue_powerup_traits;
    c_player_traits m_yellow_powerup_traits;
    unsigned char m_red_powerup_duration_seconds;
    unsigned char m_blue_powerup_duration_seconds;
    unsigned char m_yellow_powerup_duration_seconds;
    unsigned char m_pad;
};

struct s_game_engine_team_options_team_definition
{
    c_flags_no_init<e_game_engine_team_options_team_flags, unsigned char, 4> flags;
    c_enum<e_multiplayer_team_designator, char, _multiplayer_team_designator_none, k_multiplayer_team_designator_count, s_multiplayer_team_designator_string_resolver> designator;
    c_enum<e_multiplayer_team_designator, char, _multiplayer_team_designator_none, k_multiplayer_team_designator_count, s_multiplayer_team_designator_string_resolver> initial_designator;
    unsigned char max_players;
    long name;
    unsigned long primary_color;
    unsigned long secondary_color;
    unsigned long ui_color;
};

class c_game_engine_team_options_team
{
public:
    void set(s_game_engine_team_options_team_definition const * definition);

private:
    c_flags_no_init<e_game_engine_team_options_team_flags, unsigned char, 4> m_flags;
    unsigned char m_pad0[3];
    c_string_table<1, 32> m_name;
    c_enum<e_multiplayer_team_designator, char, _multiplayer_team_designator_none, k_multiplayer_team_designator_count, s_multiplayer_team_designator_string_resolver> m_designator;
    c_enum<e_multiplayer_team_designator, char, _multiplayer_team_designator_none, k_multiplayer_team_designator_count, s_multiplayer_team_designator_string_resolver> m_initial_designator;
    unsigned char m_pad1[2];
    unsigned long m_primary_color;
    unsigned long m_secondary_color;
    unsigned long m_ui_color;
    short m_max_players;
    unsigned char m_pad2[2];
};

struct s_game_engine_team_options_definition
{
    unsigned char model_override;
    c_enum_no_init<e_game_engine_type, unsigned char, 0, k_game_engine_type_count> designator_switch_type;
    unsigned char pad[2];
    s_static_array<s_game_engine_team_options_team_definition, 8> teams;
};

class c_game_engine_team_options
{
public:
    void initialize(void);
    void set(s_game_engine_team_options_definition const * definition);

private:
    unsigned char m_model_override;
    c_enum_no_init<e_game_engine_type, unsigned char, 0, k_game_engine_type_count> m_designator_switch_type;
    unsigned char m_pad[2];
    s_static_array<c_game_engine_team_options_team, 8> m_teams;
};

struct s_game_engine_loadout_definition
{
    unsigned char m_data[0x10];
};

class c_game_engine_loadout_traits
{
public:
    void initialize(void);
    void set(s_game_engine_loadout_definition const * definition);

private:
    unsigned char m_data[0x100];
};

struct s_game_engine_base_variant_definition
{
    long name;
    long description;
    s_tag_block miscellaneous_options;
    s_tag_block respawn_options;
    s_tag_block social_options;
    s_tag_block map_override_options;
    s_tag_block team_options;
    s_tag_block loadout_traits;
};

class c_game_engine_base_variant
{
public:
    virtual long get_game_engine_name_string_id(void) const;
    virtual long get_game_engine_default_description_string_id(void) const;

    void get_game_engine_name(c_static_wchar_string<1024> * buffer) const;
    void get_game_engine_description(c_static_wchar_string<1024> * buffer) const;
    void set(s_game_engine_base_variant_definition const * definition, e_game_engine_type game_engine_index);
    void set_team_scoring_method(e_team_scoring_method method);

private:
    s_content_item_metadata m_metadata;
    c_game_engine_miscellaneous_options m_miscellaneous_options;
    c_game_engine_respawn_options m_respawn_options;
    c_game_engine_social_options m_social_options;
    c_game_engine_map_override_options m_map_override_options;
    c_game_engine_team_options m_team_options;
    c_game_engine_loadout_traits m_loadout_traits;
};

struct s_game_globals
{
    unsigned char m_pad[0x230];
    s_tag_reference multiplayer_globals;
};

struct s_multiplayer_universal_globals_definition
{
    unsigned char m_pad[0x2c];
    s_tag_reference multiplayer_text;
    unsigned char m_pad2[0x20];
};

struct s_multiplayer_globals_definition
{
    s_tag_block universal;
};

/* ---------- prototypes */

extern s_game_engine_player_traits const * game_engine_settings_player_traits_get_by_name(long name);
extern long multiplayer_get_weapon_set_index_by_name(long name);
extern long multiplayer_get_weapon_set_name(long index);
extern long multiplayer_get_vehicle_set_index_by_name(long name);
extern long multiplayer_get_vehicle_set_name(long index);
extern void game_engine_get_string(long string_id, c_static_wchar_string<1024> * buffer);
extern s_game_globals * scenario_try_and_get_game_globals(void);
extern bool string_list_get_interface_string(long string_list_index, long string_id, c_static_wchar_string<1024> * buffer, bool * out_found = NULL);
extern void content_item_metadata_set_display_information(s_content_item_metadata * metadata, wchar_t const * name, wchar_t const * description);
extern bool security_calculate_hash(void const * data, unsigned long size, bool secure, s_network_http_request_hash * out_hash);
extern unsigned __int64 game_engine_variant_get_uid(c_game_engine_base_variant const * variant, unsigned int variant_size);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_ENGINE_TRAITS_H__
