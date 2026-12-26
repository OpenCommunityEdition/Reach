#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_constants.cpp"

/* ---------- headers */

#include "omaha\game\game_constants.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static char const * g_multiplayer_team_designator_strings[] =
{
    "none",
    "defenders",
    "attackers",
    "3rd_party",
    "4th_party",
    "5th_party",
    "6th_party",
    "7th_party",
    "8th_party",
    "neutral",
};

/* ---------- public code */

void s_multiplayer_team_designator_string_resolver::to_string(e_multiplayer_team_designator value, c_static_string<64> * buffer)
{
    assert_tag_debug_untracked_jul_11_2011(38, VALID_INDEX(value-NONE, NUMBEROF(g_multiplayer_team_designator_strings)));
    buffer->print("%s", g_multiplayer_team_designator_strings[value - NONE]);
}
