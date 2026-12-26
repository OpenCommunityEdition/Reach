#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_mode_definitions.cpp"

/* ---------- headers */

#include "omaha\game\game_mode_definitions.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\game\game.h"
#include "omaha\game\game_options.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\main\main_game.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_group_series.h"
#include "omaha\tag_files\tag_struct_fixup.h"
#include "omaha\units\units.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_game_mode_flags debug_game_mode_flags;

/* ---------- public code */

bool test_game_type_player_count(e_game_type_player_count game_type_player_count, long player_count)
{
    bool result = true;

    switch (game_type_player_count)
    {
    case _game_type_player_count_solo:
        result = player_count == 1;
        break;
    case _game_type_player_count_four_players:
        result = player_count == 4;
        break;
    case _game_type_player_count_coop:
        result = player_count > 1;
        break;
    }

    return result;
}

bool test_allowed_game_mode_flags(s_game_mode_flags const & game_mode_flags)
{
    bool allowed = true;

    if (!game_mode_flags.game_types.is_clear())
    {
        if (!debug_game_mode_flags.game_types.is_clear())
        {
            allowed &= (debug_game_mode_flags.game_types.get_unsafe() & game_mode_flags.game_types.get_unsafe()) != 0;
        }
        else if (game_is_campaign())
        {
            allowed &= game_mode_flags.game_types.test(_game_type_campaign);
        }
        else if (game_is_survival())
        {
            allowed &= game_mode_flags.game_types.test(_game_type_firefight);
        }
        else if (game_is_multiplayer())
        {
            allowed &= game_mode_flags.game_types.test(_game_type_multiplayer);
        }
    }

    if (!game_mode_flags.activity_types.is_clear())
    {
        if (!debug_game_mode_flags.activity_types.is_clear())
        {
            allowed &= (debug_game_mode_flags.activity_types.get_unsafe() & game_mode_flags.activity_types.get_unsafe()) != 0;
        }
        else if (game_options_get()->matchmaking_enabled)
        {
            allowed &= game_mode_flags.activity_types.test(_game_activity_type_matchmaking);
        }
        else
        {
            allowed &= game_mode_flags.activity_types.test(_game_activity_type_custom_game);
        }
    }

    if (game_mode_flags.player_count != _game_type_player_count_any)
    {
        if (debug_game_mode_flags.player_count != _game_type_player_count_any)
        {
            allowed &= debug_game_mode_flags.player_count == game_mode_flags.player_count;
        }
        else
        {
            allowed &= test_game_type_player_count(game_mode_flags.player_count, players_get_active_and_in_game_count(false));
        }
    }

    if (!game_mode_flags.difficulty_levels.is_clear())
    {
        if (!debug_game_mode_flags.difficulty_levels.is_clear())
        {
            allowed &= (debug_game_mode_flags.difficulty_levels.get_unsafe() & game_mode_flags.difficulty_levels.get_unsafe()) != 0;
        }
        else
        {
            allowed &= game_mode_flags.difficulty_levels.test(game_difficulty_level_get());
        }
    }

    return allowed;
}

bool test_disallowed_game_mode_flags(s_game_mode_flags const & game_mode_flags)
{
    bool disallowed = false;

    if (!game_mode_flags.game_types.is_clear())
    {
        if (!debug_game_mode_flags.game_types.is_clear())
        {
            disallowed &= (debug_game_mode_flags.game_types.get_unsafe() & game_mode_flags.game_types.get_unsafe()) != 0;
        }
        else if (game_is_campaign())
        {
            disallowed |= game_mode_flags.game_types.test(_game_type_campaign);
        }
        else if (game_is_survival())
        {
            disallowed |= game_mode_flags.game_types.test(_game_type_firefight);
        }
        else if (game_is_multiplayer())
        {
            disallowed |= game_mode_flags.game_types.test(_game_type_multiplayer);
        }
    }

    if (!game_mode_flags.activity_types.is_clear())
    {
        if (!debug_game_mode_flags.activity_types.is_clear())
        {
            disallowed &= (debug_game_mode_flags.activity_types.get_unsafe() & game_mode_flags.activity_types.get_unsafe()) != 0;
        }
        else if (game_options_get()->matchmaking_enabled)
        {
            disallowed |= game_mode_flags.activity_types.test(_game_activity_type_matchmaking);
        }
        else
        {
            disallowed |= game_mode_flags.activity_types.test(_game_activity_type_custom_game);
        }
    }

    if (game_mode_flags.player_count != _game_type_player_count_any)
    {
        if (debug_game_mode_flags.player_count != _game_type_player_count_any)
        {
            disallowed &= debug_game_mode_flags.player_count == game_mode_flags.player_count;
        }
        else
        {
            disallowed |= test_game_type_player_count(game_mode_flags.player_count, players_get_active_and_in_game_count(false));
        }
    }

    if (!game_mode_flags.difficulty_levels.is_clear())
    {
        if (!debug_game_mode_flags.difficulty_levels.is_clear())
        {
            disallowed |= (debug_game_mode_flags.difficulty_levels.get_unsafe() & game_mode_flags.difficulty_levels.get_unsafe()) != 0;
        }
        else
        {
            disallowed |= game_mode_flags.difficulty_levels.test(game_difficulty_level_get());
        }
    }

    return disallowed;
}

void debug_game_mode_flags_force_campaign(void)
{
    debug_game_mode_flags.game_types.clear();
    debug_game_mode_flags.game_types.set(_game_type_campaign, true);
}

void debug_game_mode_flags_force_survival(void)
{
    debug_game_mode_flags.game_types.clear();
    debug_game_mode_flags.game_types.set(_game_type_firefight, true);
}

void debug_game_mode_flags_force_multiplayer(void)
{
    debug_game_mode_flags.game_types.clear();
    debug_game_mode_flags.game_types.set(_game_type_multiplayer, true);
}

void debug_game_mode_flags_force_matchmaking(void)
{
    debug_game_mode_flags.activity_types.clear();
    debug_game_mode_flags.activity_types.set(_game_activity_type_matchmaking, true);
}

void debug_game_mode_flags_force_custom_games(void)
{
    debug_game_mode_flags.activity_types.clear();
    debug_game_mode_flags.activity_types.set(_game_activity_type_custom_game, true);
}

void debug_game_mode_flags_force_solo(void)
{
    debug_game_mode_flags.player_count = _game_type_player_count_solo;
}

void debug_game_mode_flags_force_four_player_coop(void)
{
    debug_game_mode_flags.player_count = _game_type_player_count_four_players;
}

void debug_game_mode_flags_force_coop(void)
{
    debug_game_mode_flags.player_count = _game_type_player_count_coop;
}

void debug_game_mode_flags_force_difficulty(e_campaign_difficulty_level difficulty_level)
{
    debug_game_mode_flags.difficulty_levels.clear();
    debug_game_mode_flags.difficulty_levels.set(difficulty_level, true);
}

void version_old_allowed_game_type_flags_to_new_flags(
    c_flags<e_game_type_legacy, unsigned char, k_game_type_legacy_count, s_default_enum_string_resolver> const * old_game_type_flags,
    long old_player_count,
    c_flags<e_campaign_difficulty_level, unsigned char, k_campaign_difficulty_levels_count, s_default_enum_string_resolver> const * old_difficulty_flags,
    s_game_mode_flags * out_game_mode_flags)
{
#line 305
    assert_tag_debug_untracked_jul_11_2011(305, out_game_mode_flags);

    out_game_mode_flags->game_types.clear();
    out_game_mode_flags->activity_types.clear();
    out_game_mode_flags->player_count = _game_type_player_count_any;
    out_game_mode_flags->difficulty_levels.clear();

    if (old_player_count != 0)
    {
        if (old_player_count == 1)
        {
            out_game_mode_flags->player_count = _game_type_player_count_solo;
        }
        else if (old_player_count == 4)
        {
            out_game_mode_flags->player_count = _game_type_player_count_four_players;
        }
    }

    if (old_difficulty_flags != NULL)
    {
        out_game_mode_flags->difficulty_levels = *old_difficulty_flags;
    }

    if (old_game_type_flags != NULL)
    {
        if (old_game_type_flags->test(_game_type_legacy_campaign_solo))
        {
            out_game_mode_flags->game_types.set(_game_type_campaign, true);
            out_game_mode_flags->activity_types.set(_game_activity_type_matchmaking, !old_game_type_flags->test(_game_type_legacy_custom_game));
        }

        if (old_game_type_flags->test(_game_type_legacy_campaign_coop))
        {
            out_game_mode_flags->game_types.set(_game_type_campaign, true);
        }

        if (old_game_type_flags->test(_game_type_legacy_firefight))
        {
            out_game_mode_flags->game_types.set(_game_type_firefight, true);
            out_game_mode_flags->activity_types.set(_game_activity_type_matchmaking, !old_game_type_flags->test(_game_type_legacy_custom_game));
        }

        if (old_game_type_flags->test(_game_type_legacy_custom_game))
        {
            out_game_mode_flags->activity_types.set(_game_activity_type_custom_game, true);
        }

        if (old_game_type_flags->test(_game_type_legacy_matchmaking_arena) ||
            old_game_type_flags->test(_game_type_legacy_matchmaking_invasion) ||
            old_game_type_flags->test(_game_type_legacy_matchmaking_bungie))
        {
            out_game_mode_flags->game_types.set(_game_type_multiplayer, true);
            out_game_mode_flags->activity_types.set(_game_activity_type_matchmaking, true);
        }
    }
}

void version_old_disallowed_game_type_flags_to_new_flags(
    c_flags<e_game_type_legacy, unsigned char, k_game_type_legacy_count, s_default_enum_string_resolver> const * old_game_type_flags,
    long old_player_count,
    c_flags<e_campaign_difficulty_level, unsigned char, k_campaign_difficulty_levels_count, s_default_enum_string_resolver> const * old_difficulty_flags,
    s_game_mode_flags * out_game_mode_flags)
{
#line 374
    assert_tag_debug_untracked_jul_11_2011(374, out_game_mode_flags);

    out_game_mode_flags->game_types.clear();
    out_game_mode_flags->activity_types.clear();
    out_game_mode_flags->player_count = _game_type_player_count_any;
    out_game_mode_flags->difficulty_levels.clear();

    if (old_player_count != 0)
    {
        if (old_player_count == 1)
        {
            out_game_mode_flags->player_count = _game_type_player_count_solo;
        }
        else if (old_player_count == 4)
        {
            out_game_mode_flags->player_count = _game_type_player_count_four_players;
        }
    }

    if (old_difficulty_flags != NULL)
    {
        out_game_mode_flags->difficulty_levels = *old_difficulty_flags;
    }

    if (old_game_type_flags != NULL)
    {
        if (old_game_type_flags->test(_game_type_legacy_campaign_solo))
        {
            out_game_mode_flags->game_types.set(_game_type_campaign, true);
        }

        if (old_game_type_flags->test(_game_type_legacy_campaign_coop))
        {
            out_game_mode_flags->game_types.set(_game_type_campaign, true);
        }

        if (old_game_type_flags->test(_game_type_legacy_firefight))
        {
            out_game_mode_flags->game_types.set(_game_type_firefight, true);
        }

        if (old_game_type_flags->test(_game_type_legacy_firefight) &&
            old_game_type_flags->test(_game_type_legacy_matchmaking_arena) &&
            old_game_type_flags->test(_game_type_legacy_matchmaking_invasion) &&
            old_game_type_flags->test(_game_type_legacy_matchmaking_bungie))
        {
            out_game_mode_flags->activity_types.set(_game_activity_type_matchmaking, true);
        }

        if (old_game_type_flags->test(_game_type_legacy_matchmaking_arena) &&
            old_game_type_flags->test(_game_type_legacy_matchmaking_invasion) &&
            old_game_type_flags->test(_game_type_legacy_matchmaking_bungie) &&
            (old_game_type_flags->test(_game_type_legacy_custom_game) || !old_game_type_flags->test(_game_type_legacy_firefight)))
        {
            out_game_mode_flags->game_types.set(_game_type_multiplayer, true);
        }

        if (old_game_type_flags->test(_game_type_legacy_matchmaking_arena) &&
            old_game_type_flags->test(_game_type_legacy_matchmaking_invasion) &&
            old_game_type_flags->test(_game_type_legacy_matchmaking_bungie) &&
            old_game_type_flags->test(_game_type_legacy_firefight) &&
            !old_game_type_flags->test(_game_type_legacy_custom_game))
        {
            out_game_mode_flags->activity_types.set(_game_activity_type_matchmaking, true);
        }
    }
}

/* ---------- tag definitions */

char const * game_type_flags_definition_strings[k_game_type_legacy_count] =
{
    "L{campaign solo}",
    "E{campaign co-op}",
    "G{firefight}",
    "A{matchmaking arena}",
    "C{matchmaking invasion}",
    "Y{matchmaking bungie}",
    "matchmaking community",
    "custom game",
};

s_string_list_definition game_type_flags_definition =
{
    "game_type_flags_definition",
    NUMBEROF(game_type_flags_definition_strings),
    game_type_flags_definition_strings,
    0,
    0,
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    453,
};

static char const * game_type_enum_definition_strings[] =
{
    "campaign",
    "firefight",
    "multiplayer",
};

static s_string_list_definition game_type_enum_definition =
{
    "game_type_enum_definition",
    NUMBEROF(game_type_enum_definition_strings),
    game_type_enum_definition_strings,
    0,
    0,
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    465,
};

static char const * game_matchmaking_flags_definition_strings[] =
{
    "custom game",
    "matchmaking",
};

static s_string_list_definition game_matchmaking_flags_definition =
{
    "game_matchmaking_flags_definition",
    NUMBEROF(game_matchmaking_flags_definition_strings),
    game_matchmaking_flags_definition_strings,
    0,
    0,
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    472,
};

static char const * game_player_count_flags_definition_strings[] =
{
    "any",
    "1 player only",
    "4 players only",
    "more than one player",
};

static s_string_list_definition game_player_count_flags_definition =
{
    "game_player_count_flags_definition",
    NUMBEROF(game_player_count_flags_definition_strings),
    game_player_count_flags_definition_strings,
    0,
    0,
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    478,
};

static s_tag_field game_mode_flags_struct_fields[] =
{
    { _field_byte_flags, "game mode", &game_type_enum_definition, NULL },
    { _field_byte_flags, "matchmaking type", &game_matchmaking_flags_definition, NULL },
    { _field_byte_flags, "difficulty", &global_campaign_difficulty_flags, NULL },
    { _field_char_enum, "player count", &game_player_count_flags_definition, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_legacy_vtable game_mode_flags_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition game_mode_flags_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim game_mode_flags_struct_vtable_shim(&game_mode_flags_struct_legacy_vtable, &game_mode_flags_struct_manual_fixup);

s_tag_struct_definition game_mode_flags_struct =
{
    "game_mode_flags_struct",
    "game_mode_flags_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    492,
    { 0xA7F78373, 0x6E914D1A, 0xA0806AF6, 0xFDC24EA0 },
    game_mode_flags_struct_fields,
    sizeof(s_game_mode_flags),
    "sizeof(s_game_mode_flags)",
    0,
    'gtps',
    NONE,
    NULL,
    0,
    NULL,
    0,
    NULL,
    false,
    &game_mode_flags_struct_vtable_shim,
};

/* ---------- private code */
