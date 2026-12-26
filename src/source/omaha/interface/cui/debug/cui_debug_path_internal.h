#ifndef __CUI_DEBUG_PATH_INTERNAL_H__
#define __CUI_DEBUG_PATH_INTERNAL_H__
#pragma once

struct s_cui_debug_path;

struct c_cui_debug_path_token
{
    enum e_type
    {
        _type_none = -1,
        _type_identifier = 0,
        _type_left_bracket,
        _type_number,
        _type_right_bracket,
        _type_dot,
        _type_end,
    };

    c_cui_debug_path_token(void);
    c_cui_debug_path_token(e_type type);
    c_cui_debug_path_token(e_type type, char const * text, unsigned int text_length);

    e_type get_type(void) const;
    char const * get_text(void) const;
    unsigned int get_text_length(void) const;

private:
    e_type m_type;
    char const * m_text;
    unsigned int m_text_length;
};

class c_cui_debug_path_scanner
{
public:
    c_cui_debug_path_scanner(char const * buffer, unsigned int buffer_length);

    bool get_next_token(c_cui_debug_path_token * out_token);

private:
    void consume(unsigned int count);
    bool eat(char character);
    bool match(char character) const;

    char const * m_buffer_begin;
    char const * m_buffer_end;
    char const * m_read_ptr;
};

class c_cui_debug_path_parser
{
public:
    c_cui_debug_path_parser(c_cui_debug_path_scanner * scanner, s_cui_debug_path * path);

    bool parse(void);

private:
    bool match(c_cui_debug_path_token::e_type type);
    bool eat(c_cui_debug_path_token::e_type type);
    bool consume(void);
    bool get_next_token(void);
    bool parse_element(void);

    c_cui_debug_path_scanner * m_scanner;
    s_cui_debug_path * m_path;
    c_cui_debug_path_token m_token;
};

#endif // __CUI_DEBUG_PATH_INTERNAL_H__
