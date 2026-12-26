#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_engine_traits_structures.cpp"

/* ---------- headers */

#include "omaha\game\game_engine_traits_structures.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_engine_traits.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\content\content_item_metadata.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_game_engine_miscellaneous_options::initialize(void)
{
    flags.clear();
    flags.set(_teams_enabled_bit, k_default_game_engine_teams_enabled);
    flags.set(_round_reset_players_bit, k_default_game_engine_round_reset_players);
    flags.set(_round_reset_map_bit, k_default_game_engine_round_reset_map);
    flags.set(_perfection_enabled_bit, k_default_game_engine_perfection_enabled);
    round_time_limit_minutes = k_default_game_engine_round_time_limit_minutes;
    round_limit = k_default_game_engine_round_limit;
    early_victory_win_count = k_default_game_engine_early_victory_win_count;
    sudden_death_time_limit.initialize();
    grace_period_time_limit.initialize();
}

void c_game_engine_miscellaneous_options::set(c_game_engine_miscellaneous_options const * options)
{
#line 38
    assert_tag_debug_untracked_jul_11_2011(38, options!=NULL);
    set(static_cast<s_game_engine_miscellaneous_options_definition const *>(options));
}

void c_game_engine_miscellaneous_options::set(s_game_engine_miscellaneous_options_definition const * definition)
{
#line 46
    assert_tag_debug_untracked_jul_11_2011(46, definition!=NULL);
    set_teams_enabled(definition->flags.test(_teams_enabled_bit));
    set_round_reset_players(definition->flags.test(_round_reset_players_bit));
    set_round_reset_map(definition->flags.test(_round_reset_map_bit));
    set_perfection_enabled(definition->flags.test(_perfection_enabled_bit));
    set_round_time_limit_minutes(definition->round_time_limit_minutes);
    set_round_limit(definition->round_limit);
    set_early_victory_win_count(definition->early_victory_win_count);
    sudden_death_time_limit.set_value(definition->sudden_death_time_limit.get_value());
    grace_period_time_limit.set_value(definition->grace_period_time_limit.get_value());
}

void c_game_engine_miscellaneous_options::set_teams_enabled(bool enabled)
{
    flags.set(_teams_enabled_bit, enabled);
}

void c_game_engine_miscellaneous_options::set_perfection_enabled(bool enabled)
{
    flags.set(_perfection_enabled_bit, enabled);
}

void c_game_engine_miscellaneous_options::set_round_reset_players(bool enable)
{
    flags.set(_round_reset_players_bit, enable);
}

void c_game_engine_miscellaneous_options::set_round_reset_map(bool enable)
{
    flags.set(_round_reset_map_bit, enable);
}

void c_game_engine_miscellaneous_options::encode(c_bitstream * packet) const
{
    packet->write_bool("miscellaneous-options-teams", get_teams_enabled());
    packet->write_bool("miscellaneous-options-round-reset-players", get_round_reset_players());
    packet->write_bool("miscellaneous-options-round-reset-map", get_round_reset_map());
    packet->write_bool("miscellaneous-options-perfection-enabled", get_perfection_enabled());
    packet->write_integer("miscellaneous-options-round-time-limit-minutes", get_round_time_limit_minutes(), k_game_engine_round_time_limit_minutes_bit_count);
    packet->write_integer("miscellaneous-options-round-limit", get_round_limit(), k_game_engine_round_limit_bit_count);
    packet->write_integer("miscellaneous-options-early-victory-win-count", get_early_victory_win_count(), k_game_engine_early_victory_win_count_bit_count);
    sudden_death_time_limit.encode(packet);
    grace_period_time_limit.encode(packet);
}

bool c_game_engine_miscellaneous_options::get_round_reset_players(void) const
{
    return flags.test(_round_reset_players_bit);
}

bool c_game_engine_miscellaneous_options::get_round_reset_map(void) const
{
    return flags.test(_round_reset_map_bit);
}

void c_game_engine_miscellaneous_options::decode(c_bitstream * packet)
{
    set_teams_enabled(packet->read_bool("miscellaneous-options-teams"));
    set_round_reset_players(packet->read_bool("miscellaneous-options-round-reset-players"));
    set_round_reset_map(packet->read_bool("miscellaneous-options-round-reset-map"));
    set_perfection_enabled(packet->read_bool("miscellaneous-options-perfection-enabled"));
    set_round_time_limit_minutes(static_cast<unsigned char>(packet->read_integer("miscellaneous-options-round-time-limit-minutes", k_game_engine_round_time_limit_minutes_bit_count)));
    set_round_limit(static_cast<unsigned char>(packet->read_integer("miscellaneous-options-round-limit", k_game_engine_round_limit_bit_count)));
    set_early_victory_win_count(static_cast<unsigned char>(packet->read_integer("miscellaneous-options-early-victory-win-count", k_game_engine_early_victory_win_count_bit_count)));
    sudden_death_time_limit.decode(packet);
    grace_period_time_limit.decode(packet);
}

bool c_game_engine_base_variant::can_add_to_recent_list(void) const
{
    return true;
}

c_game_engine_miscellaneous_options::e_round_reset c_game_engine_miscellaneous_options::get_round_reset_setting(void) const
{
    e_round_reset reset_setting;
    bool round_reset_players = true;
    bool round_reset_map = true;
    if (round_reset_players && round_reset_map)
    {
        reset_setting = _reset_everything;
    }
    else if (round_reset_players)
    {
        reset_setting = _reset_players_only;
    }
    else
    {
        reset_setting = _reset_nothing;
    }
    return reset_setting;
}

void c_game_engine_miscellaneous_options::set_round_reset_setting(e_round_reset setting)
{
    if (VALID_INDEX(setting, k_number_of_round_reset_options))
    {
        bool round_reset_players = false;
        bool round_reset_map = false;
        switch (setting)
        {
        case _reset_nothing:
            break;
        case _reset_players_only:
            round_reset_players = true;
            break;
        case _reset_everything:
            round_reset_players = round_reset_map = true;
            break;
        }
        set_round_reset_players(round_reset_players);
        set_round_reset_map(round_reset_map);
    }
    else
    {
        generate_event(_event_warning, "game_engine:miscellaneous_option:round_reset: invalid round reset option '%d'!", setting);
        flags.set(_round_reset_players_bit, k_default_game_engine_round_reset_players);
        flags.set(_round_reset_map_bit, k_default_game_engine_round_reset_map);
    }
}

void c_game_engine_miscellaneous_options::set_round_time_limit_minutes(unsigned char value)
{
    if (value >= k_minimum_game_engine_round_time_limit_minutes && value <= k_maximum_game_engine_round_time_limit_minutes)
    {
        round_time_limit_minutes = value;
    }
    else
    {
        generate_event(_event_warning, "game_engine: invalid round_time_limit_minutes setting '%d' outside range '[%d, %d]'!", value, k_minimum_game_engine_round_time_limit_minutes, k_maximum_game_engine_round_time_limit_minutes);
        round_time_limit_minutes = k_default_game_engine_round_time_limit_minutes;
    }
}

void c_game_engine_miscellaneous_options::set_round_limit(unsigned char value)
{
    if (value >= k_minimum_game_engine_round_limit && value <= k_maximum_game_engine_round_limit)
    {
        round_limit = value;
    }
    else
    {
        generate_event(_event_warning, "game_engine: invalid round_limit setting '%d' outside range '[%d, %d]'!", value, k_minimum_game_engine_round_limit, k_maximum_game_engine_round_limit);
        round_limit = k_default_game_engine_round_limit;
    }
}

void c_game_engine_miscellaneous_options::set_early_victory_win_count(unsigned char value)
{
    if (value >= k_minimum_game_engine_early_victory_win_count && value <= k_maximum_game_engine_early_victory_win_count)
    {
        early_victory_win_count = value;
    }
    else
    {
        generate_event(_event_warning, "game_engine: invalid early_victory_win_count setting '%d' outside range '[%d, %d]'!", value, k_minimum_game_engine_early_victory_win_count, k_maximum_game_engine_early_victory_win_count);
        early_victory_win_count = k_default_game_engine_early_victory_win_count;
    }
}

void c_game_engine_respawn_options::initialize(void)
{
    m_flags.clear();
    m_flags.set(_inherit_respawn_time_bit, k_default_game_engine_respawn_time_inherited);
    m_flags.set(_respawn_with_teammate_bit, k_default_game_engine_respawn_with_teammate);
    m_flags.set(_respawn_at_location_bit, k_default_game_engine_respawn_at_location);
    m_flags.set(_respawn_on_kills_bit, k_default_game_engine_respawn_on_kills);
    m_lives_per_round = k_default_game_engine_lives_per_round;
    m_team_lives_per_round = k_default_game_engine_team_lives_per_round;
    m_respawn_time_seconds = k_default_game_engine_respawn_time_seconds;
    m_suicide_penalty_seconds = k_default_game_engine_suicide_penalty_seconds;
    m_betrayal_penalty_seconds = k_default_game_engine_betrayal_penalty_seconds;
    m_respawn_growth_seconds = k_default_game_engine_respawn_growth_seconds;
    m_initial_loadout_selection_time_seconds = k_default_game_engine_initial_loadout_selection_time_seconds;
    m_respawn_player_traits_duration_seconds = k_default_game_engine_respawn_player_traits_duration_seconds;
    m_respawn_player_traits.clear();
}

void c_game_engine_respawn_options::set(c_game_engine_respawn_options const * options)
{
#line 207
    assert_tag_debug_untracked_jul_11_2011(207, options!=NULL);
    set_inherit_respawn_time_enabled(options->get_inherit_respawn_time_enabled());
    set_respawn_with_teammate_enabled(options->get_respawn_with_teammate_enabled());
    set_respawn_at_location_enabled(options->get_respawn_at_location_enabled());
    set_respawn_on_kills_enabled(options->get_respawn_on_kills_enabled());
    set_lives_per_round(options->get_lives_per_round());
    set_team_lives_per_round(options->get_team_lives_per_round());
    set_respawn_time_seconds(options->get_respawn_time_seconds_setting());
    set_suicide_penalty_seconds(options->get_suicide_penalty_seconds());
    set_betrayal_penalty_seconds(options->get_betrayal_penalty_seconds());
    set_respawn_growth_seconds(options->get_respawn_growth_seconds());
    set_initial_loadout_selection_time_seconds(options->get_initial_loadout_selection_time_seconds());
    set_respawn_player_traits_duration_seconds(options->get_respawn_player_traits_duration_seconds());
    set_respawn_player_traits(options->get_respawn_player_traits());
}

void c_game_engine_respawn_options::set_inherit_respawn_time_enabled(bool value)
{
    m_flags.set(_inherit_respawn_time_bit, value);
}

bool c_game_engine_respawn_options::get_respawn_with_teammate_enabled(void) const
{
    return m_flags.test(_respawn_with_teammate_bit);
}

void c_game_engine_respawn_options::set_respawn_with_teammate_enabled(bool value)
{
    m_flags.set(_respawn_with_teammate_bit, value);
}

bool c_game_engine_respawn_options::get_respawn_at_location_enabled(void) const
{
    return m_flags.test(_respawn_at_location_bit);
}

void c_game_engine_respawn_options::set_respawn_at_location_enabled(bool value)
{
    m_flags.set(_respawn_at_location_bit, value);
}

bool c_game_engine_respawn_options::get_respawn_on_kills_enabled(void) const
{
    return m_flags.test(_respawn_on_kills_bit);
}

void c_game_engine_respawn_options::set_respawn_on_kills_enabled(bool value)
{
    m_flags.set(_respawn_on_kills_bit, value);
}

c_player_traits const * c_game_engine_respawn_options::get_respawn_player_traits(void) const
{
    return &m_respawn_player_traits;
}

void c_game_engine_respawn_options::set_respawn_player_traits(c_player_traits const * traits)
{
    m_respawn_player_traits.set(traits, true);
}

void c_game_engine_respawn_options::encode(c_bitstream * packet) const
{
    packet->write_bool("respawn-options-inherit-respawn-time", get_inherit_respawn_time_enabled());
    packet->write_bool("respawn-options-respawn-with-teammate", get_respawn_with_teammate_enabled());
    packet->write_bool("respawn-options-respawn-at-location", get_respawn_at_location_enabled());
    packet->write_bool("respawn-options-respawn-on-kills", get_respawn_on_kills_enabled());
    packet->write_integer("respawn-options-lives-per-round", m_lives_per_round, k_game_engine_lives_per_round_bit_count);
    packet->write_integer("respawn-options-team-lives-per-round", m_team_lives_per_round, k_game_engine_team_lives_per_round_bit_count);
    packet->write_integer("respawn-options-respawn-time", m_respawn_time_seconds, k_game_engine_respawn_time_seconds_bit_count);
    packet->write_integer("respawn-options-suicide-time", m_suicide_penalty_seconds, k_game_engine_suicide_penalty_seconds_bit_count);
    packet->write_integer("respawn-options-betrayal-time", m_betrayal_penalty_seconds, k_game_engine_betrayal_penalty_seconds_bit_count);
    packet->write_integer("respawn-options-respawn-growth-time", m_respawn_growth_seconds, k_game_engine_respawn_growth_seconds_bit_count);
    packet->write_integer("respawn-options-initial-loadout-selection-time", m_initial_loadout_selection_time_seconds, k_game_engine_initial_loadout_selection_time_seconds_bit_count);
    packet->write_integer("respawn-options-player-traits-duration", m_respawn_player_traits_duration_seconds, k_game_engine_respawn_player_traits_duration_seconds_bit_count);
    m_respawn_player_traits.encode(packet);
}

void c_game_engine_respawn_options::decode(c_bitstream * packet)
{
    set_inherit_respawn_time_enabled(packet->read_bool("respawn-options-inherit-respawn-time"));
    set_respawn_with_teammate_enabled(packet->read_bool("respawn-options-respawn-with-teammate"));
    set_respawn_at_location_enabled(packet->read_bool("respawn-options-respawn-at-location"));
    set_respawn_on_kills_enabled(packet->read_bool("respawn-options-respawn-on-kills"));
    m_lives_per_round = static_cast<unsigned char>(packet->read_integer("respawn-options-lives-per-round", k_game_engine_lives_per_round_bit_count));
    m_team_lives_per_round = static_cast<unsigned char>(packet->read_integer("respawn-options-team-lives-per-round", k_game_engine_team_lives_per_round_bit_count));
    m_respawn_time_seconds = static_cast<unsigned char>(packet->read_integer("respawn-options-respawn-time", k_game_engine_respawn_time_seconds_bit_count));
    m_suicide_penalty_seconds = static_cast<unsigned char>(packet->read_integer("respawn-options-suicide-time", k_game_engine_suicide_penalty_seconds_bit_count));
    m_betrayal_penalty_seconds = static_cast<unsigned char>(packet->read_integer("respawn-options-betrayal-time", k_game_engine_betrayal_penalty_seconds_bit_count));
    m_respawn_growth_seconds = static_cast<unsigned char>(packet->read_integer("respawn-options-respawn-growth-time", k_game_engine_respawn_growth_seconds_bit_count));
    m_initial_loadout_selection_time_seconds = static_cast<unsigned char>(packet->read_integer("respawn-options-initial-loadout-selection-time", k_game_engine_initial_loadout_selection_time_seconds_bit_count));
    m_respawn_player_traits_duration_seconds = static_cast<unsigned char>(packet->read_integer("respawn-options-player-traits-duration", k_game_engine_respawn_player_traits_duration_seconds_bit_count));
    m_respawn_player_traits.decode(packet);
}

void c_game_engine_respawn_options::set_lives_per_round(unsigned char value)
{
    if (value >= k_minimum_game_engine_lives_per_round && value <= k_maximum_game_engine_lives_per_round)
    {
        m_lives_per_round = value;
    }
    else
    {
        generate_event(_event_warning, "game_engine:game_engine: invalid lives_per_round setting '%d' outside range '[%d, %d]'!", value, k_minimum_game_engine_lives_per_round, k_maximum_game_engine_lives_per_round);
        m_lives_per_round = k_default_game_engine_lives_per_round;
    }
}

void c_game_engine_respawn_options::set_team_lives_per_round(unsigned char value)
{
    if (value >= k_minimum_game_engine_team_lives_per_round && value <= k_maximum_game_engine_team_lives_per_round)
    {
        m_team_lives_per_round = value;
    }
    else
    {
        generate_event(_event_warning, "game_engine:game_engine: invalid team_lives_per_round setting '%d' outside range '[%d, %d]'!", value, k_minimum_game_engine_team_lives_per_round, k_maximum_game_engine_team_lives_per_round);
        m_team_lives_per_round = k_default_game_engine_team_lives_per_round;
    }
}

void c_game_engine_respawn_options::set_respawn_time_seconds(unsigned char value)
{
    if (value >= k_minimum_game_engine_respawn_time_seconds && value <= k_maximum_game_engine_respawn_time_seconds)
    {
        m_respawn_time_seconds = value;
    }
    else
    {
        generate_event(_event_warning, "game_engine:game_engine: invalid respawn_time_seconds setting '%d' outside range '[%d, %d]'!", value, k_minimum_game_engine_respawn_time_seconds, k_maximum_game_engine_respawn_time_seconds);
        m_respawn_time_seconds = k_default_game_engine_respawn_time_seconds;
    }
}

void c_game_engine_respawn_options::set_suicide_penalty_seconds(unsigned char value)
{
    if (value >= k_minimum_game_engine_suicide_penalty_seconds && value <= k_maximum_game_engine_suicide_penalty_seconds)
    {
        m_suicide_penalty_seconds = value;
    }
    else
    {
        generate_event(_event_warning, "game_engine:game_engine: invalid suicide_penalty_seconds setting '%d' outside range '[%d, %d]'!", value, k_minimum_game_engine_suicide_penalty_seconds, k_maximum_game_engine_suicide_penalty_seconds);
        m_suicide_penalty_seconds = k_default_game_engine_suicide_penalty_seconds;
    }
}

void c_game_engine_respawn_options::set_betrayal_penalty_seconds(unsigned char value)
{
    if (value >= k_minimum_game_engine_betrayal_penalty_seconds && value <= k_maximum_game_engine_betrayal_penalty_seconds)
    {
        m_betrayal_penalty_seconds = value;
    }
    else
    {
        generate_event(_event_warning, "game_engine:game_engine: invalid betrayal_penalty_seconds setting '%d' outside range '[%d, %d]'!", value, k_minimum_game_engine_betrayal_penalty_seconds, k_maximum_game_engine_betrayal_penalty_seconds);
        m_betrayal_penalty_seconds = k_default_game_engine_betrayal_penalty_seconds;
    }
}

void c_game_engine_respawn_options::set_respawn_growth_seconds(unsigned char value)
{
    if (value >= k_minimum_game_engine_respawn_growth_seconds && value <= k_maximum_game_engine_respawn_growth_seconds)
    {
        m_respawn_growth_seconds = value;
    }
    else
    {
        generate_event(_event_warning, "game_engine:game_engine: invalid respawn_growth_seconds setting '%d' outside range '[%d, %d]'!", value, k_minimum_game_engine_respawn_growth_seconds, k_maximum_game_engine_respawn_growth_seconds);
        m_respawn_growth_seconds = k_default_game_engine_respawn_growth_seconds;
    }
}

void c_game_engine_respawn_options::set_initial_loadout_selection_time_seconds(unsigned char value)
{
    if (value >= k_minimum_game_engine_initial_loadout_selection_time_seconds && value <= k_maximum_game_engine_initial_loadout_selection_time_seconds)
    {
        m_initial_loadout_selection_time_seconds = value;
    }
    else
    {
        generate_event(_event_warning, "game_engine:game_engine: invalid initial_loadout_selection_time_seconds setting '%d' outside range '[%d, %d]'!", value, k_minimum_game_engine_initial_loadout_selection_time_seconds, k_maximum_game_engine_initial_loadout_selection_time_seconds);
        m_initial_loadout_selection_time_seconds = k_default_game_engine_initial_loadout_selection_time_seconds;
    }
}

void c_game_engine_respawn_options::set_respawn_player_traits_duration_seconds(unsigned char value)
{
    if (value >= k_minimum_game_engine_respawn_player_traits_duration_seconds && value <= k_maximum_game_engine_respawn_player_traits_duration_seconds)
    {
        m_respawn_player_traits_duration_seconds = value;
    }
    else
    {
        generate_event(_event_warning, "game_engine:game_engine: invalid respawn_player_traits_duration_seconds setting '%d' outside range '[%d, %d]'!", value, k_minimum_game_engine_respawn_player_traits_duration_seconds, k_maximum_game_engine_respawn_player_traits_duration_seconds);
        m_respawn_player_traits_duration_seconds = k_default_game_engine_respawn_player_traits_duration_seconds;
    }
}

void c_game_engine_social_options::initialize(void)
{
    m_flags.clear();
    m_flags.set(_game_engine_social_options_friendly_fire_enabled_bit, k_default_game_engine_friendly_fire_enabled);
    m_flags.set(_game_engine_social_options_betrayal_booting_enabled_bit, k_default_game_engine_betrayal_booting_enabled);
    m_flags.set(_game_engine_social_options_enemy_voice_enabled_bit, k_default_game_engine_enemy_voice_enabled);
    m_flags.set(_game_engine_social_options_open_channel_voice_enabled_bit, k_default_game_engine_open_channel_voice_enabled);
    m_flags.set(_game_engine_social_options_dead_player_voice_enabled_bit, k_default_game_engine_dead_player_voice_enabled);
    m_team_change_setting = k_default_team_changing_setting;
}

void c_game_engine_social_options::set(c_game_engine_social_options const * options)
{
#line 296
    assert_tag_debug_untracked_jul_11_2011(296, options!=NULL);
    set_observers_enabled(options->get_observers_enabled());
    set_team_changing_setting(options->get_team_changing_setting());
    set_friendly_fire_enabled(options->get_friendly_fire_enabled());
    set_betrayal_booting_enabled(options->get_betrayal_booting_enabled());
    set_enemy_voice_enabled(options->get_enemy_voice_enabled());
    set_open_channel_voice_enabled(options->get_open_channel_voice_enabled());
    set_dead_player_voice_enabled(options->get_dead_player_voice_enabled());
}

void c_game_engine_social_options::set_observers_enabled(bool enabled)
{
}

void c_game_engine_social_options::set_friendly_fire_enabled(bool enabled)
{
    m_flags.set(_game_engine_social_options_friendly_fire_enabled_bit, enabled);
}

void c_game_engine_social_options::set_betrayal_booting_enabled(bool enabled)
{
    m_flags.set(_game_engine_social_options_betrayal_booting_enabled_bit, enabled);
}

bool c_game_engine_social_options::get_enemy_voice_enabled(void) const
{
    return m_flags.test(_game_engine_social_options_enemy_voice_enabled_bit);
}

void c_game_engine_social_options::set_enemy_voice_enabled(bool enabled)
{
    m_flags.set(_game_engine_social_options_enemy_voice_enabled_bit, enabled);
}

bool c_game_engine_social_options::get_open_channel_voice_enabled(void) const
{
    return m_flags.test(_game_engine_social_options_open_channel_voice_enabled_bit);
}

void c_game_engine_social_options::set_open_channel_voice_enabled(bool enabled)
{
    m_flags.set(_game_engine_social_options_open_channel_voice_enabled_bit, enabled);
}

bool c_game_engine_social_options::get_dead_player_voice_enabled(void) const
{
    return m_flags.test(_game_engine_social_options_dead_player_voice_enabled_bit);
}

void c_game_engine_social_options::set_dead_player_voice_enabled(bool enabled)
{
    m_flags.set(_game_engine_social_options_dead_player_voice_enabled_bit, enabled);
}

void c_game_engine_social_options::set_team_changing_setting(e_team_changing_type setting)
{
    if (VALID_INDEX(setting, k_number_of_team_changing_type_settings))
    {
        m_team_change_setting = setting;
    }
    else
    {
        generate_event(_event_warning, "game_engine:social_option:team_changing: invalid team changing setting '%d'!", setting);
    }
}

void c_game_engine_map_override_options::initialize(void)
{
    m_flags.clear();
    m_flags.set(_grenades_on_map_bit, k_default_game_engine_grenades_on_map);
    m_flags.set(_shortcuts_on_map_bit, k_default_game_engine_shortcuts_on_map);
    m_flags.set(_equipment_on_map_bit, k_default_game_engine_equipment_on_map);
    m_flags.set(_powerups_on_map_bit, k_default_game_engine_powerups_on_map);
    m_flags.set(_turrets_on_map_bit, k_default_game_engine_turrets_on_map);
    m_flags.set(_indestructible_vehicles_bit, k_default_game_engine_indestructible_vehicles);
    m_base_player_traits.clear();
    m_weapon_set_absolute_index = k_default_game_engine_weapon_set;
    m_vehicle_set_absolute_index = k_default_game_engine_vehicle_set;
    m_red_powerup_traits.clear();
    m_blue_powerup_traits.clear();
    m_yellow_powerup_traits.clear();
    m_red_powerup_duration_seconds = k_default_red_powerup_duration_seconds;
    m_blue_powerup_duration_seconds = k_default_blue_powerup_duration_seconds;
    m_yellow_powerup_duration_seconds = k_default_yellow_powerup_duration_seconds;
    m_pad = 0;
}

void c_game_engine_map_override_options::set(c_game_engine_map_override_options const * options)
{
#line 352
    assert_tag_debug_untracked_jul_11_2011(352, options!=NULL);
    m_flags = options->m_flags;
    set_base_player_traits(options->get_base_player_traits());
    set_weapon_set_absolute_index(options->get_weapon_set_absolute_index());
    set_vehicle_set_absolute_index(options->get_vehicle_set_absolute_index());
    set_red_powerup_traits(options->get_red_powerup_traits());
    set_blue_powerup_traits(options->get_blue_powerup_traits());
    set_yellow_powerup_traits(options->get_yellow_powerup_traits());
    set_red_powerup_duration_seconds(options->get_red_powerup_duration_seconds());
    set_blue_powerup_duration_seconds(options->get_blue_powerup_duration_seconds());
    set_yellow_powerup_duration_seconds(options->get_yellow_powerup_duration_seconds());
    m_pad = 0;
}

void c_game_engine_map_override_options::set_base_player_traits(c_player_traits const * traits)
{
    m_base_player_traits.set(traits, true);
}

c_player_traits const * c_game_engine_map_override_options::get_red_powerup_traits(void) const
{
    return &m_red_powerup_traits;
}

void c_game_engine_map_override_options::set_red_powerup_traits(c_player_traits const * traits)
{
    m_red_powerup_traits.set(traits, true);
}

c_player_traits const * c_game_engine_map_override_options::get_blue_powerup_traits(void) const
{
    return &m_blue_powerup_traits;
}

void c_game_engine_map_override_options::set_blue_powerup_traits(c_player_traits const * traits)
{
    m_blue_powerup_traits.set(traits, true);
}

c_player_traits const * c_game_engine_map_override_options::get_yellow_powerup_traits(void) const
{
    return &m_yellow_powerup_traits;
}

void c_game_engine_map_override_options::set_yellow_powerup_traits(c_player_traits const * traits)
{
    m_yellow_powerup_traits.set(traits, true);
}

unsigned char c_game_engine_map_override_options::get_red_powerup_duration_seconds(void) const
{
    return m_red_powerup_duration_seconds;
}

unsigned char c_game_engine_map_override_options::get_blue_powerup_duration_seconds(void) const
{
    return m_blue_powerup_duration_seconds;
}

unsigned char c_game_engine_map_override_options::get_yellow_powerup_duration_seconds(void) const
{
    return m_yellow_powerup_duration_seconds;
}

void c_game_engine_map_override_options::encode(c_bitstream * packet) const
{
    packet->write_flags("flags", m_flags);
    get_base_player_traits()->encode(packet);
    packet->write_signed_integer("map-override-weapon-set", get_weapon_set_absolute_index(), k_game_engine_weapon_set_bit_count);
    packet->write_signed_integer("map-override-vehicle-set", get_vehicle_set_absolute_index(), k_game_engine_vehicle_set_bit_count);
    get_red_powerup_traits()->encode(packet);
    get_blue_powerup_traits()->encode(packet);
    get_yellow_powerup_traits()->encode(packet);
    packet->write_integer("map-override-red-powerup-duration", get_red_powerup_duration_seconds(), k_powerup_duration_seconds_bit_count);
    packet->write_integer("map-override-blue-powerup-duration", get_blue_powerup_duration_seconds(), k_powerup_duration_seconds_bit_count);
    packet->write_integer("map-override-yellow-powerup-duration", get_yellow_powerup_duration_seconds(), k_powerup_duration_seconds_bit_count);
}

void c_game_engine_map_override_options::decode(c_bitstream * packet)
{
    packet->read_flags("flags", &m_flags);
    get_base_player_traits_writeable()->decode(packet);
    set_weapon_set_absolute_index(static_cast<short>(packet->read_signed_integer("map-override-weapon-set", k_game_engine_weapon_set_bit_count)));
    set_vehicle_set_absolute_index(static_cast<short>(packet->read_signed_integer("map-override-vehicle-set", k_game_engine_vehicle_set_bit_count)));
    get_red_powerup_traits_writeable()->decode(packet);
    get_blue_powerup_traits_writeable()->decode(packet);
    get_yellow_powerup_traits_writeable()->decode(packet);
    set_red_powerup_duration_seconds(static_cast<unsigned char>(packet->read_integer("map-override-red-powerup-duration", k_powerup_duration_seconds_bit_count)));
    set_blue_powerup_duration_seconds(static_cast<unsigned char>(packet->read_integer("map-override-blue-powerup-duration", k_powerup_duration_seconds_bit_count)));
    set_yellow_powerup_duration_seconds(static_cast<unsigned char>(packet->read_integer("map-override-yellow-powerup-duration", k_powerup_duration_seconds_bit_count)));
}

c_player_traits * c_game_engine_map_override_options::get_base_player_traits_writeable(void)
{
    return &m_base_player_traits;
}

c_player_traits * c_game_engine_map_override_options::get_red_powerup_traits_writeable(void)
{
    return &m_red_powerup_traits;
}

c_player_traits * c_game_engine_map_override_options::get_blue_powerup_traits_writeable(void)
{
    return &m_blue_powerup_traits;
}

c_player_traits * c_game_engine_map_override_options::get_yellow_powerup_traits_writeable(void)
{
    return &m_yellow_powerup_traits;
}

void c_game_engine_map_override_options::set_weapon_set_absolute_index(short absolute_index)
{
    m_weapon_set_absolute_index = absolute_index;
}

void c_game_engine_map_override_options::set_vehicle_set_absolute_index(short absolute_index)
{
    m_vehicle_set_absolute_index = absolute_index;
}

void c_game_engine_map_override_options::set_red_powerup_duration_seconds(unsigned char seconds)
{
    if ((seconds >= k_minimum_powerup_duration_seconds && seconds <= k_maximum_powerup_duration_seconds) || seconds == k_permanent_powerup_duration_seconds)
    {
        m_red_powerup_duration_seconds = seconds;
    }
    else
    {
        generate_event(_event_warning, "game_engine:map_option:powerups: invalid red powerup duration '%d' seconds!", seconds);
        m_red_powerup_duration_seconds = k_default_red_powerup_duration_seconds;
    }
}

void c_game_engine_map_override_options::set_blue_powerup_duration_seconds(unsigned char seconds)
{
    if ((seconds >= k_minimum_powerup_duration_seconds && seconds <= k_maximum_powerup_duration_seconds) || seconds == k_permanent_powerup_duration_seconds)
    {
        m_blue_powerup_duration_seconds = seconds;
    }
    else
    {
        generate_event(_event_warning, "game_engine:map_option:powerups: invalid blue powerup duration '%d' seconds!", seconds);
        m_blue_powerup_duration_seconds = k_default_blue_powerup_duration_seconds;
    }
}

void c_game_engine_map_override_options::set_yellow_powerup_duration_seconds(unsigned char seconds)
{
    if ((seconds >= k_minimum_powerup_duration_seconds && seconds <= k_maximum_powerup_duration_seconds) || seconds == k_permanent_powerup_duration_seconds)
    {
        m_yellow_powerup_duration_seconds = seconds;
    }
    else
    {
        generate_event(_event_warning, "game_engine:map_option:powerups: invalid yellow powerup duration '%d' seconds!", seconds);
        m_yellow_powerup_duration_seconds = k_default_yellow_powerup_duration_seconds;
    }
}

void c_game_engine_team_options_team::initialize(long team_index)
{
    m_flags.clear();
    m_flags.set(_game_engine_team_options_team_enabled_bit, true);
    m_name.initialize();
    m_initial_designator = static_cast<e_multiplayer_team_designator>(team_index);
    m_model_override = _player_model_choice_spartan;
    m_color_override = NONE;
    m_ui_text_tint_color_override = NONE;
    m_ui_bitmap_tint_color_override = NONE;
    m_fireteam_count = 1;
}

void c_game_engine_team_options_team::set(c_game_engine_team_options_team const * options)
{
    m_flags = options->m_flags;
    m_name = options->m_name;
    if (m_flags.test(_game_engine_team_options_team_enabled_bit))
    {
        m_initial_designator = options->m_initial_designator;
    }
    else
    {
        m_initial_designator = _multiplayer_team_designator_none;
    }
    m_model_override = options->m_model_override;
    m_color_override = options->m_color_override;
    m_ui_text_tint_color_override = options->m_ui_text_tint_color_override;
    m_ui_bitmap_tint_color_override = options->m_ui_bitmap_tint_color_override;
    m_fireteam_count = options->m_fireteam_count;
}

void c_game_engine_team_options_team::encode(c_bitstream * packet) const
{
    packet->write_flags("team-flags", m_flags);
    m_name.encode(packet);
    packet->write_enum("team-initial-designator", m_initial_designator);
    packet->write_enum("team-model-override", m_model_override);
    packet->write_integer("team-color-override", m_color_override, k_team_color_override_bit_count);
    packet->write_integer("team-ui-text-tint-color-override", m_ui_text_tint_color_override, k_team_color_override_bit_count);
    packet->write_integer("team-ui-bitmap-tint-color-override", m_ui_bitmap_tint_color_override, k_team_color_override_bit_count);
    packet->write_integer("fireteam-count", m_fireteam_count, k_team_fireteam_count_bit_count);
}

void c_game_engine_team_options_team::decode(c_bitstream * packet)
{
    packet->read_flags("team-flags", &m_flags);
    m_name.decode(packet);
    packet->read_enum("team-initial-designator", &m_initial_designator);
    packet->read_enum("team-model-override", &m_model_override);
    m_color_override = packet->read_integer("team-color-override", k_team_color_override_bit_count);
    m_ui_text_tint_color_override = packet->read_integer("team-ui-text-tint-color-override", k_team_color_override_bit_count);
    m_ui_bitmap_tint_color_override = packet->read_integer("team-ui-bitmap-tint-color-override", k_team_color_override_bit_count);
    m_fireteam_count = static_cast<short>(packet->read_integer("fireteam-count", k_team_fireteam_count_bit_count));
}

void c_game_engine_team_options::initialize(void)
{
    m_model_override = _game_engine_team_options_model_override_none;
    m_designator_switch_type = _game_engine_team_options_designator_switch_rotate;
    for (long team_index = 0; team_index < m_teams.get_count(); team_index++)
    {
        m_teams[team_index].initialize(team_index);
    }
}

void c_game_engine_team_options::set(c_game_engine_team_options const * options)
{
    m_model_override = options->m_model_override;
    m_designator_switch_type = options->m_designator_switch_type;
    for (long team_index = 0; team_index < m_teams.get_count(); team_index++)
    {
        m_teams[team_index].set(&options->m_teams[team_index]);
    }
}

void c_game_engine_team_options::encode(c_bitstream * packet) const
{
    packet->write_enum("model-override", m_model_override);
    packet->write_enum("designator-switch-type", m_designator_switch_type);
    for (long team_index = 0; team_index < m_teams.get_count(); team_index++)
    {
        m_teams[team_index].encode(packet);
    }
}

void c_game_engine_team_options::decode(c_bitstream * packet)
{
    packet->read_enum("model-override", &m_model_override);
    packet->read_enum("designator-switch-type", &m_designator_switch_type);
    for (long team_index = 0; team_index < m_teams.get_count(); team_index++)
    {
        m_teams[team_index].decode(packet);
    }
}

void c_game_engine_base_variant::initialize(void)
{
    content_item_metadata_set_defaults(&m_metadata);
    m_miscellaneous_options.initialize();
    m_respawn_options.initialize();
    m_social_options.initialize();
    m_map_override_options.initialize();
    m_team_options.initialize();
    m_loadout_traits.initialize();
    m_base_flags.clear();
    m_team_scoring_method = _team_scoring_method_default;
}

void c_game_engine_base_variant::validate(void)
{
    c_game_engine_base_variant local_copy;
    local_copy.initialize();
    local_copy.set(this);
    set(&local_copy);
}

void c_game_engine_base_variant::encode(c_bitstream * packet) const
{
    content_item_metadata_encode(&m_metadata, packet);
    packet->write_bool("variant-built-in", get_built_in());
    m_miscellaneous_options.encode(packet);
    m_respawn_options.encode(packet);
    packet->write_bool("social-options-observers", m_social_options.get_observers_enabled());
    packet->write_integer("social-options-team-changing", m_social_options.get_team_changing_setting(), k_team_changing_setting_bit_count);
    packet->write_bool("social-options-friendly-fire", m_social_options.get_friendly_fire_enabled());
    packet->write_bool("social-options-betrayal-booting", m_social_options.get_betrayal_booting_enabled());
    packet->write_bool("social-options-enemy-voice", m_social_options.get_enemy_voice_enabled());
    packet->write_bool("social-options-open-channel-voice", m_social_options.get_open_channel_voice_enabled());
    packet->write_bool("social-options-dead-player-voice", m_social_options.get_dead_player_voice_enabled());
    m_map_override_options.encode(packet);
    packet->write_integer("team-scoring-method", m_team_scoring_method, k_team_scoring_method_bit_count);
    get_team_options()->encode(packet);
    m_loadout_traits.encode(packet);
}

void c_game_engine_base_variant::decode(c_bitstream * packet)
{
    initialize();
    content_item_metadata_decode(packet, &m_metadata);
    set_built_in(packet->read_bool("variant-built-in"));
    m_miscellaneous_options.decode(packet);
    m_respawn_options.decode(packet);
    m_social_options.set_observers_enabled(packet->read_bool("social-options-observers"));
    m_social_options.set_team_changing_setting(static_cast<e_team_changing_type>(packet->read_integer("social-options-team-changing", k_team_changing_setting_bit_count)));
    m_social_options.set_friendly_fire_enabled(packet->read_bool("social-options-friendly-fire"));
    m_social_options.set_betrayal_booting_enabled(packet->read_bool("social-options-betrayal-booting"));
    m_social_options.set_enemy_voice_enabled(packet->read_bool("social-options-enemy-voice"));
    m_social_options.set_open_channel_voice_enabled(packet->read_bool("social-options-open-channel-voice"));
    m_social_options.set_dead_player_voice_enabled(packet->read_bool("social-options-dead-player-voice"));
    m_map_override_options.decode(packet);
    set_team_scoring_method(static_cast<e_team_scoring_method>(packet->read_integer("team-scoring-method", k_team_scoring_method_bit_count)));
    m_team_options.decode(packet);
    m_loadout_traits.decode(packet);
}

bool c_game_engine_base_variant::lossy_compare(c_game_engine_base_variant * other)
{
    bool is_equal = true;
    c_player_traits * player_traits = m_map_override_options.get_base_player_traits_writeable();
    c_player_traits * other_player_traits = other->get_map_override_options_writeable()->get_base_player_traits_writeable();
    player_traits->get_movement_traits_writeable()->set_jump_modifier(0, true);
    other_player_traits->get_movement_traits_writeable()->set_jump_modifier(0, true);
    return is_equal;
}

c_game_engine_map_override_options * c_game_engine_base_variant::get_map_override_options_writeable(void)
{
    return &m_map_override_options;
}

long c_game_engine_base_variant::get_score_to_win_round(void) const
{
    return 0;
}

void c_game_engine_base_variant::set_score_to_win_round(long score_to_win_round)
{
}

bool c_game_engine_base_variant::can_be_cast_to(e_game_engine_type type, void const ** pointer) const
{
#line 757
    assert_tag_debug_untracked_jul_11_2011(757, pointer!=NULL);
    *pointer = NULL;
    return false;
}

void c_game_engine_base_variant::custom_team_score_stats(e_multiplayer_team team_index, long old_score, long new_score) const
{
}

void c_game_engine_base_variant::set(c_game_engine_base_variant const * variant)
{
#line 776
    assert_tag_debug_untracked_jul_11_2011(776, variant!=NULL);
    set_metadata(variant->get_metadata());
    set_built_in(variant->get_built_in());
    m_miscellaneous_options.set(variant->get_miscellaneous_options());
    m_respawn_options.set(variant->get_respawn_options());
    m_social_options.set(variant->get_social_options());
    m_map_override_options.set(variant->get_map_override_options());
    m_team_options.set(variant->get_team_options());
    m_loadout_traits.set(variant->get_loadout_traits());
    set_team_scoring_method(variant->get_team_scoring_method());
}

void c_game_engine_base_variant::set_metadata(s_content_item_metadata const * metadata)
{
    m_metadata = *metadata;
    content_item_metadata_clean_strings(&m_metadata);
    set_built_in(false);
}

void c_game_engine_base_variant::set_name(wchar_t const * name)
{
    content_item_metadata_set_display_name(&m_metadata, name);
}

void c_game_engine_base_variant::set_description(wchar_t const * description)
{
    content_item_metadata_set_display_description(&m_metadata, description);
}

bool c_game_engine_base_variant::get_built_in(void) const
{
    return m_base_flags.test(_built_in_variant_bit);
}

void c_game_engine_base_variant::set_built_in(bool built_in)
{
    m_base_flags.set(_built_in_variant_bit, built_in);
}

void c_game_engine_base_variant::set_team_scoring_method(e_team_scoring_method method)
{
    if (method >= _team_scoring_method_first && method <= _team_scoring_method_last)
    {
        m_team_scoring_method = method;
    }
    else
    {
        generate_event(_event_warning, "game_engine:team_scoring: invalid team scoring method '%d'!", method);
        m_team_scoring_method = _team_scoring_method_default;
    }
}

char c_game_engine_base_variant::get_betrayal_points(void) const
{
    return 0;
}

bool c_game_engine_base_variant::scoreboard_should_show_player_rating(void) const
{
    return false;
}

/* ---------- private code */
