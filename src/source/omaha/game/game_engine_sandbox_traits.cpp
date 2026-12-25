/* ---------- headers */

#include "omaha\game\game_engine_sandbox_traits.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\game\game_engine_group.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

static long const k_sandbox_name_string_id = 0x0323;
static long const k_sandbox_description_string_id = 0x0324;

/* ---------- definitions */

/* ---------- prototypes */

static bool player_traits_valid(c_player_traits const * traits);
static short respawn_time_preset_to_seconds(short enum_value);

/* ---------- globals */

/* ---------- public code */

long c_game_engine_sandbox_variant::get_game_engine_name_string_id(void) const
{
    return k_sandbox_name_string_id;
}

long c_game_engine_sandbox_variant::get_game_engine_default_description_string_id(void) const
{
    return k_sandbox_description_string_id;
}

void c_game_engine_sandbox_variant::initialize(void)
{
    c_game_engine_custom_variant::initialize();

    m_flags.clear();
    set_edit_mode(_sandbox_edit_mode_all_players);
    set_respawn_time(k_default_sandbox_respawn_time);
    set_open_channel_voice(k_default_sandbox_open_channel_voice);
    m_player_traits.clear();

    m_social_options.set_observers_enabled(false);
    m_miscellaneous_options.set_round_limit(1);
    m_miscellaneous_options.set_round_time_limit_minutes(0);
    m_miscellaneous_options.set_teams_enabled(true);
    m_respawn_options.set_initial_loadout_selection_time_seconds(0);
}

void c_game_engine_sandbox_variant::set_open_channel_voice(bool enabled)
{
    m_flags.set(_sandbox_variant_open_channel_voice_bit, enabled);
}

void c_game_engine_sandbox_variant::validate(void)
{
    if (!is_valid())
    {
        generate_event(_event_error, "sandbox:variant was not valid, nuking.");
        initialize();
    }
}

bool c_game_engine_sandbox_variant::is_valid(void) const
{
    bool valid = c_game_engine_custom_variant::is_valid();
    valid = valid && m_flags.valid();
    valid = valid && m_edit_mode.in_range();
    valid = valid && player_traits_valid(&m_player_traits);
    valid = valid && IN_RANGE_INCLUSIVE(m_respawn_time, k_minimum_sandbox_respawn_time, k_maximum_sandbox_respawn_time);
    return valid;
}

bool c_player_traits::equivalent(c_player_traits const * other) const
{
    return get_shield_vitality_traits()->equivalent(other->get_shield_vitality_traits()) &&
        get_weapons_traits()->equivalent(other->get_weapons_traits()) &&
        get_movement_traits()->equivalent(other->get_movement_traits()) &&
        get_appearance_traits()->equivalent(other->get_appearance_traits()) &&
        get_sensor_traits()->equivalent(other->get_sensor_traits());
}

bool c_player_trait_shield_vitality::equivalent(c_player_trait_shield_vitality const * other) const
{
    return get_damage_resistance_percentage_setting() == other->get_damage_resistance_percentage_setting() &&
        get_body_recharge_rate_percentage_setting() == other->get_body_recharge_rate_percentage_setting() &&
        get_shield_recharge_rate_percentage_setting() == other->get_shield_recharge_rate_percentage_setting() &&
        get_overshield_recharge_rate_percentage_setting() == other->get_overshield_recharge_rate_percentage_setting() &&
        get_vampirism_percentage_setting() == other->get_vampirism_percentage_setting() &&
        get_headshot_immunity_setting() == other->get_headshot_immunity_setting() &&
        get_body_multiplier_setting() == other->get_body_multiplier_setting() &&
        get_shield_multiplier_setting() == other->get_shield_multiplier_setting() &&
        get_assassination_immunity_setting() == other->get_assassination_immunity_setting() &&
        get_deathless_setting() == other->get_deathless_setting();
}

bool c_player_trait_appearance::equivalent(c_player_trait_appearance const * other) const
{
    return get_active_camo_setting() == other->get_active_camo_setting() &&
        get_waypoint_setting() == other->get_waypoint_setting() &&
        get_gamertag_setting() == other->get_gamertag_setting() &&
        get_aura_setting() == other->get_aura_setting() &&
        get_forced_change_color_setting() == other->get_forced_change_color_setting();
}

bool c_player_trait_sensors::equivalent(c_player_trait_sensors const * other) const
{
    return get_motion_tracker_setting() == other->get_motion_tracker_setting() &&
        get_motion_tracker_range_setting() == other->get_motion_tracker_range_setting() &&
        get_directional_damage_setting() == other->get_directional_damage_setting();
}

void c_game_engine_sandbox_variant::set(c_game_engine_sandbox_variant const * variant)
{
    c_game_engine_base_variant::set(variant);

    m_flags = variant->m_flags;
    set_edit_mode(variant->get_edit_mode());
    set_respawn_time(variant->get_respawn_time());
    set_player_traits(variant->get_player_traits());
}

short c_game_engine_sandbox_variant::get_respawn_time(void) const
{
    return m_respawn_time;
}

void c_game_engine_sandbox_variant::set_player_traits(c_player_traits const * traits)
{
    m_player_traits.set(traits, true);
}

void c_game_engine_sandbox_variant::set(s_game_engine_sandbox_variant_definition const * variant_definition)
{
    c_game_engine_base_variant::set(variant_definition, _game_engine_type_campaign);

    m_flags.set_unsafe(static_cast<unsigned char>(variant_definition->flags));
    set_edit_mode(static_cast<e_sandbox_edit_mode_settings>(variant_definition->edit_mode));
    set_respawn_time(respawn_time_preset_to_seconds(variant_definition->respawn_time));
    set_player_traits(game_engine_settings_player_traits_get_by_name(variant_definition->player_traits));
}

void c_game_engine_sandbox_variant::set_player_traits(s_game_engine_player_traits const * traits)
{
    m_player_traits.set(traits, true);
}

void c_game_engine_sandbox_variant::encode(c_bitstream * packet) const
{
    c_game_engine_custom_variant::encode(packet);

    packet->write_flags("flags", m_flags);
    packet->write_integer("sandbox-edit-mode", get_edit_mode(), k_sandbox_edit_mode_bit_count);
    packet->write_integer("sandbox-respawn-time", get_respawn_time(), k_sandbox_respawn_time_bit_count);
    get_player_traits()->encode(packet);
}

void c_game_engine_sandbox_variant::decode(c_bitstream * packet)
{
    initialize();

    c_game_engine_custom_variant::decode(packet);

    packet->read_flags("flags", &m_flags);
    set_edit_mode(static_cast<e_sandbox_edit_mode_settings>(packet->read_integer("sandbox-edit-mode", k_sandbox_edit_mode_bit_count)));
    set_respawn_time(static_cast<short>(packet->read_integer("sandbox-respawn-time", k_sandbox_respawn_time_bit_count)));
    get_player_traits_writeable()->decode(packet);
}

c_player_traits * c_game_engine_sandbox_variant::get_player_traits_writeable(void)
{
    return &m_player_traits;
}

void c_game_engine_sandbox_variant::set_edit_mode(e_sandbox_edit_mode_settings value)
{
    if (VALID_INDEX(value, k_number_of_sandbox_edit_mode_settings))
    {
        m_edit_mode = value;
    }
    else
    {
        generate_event(_event_warning, "game_engine:sandbox: invalid edit_mode setting '%d' outside range '[0, %d)'!", value, k_number_of_sandbox_edit_mode_settings);
        m_edit_mode = _sandbox_edit_mode_all_players;
    }
}

void c_game_engine_sandbox_variant::set_respawn_time(short value)
{
    if (IN_RANGE_INCLUSIVE(value, k_minimum_sandbox_respawn_time, k_maximum_sandbox_respawn_time))
    {
        m_respawn_time = value;
    }
    else
    {
        generate_event(_event_warning, "game_engine:sandbox: invalid respawn_time setting '%d' outside range '[%d, %d]'!", value, k_minimum_sandbox_respawn_time, k_maximum_sandbox_respawn_time);
        m_respawn_time = k_default_sandbox_respawn_time;
    }
}

void sandbox_load_label_strings_from_megalo_engine(char const * name)
{
}

/* ---------- private code */

static bool player_traits_valid(c_player_traits const * traits)
{
    c_player_traits validated_traits;
    validated_traits.set(traits, true);
    return validated_traits.equivalent(traits);
}

static short respawn_time_preset_to_seconds(short enum_value)
{
    static short const k_respawn_time_presets[s_game_engine_sandbox_variant_definition::k_number_of_sandbox_respawn_time_presets] = { 0, 3, 4, 5, 6, 7, 8, 9, 10, 15, 30, 60 };

    assert_decomp(
        VALID_INDEX(enum_value,s_game_engine_sandbox_variant_definition::k_number_of_sandbox_respawn_time_presets),
        "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_engine_sandbox_traits.cpp",
        39);

    return k_respawn_time_presets[enum_value];
}
