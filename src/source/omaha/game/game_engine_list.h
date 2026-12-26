#pragma once
#ifndef __GAME_ENGINE_LIST_H__
#define __GAME_ENGINE_LIST_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_game_engine_type
{
    _game_engine_type_none = 0,
    _game_engine_type_sandbox = 1,
    _game_engine_type_megalogamengine = 2,
    _game_engine_type_megalo = _game_engine_type_megalogamengine,
    _game_engine_type_custom = _game_engine_type_megalogamengine, // c_game_engine_custom_variant, custom_engine
    _game_engine_type_campaign = 3,
    _game_engine_type_survival = 4,
    k_game_engine_type_count = 5
};

enum e_game_engine_string_id
{
    _game_engine_string_id_sandbox = 0x12A,
    _game_engine_string_id_megalogamengine = 0x12B,
    _game_engine_string_id_campaign_game_engine = 0x12C,
    _game_engine_string_id_survival_game_engine = 0x12D,
    _game_engine_string_id_unknown = 0x138,
};

/* ---------- definitions */

class c_game_engine;

struct s_game_engine_type_string_resolver
{
    static void to_string(e_game_engine_type value, c_static_string<64> * buffer);
};

typedef c_enum<e_game_engine_type, unsigned char, 0, k_game_engine_type_count, s_game_engine_type_string_resolver> c_game_engine_type;

/* ---------- prototypes */

extern char const * game_engine_type_get_string(e_game_engine_type game_engine_type);
extern long game_engine_type_get_string_id(e_game_engine_type game_engine_type);

/* ---------- globals */

extern char const * k_game_engine_type_names[k_game_engine_type_count];
extern c_game_engine * game_engines[k_game_engine_type_count];
extern c_game_engine * sandbox_engine;
extern c_game_engine * custom_engine;
extern c_game_engine * campaign_engine;
extern c_game_engine * survival_engine;

/* ---------- public code */

#endif // __GAME_ENGINE_LIST_H__
