#ifndef __GAME_ENGINE_INTERNAL_H__
#define __GAME_ENGINE_INTERNAL_H__
#pragma once

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\game\game_engine.h"

/* ---------- constants */

/* ---------- definitions */

class c_game_engine_scope_lock
{
public:
    c_game_engine_scope_lock(void);
    ~c_game_engine_scope_lock(void);
};

struct s_player_navpoint_data
{
    bool last_living_location_valid;
    unsigned char pad_01[0x1B];
};

struct s_game_engine_globals
{
    unsigned char pad_00[0x31F8];
    s_static_array<s_player_navpoint_data, 16> player_navpoint_data;
};

/* ---------- prototypes */

/* ---------- globals */

extern __declspec(thread) s_game_engine_globals * game_engine_globals;

/* ---------- public code */

#endif // __GAME_ENGINE_INTERNAL_H__
