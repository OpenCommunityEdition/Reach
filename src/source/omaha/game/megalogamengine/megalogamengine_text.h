#pragma once
#ifndef __MEGALOGAMENGINE_TEXT_H__
#define __MEGALOGAMENGINE_TEXT_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_stack.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\megalogamengine\megalogamengine_custom_timer_reference.h"
#include "omaha\game\megalogamengine\megalogamengine_custom_variable_reference.h"
#include "omaha\game\megalogamengine\megalogamengine_object_reference.h"
#include "omaha\game\megalogamengine\megalogamengine_player_reference.h"
#include "omaha\game\megalogamengine\megalogamengine_team_reference.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;
struct utf8;

template<long k_maximum_count>
class c_static_wchar_string;

enum e_replaceable_token_type
{
    _replaceable_token_type_none = -1,
    _replaceable_token_type_player = 0,
    _replaceable_token_type_team,
    _replaceable_token_type_object,
    _replaceable_token_type_number,
    _replaceable_token_type_timer,
    k_replaceable_token_type_count
};

class c_resolved_token
{
public:
    void initialize(void);
    void print_to(c_static_string<128> * string) const;
    void print_to(c_static_wchar_string<128> * string) const;
    bool operator==(c_resolved_token const & other) const;
    bool operator!=(c_resolved_token const & other) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    e_replaceable_token_type get_type(void) const;

private:
    friend class c_replaceable_token;

    union
    {
        long m_player_index;
        long m_team_designator;
        long m_object_index;
        long m_number;
        long m_timer_seconds;
    };
    c_enum_no_init<e_replaceable_token_type, char, _replaceable_token_type_none, k_replaceable_token_type_count> m_type; // 0x4
};

class c_replaceable_token
{
public:
    void initialize(void);
    bool operator==(c_replaceable_token const & other) const;
    bool operator!=(c_replaceable_token const & other) const;
    void print_to(c_static_string<128> * string) const;
    void print_to(c_static_wchar_string<128> * string) const;
    void resolve_references(c_resolved_token * resolved_token) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    e_replaceable_token_type get_type(void) const;

private:
    union
    {
        c_player_reference m_player;
        c_team_reference m_team;
        c_object_reference m_object;
        c_custom_variable_reference m_variable;
        c_custom_timer_reference m_timer;
    };
    c_enum_no_init<e_replaceable_token_type, char, _replaceable_token_type_none, k_replaceable_token_type_count> m_type; // 0x3
};

class c_resolved_dynamic_string
{
public:
    void initialize(void);
    void print_to_buffer(c_static_string<128> * buffer) const;
    void print_to_buffer(c_static_wchar_string<128> * buffer) const;
    bool operator==(c_resolved_dynamic_string const & other) const;
    bool operator!=(c_resolved_dynamic_string const & other) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

private:
    friend class c_dynamic_string;

    s_static_array<c_resolved_token, 2> tokens;
    long string_index; // 0x10
};

class c_dynamic_string
{
public:
    void initialize(void);
    bool operator==(c_dynamic_string const & other) const;
    bool operator!=(c_dynamic_string const & other) const;
    void print_to_buffer(c_static_string<128> * buffer) const;
    void print_to_buffer(c_static_wchar_string<128> * buffer) const;
    void resolve_references(c_resolved_dynamic_string * resolved_string) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

    bool is_empty(void) const
    {
        return string_index == NONE;
    }

private:
    s_static_array<c_replaceable_token, 2> tokens;
    short string_index; // 0x8
};

struct s_replacement_info
{
    e_replaceable_token_type token_type;
    long character_index;
};

/* ---------- prototypes */

extern bool populate_replacement_list(wchar_t const * string, c_static_stack<s_replacement_info, 2> * replacement_list);
extern e_replaceable_token_type get_token_type_for_character(wchar_t character);
extern bool strings_have_same_replacement_tokens(utf8 const * string0, utf8 const * string1);

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_TEXT_H__
