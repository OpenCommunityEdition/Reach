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
#include "omaha\game\game_engine_traits_structures.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\materials.h"
#include "omaha\game\megalogamengine\string_table.h"
#include "omaha\game\multiplayer_definitions.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\content\content_item_metadata.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\text\static_wchar_string.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_engine_traits.h"

/* ---------- constants */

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

/* ---------- definitions */

struct s_game_engine_player_traits;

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

struct s_game_engine_social_options_definition
{
    long flags;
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
    c_flags_no_init<e_map_override_option_flags, unsigned char, k_number_of_map_override_option_flags, s_map_override_option_string_resolver> flags;
};

struct s_game_engine_team_options_team_definition
{
    c_flags_no_init<e_game_engine_team_options_team_flags, unsigned char, k_number_of_game_engine_team_options_team_flags> flags;
    c_enum<e_multiplayer_team_designator, char, _multiplayer_team_designator_none, k_multiplayer_team_designator_count, s_multiplayer_team_designator_string_resolver> initial_designator;
    c_enum_no_init<e_player_model_choice, char, _player_model_choice_spartan, k_player_model_choice_count> model_override;
    unsigned char fireteam_count;
    long name;
    unsigned long color_override;
    unsigned long ui_text_tint_color_override;
    unsigned long ui_bitmap_tint_color_override;
};

struct s_game_engine_team_options_definition
{
    c_enum<e_game_engine_team_options_model_override_type, unsigned char, _game_engine_team_options_model_override_none, k_number_of_game_engine_team_options_model_override_types> model_override;
    c_enum<e_game_engine_team_options_designator_switch_type, unsigned char, _game_engine_team_options_designator_switch_none, k_number_of_game_engine_team_options_designator_switch_types> designator_switch_type;
    unsigned char pad[2];
    s_static_array<s_game_engine_team_options_team_definition, k_maximum_game_engine_teams> teams;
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
extern bool security_calculate_hash(void const * data, unsigned long size, bool secure, s_network_http_request_hash * out_hash);
extern unsigned __int64 game_engine_variant_get_uid(c_game_engine_base_variant const * variant, unsigned int variant_size);

/* ---------- globals */

/* ---------- public code */

inline long c_game_engine_base_variant::get_game_statistic_name_string_offset(e_language language, long statistic_index) const
{
#line 597
    assert_tag_debug_untracked_jul_11_2011(597, false);
    return NONE;
}

inline utf8 const * c_game_engine_base_variant::get_game_statistic_name_string(e_language language, long statistic_index) const
{
#line 598
    assert_tag_debug_untracked_jul_11_2011(598, false);
    return reinterpret_cast<utf8 const *>("");
}

inline void c_game_engine_base_variant::format_game_statistic_value_for_display(long statistic_index, long value, c_static_wchar_string<1024> * buffer) const
{
#line 599
    assert_tag_debug_untracked_jul_11_2011(599, false);
}

inline long c_game_engine_base_variant::compare_players_by_statistic(long statistic_index, long player0_index, long player1_index) const
{
#line 600
    assert_tag_debug_untracked_jul_11_2011(600, false);
    return 0;
}

inline long c_game_engine_base_variant::compare_teams_by_statistic(long statistic_index, long team0_index, long team1_index) const
{
#line 601
    assert_tag_debug_untracked_jul_11_2011(601, false);
    return 0;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __GAME_ENGINE_TRAITS_H__
