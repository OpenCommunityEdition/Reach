#pragma once
#ifndef __AI_PLAYER_H__
#define __AI_PLAYER_H__

struct ai_player_state
{
    long player_index;
    unsigned char pad_04[0x20 - 0x04];
    long fire_team_index;
    short next_fire_team_player_state_index;
    unsigned char pad_26[0x3C - 0x26];
};

extern __declspec(thread) ai_player_state * g_ai_players;

extern short ai_player_index_get(long player_index);
extern long ai_player_get_fire_team_index(long player_index);
extern bool actor_player_datum_available_to_current_thread(void);

#endif // __AI_PLAYER_H__
