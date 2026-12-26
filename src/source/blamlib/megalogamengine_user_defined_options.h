#pragma once
#ifndef __MEGALOGAMENGINE_USER_DEFINED_OPTIONS_H__
#define __MEGALOGAMENGINE_USER_DEFINED_OPTIONS_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_stack.h"
#include "omaha\game\game_engine_player_traits_structures.h"

/* ---------- constants */

enum
{
    k_maximum_user_defined_options = 16,
    k_maximum_user_defined_option_values = 8,
    k_maximum_user_defined_option_string_count = 112,
    k_user_defined_option_value_minimum = -500,
    k_user_defined_option_value_maximum = 500,
};

/* ---------- definitions */

class c_bitstream;

struct s_player_trait_option
{
    c_player_traits player_traits;
    unsigned char name_string_index; // 0x2C
    unsigned char description_string_index; // 0x2D

    bool is_valid(void) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
};

struct s_user_defined_option_value
{
    short value;
    unsigned char name_string_index;
    unsigned char description_string_index;

    void encode(c_bitstream * packet, bool is_ranged_option) const;
    void decode(c_bitstream * packet, bool is_ranged_option);
};

struct s_user_defined_option
{
    unsigned char name_string_index;
    unsigned char description_string_index;
    bool is_ranged_option;
    unsigned char default_value_index;
    union
    {
    long default_value;
        short default_value_or_index;
    };
    c_static_stack<s_user_defined_option_value, k_maximum_user_defined_option_values> values;

    void initialize(void);
    bool is_valid(void) const;
    bool value_or_index_is_valid(long value_or_index) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_USER_DEFINED_OPTIONS_H__

