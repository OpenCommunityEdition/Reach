#pragma once
#ifndef __CSERIES_STRINGS_H__
#define __CSERIES_STRINGS_H__

/* ---------- headers */

#include "core\corelib\cseries\cseries_string.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

#ifndef __STATIC_STRING_H__

template<long k_maximum_count>
struct s_static_string
{
    char m_string[k_maximum_count];
    typedef char t_buffer[k_maximum_count];
    operator char const *(void) const { return m_string; }
    t_buffer & get_buffer(void)
    {
        return m_string;
    }
    char const * get_string(void) const;
    void set(char const * string);
    void set_wchar(wchar_t const * string);
    void clear(void);
    void null_terminate(void)
    {
        m_string[k_maximum_count - 1] = '\0';
    }
    char const * print(char const * format, ...);
    long length(void) const;
    bool is_equal(char const * string) const;
    char const * append(char const * string)
    {
        csstrnzcat(m_string, string, k_maximum_count);
        return m_string;
    }
    char const * append_print(char const * format, ...);
};

template<long k_maximum_count>
class c_static_string : public s_static_string<k_maximum_count>
{
public:
    c_static_string(void);
    c_static_string(char const * string);
};

class c_string_builder : public s_static_string<256>
{
public:
    c_string_builder(char const * format, ...);
    ~c_string_builder(void);
};

#endif // __STATIC_STRING_H__

/* ---------- prototypes */

extern char const * find_string_end(char const * string, char const * delimiter);
extern void wchar_string_to_ascii_string(wchar_t const * source, char * destination, long destination_length, long * out_length);
extern void string_replace_character(char * string, char find, char replace);
extern bool string_is_not_empty(char const * string);
extern char const * find_string_end_not_in_delimiter(char const * string, char const * delimiters);
extern void string_terminate_at_first_delimiter(char * string, char const * delimiters);
extern long string_list_find(char const * string, long count, char const * const * const list);
template<typename t_element> class c_wrapped_array;
class c_wrapped_flags;
extern long string_list_find_explicit(c_wrapped_array<char const> const & string, c_wrapped_array<char const *> const & string_list);
extern void string_copy_until_delimiter(c_wrapped_array<char> out_dest, char const * source, char const * delimiters);
extern void string_copy_bounded(c_wrapped_array<char> out_dest_string, c_wrapped_array<char const> source_string);
extern void parse_flags_string(char const * flags_string, c_wrapped_array<char const *> const & flag_names, c_wrapped_flags out_flags);


/* ---------- globals */

/* ---------- public code */

#endif // __CSERIES_STRINGS_H__
