/* ---------- headers */

#include "omaha\game\game_engine_traits.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_engine_traits.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_game_engine_respawn_options::set(s_game_engine_respawn_options_definition const * definition)
{
#line 31
    assert_tag_debug_untracked_jul_11_2011(31, definition!=NULL);

    set_inherit_respawn_time_enabled(TEST_BIT(definition->flags, _game_engine_respawn_options_inherit_respawn_time_bit) != 0);
    set_respawn_with_teammate_enabled(TEST_BIT(definition->flags, _game_engine_respawn_options_respawn_with_teammate_bit) != 0);
    set_respawn_at_location_enabled(TEST_BIT(definition->flags, _game_engine_respawn_options_respawn_at_location_bit) != 0);
    set_respawn_on_kills_enabled(TEST_BIT(definition->flags, _game_engine_respawn_options_respawn_on_kills_bit) != 0);
    set_lives_per_round(definition->lives_per_round);
    set_team_lives_per_round(definition->team_lives_per_round);
    set_respawn_time_seconds(definition->respawn_time_seconds);
    set_suicide_penalty_seconds(definition->suicide_penalty_seconds);
    set_betrayal_penalty_seconds(definition->betrayal_penalty_seconds);
    set_respawn_growth_seconds(definition->respawn_growth_seconds);
    set_initial_loadout_selection_time_seconds(definition->initial_loadout_selection_time_seconds);
    set_respawn_player_traits_duration_seconds(definition->respawn_player_traits_duration_seconds);
    set_respawn_player_traits(game_engine_settings_player_traits_get_by_name(definition->respawn_player_traits_name));
}

void c_game_engine_respawn_options::set_respawn_player_traits(s_game_engine_player_traits const * traits)
{
    m_respawn_player_traits.set(traits, true);
}

void c_game_engine_social_options::set(s_game_engine_social_options_definition const * definition)
{
#line 53
    assert_tag_debug_untracked_jul_11_2011(53, definition!=NULL);

    m_flags.set(_game_engine_social_options_friendly_fire_enabled_bit, TEST_BIT(definition->flags, _game_engine_social_options_definition_friendly_fire_enabled_bit) != 0);
    m_flags.set(_game_engine_social_options_betrayal_booting_enabled_bit, TEST_BIT(definition->flags, _game_engine_social_options_definition_betrayal_booting_enabled_bit) != 0);
    m_flags.set(_game_engine_social_options_enemy_voice_enabled_bit, TEST_BIT(definition->flags, _game_engine_social_options_definition_enemy_voice_enabled_bit) != 0);
    m_flags.set(_game_engine_social_options_open_channel_voice_enabled_bit, TEST_BIT(definition->flags, _game_engine_social_options_definition_open_channel_voice_enabled_bit) != 0);
    m_flags.set(_game_engine_social_options_dead_player_voice_enabled_bit, TEST_BIT(definition->flags, _game_engine_social_options_definition_dead_player_voice_enabled_bit) != 0);

    e_team_changing_type team_changing;
    if (TEST_BIT(definition->flags, _game_engine_social_options_definition_team_changing_balancing_only_bit))
    {
        team_changing = _team_changing_balancing_only;
    }
    else if (TEST_BIT(definition->flags, _game_engine_social_options_definition_team_changing_enabled_bit))
    {
        team_changing = _team_changing_enabled;
    }
    else
    {
        team_changing = _team_changing_none;
    }
    set_team_changing_setting(team_changing);
}

void c_game_engine_map_override_options::set(s_game_engine_map_override_options_definition const * definition)
{
#line 87
    assert_tag_debug_untracked_jul_11_2011(87, definition!=NULL);

    m_flags = definition->flags;
    set_base_player_traits(game_engine_settings_player_traits_get_by_name(definition->player_traits));
    set_weapon_set_absolute_index(static_cast<short>(multiplayer_get_weapon_set_index_by_name(definition->weapon_set)));
    set_vehicle_set_absolute_index(static_cast<short>(multiplayer_get_vehicle_set_index_by_name(definition->vehicle_set)));
    set_red_powerup_traits(game_engine_settings_player_traits_get_by_name(definition->red_powerup_traits));
    set_blue_powerup_traits(game_engine_settings_player_traits_get_by_name(definition->blue_powerup_traits));
    set_yellow_powerup_traits(game_engine_settings_player_traits_get_by_name(definition->yellow_powerup_traits));
    set_red_powerup_duration_seconds(definition->red_powerup_duration_seconds);
    set_blue_powerup_duration_seconds(definition->blue_powerup_duration_seconds);
    set_yellow_powerup_duration_seconds(definition->yellow_powerup_duration_seconds);
    m_pad = 0;
}

void c_game_engine_map_override_options::set_base_player_traits(s_game_engine_player_traits const * traits)
{
    m_base_player_traits.set(traits, true);
}

void c_game_engine_map_override_options::set_red_powerup_traits(s_game_engine_player_traits const * traits)
{
    m_red_powerup_traits.set(traits, true);
}

void c_game_engine_map_override_options::set_blue_powerup_traits(s_game_engine_player_traits const * traits)
{
    m_blue_powerup_traits.set(traits, true);
}

void c_game_engine_map_override_options::set_yellow_powerup_traits(s_game_engine_player_traits const * traits)
{
    m_yellow_powerup_traits.set(traits, true);
}

long c_game_engine_map_override_options::get_weapon_set(void) const
{
    return multiplayer_get_weapon_set_name(get_weapon_set_absolute_index());
}

void c_game_engine_map_override_options::set_weapon_set(long weapon_set)
{
    short index = static_cast<short>(multiplayer_get_weapon_set_index_by_name(weapon_set));
    set_weapon_set_absolute_index(index);
}

long c_game_engine_map_override_options::get_vehicle_set(void) const
{
    return multiplayer_get_vehicle_set_name(get_vehicle_set_absolute_index());
}

void c_game_engine_map_override_options::set_vehicle_set(long vehicle_set)
{
    short index = static_cast<short>(multiplayer_get_vehicle_set_index_by_name(vehicle_set));
    set_vehicle_set_absolute_index(index);
}

void c_game_engine_team_options_team::set(s_game_engine_team_options_team_definition const * definition)
{
    c_static_wchar_string<1024> name;
    game_engine_get_string(definition->name, &name);

    utf8 utf8_name[32];
    wchar_string_to_utf8_string(name, utf8_name, NUMBEROF(utf8_name), NULL);

    m_flags = definition->flags;
    m_name.clear();
    if (m_flags.test(_game_engine_team_options_team_enabled_bit))
    {
        m_name.add(utf8_name);
        m_initial_designator = definition->initial_designator;
    }
    else
    {
        m_initial_designator = _multiplayer_team_designator_none;
    }

    m_model_override = definition->model_override;
    m_color_override = definition->color_override;
    m_ui_text_tint_color_override = definition->ui_text_tint_color_override;
    m_ui_bitmap_tint_color_override = definition->ui_bitmap_tint_color_override;
    m_fireteam_count = definition->fireteam_count;
}

void c_game_engine_team_options::set(s_game_engine_team_options_definition const * definition)
{
    m_model_override = definition->model_override;
    m_designator_switch_type = definition->designator_switch_type;
    for (long index = 0; index < m_teams.get_count(); index++)
    {
        m_teams[index].set(&definition->teams[index]);
    }
}

void c_game_engine_base_variant::get_game_engine_name(c_static_wchar_string<1024> * buffer) const
{
    game_engine_get_string(get_game_engine_name_string_id(), buffer);
}

void c_game_engine_base_variant::get_game_engine_description(c_static_wchar_string<1024> * buffer) const
{
#line 196
    assert_tag_debug_untracked_jul_11_2011(196, buffer!=NULL);

    buffer->clear();

    s_game_globals * globals = scenario_try_and_get_game_globals();
    if (globals != NULL && globals->multiplayer_globals.index != NONE)
    {
        s_multiplayer_globals_definition * multiplayer_globals = static_cast<s_multiplayer_globals_definition *>(tag_get('mulg', globals->multiplayer_globals.index));
        if (multiplayer_globals->universal.count > 0)
        {
            s_multiplayer_universal_globals_definition * universal_data = static_cast<s_multiplayer_universal_globals_definition *>(tag_block_get_element_with_size(&multiplayer_globals->universal, 0, sizeof(s_multiplayer_universal_globals_definition)));
            long description_string_id = get_game_engine_default_description_string_id();
            if (description_string_id != -1)
            {
                string_list_get_interface_string(universal_data->multiplayer_text.index, description_string_id, buffer);
            }
        }
    }
}

void c_game_engine_base_variant::set(s_game_engine_base_variant_definition const * definition, e_game_engine_type game_engine_index)
{
    c_static_wchar_string<1024> name;
    c_static_wchar_string<1024> description;

#line 226
    assert_tag_debug_untracked_jul_11_2011(226, definition!=NULL);

    game_engine_get_string(definition->name, &name);
    game_engine_get_string(definition->description, &description);

    content_item_metadata_set_display_information(&m_metadata, name.get_string(), description.get_string());

    if (definition->miscellaneous_options.count > 0)
    {
        m_miscellaneous_options.set(static_cast<s_game_engine_miscellaneous_options_definition *>(tag_block_get_element_with_size(&definition->miscellaneous_options, 0, sizeof(s_game_engine_miscellaneous_options_definition))));
    }
    else
    {
        m_miscellaneous_options.initialize();
    }

    if (definition->respawn_options.count > 0)
    {
        m_respawn_options.set(static_cast<s_game_engine_respawn_options_definition *>(tag_block_get_element_with_size(&definition->respawn_options, 0, sizeof(s_game_engine_respawn_options_definition))));
    }
    else
    {
        m_respawn_options.initialize();
    }

    if (definition->social_options.count > 0)
    {
        m_social_options.set(static_cast<s_game_engine_social_options_definition *>(tag_block_get_element_with_size(&definition->social_options, 0, sizeof(s_game_engine_social_options_definition))));
    }
    else
    {
        m_social_options.initialize();
    }

    if (definition->map_override_options.count > 0)
    {
        m_map_override_options.set(static_cast<s_game_engine_map_override_options_definition *>(tag_block_get_element_with_size(&definition->map_override_options, 0, sizeof(s_game_engine_map_override_options_definition))));
    }
    else
    {
        m_map_override_options.initialize();
    }

    if (definition->team_options.count > 0)
    {
        m_team_options.set(static_cast<s_game_engine_team_options_definition *>(tag_block_get_element_with_size(&definition->team_options, 0, sizeof(s_game_engine_team_options_definition))));
    }
    else
    {
        m_team_options.initialize();
    }

    if (definition->loadout_traits.count > 0)
    {
        m_loadout_traits.set(static_cast<s_game_engine_loadout_definition *>(tag_block_get_element_with_size(&definition->loadout_traits, 0, sizeof(s_game_engine_loadout_definition))));
    }
    else
    {
        m_loadout_traits.initialize();
    }

    set_team_scoring_method(_team_scoring_method_default);
}

unsigned __int64 game_engine_variant_get_uid(c_game_engine_base_variant const * variant, unsigned int variant_size)
{
#line 298
    assert_tag_debug_untracked_jul_11_2011(298, variant);
#line 299
    assert_tag_debug_untracked_jul_11_2011(299, variant_size >= sizeof(void *));

    void const * buffer = reinterpret_cast<unsigned char const *>(variant) + sizeof(void *);
    unsigned long buffer_size = variant_size - sizeof(void *);
    union
    {
        s_network_http_request_hash value;
        unsigned __int64 uid;
    } hash;
    security_calculate_hash(buffer, buffer_size, false, &hash.value);
    return hash.uid;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- private code */
