#pragma once
#ifndef __GAME_ENGINE_COOP_SPAWNING_H__
#define __GAME_ENGINE_COOP_SPAWNING_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_coop_spawning
{
public:
    static void player_changed_respawn_target(long player_index);
    static bool should_show_marker(void);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_ENGINE_COOP_SPAWNING_H__
