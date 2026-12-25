#pragma once
#ifndef __MEGALOGAMENGINE_TEXT_H__
#define __MEGALOGAMENGINE_TEXT_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;

enum e_replaceable_token_type
{
    _replaceable_token_type_none = -1,
    _replaceable_token_type_0 = 0,
    _replaceable_token_type_1,
    _replaceable_token_type_2,
    _replaceable_token_type_3,
    _replaceable_token_type_4,
    k_replaceable_token_type_count
};

class c_replaceable_token
{
public:
    void initialize(void);
    bool operator==(c_replaceable_token const &other) const;
    bool operator!=(c_replaceable_token const &other) const;
    void encode(c_bitstream *packet) const;
    void decode(c_bitstream *packet);
    e_replaceable_token_type get_type(void) const;

private:
    c_enum_no_init<e_replaceable_token_type, char, _replaceable_token_type_none, k_replaceable_token_type_count> m_type;
    short m_data;
};

class c_dynamic_string
{
public:
    void initialize(void);
    bool operator==(c_dynamic_string const &other) const;
    bool operator!=(c_dynamic_string const &other) const;
    void encode(c_bitstream *packet) const;
    void decode(c_bitstream *packet);

private:
    s_static_array<c_replaceable_token, 2> m_tokens;
    short m_string_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_TEXT_H__
