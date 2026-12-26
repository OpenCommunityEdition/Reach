#ifndef __CUI_STRING_PARSE_H__
#define __CUI_STRING_PARSE_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_string_token
{
public:
    enum e_type
    {
        _type_invalid = -1,
        _type_substring = 0,
        _type_property_begin = 1,
        _type_identifier = 2,
        _type_dot = 3,
        _type_property_end = 4,
        _type_end = 5,
    };

    c_cui_string_token(void);
    c_cui_string_token(e_type type, wchar_t const *text, unsigned int length);

    e_type get_type(void) const;

private:
    e_type m_type;
    wchar_t const *m_text;
    unsigned int m_length;
};

class c_cui_string_scanner
{
public:
    bool get_next_token(c_cui_string_token *out_token);

private:
    enum e_state
    {
        _state_substring = 0,
        _state_component_property = 1,
    };

    void consume(unsigned int count);
    bool match(wchar_t ch) const;
    bool match(wchar_t const *text, unsigned int length) const;
    bool eat(wchar_t ch);
    bool eat(wchar_t const *text);

    wchar_t const *m_buffer_begin;
    wchar_t const *m_buffer_end;
    wchar_t const *m_read_ptr;
    e_state m_state;
};

class c_cui_string_element
{
public:
    enum e_type
    {
        _type_substring = 0,
        _type_component_property = 1,
        _type_end = 2,
    };

    c_cui_string_element(c_cui_string_token const &token);
    c_cui_string_element(c_cui_string_token const &component_token, c_cui_string_token const &property_token);

private:
    e_type m_type;
    c_cui_string_token m_component_token;
    c_cui_string_token m_property_token;
};

class c_cui_string_parser
{
public:
    bool parse(c_cui_string_element *out_element);

private:
    bool get_next_token(void);
    bool consume(void);
    bool match(c_cui_string_token::e_type type);
    bool eat(c_cui_string_token::e_type type, c_cui_string_token *out_token);
    bool parse_substring(c_cui_string_element *out_element);
    bool parse_component_property(c_cui_string_element *out_element);
    bool parse_end(c_cui_string_element *out_element);

    c_cui_string_scanner *m_scanner;
    c_cui_string_token m_current_token;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline c_cui_string_token::c_cui_string_token(e_type type, wchar_t const *text, unsigned int length)
    : m_type(type),
      m_text(text),
      m_length(length)
{
    assert_decomp(m_text, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_string_parse.h", 42);
}

inline c_cui_string_token::e_type c_cui_string_token::get_type(void) const
{
    return m_type;
}

inline void c_cui_string_scanner::consume(unsigned int count)
{
    assert_decomp(m_read_ptr + count <= m_buffer_end, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_string_parse.h", 77);
    m_read_ptr += count;
}

inline bool c_cui_string_scanner::match(wchar_t ch) const
{
    return m_read_ptr < m_buffer_end && *m_read_ptr == ch;
}

inline bool c_cui_string_scanner::eat(wchar_t ch)
{
    bool result = false;
    if (match(ch))
    {
        consume(1);
        result = true;
    }
    return result;
}

inline c_cui_string_element::c_cui_string_element(c_cui_string_token const &token)
    : m_type(token.get_type() == c_cui_string_token::_type_substring ? _type_substring : _type_end),
      m_component_token(token),
      m_property_token()
{
    assert_decomp(m_type != _type_end || token.get_type() == c_cui_string_token::_type_end, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_string_parse.h", 146);
}

inline c_cui_string_element::c_cui_string_element(c_cui_string_token const &component_token, c_cui_string_token const &property_token)
    : m_type(_type_component_property),
      m_component_token(component_token),
      m_property_token(property_token)
{
}

inline bool c_cui_string_parser::consume(void)
{
    m_current_token = c_cui_string_token();
    return get_next_token();
}

inline bool c_cui_string_parser::match(c_cui_string_token::e_type type)
{
    return m_current_token.get_type() == type;
}

inline bool c_cui_string_parser::eat(c_cui_string_token::e_type type, c_cui_string_token *out_token)
{
    bool result = false;
    if (match(type))
    {
        *out_token = m_current_token;
        consume();
        result = true;
    }
    return result;
}

#endif // __CUI_STRING_PARSE_H__
