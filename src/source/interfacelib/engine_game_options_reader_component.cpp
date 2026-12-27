/* ---------- headers */

#include "interfacelib\engine_game_options_reader_component.h"

#include "core\corelib\cseries\cseries_macros.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_options.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_engine_game_options_reader_component_type_name = 0x00100047,
    k_engine_game_options_reader_component_category = 13,

    k_property_game_mode = 0x000E025E,
    k_property_game_engine_type = 0x000E025B,
    k_property_map_id = 0x000E03CC,
    k_property_campaign_id = 0x000E007A,
    k_property_campaign_difficulty_level = 0x000E0071,
    k_property_campaign_insertion_point = 0x000E007C,
    k_property_campaign_metagame_enabled = 0x000E0085,
    k_property_campaign_metagame_scoring = 0x000E0086,
    k_property_game_playback_type = 0x000E0260,
    k_property_is_matchmade_game = 0x000E030D
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_engine_game_options_reader_component_properties[] =
{
    {
        { k_property_game_mode, _cui_property_type_long, 2, &g_game_mode_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_engine_game_options_reader_component, c_enum<e_game_mode, char, 0, 6, s_default_enum_string_resolver>, &c_engine_game_options_reader_component::get_game_mode>,
        NULL
    },
    {
        { k_property_game_engine_type, _cui_property_type_long, 2, &g_game_engine_type_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_engine_game_options_reader_component, c_enum<e_game_engine_type, unsigned char, 0, 5, s_game_engine_type_string_resolver>, &c_engine_game_options_reader_component::get_game_engine_type>,
        NULL
    },
    {
        { k_property_map_id, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_engine_game_options_reader_component, long, &c_engine_game_options_reader_component::get_map_id>,
        NULL
    },
    {
        { k_property_campaign_id, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_engine_game_options_reader_component, long, &c_engine_game_options_reader_component::get_campaign_id>,
        NULL
    },
    {
        { k_property_campaign_difficulty_level, _cui_property_type_long, 2, &g_campaign_difficulty_level_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_engine_game_options_reader_component, c_enum<e_campaign_difficulty_level, char, -1, 4, s_default_enum_string_resolver>, &c_engine_game_options_reader_component::get_campaign_difficulty_level>,
        NULL
    },
    {
        { k_property_campaign_insertion_point, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_engine_game_options_reader_component, short, &c_engine_game_options_reader_component::get_campaign_insertion_point>,
        NULL
    },
    {
        { k_property_campaign_metagame_enabled, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_engine_game_options_reader_component, bool, &c_engine_game_options_reader_component::is_campaign_metagame_enabled>,
        NULL
    },
    {
        { k_property_campaign_metagame_scoring, _cui_property_type_long, 2, &g_campaign_metagame_scoring_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_engine_game_options_reader_component, c_enum<e_campaign_metagame_scoring, char, 0, 3, s_default_enum_string_resolver>, &c_engine_game_options_reader_component::get_campaign_metagame_scoring>,
        NULL
    },
    {
        { k_property_game_playback_type, _cui_property_type_long, 2, &g_game_playback_type_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_engine_game_options_reader_component, c_enum<e_game_playback_type, char, 0, 4, s_default_enum_string_resolver>, &c_engine_game_options_reader_component::get_game_playback_type>,
        NULL
    },
    {
        { k_property_is_matchmade_game, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_engine_game_options_reader_component, bool, &c_engine_game_options_reader_component::is_matchmade_game>,
        NULL
    }
};

s_cui_component_description const c_cui_class_component_description<c_engine_game_options_reader_component>::g_instance =
{
    NULL,
    k_engine_game_options_reader_component_type_name,
    k_engine_game_options_reader_component_category,
    cui_component_create<c_engine_game_options_reader_component>,
    cui_component_clone<c_engine_game_options_reader_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_engine_game_options_reader_component>::g_instance(
    g_engine_game_options_reader_component_properties,
    NUMBEROF(g_engine_game_options_reader_component_properties));

/* ---------- public code */

c_engine_game_options_reader_component::c_engine_game_options_reader_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_engine_game_options_reader_component>::get(),
        c_cui_class_property_table<c_engine_game_options_reader_component>::get_instance())
{
}

c_engine_game_options_reader_component::c_engine_game_options_reader_component(
    c_engine_game_options_reader_component const & other) :
    c_cui_object_component(other)
{
}

c_enum<e_game_mode, char, 0, 6, s_default_enum_string_resolver> c_engine_game_options_reader_component::get_game_mode(void) const
{
    return game_options_get()->game_mode;
}

c_enum<e_game_engine_type, unsigned char, 0, 5, s_game_engine_type_string_resolver> c_engine_game_options_reader_component::get_game_engine_type(void) const
{
    return game_engine_get_type();
}

long c_engine_game_options_reader_component::get_map_id(void) const
{
    return game_options_get()->map_id;
}

long c_engine_game_options_reader_component::get_campaign_id(void) const
{
    return game_options_get()->campaign_id;
}

c_enum<e_campaign_difficulty_level, char, -1, 4, s_default_enum_string_resolver> c_engine_game_options_reader_component::get_campaign_difficulty_level(void) const
{
    return game_options_get()->campaign_difficulty;
}

short c_engine_game_options_reader_component::get_campaign_insertion_point(void) const
{
    return game_options_get()->campaign_insertion_point;
}

bool c_engine_game_options_reader_component::is_campaign_metagame_enabled(void) const
{
    return game_options_get()->metagame_enabled;
}

c_enum<e_campaign_metagame_scoring, char, 0, 3, s_default_enum_string_resolver> c_engine_game_options_reader_component::get_campaign_metagame_scoring(void) const
{
    return game_options_get()->metagame_scoring;
}

c_enum<e_game_playback_type, char, 0, 4, s_default_enum_string_resolver> c_engine_game_options_reader_component::get_game_playback_type(void) const
{
    return static_cast<e_game_playback_type>(game_options_get()->field_F9BC);
}

bool c_engine_game_options_reader_component::is_matchmade_game(void) const
{
    return game_options_get()->matchmaking_enabled;
}

/* ---------- private code */
