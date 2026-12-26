/* ---------- headers */

#include "blamlib\game_engine_campaign_traits.h"

#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_game_engine_campaign_variant::initialize(void)
{
    c_game_engine_base_variant::initialize();
    m_miscellaneous_options.set_round_limit(0);
    m_miscellaneous_options.set_round_time_limit_minutes(0);
}

void c_game_engine_campaign_variant::set(s_game_engine_campaign_variant_definition const * definition)
{
    c_game_engine_base_variant::set(definition, static_cast<e_game_engine_type>(3));
}
