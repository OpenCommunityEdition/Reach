#pragma once
#ifndef __XML_PARSER_H__
#define __XML_PARSER_H__

/* ---------- headers */

#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"

/* ---------- constants */

enum
{
    k_xml_tag_start_character = '<',
    k_xml_tag_beginning_of_the_end_character = '/',
    k_xml_tag_end_character = '>',
};

/* ---------- definitions */

template<typename t_char>
class c_xml_tag_parser
{
public:
    virtual bool parse_tag(t_char const *, long *, t_char *, long, long *) = 0;
    c_xml_tag_parser(t_char const * tag_text);
    virtual ~c_xml_tag_parser(void);
    t_char const * get_tag_text(void);
    static bool xml_get_string_attribute(t_char const * input, t_char const * attribute_name, t_char * out_value, long max_length);
    static bool xml_get_hexidecimal_attribute(t_char const * input, t_char const * attribute_name, unsigned long * out_value);

private:
    t_char const * m_tag_text;
};

template<typename t_char>
class c_xml_parser
{
public:
    enum
    {
        _parser_error_bit = 0,
        _parser_overflow_bit,
        k_number_of_parser_flags,
    };

    c_xml_parser(void);
    virtual ~c_xml_parser(void);
    void set_parsers(c_xml_tag_parser<t_char> ** const tag_parsers, long number_of_tag_parsers);
    bool parse_text(t_char const * text, t_char * output_text_buffer, long output_text_buffer_length);
    virtual bool parse_non_tag(t_char const * stream, long * out_text_stream_characters_parsed, t_char * output_text_buffer, long output_text_buffer_length, long * out_output_characters_written);
    bool parse_xml_tag(t_char const * stream, long * out_text_stream_characters_parsed, t_char * output_text_buffer, long output_text_buffer_length, long * out_output_characters_written);
    bool has_overflowed(void);

private:
    long m_number_of_tag_parsers;
    c_xml_tag_parser<t_char> ** m_tag_parsers;
    long m_flags;
};

/* ---------- prototypes */

extern wchar_t const * xstrchr(wchar_t const * string, wchar_t character);

/* ---------- globals */

/* ---------- public code */

template<typename t_char>
inline t_char const * c_xml_tag_parser<t_char>::get_tag_text(void)
{
    return m_tag_text;
}

template<typename t_char>
inline bool c_xml_parser<t_char>::has_overflowed(void)
{
    return (TEST_BIT(m_flags, _parser_overflow_bit) != 0);
}

#endif // __XML_PARSER_H__

