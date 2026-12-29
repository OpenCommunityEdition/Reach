#pragma once
#ifndef __UNICODE_H__
#define __UNICODE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct utf8;

#pragma pack(push, 1)
struct utf32
{
    long character;
};
#pragma pack(pop)

struct s_escape_table
{
    wchar_t escape_character;
    unsigned short alignment_reserved;
    utf32 replacement;
    void (*ascii_handler)(char const *, char const **, utf32 *, long, long *);
    void (*wchar_handler)(wchar_t const *, wchar_t const **, utf32 *, long, long *);
};

struct utf8
{
    unsigned char character;
};

/* ---------- prototypes */

extern int ustrcmp(wchar_t const * s1, wchar_t const * s2);
extern int ustricmp(wchar_t const * s1, wchar_t const * s2);
extern wchar_t const * ustrstr(wchar_t const * s1, wchar_t const * s2);
extern unsigned int ustrlen(wchar_t const * s);
extern wchar_t const * ustrchr(wchar_t const * s, wchar_t c);
extern int usnprintf(wchar_t * string, long size, wchar_t const * format, ...);

extern int usnzprintf(wchar_t * string, long size, wchar_t const * format, ...);

extern wchar_t * ustrncpy(wchar_t * s1, wchar_t const * s2, long size);
extern wchar_t * ustrnzcpy(wchar_t * s1, wchar_t const * s2, long s1_size);
extern wchar_t * ustrnzcat(wchar_t * s1, wchar_t const * s2, long s1_size);
extern wchar_t * ustrnupr(wchar_t * s1, long size);
extern wchar_t * ustrnlwr(wchar_t * s1, long size);
extern int ustrncmp(wchar_t const * s1, wchar_t const * s2, long size);
extern int ustrnicmp(wchar_t const * s1, wchar_t const * s2, long size);
extern void wchar_string_to_clean_wchar_string(wchar_t const * source, wchar_t * destination, long max_chars, long * out_length);
extern void ascii_string_to_wchar_string(char const * source, wchar_t * destination, long max_chars, long * out_length);
extern void utf8_string_to_wchar_string(utf8 const * source, wchar_t * destination, long max_chars, long * out_length);
extern void truncate_wchar_string_to_ascii_string(wchar_t const * source, char * destination, long destination_length, long * out_length);
extern int usnzprintf(wchar_t * buffer, long buffer_size, wchar_t const * format, ...);
extern unsigned int ustrnlen(wchar_t const * string, long size);

extern utf32 wchar_string_to_utf32_characters(wchar_t const * source, s_escape_table const * escape_table, wchar_t const ** out_source, long * out_source_chars_read, utf32 * out_characters, long max_characters, long * out_characters_written);
extern void ascii_string_to_utf32_string(char const * source, s_escape_table const * escape_table, utf32 * destination, long max_characters, long * out_characters_read);
extern void wchar_string_to_utf32_string(wchar_t const * source, s_escape_table const * escape_table, utf32 * destination, long max_characters, long * out_characters_read);
extern bool utf32_isspace(utf32 character);
extern bool utf32_isprint(utf32 character);
extern bool utf32_ismonochrome(utf32 character);
extern bool utf32_can_line_break(utf32 previous_character, utf32 character);
extern int uvsnzprintf(wchar_t * string, long size, wchar_t const * format, char * argument_list);

/* ---------- globals */

/* ---------- public code */

extern void unicode_set_font_change_character_sequence(enum e_font_id font_id, wchar_t * const out_sequence);
extern void unicode_set_color_change_character_sequence(unsigned long color, wchar_t * const out_sequence);
#endif // __UNICODE_H__
