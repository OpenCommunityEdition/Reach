#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_heat.cpp"

/* ---------- headers */

#include "omaha\game\game_heat.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\game_options.h"
#include "omaha\game\game_time.h"
#include "omaha\game\incidents\incident_definitions.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\scenario\scenario.h"

#include <string.h>

/* ---------- constants */

enum e_player_heat_flags
{
    _player_heat_on_fire_bit = 0,
    _player_heat_betrayal_penalty_bit = 1,
    k_player_heat_flag_count = 2
};

/* ---------- definitions */

struct s_game_heat_player_globals
{
    c_flags_no_init<e_player_heat_flags, long, k_player_heat_flag_count> flags;
    short heat;
    short stun_end_time;
};

struct s_game_heat_globals
{
    s_static_array<s_game_heat_player_globals, k_maximum_players> player_heat;
};

/* ---------- prototypes */

void __tls_set_g_game_heat_globals_allocator(void * new_address);
s_game_heat_player_globals * player_heat_get(long absolute_player_index);
void game_heat_initialize(void);
void game_heat_dispose(void);
void game_heat_initialize_for_new_map(void);
void game_heat_dispose_from_old_map(void);
void game_heat_update(void);
void player_award_heat(long player_index, long heat_award);
bool player_can_modify_heat(long absolute_player_index);
void game_heat_set_player_on_fire(long absolute_player_index);
bool player_heat_is_on_betrayal_penalty(long player_index);
bool player_heat_is_on_fire(long player_index);
float player_get_heat(long player_index);

/* ---------- globals */

t_restricted_allocation_manager<k_game_state_shared_region, NULL, NULL, &__tls_set_g_game_heat_globals_allocator> g_game_heat_globals_allocator;
__declspec(thread) s_game_heat_globals * game_heat_globals;

/* ---------- public code */

void __tls_set_g_game_heat_globals_allocator(void * new_address)
{
    game_heat_globals = static_cast<s_game_heat_globals *>(new_address);
}

s_game_heat_player_globals * player_heat_get(long absolute_player_index)
{
#line 54
    assert_tag_debug_untracked_jul_11_2011(54, VALID_INDEX(absolute_player_index, NUMBEROF(game_heat_globals->player_heat)));
    return &game_heat_globals->player_heat[absolute_player_index];
}

void game_heat_initialize(void)
{
    game_heat_globals = static_cast<s_game_heat_globals *>(g_game_heat_globals_allocator.reserve_memory("game heat globals", NULL, sizeof(s_game_heat_globals), 0));
#line 63
    assert_tag_debug_untracked_jul_11_2011(63, game_heat_globals);
    memset(game_heat_globals, 0, sizeof(s_game_heat_globals));
}

void game_heat_dispose(void)
{
}

void game_heat_initialize_for_new_map(void)
{
    memset(game_heat_globals, 0, sizeof(s_game_heat_globals));
}

void game_heat_dispose_from_old_map(void)
{
}

void game_heat_update(void)
{
    for (long absolute_player_index = 0; absolute_player_index < NUMBEROF(game_heat_globals->player_heat); absolute_player_index++)
    {
        s_game_heat_player_globals * player_heat = player_heat_get(absolute_player_index);
        if (player_can_modify_heat(absolute_player_index))
        {
            if (player_heat->heat > 0)
            {
                s_incident_global_properties_definition const * incident_global_properties = incident_global_properties_try_and_get(scenario_get_game_globals());
                if (player_heat->heat == incident_global_properties->maximum_heat)
                {
                    game_heat_set_player_on_fire(absolute_player_index);
                }
                else if (incident_global_properties->full_heat_decay_time > 0.0f)
                {
                    float decay_per_tick = static_cast<float>(incident_global_properties->maximum_heat) / game_seconds_to_ticks_real(incident_global_properties->full_heat_decay_time);
                    player_heat->heat = static_cast<short>(PIN(static_cast<float>(player_heat->heat) - decay_per_tick, 0.0f, static_cast<float>(incident_global_properties->maximum_heat)));
                }
            }
            player_heat->flags.set(_player_heat_on_fire_bit, false);
            player_heat->flags.set(_player_heat_betrayal_penalty_bit, false);
        }
    }
}

void player_award_heat(long player_index, long heat_award)
{
    long absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
    if (VALID_INDEX(absolute_player_index, NUMBEROF(game_heat_globals->player_heat)))
    {
        s_incident_global_properties_definition const * incident_global_properties = incident_global_properties_try_and_get(scenario_get_game_globals());
        s_game_heat_player_globals * player_heat = player_heat_get(absolute_player_index);
        if (heat_award < 0)
        {
            player_heat->flags.set(_player_heat_betrayal_penalty_bit, true);
            player_heat->heat = 0;
            player_heat->stun_end_time = static_cast<short>(game_time_get() + game_seconds_to_ticks_round(incident_global_properties->betrayal_heat_stun_time));
        }
        else if (player_can_modify_heat(absolute_player_index) && player_heat->heat < incident_global_properties->maximum_heat)
        {
            player_heat->heat += heat_award;
            player_heat->heat = static_cast<short>(PIN(player_heat->heat, 0, incident_global_properties->maximum_heat));
        }
    }
}

bool player_can_modify_heat(long absolute_player_index)
{
    return game_time_get() > player_heat_get(absolute_player_index)->stun_end_time;
}

void game_heat_set_player_on_fire(long absolute_player_index)
{
    s_incident_global_properties_definition const * incident_global_properties = incident_global_properties_try_and_get(scenario_get_game_globals());
    s_game_heat_player_globals * player_heat = player_heat_get(absolute_player_index);
    if (player_can_modify_heat(absolute_player_index))
    {
        player_heat->flags.set(_player_heat_on_fire_bit, true);
        player_heat->heat = 0;
        player_heat->stun_end_time = static_cast<short>(game_time_get() + game_seconds_to_ticks_round(incident_global_properties->full_heat_stun_time));
    }
}

bool player_heat_is_on_betrayal_penalty(long player_index)
{
    bool result = false;
    {
        long absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
        if (VALID_INDEX(absolute_player_index, NUMBEROF(game_heat_globals->player_heat)))
        {
            result = player_heat_get(absolute_player_index)->flags.test(_player_heat_betrayal_penalty_bit);
        }
    }
    return result;
}

bool player_heat_is_on_fire(long player_index)
{
    bool result = false;
    {
        long absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
        if (VALID_INDEX(absolute_player_index, NUMBEROF(game_heat_globals->player_heat)))
        {
            result = player_heat_get(absolute_player_index)->flags.test(_player_heat_on_fire_bit);
        }
    }
    return result;
}

float player_get_heat(long player_index)
{
    float result = 0.0f;
    long absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
    if (VALID_INDEX(absolute_player_index, NUMBEROF(game_heat_globals->player_heat)))
    {
        s_incident_global_properties_definition const * incident_global_properties = incident_global_properties_try_and_get(scenario_get_game_globals());
        if (incident_global_properties->maximum_heat > 0)
        {
            if (player_heat_is_on_fire(player_index))
            {
                result = 1.0f;
            }
            else
            {
                result = static_cast<float>(player_heat_get(absolute_player_index)->heat) / static_cast<float>(incident_global_properties->maximum_heat);
            }
        }
    }
    return result;
}

/* ---------- private code */
