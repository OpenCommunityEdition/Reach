#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_engine_campaign.cpp"

/* ---------- headers */

#include "omaha\game\game_engine_campaign.h"
#include "blamlib\game_engine_campaign_traits.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "omaha\editor\editor_stubs.h"
#include "omaha\game\game_engine_internal.h"
#include "omaha\game\game_engine_list.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\game_options.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\sound\game_sound.h"
#include <new>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static c_campaign_engine const internal_campaign_engine;
c_game_engine * campaign_engine = const_cast<c_campaign_engine *>(&internal_campaign_engine);

static c_game_engine_campaign_variant const * campaign_variant = NULL;

/* ---------- public code */

bool c_campaign_engine::initialize_for_new_map(void) const
{
    assert_tag_debug_untracked_jul_11_2011(79, campaign_variant==NULL);

    vassert_tag_debug_untracked_jul_11_2011(84, current_game_variant()->get_active_variant()->can_be_cast_to(_game_engine_type_campaign, reinterpret_cast<void const **>(&campaign_variant)), "campaign game engine being initialized under non campaign game variant");

    new (game_engine_globals->engine_specific_globals) s_campaign_globals();

    return true;
}

void c_campaign_engine::dispose_from_old_map(void) const
{
    campaign_variant = NULL;
}

e_game_engine_type c_campaign_engine::get_type(void) const
{
    return _game_engine_type_campaign;
}

e_network_game_simulation_protocol c_campaign_engine::get_simulation_protocol(void) const
{
    return _network_game_simulation_protocol_synchronous;
}

bool c_campaign_engine::requires_valid_multiplayer_globals_in_scenario(void) const
{
    return false;
}

bool c_campaign_engine::desires_round_based_fading(void) const
{
    return false;
}

bool c_campaign_engine::competitive_game_in_progress(void) const
{
    return false;
}

bool c_campaign_engine::requires_scenario_object(
    long object_definition_index,
    e_object_type object_type,
    long scenario_object_index,
    s_scenario_object const * scenario_object,
    s_scenario_multiplayer_object_properties const * multiplayer_properties) const
{
    bool required = c_game_engine::requires_scenario_object(object_definition_index, object_type, scenario_object_index, scenario_object, multiplayer_properties);

    if (game_in_editor())
    {
        required = true;
    }

    return required;
}

bool c_campaign_engine::requires_unplaced_object(s_object_placement_data const * placement_data) const
{
    return game_in_editor();
}

void c_campaign_engine::player_update(long player_index) const
{
}

bool c_campaign_engine::desires_garbage_collection(void) const
{
    return false;
}

bool c_campaign_engine::desires_influence_based_spawning(void) const
{
    return false;
}

/* ---------- private code */
