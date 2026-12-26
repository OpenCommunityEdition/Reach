/* ---------- headers */

#include <stdlib.h>
#include <string.h>
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\debug\cui_debug_path.h"
#include "omaha\interface\cui\debug\cui_debug_path_internal.h"
#include "omaha\tag_files\string_ids.h"

/* ---------- constants */

#define k_cui_debug_path_file "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\debug\\cui_debug_path.cpp"
#define k_cui_debug_path_header "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/debug/cui_debug_path.h"

enum
{
    k_string_id_empty_string = _string_id_empty_string,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

s_cui_debug_path::s_element::s_element(long identifier) :
    type(identifier),
    index(0)
{
    assert_decomp(identifier != k_string_id_empty_string && identifier != k_string_id_invalid, k_cui_debug_path_header, 28);
}

s_cui_debug_path::s_element::s_element(long identifier, long index) :
    type(identifier),
    index(index)
{
    assert_decomp(identifier != k_string_id_empty_string && identifier != k_string_id_invalid && index >= 0, k_cui_debug_path_header, 30);
}

bool operator==(s_cui_debug_path const & a, s_cui_debug_path const & b)
{
    bool result = false;
    if (a.elements.size() == b.elements.size())
    {
        s_cui_debug_path::s_element const * left = a.elements.begin();
        s_cui_debug_path::s_element const * right = b.elements.begin();
        result = true;
        while (left != a.elements.end() && right != b.elements.end())
        {
            if (*left != *right)
            {
                result = false;
                break;
            }
            ++left;
            ++right;
        }
    }
    return result;
}

bool operator!=(s_cui_debug_path::s_element const & a, s_cui_debug_path::s_element const & b)
{
    return !(a == b);
}

bool operator==(s_cui_debug_path::s_element const & a, s_cui_debug_path::s_element const & b)
{
    return a.type == b.type && a.index == b.index;
}

c_cui_debug_path_token::c_cui_debug_path_token(void) :
    m_type(_type_none),
    m_text(NULL),
    m_text_length(0)
{
}

c_cui_debug_path_token::c_cui_debug_path_token(e_type type) :
    m_type(_type_end),
    m_text(NULL),
    m_text_length(0)
{
    assert_decomp(m_type == _type_none || m_type == _type_end, k_cui_debug_path_file, 72);
}

c_cui_debug_path_token::c_cui_debug_path_token(e_type type, char const * text, unsigned int text_length) :
    m_type(type),
    m_text(text),
    m_text_length(text_length)
{
    assert_decomp(m_text, k_cui_debug_path_file, 74);
}

c_cui_debug_path_token::e_type c_cui_debug_path_token::get_type(void) const
{
    return m_type;
}

char const * c_cui_debug_path_token::get_text(void) const
{
    return m_text;
}

unsigned int c_cui_debug_path_token::get_text_length(void) const
{
    return m_text_length;
}

c_cui_debug_path_scanner::c_cui_debug_path_scanner(char const * buffer, unsigned int buffer_length) :
    m_buffer_begin(buffer),
    m_buffer_end(buffer + buffer_length),
    m_read_ptr(buffer)
{
}

void c_cui_debug_path_scanner::consume(unsigned int count)
{
    assert_decomp(m_read_ptr + count <= m_buffer_end, k_cui_debug_path_file, 97);
    m_read_ptr += count;
}

bool c_cui_debug_path_scanner::eat(char character)
{
    bool result = false;
    if (match(character))
    {
        consume(1);
        result = true;
    }
    return result;
}

bool c_cui_debug_path_scanner::match(char character) const
{
    return m_read_ptr < m_buffer_end && *m_read_ptr == character;
}

bool c_cui_debug_path_scanner::get_next_token(c_cui_debug_path_token * out_token)
{
    assert_decomp(out_token, k_cui_debug_path_file, 113);
    bool result = true;
    if (m_read_ptr < m_buffer_end)
    {
        c_cui_debug_path_token::e_type token_type = c_cui_debug_path_token::_type_none;
        char const * token_text = m_read_ptr;
        result = false;
        if (eat('['))
        {
            token_type = c_cui_debug_path_token::_type_left_bracket;
        }
        else if (eat(']'))
        {
            token_type = c_cui_debug_path_token::_type_right_bracket;
        }
        else if (eat('.'))
        {
            token_type = c_cui_debug_path_token::_type_dot;
        }
        else if (eat('0'))
        {
            token_type = c_cui_debug_path_token::_type_number;
        }
        else if (*m_read_ptr == '_' || (*m_read_ptr >= 'a' && *m_read_ptr <= 'z') || (*m_read_ptr >= 'A' && *m_read_ptr <= 'Z'))
        {
            consume(1);
            while (m_read_ptr < m_buffer_end && (*m_read_ptr == '_' || (*m_read_ptr >= 'a' && *m_read_ptr <= 'z') || (*m_read_ptr >= 'A' && *m_read_ptr <= 'Z') || (*m_read_ptr >= '0' && *m_read_ptr <= '9')))
            {
                consume(1);
            }
            token_type = c_cui_debug_path_token::_type_identifier;
        }
        else if (*m_read_ptr >= '1' && *m_read_ptr <= '9')
        {
            consume(1);
            while (m_read_ptr < m_buffer_end && (*m_read_ptr >= '0' && *m_read_ptr <= '9'))
            {
                consume(1);
            }
            token_type = c_cui_debug_path_token::_type_number;
        }
        if (token_type != c_cui_debug_path_token::_type_none)
        {
            *out_token = c_cui_debug_path_token(token_type, token_text, m_read_ptr - token_text);
            result = true;
        }
    }
    else
    {
        *out_token = c_cui_debug_path_token(c_cui_debug_path_token::_type_end);
    }
    return result;
}

c_cui_debug_path_parser::c_cui_debug_path_parser(c_cui_debug_path_scanner * scanner, s_cui_debug_path * path) :
    m_scanner(scanner),
    m_path(path),
    m_token()
{
    assert_decomp(m_scanner, k_cui_debug_path_file, 230);
    assert_decomp(m_path, k_cui_debug_path_file, 231);
    get_next_token();
}

bool c_cui_debug_path_parser::parse(void)
{
    bool success = true;
    while (true)
    {
        success = match(c_cui_debug_path_token::_type_identifier) && parse_element();
        if (!success || (success && match(c_cui_debug_path_token::_type_end)))
        {
            break;
        }
        eat(c_cui_debug_path_token::_type_dot);
    }
    return success && eat(c_cui_debug_path_token::_type_end);
}

bool c_cui_debug_path_parser::match(c_cui_debug_path_token::e_type type)
{
    return m_token.get_type() == type;
}

bool c_cui_debug_path_parser::eat(c_cui_debug_path_token::e_type type)
{
    bool result = false;
    if (match(type))
    {
        consume();
        result = true;
    }
    return result;
}

bool c_cui_debug_path_parser::consume(void)
{
    m_token = c_cui_debug_path_token();
    return get_next_token();
}

bool c_cui_debug_path_parser::get_next_token(void)
{
    return m_scanner->get_next_token(&m_token);
}

bool c_cui_debug_path_parser::parse_element(void)
{
    s_static_string<128> identifier_string;
    identifier_string.set_bounded(m_token.get_text(), m_token.get_text_length());
    long identifier = string_id_retrieve(identifier_string.get_string());
    bool success = false;
    consume();
    if (identifier != k_string_id_invalid)
    {
        if (match(c_cui_debug_path_token::_type_left_bracket))
        {
            consume();
            if (match(c_cui_debug_path_token::_type_number))
            {
                char * end = NULL;
                long index = strtol(m_token.get_text(), &end, 10);
                if (end == m_token.get_text() + m_token.get_text_length())
                {
                    consume();
                    if (eat(c_cui_debug_path_token::_type_right_bracket))
                    {
                        success = cui_static_vector_push_back(m_path->elements, s_cui_debug_path::s_element(identifier, index));
                    }
                }
            }
        }
        else
        {
            success = cui_static_vector_push_back(m_path->elements, s_cui_debug_path::s_element(identifier));
        }
    }
    return success;
}

bool cui_debug_parse_path(char const * path_string, s_cui_debug_path * out_path)
{
    assert_decomp(path_string, k_cui_debug_path_file, 315);
    assert_decomp(out_path, k_cui_debug_path_file, 316);
    c_cui_debug_path_scanner scanner(path_string, strlen(path_string));
    c_cui_debug_path_parser parser(&scanner, out_path);
    return parser.parse();
}

c_static_string<256> cui_debug_path_to_string(s_cui_debug_path const & path)
{
    c_static_string<256> text;
    s_cui_debug_path::s_element const * end = path.elements.end();
    for (s_cui_debug_path::s_element const * element = path.elements.begin(); element != end; ++element)
    {
        text.append(string_id_get_string_const(element->type));
        if (element->index > 0)
        {
            text.append_print("[%d]", element->index);
        }
        if (element + 1 != end)
        {
            text.append(".");
        }
    }
    return text;
}

/* ---------- private code */
