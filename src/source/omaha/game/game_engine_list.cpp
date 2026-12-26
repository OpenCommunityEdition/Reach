#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_engine_list.cpp"

/* ---------- headers */

#include "omaha\game\game_engine_list.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_string.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

c_game_engine * game_engines[k_game_engine_type_count] =
{
    NULL,
    sandbox_engine,
    custom_engine,
    campaign_engine,
    survival_engine,
};

char const * k_game_engine_type_names[k_game_engine_type_count] =
{
    "none",
    "sandbox",
    "megalo",
    "campaign",
    "survival",
};

/* ---------- private variables */

static long const k_game_engine_type_string_ids[k_game_engine_type_count] =
{
    _game_engine_string_id_unknown,
    _game_engine_string_id_sandbox,
    _game_engine_string_id_megalogamengine,
    _game_engine_string_id_campaign_game_engine,
    _game_engine_string_id_survival_game_engine,
};

/* ---------- public code */

void s_game_engine_type_string_resolver::to_string(e_game_engine_type value, c_static_string<64> * buffer)
{
#line 61
    assert_tag_debug_untracked_jul_11_2011(61, (long)value >= (long)c_game_engine_type::k_minimum_value);
    assert_tag_debug_untracked_jul_11_2011(61, (long)value < (long)c_game_engine_type::k_maximum_value_plus_one);
    value = static_cast<e_game_engine_type>(PIN((long)value, 0, k_game_engine_type_count - 1));
    buffer->set(k_game_engine_type_names[value]);
}

char const * game_engine_type_get_string(e_game_engine_type game_engine_type)
{
    char const * string = "unknown";
    if (VALID_INDEX(game_engine_type, k_game_engine_type_count))
    {
        string = k_game_engine_type_names[game_engine_type];
    }
    return string;
}

long game_engine_type_get_string_id(e_game_engine_type game_engine_type)
{
    long string_id = VALID_INDEX(game_engine_type, k_game_engine_type_count) ?
        k_game_engine_type_string_ids[game_engine_type] : _game_engine_string_id_unknown;
    return string_id;
}

/* ---------- private code */
