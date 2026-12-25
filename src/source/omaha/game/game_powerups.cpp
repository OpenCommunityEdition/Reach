/* ---------- headers */

#include "omaha\game\game_powerups.h"

#include <stddef.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_player_traits_structures.h"
#include "omaha\game\game_engine_traits_structures.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\sound\game_sound.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_powerups.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

float game_get_powerup_duration_seconds(e_multiplayer_powerup_flavor powerup_flavor)
{
    float duration = 0.0f;
    if (game_is_multiplayer() && game_engine_running())
    {
        c_game_variant const * variant = current_game_variant();
        c_game_engine_base_variant const * base_variant = variant->get_active_variant();
        switch (powerup_flavor)
        {
        case _powerup_flavor_red:
            {
                duration = static_cast<float>(base_variant->get_map_override_options()->get_red_powerup_duration_seconds());
            }
            break;
        case _powerup_flavor_blue:
            {
                duration = static_cast<float>(base_variant->get_map_override_options()->get_blue_powerup_duration_seconds());
            }
            break;
        case _powerup_flavor_yellow:
            {
                duration = static_cast<float>(base_variant->get_map_override_options()->get_yellow_powerup_duration_seconds());
            }
            break;
        default:
            break;
        }
    }

    return duration;
}

void game_get_powerup_traits(e_multiplayer_powerup_flavor powerup_flavor, c_player_traits * powerup_traits)
{
    assert_tag_debug_untracked_jul_11_2011(47, powerup_traits!=NULL);

    powerup_traits->clear();
    if (game_is_multiplayer() && game_engine_running())
    {
        c_game_variant const * variant = current_game_variant();
        c_game_engine_base_variant const * base_variant = variant->get_active_variant();
        bool const force = false;
        switch (powerup_flavor)
        {
        case _powerup_flavor_red:
            {
                powerup_traits->set(base_variant->get_map_override_options()->get_red_powerup_traits(), force);
            }
            break;
        case _powerup_flavor_blue:
            {
                powerup_traits->set(base_variant->get_map_override_options()->get_blue_powerup_traits(), force);
            }
            break;
        case _powerup_flavor_yellow:
            {
                powerup_traits->set(base_variant->get_map_override_options()->get_yellow_powerup_traits(), force);
            }
            break;
        default:
            break;
        }
    }
}

/* ---------- private code */
