#ifndef __GAME_ENGINE_VARIANT_H__
#define __GAME_ENGINE_VARIANT_H__
#pragma once

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_game_engine_type
{
    _game_engine_type_none = 0,
    _game_engine_type_campaign = 1,
    _game_engine_type_forge = 2,
    _game_engine_type_megalo = 3,
    _game_engine_type_survival = 4,
    _game_engine_type_5 = 5,
    k_game_engine_type_count = 6
};

/* ---------- definitions */

class c_bitstream;
class c_game_engine_map_override_options;

class c_game_engine_social_options
{
public:
    enum e_game_engine_social_options_flags
    {
        _game_engine_social_options_friendly_fire_enabled_bit = 0,
        _game_engine_social_options_betrayal_booting_enabled_bit = 1,
        k_game_engine_social_options_flag_count = 5,
    };

    bool get_betrayal_booting_enabled(void) const;

private:
    c_flags_no_init<e_game_engine_social_options_flags, short, k_game_engine_social_options_flag_count, s_default_enum_string_resolver> m_flags;
};

class c_game_engine_base_variant
{
public:
    c_game_engine_social_options const * get_social_options(void) const;
    c_game_engine_map_override_options const * get_map_override_options(void) const;
};

class c_game_variant
{
public:
    c_game_variant(void);
    void encode(c_bitstream * packet) const;
    bool decode(c_bitstream * packet);
    void copy_from_and_validate(c_game_variant const * source);
    bool is_equal_to(c_game_variant const * other) const;
    bool lossy_compare(c_game_variant * other);
    e_game_engine_type get_game_engine_index(void) const;
    c_game_engine_base_variant const * get_active_variant(void) const;

private:
    unsigned char m_data[0xF804];
};

/* ---------- prototypes */

extern c_game_variant const * current_game_variant(void);
extern bool game_engine_variant_is_valid(c_game_variant const * variant);
extern void game_engine_variant_describe_invalidity(c_game_variant const * variant);
extern bool game_engine_variant_has_teams(c_game_variant const * variant);

#endif // __GAME_ENGINE_VARIANT_H__
