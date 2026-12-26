#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\simulation\\simulation_damage_tracker.cpp"

/* ---------- headers */

#include "omaha\simulation\simulation_damage_tracker.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_options.h"
#include "omaha\game\game_time.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

long g_player_last_damaged_player_timestamps[k_maximum_players][k_maximum_players];

/* ---------- public code */

void simulation_damage_tracker_initialize_for_new_map(void)
{
    for (long damaging_player = 0; damaging_player < k_maximum_players; damaging_player++)
    {
        for (long damaged_player = 0; damaged_player < k_maximum_players; damaged_player++)
        {
            g_player_last_damaged_player_timestamps[damaging_player][damaged_player] = NONE;
        }
    }
}

void simulation_player_damaged_player(long damaging_player_index, long damaging_object_index, long damaged_player_index, bool friendly_fire)
{
    long damaging_absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(damaging_player_index);
    long damaged_absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(damaged_player_index);

    assert_tag_debug_untracked_jul_11_2011(46, VALID_INDEX(damaging_absolute_player_index, k_maximum_players));
    assert_tag_debug_untracked_jul_11_2011(47, VALID_INDEX(damaged_absolute_player_index, k_maximum_players));

    g_player_last_damaged_player_timestamps[damaging_absolute_player_index][damaged_absolute_player_index] = game_time_get();
}

long simulation_get_ticks_since_player_damaged_player(long damaging_absolute_player_index, long damaged_absolute_player_index)
{
    assert_tag_debug_untracked_jul_11_2011(59, VALID_INDEX(damaging_absolute_player_index, k_maximum_players));
    assert_tag_debug_untracked_jul_11_2011(60, VALID_INDEX(damaged_absolute_player_index, k_maximum_players));

    long last_damaged_timestamp = g_player_last_damaged_player_timestamps[damaging_absolute_player_index][damaged_absolute_player_index];
    long ticks_since_damaged = NONE;

    if (last_damaged_timestamp != NONE)
    {
        ticks_since_damaged = game_time_get() - last_damaged_timestamp;
    }

    return ticks_since_damaged;
}

/* ---------- private code */
