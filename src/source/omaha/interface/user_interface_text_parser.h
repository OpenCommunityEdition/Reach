#pragma once
#ifndef __USER_INTERFACE_TEXT_PARSER_H__
#define __USER_INTERFACE_TEXT_PARSER_H__

/* ---------- headers */

#include "omaha\text\xml_parser.h"

/* ---------- constants */

/* ---------- definitions */

template<long k_maximum_count>
class c_static_wchar_string;

enum e_controller_index;

typedef bool (*t_magic_string_game_tag_parser_callback)(void * data, wchar_t * buffer, long buffer_length);

class c_game_tag_parser :
    public c_xml_tag_parser<wchar_t>
{
public:
    c_game_tag_parser(wchar_t const * tag_name);
    virtual ~c_game_tag_parser(void);
    virtual bool parse_tag(wchar_t const * input, long * input_offset, wchar_t * output, long output_length, long * output_offset) = 0;
    virtual bool get_magic_string(wchar_t * buffer, long buffer_length) = 0;
    wchar_t get_magic_character(void) const;
    void set_magic_character(wchar_t character);

protected:
    wchar_t m_magic_character;
};

class c_simple_game_tag_parser :
    public c_game_tag_parser
{
public:
    c_simple_game_tag_parser(wchar_t const * tag_name);
    virtual bool parse_tag(wchar_t const * input, long * input_offset, wchar_t * output, long output_length, long * output_offset);
    virtual bool get_magic_string(wchar_t * buffer, long buffer_length);
};

class c_magic_string_game_tag_parser :
    public c_game_tag_parser
{
public:
    c_magic_string_game_tag_parser(wchar_t const * tag_name, void * callback_data, t_magic_string_game_tag_parser_callback callback);
    virtual bool parse_tag(wchar_t const * input, long * input_offset, wchar_t * output, long output_length, long * output_offset);
    virtual bool get_magic_string(wchar_t * buffer, long buffer_length);

protected:
    void * m_callback_data;
    t_magic_string_game_tag_parser_callback m_callback;
};

class c_user_interface_text_parse_manager
{
public:
    enum
    {
        k_maximum_tag_parsers = 256,
        k_first_parse_magic_character = 0xF7FF,
        k_last_parse_magic_character = 0xF8FE,
    };

    struct s_parser_entry
    {
        c_game_tag_parser * parser;
        long screen_index;
    };

    c_user_interface_text_parse_manager(void);
    void initialize(void);
    static void dispose(void);
    void register_parser(c_game_tag_parser * parser, long screen_index);
    void unregister_parser(c_game_tag_parser * parser, long screen_index);
    bool parse_xml_text(wchar_t const * text_buffer, wchar_t * output_buffer, long output_buffer_length, bool * has_overflowed, long screen_index);
    bool parse_magic_character(wchar_t character, wchar_t * result_buffer, long result_buffer_length);
    static bool unicode_character_is_magic_character(wchar_t character);

private:
    long m_tag_parser_count;
    s_parser_entry m_tag_parsers[k_maximum_tag_parsers];
};

/* ---------- prototypes */

extern void user_interface_parse_interface_string(e_controller_index controller_index, c_static_wchar_string<1024> * text);

extern void user_interface_text_parser_register(c_game_tag_parser * parser, long screen_index);
extern void user_interface_text_parser_unregister(c_game_tag_parser * parser, long screen_index);
extern bool user_interface_text_parse_xml(wchar_t const * source, wchar_t * destination, long maximum_characters, bool * overflowed, long screen_index);

extern bool unicode_character_is_magic_character(wchar_t character);
extern void user_interface_text_parser_initialize(void);
extern void user_interface_text_parser_dispose(void);
extern bool user_interface_text_parse_magic_character(wchar_t character, wchar_t * result_buffer, long result_buffer_length);

/* ---------- globals */

/* ---------- public code */

inline wchar_t c_game_tag_parser::get_magic_character(void) const
{
    return m_magic_character;
}

inline void c_game_tag_parser::set_magic_character(wchar_t character)
{
    m_magic_character = character;
}

#endif // __USER_INTERFACE_TEXT_PARSER_H__
