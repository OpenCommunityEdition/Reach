/* ---------- headers */

#include "omaha\interface\cui\cui_string_parse.h"
#include "omaha\text\unicode.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool c_cui_string_scanner::get_next_token(c_cui_string_token *out_token)
{
    assert_decomp(out_token, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_string_parse.cpp", 17);
    bool result = true;
    if (m_read_ptr < m_buffer_end)
    {
        c_cui_string_token token;
        wchar_t const *start = m_read_ptr;
        result = false;
        switch (m_state)
        {
        case _state_substring:
            if (eat(L"{cui:"))
            {
                m_state = _state_component_property;
                token = c_cui_string_token(c_cui_string_token::_type_property_begin, start, m_read_ptr - start);
            }
            else if (*m_read_ptr != L'{')
            {
                consume(1);
                while (m_read_ptr < m_buffer_end && *m_read_ptr != L'{')
                {
                    consume(1);
                }
                token = c_cui_string_token(c_cui_string_token::_type_substring, start, m_read_ptr - start);
            }
            break;

        case _state_component_property:
            if (eat(L'}'))
            {
                m_state = _state_substring;
                token = c_cui_string_token(c_cui_string_token::_type_property_end, start, m_read_ptr - start);
            }
            else if (eat(L'.'))
            {
                token = c_cui_string_token(c_cui_string_token::_type_dot, start, m_read_ptr - start);
            }
            else if (*m_read_ptr == L'_' || (*m_read_ptr >= L'a' && *m_read_ptr <= L'z') || (*m_read_ptr >= L'A' && *m_read_ptr <= L'Z'))
            {
                consume(1);
                while (m_read_ptr < m_buffer_end && (*m_read_ptr == L'_' || (*m_read_ptr >= L'a' && *m_read_ptr <= L'z') || (*m_read_ptr >= L'A' && *m_read_ptr <= L'Z') || (*m_read_ptr >= L'0' && *m_read_ptr <= L'9')))
                {
                    consume(1);
                }
                token = c_cui_string_token(c_cui_string_token::_type_identifier, start, m_read_ptr - start);
            }
            break;
        }

        if (token.get_type() != c_cui_string_token::_type_invalid)
        {
            *out_token = token;
            result = true;
        }
    }
    else
    {
        *out_token = c_cui_string_token(c_cui_string_token::_type_end, m_read_ptr, 0);
    }
    return result;
}

bool c_cui_string_parser::parse(c_cui_string_element *out_element)
{
    assert_decomp(out_element, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_string_parse.cpp", 135);
    c_cui_string_token::e_type token_type = m_current_token.get_type();
    bool result = false;
    if (token_type == c_cui_string_token::_type_substring)
    {
        result = parse_substring(out_element);
    }
    else if (token_type == c_cui_string_token::_type_property_begin)
    {
        result = parse_component_property(out_element);
    }
    else if (token_type == c_cui_string_token::_type_end)
    {
        result = parse_end(out_element);
    }
    return result;
}

/* ---------- private code */

bool c_cui_string_scanner::match(wchar_t const *text, unsigned int length) const
{
    return ustrncmp(m_read_ptr, text, (m_buffer_end - m_read_ptr) > length ? length : (m_buffer_end - m_read_ptr)) == 0;
}

bool c_cui_string_scanner::eat(wchar_t const *text)
{
    unsigned int length = ustrlen(text);
    bool result = false;
    if (match(text, length))
    {
        consume(length);
        result = true;
    }
    return result;
}

bool c_cui_string_parser::parse_substring(c_cui_string_element *out_element)
{
    *out_element = c_cui_string_element(m_current_token);
    consume();
    return true;
}

bool c_cui_string_parser::parse_component_property(c_cui_string_element *out_element)
{
    c_cui_string_token temp_token;
    c_cui_string_token component_token;
    c_cui_string_token property_token;
    bool result = false;
    consume();
    if (eat(c_cui_string_token::_type_identifier, &component_token) &&
        eat(c_cui_string_token::_type_dot, &temp_token) &&
        eat(c_cui_string_token::_type_identifier, &property_token) &&
        eat(c_cui_string_token::_type_property_end, &temp_token))
    {
        *out_element = c_cui_string_element(component_token, property_token);
        result = true;
    }
    return result;
}

bool c_cui_string_parser::parse_end(c_cui_string_element *out_element)
{
    *out_element = c_cui_string_element(m_current_token);
    return true;
}
