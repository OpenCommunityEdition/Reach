/* ---------- headers */

#include <string.h>

#include "omaha\interface\user_interface_text_parser.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\interface\user_interface_global_text_parsers.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\text\unicode.h"
#include "omaha\text\xml_parser.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\user_interface_text_parser.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- private variables */

static c_user_interface_text_parse_manager g_parse_manager;

/* ---------- public code */

bool unicode_character_is_magic_character(wchar_t character)
{
    return g_parse_manager.unicode_character_is_magic_character(character);
}

bool c_user_interface_text_parse_manager::unicode_character_is_magic_character(wchar_t character)
{
    return IN_RANGE_INCLUSIVE(character, k_first_parse_magic_character, k_last_parse_magic_character);
}

void user_interface_text_parser_initialize(void)
{
    g_parse_manager.initialize();
    user_interface_register_global_text_parsers();
}

void user_interface_text_parser_dispose(void)
{
    user_interface_unregister_global_text_parsers();
    g_parse_manager.dispose();
}

void user_interface_text_parser_register(c_game_tag_parser * parser, long screen_index)
{
    g_parse_manager.register_parser(parser, screen_index);
}

void user_interface_text_parser_unregister(c_game_tag_parser * parser, long screen_index)
{
    g_parse_manager.unregister_parser(parser, screen_index);
}

bool user_interface_text_parse_xml(wchar_t const * text_buffer, wchar_t * output_buffer, long output_buffer_length, bool * has_overflowed, long screen_index)
{
    return g_parse_manager.parse_xml_text(text_buffer, output_buffer, output_buffer_length, has_overflowed, screen_index);
}

bool user_interface_text_parse_magic_character(wchar_t character, wchar_t * result_buffer, long result_buffer_length)
{
    return g_parse_manager.parse_magic_character(character, result_buffer, result_buffer_length);
}

c_game_tag_parser::c_game_tag_parser(wchar_t const * tag_text) :
    c_xml_tag_parser<wchar_t>(tag_text),
    m_magic_character(0)
{
}

c_game_tag_parser::~c_game_tag_parser(void)
{
}

c_simple_game_tag_parser::c_simple_game_tag_parser(wchar_t const * tag_text) :
    c_game_tag_parser(tag_text)
{
}

bool c_simple_game_tag_parser::parse_tag(wchar_t const * text_stream, long * out_text_stream_characters_parsed, wchar_t * output_text_buffer, long output_text_buffer_length, long * out_output_characters_written)
{
    (void)text_stream;
    (void)out_text_stream_characters_parsed;
    (void)output_text_buffer;
    (void)output_text_buffer_length;
    (void)out_output_characters_written;

    bool success = true;
    assert_tag_debug_untracked_jul_11_2011(166, !"implement me in a derived class!");
    return success;
}

bool c_simple_game_tag_parser::get_magic_string(wchar_t * buffer, long buffer_length)
{
    (void)buffer;
    (void)buffer_length;

    return false;
}

c_magic_string_game_tag_parser::c_magic_string_game_tag_parser(wchar_t const * tag_text, void * callback_data, t_magic_string_game_tag_parser_callback callback) :
    c_game_tag_parser(tag_text),
    m_callback_data(callback_data),
    m_callback(callback)
{
    vassert_tag_debug_untracked_jul_11_2011(188, m_callback!=NULL, "m_game_data_function!=NULL");
}

bool c_magic_string_game_tag_parser::parse_tag(wchar_t const * text_stream, long * out_text_stream_characters_parsed, wchar_t * output_text_buffer, long output_text_buffer_length, long * out_output_characters_written)
{
    (void)output_text_buffer_length;

    bool success = false;
    wchar_t const * tag_end = xstrchr(text_stream, '>');
    if (tag_end != NULL)
    {
        *out_text_stream_characters_parsed = tag_end - text_stream + 1;
        *output_text_buffer = get_magic_character();
        *out_output_characters_written = 1;
        success = true;
    }
    else
    {
        generate_event(_event_warning, "ui: unterminated XML tag");
    }

    return success;
}

bool c_magic_string_game_tag_parser::get_magic_string(wchar_t * buffer, long buffer_length)
{
    assert_tag_debug_untracked_jul_11_2011(222, buffer!=NULL);
    assert_tag_debug_untracked_jul_11_2011(223, buffer_length>0);

    return m_callback(m_callback_data, buffer, buffer_length);
}

c_user_interface_text_parse_manager::c_user_interface_text_parse_manager(void) :
    m_tag_parser_count(0)
{
    memset(m_tag_parsers, 0, sizeof(m_tag_parsers));
}

void c_user_interface_text_parse_manager::initialize(void)
{
    memset(m_tag_parsers, 0, sizeof(m_tag_parsers));
}

void c_user_interface_text_parse_manager::dispose(void)
{
}

void c_user_interface_text_parse_manager::register_parser(c_game_tag_parser * parser, long screen_index)
{
    if (m_tag_parser_count < NUMBEROF(m_tag_parsers))
    {
        bool unique_parser = true;
        for (long existing_parser_index = 0; existing_parser_index < m_tag_parser_count; existing_parser_index++)
        {
            if (m_tag_parsers[existing_parser_index].screen_index != screen_index
                || ustrcmp(m_tag_parsers[existing_parser_index].parser->get_tag_text(), parser->get_tag_text()) != 0)
            {
            }
            else
            {
                char parser_tag_text[128];
                wchar_string_to_ascii_string(parser->get_tag_text(), parser_tag_text, NUMBEROF(parser_tag_text), NULL);
                generate_event(_event_warning, "ui: tried to register duplicate text parser '%s'", parser_tag_text);
                unique_parser = false;
                break;
            }
        }

        if (unique_parser)
        {
            c_big_flags<k_maximum_tag_parsers> magic_character_bitvector;

            long parser_index = m_tag_parser_count;
            assert_tag_debug_untracked_jul_11_2011(284, parser!=NULL);

            for (parser_index = 0; parser_index < m_tag_parser_count; parser_index++)
            {
                assert_tag_debug_untracked_jul_11_2011(292, m_tag_parsers[parser_index].parser!=NULL);
                wchar_t magic_character = m_tag_parsers[parser_index].parser->get_magic_character();
                long magic_character_index = magic_character - k_first_parse_magic_character;
                magic_character_bitvector.set(magic_character_index, true);
            }

            parser_index = m_tag_parser_count;
            assert_tag_debug_untracked_jul_11_2011(300, VALID_INDEX(parser_index, NUMBEROF(m_tag_parsers)));
            assert_tag_debug_untracked_jul_11_2011(301, m_tag_parsers[parser_index].parser==NULL);

            m_tag_parsers[parser_index].parser = parser;
            m_tag_parsers[parser_index].screen_index = screen_index;

            parser->set_magic_character(0);

            for (parser_index = 0; parser_index < NUMBEROF(m_tag_parsers) && magic_character_bitvector.test(parser_index); parser_index++)
            {
            }

            wchar_t magic_character = static_cast<wchar_t>(k_first_parse_magic_character + parser_index);
            parser->set_magic_character(magic_character);

            m_tag_parser_count++;
        }
    }
    else
    {
        generate_event(_event_warning, "ui: maximum number of text tag parsers registered!");
    }
}

void c_user_interface_text_parse_manager::unregister_parser(c_game_tag_parser * parser, long screen_index)
{
    assert_tag_debug_untracked_jul_11_2011(333, parser!=NULL);

    if (IN_RANGE_INCLUSIVE(parser->get_magic_character(), k_first_parse_magic_character, k_last_parse_magic_character))
    {
        for (long parser_index = 0; parser_index < m_tag_parser_count; parser_index++)
        {
            if (m_tag_parsers[parser_index].parser == parser && m_tag_parsers[parser_index].screen_index == screen_index)
            {
                m_tag_parsers[parser_index].parser = NULL;
                for (long index = parser_index; index < m_tag_parser_count; index++)
                {
                    m_tag_parsers[index] = m_tag_parsers[index + 1];
                }
                m_tag_parser_count--;
                break;
            }
        }
    }
}

bool c_user_interface_text_parse_manager::parse_xml_text(wchar_t const * text_buffer, wchar_t * output_buffer, long output_buffer_length, bool * has_overflowed, long screen_index)
{
    c_xml_parser<wchar_t> parser;
    c_xml_tag_parser<wchar_t> * available_parsers[k_maximum_tag_parsers];
    long available_parser_count = 0;

    for (long parser_index = 0; parser_index < m_tag_parser_count; parser_index++)
    {
        if (m_tag_parsers[parser_index].screen_index == NONE || m_tag_parsers[parser_index].screen_index == screen_index)
        {
            available_parsers[available_parser_count++] = m_tag_parsers[parser_index].parser;
        }
    }

    parser.set_parsers(available_parsers, available_parser_count);
    bool success = parser.parse_text(text_buffer, output_buffer, output_buffer_length);
    if (has_overflowed != NULL)
    {
        *has_overflowed = parser.has_overflowed();
    }
    return success;
}

bool c_user_interface_text_parse_manager::parse_magic_character(wchar_t character, wchar_t * result_buffer, long result_buffer_length)
{
    bool success = false;
    wchar_t parse_result_buffer[1024];
    long parser_index;

    parse_result_buffer[0] = 0;

    assert_tag_debug_untracked_jul_11_2011(406, result_buffer!=NULL);
    assert_tag_debug_untracked_jul_11_2011(407, result_buffer_length>0);
    assert_tag_debug_untracked_jul_11_2011(408, unicode_character_is_magic_character(character));

    for (parser_index = 0; parser_index < m_tag_parser_count; parser_index++)
    {
        assert_tag_debug_untracked_jul_11_2011(412, m_tag_parsers[parser_index].parser!=NULL);

        if (m_tag_parsers[parser_index].parser->get_magic_character() == character)
        {
            if (m_tag_parsers[parser_index].parser->get_magic_string(parse_result_buffer, NUMBEROF(parse_result_buffer)))
            {
                long parse_result_string_length = static_cast<long>(ustrnlen(parse_result_buffer, NUMBEROF(parse_result_buffer)));
                long const result_string_length = static_cast<long>(ustrnlen(result_buffer, result_buffer_length));

                if (parse_result_string_length == 0)
                {
                    memmove(result_buffer, result_buffer + 1, result_string_length * sizeof(wchar_t));
                }
                else if (parse_result_string_length == 1)
                {
                    result_buffer[0] = parse_result_buffer[0];
                }
                else
                {
                    long new_result_buffer_length = result_string_length + parse_result_string_length;
                    if (new_result_buffer_length > result_buffer_length)
                    {
                        parse_result_string_length -= new_result_buffer_length - result_buffer_length;
                    }
                    long replacement_difference = parse_result_string_length - 1;
                    assert_tag_debug_untracked_jul_11_2011(454, replacement_difference>=0);

                    new_result_buffer_length = result_string_length + replacement_difference + 1;
                    wchar_t const * src = result_buffer + 1;
                    wchar_t * dest = result_buffer + replacement_difference + 1;
                    long const replace_count = (result_string_length - 1 > result_buffer_length - replacement_difference - 1)
                        ? (result_buffer_length - replacement_difference - 1)
                        : (result_string_length - 1);
                    assert_tag_debug_untracked_jul_11_2011(463, replace_count>=0);

                    if (replace_count > 0)
                    {
                        memmove(dest, src, replace_count * sizeof(wchar_t));
                    }

                    memcpy(result_buffer, parse_result_buffer, (replacement_difference + 1) * sizeof(wchar_t));
                    result_buffer[new_result_buffer_length - 1] = 0;
                }

                success = true;
            }

            break;
        }
    }

    return success;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- private code */
