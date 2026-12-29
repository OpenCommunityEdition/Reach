/* ---------- headers */

#include "omaha\interface\user_interface_html_text_parsers.h"

#include <string.h>

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\text\draw_string.h"
#include "omaha\text\unicode.h"

/* ---------- constants */

enum
{
    k_html_alignment_left_char = 0xE405,
    k_html_alignment_right_char = 0xE406,
    k_html_alignment_center_char = 0xE407,
    k_html_font_close_char = 0xE408,
    k_html_color_close_char = 0xE409,
    k_html_alignment_close_char = 0xE40A,

    k_html_font_attribute_length = 64,
    k_html_align_attribute_length = 32,
    k_html_output_sequence_length = 16,
    k_html_font_name_count = 11,
};

/* ---------- definitions */

/* ---------- prototypes */

bool build_unicode_font_change_sequence(e_font_id font_id, wchar_t * output_buffer, long output_buffer_length);
bool build_unicode_color_change_sequence(unsigned long color, wchar_t * output_buffer, long output_buffer_length);
bool get_html_alignment_change(wchar_t const * input, e_text_justification * out_justification);

/* ---------- globals */

/* ---------- public code */

c_html_comment_game_tag_parser::c_html_comment_game_tag_parser(void) :
    c_simple_game_tag_parser(L"<!--")
{
}

bool c_html_comment_game_tag_parser::parse_tag(
    wchar_t const * input,
    long * input_offset,
    wchar_t * output,
    long output_length,
    long * output_offset)
{
    (void)output;
    (void)output_length;
    (void)output_offset;

    bool success = true;
    {
        wchar_t const close_sequence[] = L"-->";
        wchar_t const * tag_end = ustrstr(input, close_sequence);
        if (tag_end != NULL)
        {
            tag_end += 3;
            *input_offset = tag_end - input;
        }
        else
        {
            *input_offset = ustrlen(input);
        }
    }

    return success;
}

c_html_line_break_game_tag_parser::c_html_line_break_game_tag_parser(void) :
    c_simple_game_tag_parser(L"<br")
{
}

bool c_html_line_break_game_tag_parser::parse_tag(
    wchar_t const * input,
    long * input_offset,
    wchar_t * output,
    long output_length,
    long * output_offset)
{
    bool success = false;
    {
        wchar_t const * tag_end = ustrchr(input, L'>');
        if (tag_end != NULL)
        {
            wchar_t const replacement[] = L"\n";
            {
                long const replacement_length = 1;
                if (output_length >= replacement_length)
                {
                    for (long char_index = 0; char_index < replacement_length; char_index++)
                    {
                        output[char_index] = replacement[char_index];
                    }
                    *input_offset = (tag_end - input) + 1;
                    *output_offset = replacement_length;
                    success = true;
                }
                else
                {
                    generate_event(_event_warning, "ui: unable to parse html <br/> tag");
                }
            }
        }
        else
        {
            generate_event(_event_warning, "ui: unterminated html <br/> tag");
        }
    }

    return success;
}

c_html_paragraph_game_tag_parser::c_html_paragraph_game_tag_parser(void) :
    c_simple_game_tag_parser(L"<p")
{
}

bool c_html_paragraph_game_tag_parser::parse_tag(
    wchar_t const * input,
    long * input_offset,
    wchar_t * output,
    long output_length,
    long * output_offset)
{
    bool success = false;
    {
        wchar_t const * tag_end = ustrchr(input, L'>');
        if (tag_end != NULL)
        {
            wchar_t const replacement[] = L"\n\n";
            long const replacement_length = 2;
            if (output_length >= replacement_length)
            {
                long output_index;
                for (output_index = 0; output_index < replacement_length; output_index++)
                {
                    output[output_index] = replacement[output_index];
                }
                *input_offset = (tag_end - input) + 1;
                *output_offset = replacement_length;

                e_text_justification justification;
                if (get_html_alignment_change(input, &justification))
                {
                    if (output_index < output_length)
                    {
                        switch (justification)
                        {
                        case _text_justification_left:
                            output[output_index++] = k_html_alignment_left_char;
                            break;
                        case _text_justification_right:
                            output[output_index++] = k_html_alignment_right_char;
                            break;
                        case _text_justification_center:
                            output[output_index++] = k_html_alignment_center_char;
                            break;
                        }
                        (*output_offset)++;
                    }
                    else
                    {
                        generate_event(_event_warning, "ui: unable to parse html justification change in <p> tag");
                    }
                }

                success = true;
            }
            else
            {
                generate_event(_event_warning, "ui: unable to parse html <p> tag");
            }
        }
        else
        {
            generate_event(_event_warning, "ui: unterminated html <p> tag");
        }
    }

    return success;
}

c_html_paragraph_close_game_tag_parser::c_html_paragraph_close_game_tag_parser(void) :
    c_simple_game_tag_parser(L"</p")
{
}

bool c_html_paragraph_close_game_tag_parser::parse_tag(
    wchar_t const * input,
    long * input_offset,
    wchar_t * output,
    long output_length,
    long * output_offset)
{
    bool success = false;
    {
        wchar_t const * tag_end = ustrchr(input, L'>');
        if (tag_end != NULL)
        {
            wchar_t const replacement[] = { k_html_alignment_close_char, L'\n', L'\n', L'\0' };
            {
                long const replacement_length = 3;
                if (output_length >= replacement_length)
                {
                    for (long char_index = 0; char_index < replacement_length; char_index++)
                    {
                        output[char_index] = replacement[char_index];
                    }
                    *input_offset = (tag_end - input) + 1;
                    *output_offset = replacement_length;
                    success = true;
                }
                else
                {
                    generate_event(_event_warning, "ui: unable to parse html </p> tag");
                }
            }
        }
        else
        {
            generate_event(_event_warning, "ui: unterminated html </p> tag");
        }
    }

    return success;
}

c_html_div_game_tag_parser::c_html_div_game_tag_parser(void) :
    c_simple_game_tag_parser(L"<div")
{
}

bool c_html_div_game_tag_parser::parse_tag(
    wchar_t const * input,
    long * input_offset,
    wchar_t * output,
    long output_length,
    long * output_offset)
{
    bool success = false;
    {
        wchar_t const * tag_end = ustrchr(input, L'>');
        if (tag_end != NULL)
        {
            wchar_t const replacement[] = L"\n";
            long const replacement_length = 1;
            if (output_length >= replacement_length)
            {
                long output_index;
                for (output_index = 0; output_index < replacement_length; output_index++)
                {
                    output[output_index] = replacement[output_index];
                }
                *input_offset = (tag_end - input) + 1;
                *output_offset = replacement_length;

                e_text_justification justification;
                if (get_html_alignment_change(input, &justification))
                {
                    if (output_index < output_length)
                    {
                        switch (justification)
                        {
                        case _text_justification_left:
                            output[output_index++] = k_html_alignment_left_char;
                            break;
                        case _text_justification_right:
                            output[output_index++] = k_html_alignment_right_char;
                            break;
                        case _text_justification_center:
                            output[output_index++] = k_html_alignment_center_char;
                            break;
                        }
                        (*output_offset)++;
                    }
                    else
                    {
                        generate_event(_event_warning, "ui: unable to parse html justification change in <div> tag");
                    }
                }

                success = true;
            }
            else
            {
                generate_event(_event_warning, "ui: unable to parse html <div> tag");
            }
        }
        else
        {
            generate_event(_event_warning, "ui: unterminated html <div> tag");
        }
    }

    return success;
}

c_html_div_close_game_tag_parser::c_html_div_close_game_tag_parser(void) :
    c_simple_game_tag_parser(L"</div")
{
}

bool c_html_div_close_game_tag_parser::parse_tag(
    wchar_t const * input,
    long * input_offset,
    wchar_t * output,
    long output_length,
    long * output_offset)
{
    bool success = false;
    {
        wchar_t const * tag_end = ustrchr(input, L'>');
        if (tag_end != NULL)
        {
            wchar_t const replacement[] = { k_html_alignment_close_char, L'\n', L'\0' };
            {
                long const replacement_length = 2;
                if (output_length >= replacement_length)
                {
                    for (long char_index = 0; char_index < replacement_length; char_index++)
                    {
                        output[char_index] = replacement[char_index];
                    }
                    *input_offset = (tag_end - input) + 1;
                    *output_offset = replacement_length;
                    success = true;
                }
                else
                {
                    generate_event(_event_warning, "ui: unable to parse html </div> tag");
                }
            }
        }
        else
        {
            generate_event(_event_warning, "ui: unterminated html </div> tag");
        }
    }

    return success;
}

c_html_font_game_tag_parser::c_html_font_game_tag_parser(void) :
    c_simple_game_tag_parser(L"<font")
{
}

bool c_html_font_game_tag_parser::parse_tag(
    wchar_t const * input,
    long * input_offset,
    wchar_t * output,
    long output_length,
    long * output_offset)
{
    bool success = false;
    {
        wchar_t const * tag_end = ustrchr(input, L'>');
        if (tag_end != NULL)
        {
            wchar_t face_value[k_html_font_attribute_length];
            {
                bool found_font = false;
                wchar_t const * font_names[k_html_font_name_count] =
                {
                    L"terminal",
                    L"body_text",
                    L"title",
                    L"super_large",
                    L"large_body",
                    L"split_screen_hud_message",
                    L"full_screen_hud_message",
                    L"english_body_text",
                    L"hud_number",
                    L"subtitle",
                    L"main_menu",
                };
                {
                    wchar_t sequence[k_html_output_sequence_length] = { 0 };
                    {
                        e_font_id font_id;
                        long sequence_length = 0;
                        if (c_xml_tag_parser<wchar_t>::xml_get_string_attribute(input, L"face", face_value, k_html_font_attribute_length))
                        {
                            for (unsigned long font_index = 0; font_index < k_html_font_name_count; font_index++)
                            {
                                if (ustrnicmp(face_value, font_names[font_index], k_html_font_attribute_length) == 0)
                                {
                                    font_id = static_cast<e_font_id>(font_index);
                                    found_font = true;
                                    break;
                                }
                            }
                        }

                        if (found_font)
                        {
                            if (build_unicode_font_change_sequence(font_id, sequence + sequence_length, k_html_output_sequence_length - sequence_length))
                            {
                                sequence_length += 2;
                            }
                        }

                        if (sequence_length > 0)
                        {
                            if (sequence_length <= output_length)
                            {
                                for (long char_index = 0; char_index < sequence_length; char_index++)
                                {
                                    output[char_index] = sequence[char_index];
                                }
                                *input_offset = (tag_end - input) + 1;
                                *output_offset = sequence_length;
                                success = true;
                            }
                            else
                            {
                                generate_event(_event_warning, "ui: unable to parse html <font> tag");
                            }
                        }
                        else
                        {
                            generate_event(_event_warning, "ui: empty html <font> tag");
                        }
                    }
                }
            }
        }
        else
        {
            generate_event(_event_warning, "ui: unterminated html <font> tag");
        }
    }

    return success;
}

c_html_font_close_game_tag_parser::c_html_font_close_game_tag_parser(void) :
    c_simple_game_tag_parser(L"</font")
{
}

bool c_html_font_close_game_tag_parser::parse_tag(
    wchar_t const * input,
    long * input_offset,
    wchar_t * output,
    long output_length,
    long * output_offset)
{
    bool success = false;
    {
        wchar_t const * tag_end = ustrchr(input, L'>');
        if (tag_end != NULL)
        {
            wchar_t const replacement[] = { k_html_font_close_char, L'\0' };
            {
                long const replacement_length = 1;
                if (output_length >= replacement_length)
                {
                    for (long char_index = 0; char_index < replacement_length; char_index++)
                    {
                        output[char_index] = replacement[char_index];
                    }
                    *input_offset = (tag_end - input) + 1;
                    *output_offset = replacement_length;
                    success = true;
                }
                else
                {
                    generate_event(_event_warning, "ui: unable to parse html </font> tag");
                }
            }
        }
        else
        {
            generate_event(_event_warning, "ui: unterminated html </font> tag");
        }
    }

    return success;
}

c_color_game_tag_parser::c_color_game_tag_parser(void) :
    c_simple_game_tag_parser(L"<color")
{
}

bool c_color_game_tag_parser::parse_tag(
    wchar_t const * input,
    long * input_offset,
    wchar_t * output,
    long output_length,
    long * output_offset)
{
    bool success = false;
    {
        wchar_t const * tag_end = ustrchr(input, L'>');
        if (tag_end != NULL)
        {
            unsigned long color;
            bool has_color = false;
            wchar_t sequence[k_html_output_sequence_length] = { 0 };
            long chars_written = 0;
            if (c_xml_tag_parser<wchar_t>::xml_get_hexidecimal_attribute(input, L"argb", &color))
            {
                has_color = true;
            }

            if (has_color)
            {
                if (build_unicode_color_change_sequence(color, sequence + chars_written, k_html_output_sequence_length - chars_written))
                {
                    chars_written += 5;
                }
            }

            if (chars_written > 0)
            {
                if (chars_written <= output_length)
                {
                    for (long char_index = 0; char_index < chars_written; char_index++)
                    {
                        output[char_index] = sequence[char_index];
                    }
                    *input_offset = (tag_end - input) + 1;
                    *output_offset = chars_written;
                    success = true;
                }
                else
                {
                    generate_event(_event_warning, "ui: unable to parse <color> tag");
                }
            }
            else
            {
                generate_event(_event_warning, "ui: empty <color> tag");
            }
        }
        else
        {
            generate_event(_event_warning, "ui: unterminated <color> tag");
        }
    }

    return success;
}

c_color_close_game_tag_parser::c_color_close_game_tag_parser(void) :
    c_simple_game_tag_parser(L"</color")
{
}

bool c_color_close_game_tag_parser::parse_tag(
    wchar_t const * input,
    long * input_offset,
    wchar_t * output,
    long output_length,
    long * output_offset)
{
    bool success = false;
    {
        wchar_t const * tag_end = ustrchr(input, L'>');
        if (tag_end != NULL)
        {
            wchar_t const replacement[] = { k_html_color_close_char, L'\0' };
            {
                long const replacement_length = 1;
                if (output_length >= replacement_length)
                {
                    for (long char_index = 0; char_index < replacement_length; char_index++)
                    {
                        output[char_index] = replacement[char_index];
                    }
                    *input_offset = (tag_end - input) + 1;
                    *output_offset = replacement_length;
                    success = true;
                }
                else
                {
                    generate_event(_event_warning, "ui: unable to parse </color> tag");
                }
            }
        }
        else
        {
            generate_event(_event_warning, "ui: unterminated </color> tag");
        }
    }

    return success;
}

bool build_unicode_font_change_sequence(e_font_id font_id, wchar_t * output_buffer, long output_buffer_length)
{
    bool result;
    if (output_buffer_length >= 2)
    {
        unicode_set_font_change_character_sequence(font_id, output_buffer);
        result = true;
    }
    else
    {
        result = false;
    }

    return result;
}

bool build_unicode_color_change_sequence(unsigned long color, wchar_t * output_buffer, long output_buffer_length)
{
    bool result;
    if (output_buffer_length >= 5)
    {
        unicode_set_color_change_character_sequence(color, output_buffer);
        result = true;
    }
    else
    {
        result = false;
    }

    return result;
}

bool get_html_alignment_change(wchar_t const * input, e_text_justification * out_justification)
{
    bool found_alignment = false;
    wchar_t align_value[k_html_align_attribute_length];
    if (c_xml_tag_parser<wchar_t>::xml_get_string_attribute(input, L"align", align_value, k_html_align_attribute_length))
    {
        found_alignment = true;
        if (ustrnicmp(align_value, L"left", k_html_align_attribute_length) == 0)
        {
            *out_justification = _text_justification_left;
        }
        else if (ustrnicmp(align_value, L"center", k_html_align_attribute_length) == 0)
        {
            *out_justification = _text_justification_center;
        }
        else if (ustrnicmp(align_value, L"right", k_html_align_attribute_length) == 0)
        {
            *out_justification = _text_justification_right;
        }
        else
        {
            found_alignment = false;
        }
    }

    return found_alignment;
}
