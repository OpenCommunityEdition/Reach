/* ---------- headers */

#include "blamlib\game_engine_survival_traits.h"

#include "omaha\game\game_engine_group.h"
#include "omaha\game\game_engine_team.h"
#include "omaha\game\game_engine_traits.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

static unsigned long const k_skull_flags_value_count = c_game_engine_option<c_skull_flags_game_engine_option_metadata>::k_value_count;

/* ---------- public code */

// The inclusive upper bound FLAG(k_game_skulls_count) needs one more bit
// than the skull mask itself. The generic bitstream helper stops at 16 bits.
template<>
void c_bitstream::write_valid_index<k_skull_flags_value_count, unsigned long>(char const * name, unsigned long value)
{
    static unsigned long const k_maximum_count = k_skull_flags_value_count;
    assert_decomp(value!=NONE, BITSTREAM_H_INCLUDE_PATH, 266);
    assert_decomp(VALID_INDEX(value, k_maximum_count), BITSTREAM_H_INCLUDE_PATH, 267);
    write_integer(name, value, k_game_skulls_count + 1);
}

template<>
long c_bitstream::read_valid_index<k_skull_flags_value_count>(char const * name)
{
    static unsigned long const k_maximum_count = k_skull_flags_value_count;
    long value = read_integer(name, k_game_skulls_count + 1);
    assert_decomp(value!=NONE, BITSTREAM_H_INCLUDE_PATH, 428);
    assert_decomp(VALID_INDEX(value, k_maximum_count), BITSTREAM_H_INCLUDE_PATH, 429);
    return value;
}

long survival_wave_get_round(long wave_index)
{
    return wave_index / k_survival_waves_per_round;
}

bool survival_wave_is_bonus(long wave_index)
{
    return wave_index == k_survival_bonus_wave_index;
}

bool survival_wave_is_initial(long wave_index)
{
    return wave_index % k_survival_waves_per_round == 0 && !survival_wave_is_bonus(wave_index);
}

bool survival_wave_is_boss(long wave_index)
{
    return wave_index % k_survival_waves_per_round == k_survival_waves_per_round - 1;
}

void c_game_engine_survival_variant::set_wave_properties(s_survival_wave_properties_definition const * definition, s_survival_wave_properties * properties)
{
    static_cast<c_flags_no_init<e_survival_wave_flags, unsigned char, k_survival_wave_flag_count> &>(properties->flags) = definition->flags;
    static_cast<c_enum_no_init<e_wave_squad_advance_type, unsigned char, 0, k_wave_squad_advance_type_count> &>(properties->squad_advance_type) = definition->squad_advance_type;
    properties->squad_count.set_value(static_cast<char>(definition->possible_squads.count));
    for (long squad_index = 0; squad_index < definition->possible_squads.count; squad_index++)
    {
        long const * squad_name = static_cast<long const *>(tag_block_get_element_with_size(&definition->possible_squads, squad_index, sizeof(long)));
        properties->possible_squads[squad_index].set_value(static_cast<char>(survival_mode_find_wave_template_definition_by_name(*squad_name)));
    }
}

void c_game_engine_survival_variant::initialize(void)
{
    c_game_engine_base_variant::initialize();
    m_team_options.m_model_override = _game_engine_team_options_model_override_set_by_designator;
    m_team_options.m_designator_switch_type = _game_engine_team_options_designator_switch_none;

    long team_index = 0;
    c_game_engine_team_options_team * spartan_team = &m_team_options.m_teams[0];
    spartan_team->m_flags.clear();
    spartan_team->m_flags.set(_game_engine_team_options_team_enabled_bit, true);
    spartan_team->m_flags.set(_game_engine_team_options_team_override_color_bit, true);
    spartan_team->m_name.clear();
    spartan_team->m_model_override = _player_model_choice_spartan;
    spartan_team->m_initial_designator = _multiplayer_team_designator_defender;
    spartan_team->m_color_override = 0xFF8BA76F;
    team_index++;

    for (long elite_team_index = 0; elite_team_index < 1; elite_team_index++)
    {
        c_game_engine_team_options_team * elite_team = &m_team_options.m_teams[team_index];
        elite_team->m_flags.clear();
        elite_team->m_flags.set(_game_engine_team_options_team_enabled_bit, true);
        elite_team->m_flags.set(_game_engine_team_options_team_override_color_bit, true);
        elite_team->m_name.clear();
        elite_team->m_model_override = _player_model_choice_elite;
        elite_team->m_initial_designator = _multiplayer_team_designator_attacker;
        elite_team->m_color_override = 0xFF564B82;
        team_index++;
    }

    for (; team_index < m_team_options.m_teams.get_count(); team_index++)
    {
        c_game_engine_team_options_team * team = &m_team_options.m_teams[team_index];
        team->m_flags.clear();
    }

    for (long round_index = 0; round_index < NUMBEROF(m_rounds.m_elements); round_index++)
    {
        m_rounds[round_index].initialize();
    }
    m_bonus_round.initialize();
    m_spartan_traits.clear();
    m_elite_traits.clear();
    m_ai_traits.clear();
    for (long skull_index = 0; skull_index < NUMBEROF(m_custom_skulls.m_elements); skull_index++)
    {
        m_custom_skulls[skull_index].initialize();
    }
    m_elite_respawn_options.initialize();

    m_miscellaneous_options.set_round_limit(0);
    m_miscellaneous_options.set_round_time_limit_minutes(0);
    m_miscellaneous_options.set_teams_enabled(true);
    m_respawn_options.set_respawn_time_seconds(1);
    m_social_options.set_friendly_fire_enabled(true);
    m_social_options.set_betrayal_booting_enabled(true);
    m_social_options.set_enemy_voice_enabled(true);
    m_social_options.set_open_channel_voice_enabled(true);
    m_social_options.set_dead_player_voice_enabled(true);
    set_enable_scenario_hazards(true);
    set_enable_weapon_drops(true);
    set_enable_ammo_crates(true);
    set_bonus_lives_awarded(1);
    set_bonus_target(10000);
    set_bonus_lives_on_elite_player_death(1);
    set_shared_team_life_count(7);
    m_elite_respawn_options.set_lives_per_round(0);
    m_elite_respawn_options.set_respawn_time_seconds(10);
    m_elite_respawn_options.set_suicide_penalty_seconds(5);
    m_elite_respawn_options.set_betrayal_penalty_seconds(5);
}

void c_game_engine_survival_variant::set_bonus_lives_awarded(char lives)
{
    m_bonus_lives_awarded.set_value(lives);
}

void c_game_engine_survival_variant::set_bonus_target(short target)
{
    m_bonus_target.set_value(target);
}

void c_game_engine_survival_variant::set_shared_team_life_count(short count)
{
    m_shared_team_life_count.set_value(count);
}

void c_game_engine_survival_variant::set_bonus_lives_on_elite_player_death(short lives)
{
    m_bonus_lives_on_elite_player_death.set_value(lives);
}

void c_game_engine_survival_variant::set_enable_scenario_hazards(bool enabled)
{
    m_flags.set(_survival_variant_enable_scenario_hazards_bit, enabled);
}

void c_game_engine_survival_variant::set_enable_weapon_drops(bool enabled)
{
    m_flags.set(_survival_variant_enable_weapon_drops_bit, enabled);
}

void c_game_engine_survival_variant::set_enable_ammo_crates(bool enabled)
{
    m_flags.set(_survival_variant_enable_ammo_crates_bit, enabled);
}

void c_game_engine_survival_variant::set(s_game_engine_survival_variant_definition const * definition)
{
    c_game_engine_base_variant::set(definition, _game_engine_type_survival);
    static_cast<c_flags_no_init<e_survival_variant_flags, unsigned char, k_survival_variant_flag_count> &>(m_flags) = definition->survival.flags;
    m_bonus_lives_awarded.set_value(definition->survival.bonus_lives_awarded);
    m_bonus_lives_on_elite_player_death.set_value(definition->survival.bonus_lives_on_elite_player_death);
    m_bonus_target.set_value(definition->survival.bonus_target);
    m_extra_life_score_target.set_value(definition->survival.extra_life_score_target);
    m_set_count.set_value(definition->survival.set_count);
    m_shared_team_life_count.set_value(definition->survival.shared_team_life_count);
    m_elite_life_count.set_value(definition->survival.elite_life_count);
    m_maximum_lives.set_value(definition->survival.maximum_lives);
    m_generator_count.set_value(definition->survival.generator_count);
    m_campaign_difficulty_level.set_value(definition->survival.campaign_difficulty_level);

    if (definition->survival.elite_respawn_options.count > 0)
    {
        m_elite_respawn_options.set(static_cast<s_game_engine_respawn_options_definition const *>(
            tag_block_get_element_with_size(&definition->survival.elite_respawn_options, 0, sizeof(s_game_engine_respawn_options_definition))));
    }
    else
    {
        m_elite_respawn_options.initialize();
    }

    for (long round_index = 0; round_index < definition->survival.rounds.count; round_index++)
    {
        s_survival_round_properties_definition const * round_definition = static_cast<s_survival_round_properties_definition const *>(
            tag_block_get_element_with_size(&definition->survival.rounds, round_index, sizeof(s_survival_round_properties_definition)));
        m_rounds[round_index].skull_flags.set_value(round_definition->skull_flags.get_unsafe());
        {
            s_survival_wave_properties_definition const * source = &round_definition->initial_wave;
            s_survival_wave_properties * destination = &m_rounds[round_index].initial_wave;
            set_wave_properties(source, destination);
        }
        {
            s_survival_wave_properties_definition const * source = &round_definition->primary_wave;
            s_survival_wave_properties * destination = &m_rounds[round_index].primary_wave;
            set_wave_properties(source, destination);
        }
        {
            s_survival_wave_properties_definition const * source = &round_definition->boss_wave;
            s_survival_wave_properties * destination = &m_rounds[round_index].boss_wave;
            set_wave_properties(source, destination);
        }
    }
    {
        s_survival_bonus_round_properties_definition const * source = &definition->survival.bonus_round;
        s_survival_bonus_round_properties * destination = &m_bonus_round;
        destination->duration_seconds.set_value(source->duration_seconds);
        destination->skull_flags.set_value(source->skull_flags.get_unsafe());
        set_wave_properties(&source->wave, &destination->wave);
    }
    set_spartan_traits(game_engine_settings_player_traits_get_by_name(definition->survival.spartan_traits_name));
    set_elite_traits(game_engine_settings_player_traits_get_by_name(definition->survival.elite_traits_name));
    set_ai_traits(game_engine_settings_ai_traits_get_by_name(definition->survival.ai_traits_name));
    for (long skull_index = 0; skull_index < MIN(definition->survival.custom_skulls.count, NUMBEROF(m_custom_skulls.m_elements)); skull_index++)
    {
        s_custom_skull_definition const * skull_definition = static_cast<s_custom_skull_definition const *>(
            tag_block_get_element_with_size(&definition->survival.custom_skulls, skull_index, sizeof(s_custom_skull_definition)));
        m_custom_skulls[skull_index].set(skull_definition);
    }
}

void c_game_engine_survival_variant::set_spartan_traits(s_game_engine_player_traits const * traits)
{
    m_spartan_traits.set(traits, true);
}

void c_game_engine_survival_variant::set_elite_traits(s_game_engine_player_traits const * traits)
{
    m_elite_traits.set(traits, true);
}

void c_game_engine_survival_variant::set_ai_traits(s_game_engine_ai_traits const * traits)
{
    m_ai_traits.set(traits, true);
}

void c_game_engine_survival_variant::encode(c_bitstream * packet) const
{
    c_game_engine_base_variant::encode(packet);
    packet->write_flags("m_variant_flags", m_flags);
    m_campaign_difficulty_level.encode(packet);
    m_set_count.encode(packet);
    m_bonus_lives_awarded.encode(packet);
    m_bonus_target.encode(packet);
    m_bonus_lives_on_elite_player_death.encode(packet);
    m_shared_team_life_count.encode(packet);
    m_elite_life_count.encode(packet);
    m_extra_life_score_target.encode(packet);
    m_maximum_lives.encode(packet);
    m_generator_count.encode(packet);
    m_spartan_traits.encode(packet);
    m_elite_traits.encode(packet);
    m_ai_traits.encode(packet);
    for (long skull_index = 0; skull_index < NUMBEROF(m_custom_skulls.m_elements); skull_index++)
    {
        m_custom_skulls[skull_index].encode(packet);
    }
    m_elite_respawn_options.encode(packet);
    for (long round_index = 0; round_index < NUMBEROF(m_rounds.m_elements); round_index++)
    {
        m_rounds[round_index].encode(packet);
    }
    m_bonus_round.encode(packet);
}

void c_game_engine_survival_variant::decode(c_bitstream * packet)
{
    c_game_engine_base_variant::decode(packet);
    packet->read_flags("m_variant_flags", &m_flags);
    m_campaign_difficulty_level.decode(packet);
    m_set_count.decode(packet);
    m_bonus_lives_awarded.decode(packet);
    m_bonus_target.decode(packet);
    m_bonus_lives_on_elite_player_death.decode(packet);
    m_shared_team_life_count.decode(packet);
    m_elite_life_count.decode(packet);
    m_extra_life_score_target.decode(packet);
    m_maximum_lives.decode(packet);
    m_generator_count.decode(packet);
    m_spartan_traits.decode(packet);
    m_elite_traits.decode(packet);
    m_ai_traits.decode(packet);
    for (long skull_index = 0; skull_index < NUMBEROF(m_custom_skulls.m_elements); skull_index++)
    {
        m_custom_skulls[skull_index].decode(packet);
    }
    m_elite_respawn_options.decode(packet);
    for (long round_index = 0; round_index < NUMBEROF(m_rounds.m_elements); round_index++)
    {
        m_rounds[round_index].decode(packet);
    }
    m_bonus_round.decode(packet);
}

c_game_engine_respawn_options const * c_game_engine_survival_variant::get_team_respawn_options(e_multiplayer_team team) const
{
    return game_engine_team_index_to_team_designator(team) == _multiplayer_team_designator_attacker ? &m_elite_respawn_options : &m_respawn_options;
}

c_game_engine_respawn_options const * c_game_engine_survival_variant::get_team_respawn_options(e_campaign_team team) const
{
    return team == _campaign_team_covenant_player ? &m_elite_respawn_options : &m_respawn_options;
}

s_survival_wave_properties const * c_game_engine_survival_variant::get_wave_properties(long wave_index) const
{
    s_survival_wave_properties const * properties = NULL;
    if (survival_wave_is_initial(wave_index))
    {
        properties = &m_rounds[survival_wave_get_round(wave_index)].initial_wave;
    }
    else if (survival_wave_is_boss(wave_index))
    {
        properties = &m_rounds[survival_wave_get_round(wave_index)].boss_wave;
    }
    else if (survival_wave_is_bonus(wave_index))
    {
        properties = &m_bonus_round.wave;
    }
    else
    {
        properties = &m_rounds[survival_wave_get_round(wave_index)].primary_wave;
    }
    return properties;
}

s_survival_wave_properties * c_game_engine_survival_variant::get_wave_properties_writeable(long wave_index)
{
    s_survival_wave_properties * properties = NULL;
    if (survival_wave_is_initial(wave_index))
    {
        properties = &m_rounds[survival_wave_get_round(wave_index)].initial_wave;
    }
    else if (survival_wave_is_boss(wave_index))
    {
        properties = &m_rounds[survival_wave_get_round(wave_index)].boss_wave;
    }
    else if (survival_wave_is_bonus(wave_index))
    {
        properties = &m_bonus_round.wave;
    }
    else
    {
        properties = &m_rounds[survival_wave_get_round(wave_index)].primary_wave;
    }
    return properties;
}

void s_custom_skull::initialize(void)
{
    m_spartan_traits.clear();
    m_elite_traits.clear();
    m_ai_traits.clear();
}

void s_custom_skull::set(s_custom_skull_definition const * definition)
{
    m_spartan_traits.set(game_engine_settings_player_traits_get_by_name(definition->spartan_traits_name), true);
    m_elite_traits.set(game_engine_settings_player_traits_get_by_name(definition->elite_traits_name), true);
    m_ai_traits.set(game_engine_settings_ai_traits_get_by_name(definition->ai_traits_name), true);
}

void s_custom_skull::encode(c_bitstream * packet) const
{
    m_spartan_traits.encode(packet);
    m_elite_traits.encode(packet);
    m_ai_traits.encode(packet);
}

void s_custom_skull::decode(c_bitstream * packet)
{
    m_spartan_traits.decode(packet);
    m_elite_traits.decode(packet);
    m_ai_traits.decode(packet);
}

void s_survival_wave_properties::initialize(void)
{
    flags.clear();
    squad_advance_type = _wave_squad_advance_type_random;
    squad_count.set_value(0);
    for (long squad_index = 0; squad_index < NUMBEROF(possible_squads); squad_index++)
    {
        possible_squads[squad_index].set_value(0);
    }
}

void s_survival_wave_properties::encode(c_bitstream * packet) const
{
    packet->write_flags("wave_flags", flags);
    packet->write_enum("wave_squad_advance_type", squad_advance_type);
    squad_count.encode(packet);
    for (long squad_index = 0; squad_index < NUMBEROF(possible_squads); squad_index++)
    {
        possible_squads[squad_index].encode(packet);
    }
}

void s_survival_wave_properties::decode(c_bitstream * packet)
{
    packet->read_flags("wave_flags", &flags);
    packet->read_enum("wave_squad_advance_type", &squad_advance_type);
    squad_count.decode(packet);
    for (long squad_index = 0; squad_index < NUMBEROF(possible_squads); squad_index++)
    {
        possible_squads[squad_index].decode(packet);
    }
}

void s_survival_round_properties::initialize(void)
{
    skull_flags.set_value(0);
    initial_wave.initialize();
    primary_wave.initialize();
    boss_wave.initialize();
}

void s_survival_round_properties::encode(c_bitstream * packet) const
{
    skull_flags.encode(packet);
    initial_wave.encode(packet);
    primary_wave.encode(packet);
    boss_wave.encode(packet);
}

void s_survival_round_properties::decode(c_bitstream * packet)
{
    skull_flags.decode(packet);
    initial_wave.decode(packet);
    primary_wave.decode(packet);
    boss_wave.decode(packet);
}

void s_survival_bonus_round_properties::initialize(void)
{
    duration_seconds.set_value(0);
    skull_flags.set_value(0);
    wave.initialize();
}

void s_survival_bonus_round_properties::encode(c_bitstream * packet) const
{
    duration_seconds.encode(packet);
    skull_flags.encode(packet);
    wave.encode(packet);
}

void s_survival_bonus_round_properties::decode(c_bitstream * packet)
{
    duration_seconds.decode(packet);
    skull_flags.decode(packet);
    wave.decode(packet);
}

void s_survival_set_properties::initialize(void)
{
    skull_flags.set_value(0);
}

void s_survival_set_properties::encode(c_bitstream * packet) const
{
    skull_flags.encode(packet);
}

void s_survival_set_properties::decode(c_bitstream * packet)
{
    skull_flags.decode(packet);
}

char const * s_survival_wave_properties::c_wave_squad_count_game_engine_option_metadata::get_name(void)
{
    return "\"wave-squad-count\"";
}

char const * s_survival_wave_properties::c_possible_wave_squad_game_engine_option_metadata::get_name(void)
{
    return "\"possible-wave-squad\"";
}

char const * c_skull_flags_game_engine_option_metadata::get_name(void)
{
    return "\"skull-flags\"";
}

char const * s_survival_bonus_round_properties::c_duration_seconds_game_engine_option_metadata::get_name(void)
{
    return "\"duration-seconds\"";
}

char const * c_game_engine_survival_variant::c_campaign_difficulty_level_game_engine_option_metadata::get_name(void)
{
    return "\"campaign-difficulty-level\"";
}

char const * c_game_engine_survival_variant::c_set_count_game_engine_option_metadata::get_name(void)
{
    return "\"set-count\"";
}

char const * c_game_engine_survival_variant::c_bonus_lives_awarded_game_engine_option_metadata::get_name(void)
{
    return "\"bonus-lives-awarded\"";
}

char const * c_game_engine_survival_variant::c_bonus_target_game_engine_option_metadata::get_name(void)
{
    return "\"bonus-target\"";
}

char const * c_game_engine_survival_variant::c_bonus_lives_on_elite_player_death_game_engine_option_metadata::get_name(void)
{
    return "\"bonus-lives-on-elite-player-death\"";
}

char const * c_game_engine_survival_variant::c_shared_team_life_count_game_engine_option_metadata::get_name(void)
{
    return "\"shared-team-life-count\"";
}

char const * c_game_engine_survival_variant::c_elite_life_count_game_engine_option_metadata::get_name(void)
{
    return "\"elite-life-count\"";
}

char const * c_game_engine_survival_variant::c_extra_life_score_target_game_engine_option_metadata::get_name(void)
{
    return "\"extra-life-score-target\"";
}

char const * c_game_engine_survival_variant::c_maximum_lives_game_engine_option_metadata::get_name(void)
{
    return "\"maximum-lives\"";
}

char const * c_game_engine_survival_variant::c_generator_count_game_engine_option_metadata::get_name(void)
{
    return "\"generator-count\"";
}
