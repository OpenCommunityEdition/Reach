#pragma once
#ifndef __USER_INTERFACE_TEXT_PARSER_H__
#define __USER_INTERFACE_TEXT_PARSER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

template<long k_maximum_count>
class c_static_wchar_string;

enum e_controller_index;

typedef bool (*t_magic_string_game_tag_parser_callback)(void * data, wchar_t * buffer, long buffer_length);

class c_game_tag_parser
{
public:
    c_game_tag_parser(wchar_t const * tag_name);
    virtual ~c_game_tag_parser(void);
    virtual bool parse_tag(wchar_t const * input, long * input_offset, wchar_t * output, long output_length, long * output_offset) = 0;
    virtual bool get_magic_string(wchar_t * buffer, long buffer_length) = 0;

protected:
    wchar_t const * m_tag_name;
    wchar_t m_magic_character;
};

class c_simple_game_tag_parser :
    public c_game_tag_parser
{
public:
    c_simple_game_tag_parser(wchar_t const * tag_name);
    virtual ~c_simple_game_tag_parser(void);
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

/* ---------- prototypes */

extern void user_interface_parse_interface_string(e_controller_index controller_index, c_static_wchar_string<1024> * text);

extern void user_interface_text_parser_register(c_game_tag_parser * parser, long screen_index);
extern void user_interface_text_parser_unregister(c_game_tag_parser * parser, long screen_index);
extern bool user_interface_text_parse_xml(wchar_t const * source, wchar_t * destination, long maximum_characters, bool * overflowed, long screen_index);

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_TEXT_PARSER_H__
