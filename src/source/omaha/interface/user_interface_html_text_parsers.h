#pragma once
#ifndef __USER_INTERFACE_HTML_TEXT_PARSERS_H__
#define __USER_INTERFACE_HTML_TEXT_PARSERS_H__

/* ---------- headers */

#include "omaha\interface\user_interface_text_parser.h"

/* ---------- constants */

/* ---------- definitions */

class c_html_comment_game_tag_parser :
    public c_simple_game_tag_parser
{
public:
    c_html_comment_game_tag_parser(void);
    virtual bool parse_tag(wchar_t const * input, long * input_offset, wchar_t * output, long output_length, long * output_offset);
};

class c_html_line_break_game_tag_parser :
    public c_simple_game_tag_parser
{
public:
    c_html_line_break_game_tag_parser(void);
    virtual bool parse_tag(wchar_t const * input, long * input_offset, wchar_t * output, long output_length, long * output_offset);
};

class c_html_paragraph_game_tag_parser :
    public c_simple_game_tag_parser
{
public:
    c_html_paragraph_game_tag_parser(void);
    virtual bool parse_tag(wchar_t const * input, long * input_offset, wchar_t * output, long output_length, long * output_offset);
};

class c_html_paragraph_close_game_tag_parser :
    public c_simple_game_tag_parser
{
public:
    c_html_paragraph_close_game_tag_parser(void);
    virtual bool parse_tag(wchar_t const * input, long * input_offset, wchar_t * output, long output_length, long * output_offset);
};

class c_html_div_game_tag_parser :
    public c_simple_game_tag_parser
{
public:
    c_html_div_game_tag_parser(void);
    virtual bool parse_tag(wchar_t const * input, long * input_offset, wchar_t * output, long output_length, long * output_offset);
};

class c_html_div_close_game_tag_parser :
    public c_simple_game_tag_parser
{
public:
    c_html_div_close_game_tag_parser(void);
    virtual bool parse_tag(wchar_t const * input, long * input_offset, wchar_t * output, long output_length, long * output_offset);
};

class c_html_font_game_tag_parser :
    public c_simple_game_tag_parser
{
public:
    c_html_font_game_tag_parser(void);
    virtual bool parse_tag(wchar_t const * input, long * input_offset, wchar_t * output, long output_length, long * output_offset);
};

class c_html_font_close_game_tag_parser :
    public c_simple_game_tag_parser
{
public:
    c_html_font_close_game_tag_parser(void);
    virtual bool parse_tag(wchar_t const * input, long * input_offset, wchar_t * output, long output_length, long * output_offset);
};

class c_color_game_tag_parser :
    public c_simple_game_tag_parser
{
public:
    c_color_game_tag_parser(void);
    virtual bool parse_tag(wchar_t const * input, long * input_offset, wchar_t * output, long output_length, long * output_offset);
};

class c_color_close_game_tag_parser :
    public c_simple_game_tag_parser
{
public:
    c_color_close_game_tag_parser(void);
    virtual bool parse_tag(wchar_t const * input, long * input_offset, wchar_t * output, long output_length, long * output_offset);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_HTML_TEXT_PARSERS_H__
