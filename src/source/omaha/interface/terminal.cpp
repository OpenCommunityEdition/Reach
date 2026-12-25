/* ---------- headers */

#include "omaha\interface\terminal.h"

#include <stdarg.h>
#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "foundation\baselib\memory\allocation_interface.h"
#include "foundation\baselib\multithreading\synchronization\critical_section_windows.h"
#include "omaha\cseries\cseries.h"
#include "omaha\dialogs\edit_text.h"
#include "omaha\input\input.h"
#include "omaha\interface\interface_constants.h"
#include "omaha\main\console.h"
#include "omaha\math\color_math.h"
#include "omaha\math\integer_math.h"
#include "omaha\multithreading\synchronization_spasm.h"
#include "omaha\networking\tools\telnet_console.h"
#include "omaha\profiler\profiler.h"
#include "omaha\text\draw_string.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\terminal.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

static bool terminal_update_input(float dt);
static void terminal_handle_key(key_stroke const * key);
static void terminal_update_output(float dt);
static long terminal_new_line(char const * buffer, argb_color const * color, bool tabstop);
static void terminal_remove_line(long line_index);

/* ---------- globals */

bool g_terminal_render_enable = true;

/* ---------- private variables */

static float const k_output_linger_seconds = 4.0f;
static float const k_output_fade_seconds = 1.0f;
static float const k_insertion_point_flash_seconds = 1.0f;
static short const terminal_tab_stops[5] = { 160, 320, 470, 620, 770 };
static float const k_output_total_seconds = k_output_linger_seconds + k_output_fade_seconds;
static s_terminal_globals terminal_globals;

/* ---------- public code */

void terminal_initialize(void)
{
    if (!terminal_globals.initialized)
    {
        terminal_globals.output_lines = data_new(
            "terminal output",
            k_output_maximum_lines,
            sizeof(output_line_datum),
            0,
            __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
            108,
            g_heap_allocation);
        data_make_valid(terminal_globals.output_lines);

        terminal_globals.input_state = NULL;
        terminal_globals.newest_output_line_index = NONE;
        terminal_globals.oldest_output_line_index = NONE;
        terminal_globals.initialized = true;
    }
}

void terminal_dispose(void)
{
    if (terminal_globals.initialized)
    {
        if (terminal_globals.output_lines != NULL)
        {
            if (terminal_globals.output_lines->valid)
            {
                data_make_invalid(terminal_globals.output_lines);
            }
            data_dispose(terminal_globals.output_lines, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 136);
            terminal_globals.output_lines = NULL;
        }

        terminal_globals.initialized = false;
    }
}

void terminal_clear(void)
{
    if (terminal_globals.initialized)
    {
        c_critical_section_scope scope(
            false ? g_omaha_invalid_critical_section : g_omaha_critical_sections[_critical_section_terminal]);

        terminal_globals.newest_output_line_index = NONE;
        terminal_globals.oldest_output_line_index = NONE;

        data_delete_all(terminal_globals.output_lines);
    }
}

bool terminal_gets_active(void)
{
    return terminal_globals.input_state != NULL;
}

bool terminal_gets_begin(terminal_gets_state * state)
{
    bool success = false;
    c_critical_section_scope local_critical_section_scope(
        false ? g_omaha_invalid_critical_section : g_omaha_critical_sections[_critical_section_terminal]);

    assert_tag_debug_untracked_jul_11_2011(175, state);

    if (!terminal_gets_active())
    {
        terminal_globals.input_state = state;
        terminal_globals.input_state->edit.buffer = terminal_globals.input_state->result;
        terminal_globals.input_state->edit.maximum_length = NUMBEROF(state->result) - 1;
        terminal_globals.input_state->horizontal_scroll_amount = 0;
        edit_text_new(&terminal_globals.input_state->edit);
        state->key_count = 0;

        success = true;
    }

    return success;
}

void terminal_gets_end(terminal_gets_state const * state)
{
    c_critical_section_scope local_critical_section_scope(
        false ? g_omaha_invalid_critical_section : g_omaha_critical_sections[_critical_section_terminal]);

    if (state == terminal_globals.input_state)
    {
        terminal_globals.input_state = NULL;
    }
}

bool terminal_update(float dt)
{
    bool success = false;
    static long profile_index = profiler_add_new_definition("terminal_update", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 208);
    c_profile_instance profile(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

    if (terminal_globals.initialized)
    {
        c_critical_section_scope local_critical_section_scope(
            false ? g_omaha_invalid_critical_section : g_omaha_critical_sections[_critical_section_terminal]);

        success = terminal_update_input(dt);

        if (!debugging_system_has_focus())
        {
            terminal_update_output(dt);
        }
    }

    return success;
}

void terminal_suppress_output(bool suppress_output)
{
    terminal_globals.suppress_output = suppress_output;
}

void terminal_printf(argb_color const * color, char const * format, ...)
{
    assert_tag_debug_untracked_jul_11_2011(239, format!=NULL);

    if (terminal_globals.initialized && !terminal_globals.suppress_output)
    {
        char buffer[k_terminal_printf_maximum_line_length];
        argb_color new_line_color;
        argb_color default_terminal_printf_color;
        va_list arglist;
        bool tabstop;

        default_terminal_printf_color.alpha = 1.0f;
        default_terminal_printf_color.red = 0.7f;
        default_terminal_printf_color.green = 0.7f;
        default_terminal_printf_color.blue = 0.7f;

        new_line_color = color != NULL ? *color : default_terminal_printf_color;

        va_start(arglist, format);
        cvsnzprintf(buffer, NUMBEROF(buffer), format, arglist);
        va_end(arglist);

        tabstop = strstr(buffer, "|t") != NULL;
        terminal_new_line(buffer, &new_line_color, tabstop);
        telnet_console_print(buffer);
    }
}

void terminal_draw(short_rectangle2d * screen_bounds, short_rectangle2d * frame_bounds)
{
    static long profile_index = profiler_add_new_definition("terminal_draw", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 266);
    c_profile_instance profile(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

    if (terminal_globals.initialized)
    {
        s_terminal_draw_state draw_state;
        memset(&draw_state.input_state, 0, sizeof(draw_state.input_state));
        draw_state.line_count = 0;

        {
            c_critical_section_scope scope(
                false ? g_omaha_invalid_critical_section : g_omaha_critical_sections[_critical_section_terminal]);

            if (terminal_gets_active())
            {
                terminal_globals.input_state->prompt[NUMBEROF(terminal_globals.input_state->prompt) - 1] = '\0';
                terminal_globals.input_state->result[NUMBEROF(terminal_globals.input_state->result) - 1] = '\0';
                draw_state.input_state.text.set(terminal_globals.input_state->prompt);
                draw_state.input_state.text.append(terminal_globals.input_state->result);

                if (terminal_globals.insertion_point_visible)
                {
                    short insertion_point_index = static_cast<short>(
                        terminal_globals.input_state->edit.insertion_point_index +
                        strlen(terminal_globals.input_state->prompt));
                    draw_state.input_state.text.set_character(insertion_point_index, '_');
                }

                draw_state.input_state.start_character_index = int_pin<long, long, long>(
                    terminal_globals.input_state->horizontal_scroll_amount,
                    0,
                    draw_state.input_state.text.length());
                draw_state.input_state.color = terminal_globals.input_state->color;
            }

            if (g_terminal_render_enable)
            {
                long line_index = terminal_globals.newest_output_line_index;
                while (line_index != NONE && draw_state.line_count < draw_state.output_lines.get_count())
                {
                    output_line_datum * line =
                        static_cast<output_line_datum *>(DATA_ARRAY_GET_DATA(terminal_globals.output_lines)) +
                        DATUM_INDEX_TO_ABSOLUTE_INDEX(line_index);
                    draw_state.output_lines[draw_state.line_count++] = *line;
                    line_index = line->older_line_index;
                }
            }
        }

        {
            c_simple_font_draw_string draw_string;
            c_font_cache_base * font_cache_ptr = NULL;
            draw_string.set_font(_font_terminal);
            long line_height = draw_string.get_line_height();

            short_rectangle2d render_bounds;
            short_rectangle2d render_title_safe_bounds;
            short_rectangle2d display_bounds;
            short_rectangle2d display_title_safe_bounds;
            interface_get_current_display_settings(&render_bounds, &render_title_safe_bounds, &display_bounds, &display_title_safe_bounds);

            short_rectangle2d * use_bounds = &display_title_safe_bounds;

            if (!draw_state.input_state.text.is_empty())
            {
                short_rectangle2d bounds;
                bounds.x0 = use_bounds->x0;
                bounds.x1 = use_bounds->x1;
                bounds.y0 = static_cast<short>(use_bounds->y1 - line_height);
                bounds.y1 = use_bounds->y1;

                draw_string.set_color(&draw_state.input_state.color);
                draw_string.set_bounds(&bounds);
                draw_string.draw(font_cache_ptr, draw_state.input_state.text.get_offset(draw_state.input_state.start_character_index));
            }

            if (draw_state.line_count > 0)
            {
                argb_color shadow_color = *global_real_argb_black;
                short y = static_cast<short>(use_bounds->y1 - line_height);

                for (long index = 0; index < draw_state.line_count; index++)
                {
                    output_line_datum * line = &draw_state.output_lines[index];
                    float fade = (k_output_linger_seconds - line->timer) / k_output_fade_seconds;
                    argb_color color = line->color;
                    color.alpha *= PIN(fade, 0.0f, 1.0f);
                    shadow_color.alpha = color.alpha;

                    short_rectangle2d bounds;
                    bounds.x0 = use_bounds->x0;
                    bounds.x1 = use_bounds->x1;
                    bounds.y1 = y;
                    y = static_cast<short>(y - line_height);
                    bounds.y0 = y;

                    if (line->tabstop)
                    {
                        draw_string.set_tab_stops(terminal_tab_stops, NUMBEROF(terminal_tab_stops));
                    }

                    draw_string.set_color(&color);
                    draw_string.set_shadow_color(&shadow_color);
                    draw_string.set_bounds(&bounds);
                    draw_string.draw(font_cache_ptr, line->buffer);
                    draw_string.set_tab_stops(terminal_tab_stops, 0);
                }
            }
        }
    }
}

/* ---------- private code */

static bool terminal_update_input(float dt)
{
    bool handled = false;

    if (terminal_gets_active())
    {
        terminal_globals.input_state->key_count = 0;
        long button_index;
        {
            struct s_gamepad_to_keystroke
            {
                char ascii_code;
                short key_code;

                bool valid(void) const
                {
                    return key_code != NONE;
                }
            };

            static s_gamepad_to_keystroke const k_gamepad_to_keystroke[k_gamepad_button_count] =
            {
                { -1, -1 },
                { -1, -1 },
                { -1, 77 },
                { -1, 78 },
                { -1, 79 },
                { -1, 80 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, -1 },
                { -1, 16 },
                { -1, -1 },
                { -1, -1 },
                { '_', 27 },
                { -1, 30 },
            };

            for (button_index = 0; button_index < k_gamepad_button_count; button_index++)
            {
                e_gamepad_button gamepad_button = static_cast<e_gamepad_button>(button_index);
                bool button_down = input_any_controller_button_down_this_frame(gamepad_button);
                if (button_down && k_gamepad_to_keystroke[button_index].valid())
                {
                    key_stroke key;
                    key.ascii_code = k_gamepad_to_keystroke[button_index].ascii_code;
                    key.key_code = k_gamepad_to_keystroke[button_index].key_code;
                    key.modifier_flags = 0;
                    key.repeating = false;
                    terminal_handle_key(&key);
                }
            }
        }

        {
            key_stroke keystroke;
            while (input_get_key(&keystroke))
            {
                terminal_handle_key(&keystroke);
            }

            input_suppress();

            terminal_globals.insertion_point_toggle_timer += dt;
            if (terminal_globals.insertion_point_toggle_timer > k_insertion_point_flash_seconds)
            {
                terminal_globals.insertion_point_visible = !terminal_globals.insertion_point_visible;
                terminal_globals.insertion_point_toggle_timer = 0.0f;
            }

            long insertion_character_index = static_cast<long>(
                strlen(terminal_globals.input_state->prompt) +
                terminal_globals.input_state->edit.insertion_point_index);
            long scroll_amount = terminal_globals.input_state->horizontal_scroll_amount;

            if (insertion_character_index > scroll_amount + (k_scroll_maximum_characters - 1))
            {
                scroll_amount = insertion_character_index - (k_scroll_maximum_characters - 1);
            }

            if (insertion_character_index < scroll_amount + k_scroll_minimum_characters)
            {
                scroll_amount = (insertion_character_index - k_scroll_minimum_characters < 0)
                    ? 0
                    : insertion_character_index - k_scroll_minimum_characters;
            }

            assert_tag_debug_untracked_jul_11_2011(518, scroll_amount>=0);

            terminal_globals.input_state->horizontal_scroll_amount = static_cast<short>(scroll_amount);
        }

        handled = true;
    }

    return handled;
}

static void terminal_handle_key(key_stroke const * key)
{
    assert_tag_debug_untracked_jul_11_2011(402, terminal_globals.input_state);

    if (terminal_globals.input_state->key_count < static_cast<long>(NUMBEROF(terminal_globals.input_state->keys)))
    {
        terminal_globals.input_state->keys[terminal_globals.input_state->key_count] = *key;
        terminal_globals.input_state->key_count++;
    }

    if (terminal_globals.input_state->edit.buffer != NULL)
    {
        edit_text_handle_key(&terminal_globals.input_state->edit, key);
    }

    terminal_globals.insertion_point_visible = true;
    terminal_globals.insertion_point_toggle_timer = 0.0f;
}

static void terminal_update_output(float dt)
{
    if (!terminal_globals.suppress_output && dt < 0.5)
    {
        c_critical_section_scope local_critical_section_scope(
            false ? g_omaha_invalid_critical_section : g_omaha_critical_sections[_critical_section_terminal]);

        long line_index = NONE;
        line_index = terminal_globals.newest_output_line_index;

        while (line_index != NONE)
        {
            output_line_datum * line =
                static_cast<output_line_datum *>(DATA_ARRAY_GET_DATA(terminal_globals.output_lines)) +
                DATUM_INDEX_TO_ABSOLUTE_INDEX(line_index);
            long older_line_index = line->older_line_index;

            line->timer += dt;

            if (line->timer > k_output_total_seconds)
            {
                terminal_remove_line(line_index);
            }

            line_index = older_line_index;
        }
    }
}

static long terminal_new_line(char const * buffer, argb_color const * color, bool tabstop)
{
    c_critical_section_scope local_critical_section_scope(
        false ? g_omaha_invalid_critical_section : g_omaha_critical_sections[_critical_section_terminal]);

    if (data_is_full(terminal_globals.output_lines))
    {
        terminal_remove_line(terminal_globals.oldest_output_line_index);
    }

    long new_line_index = datum_new(terminal_globals.output_lines);
    assert_tag_debug_untracked_jul_11_2011(570, new_line_index!=NONE);

    output_line_datum * new_line =
        static_cast<output_line_datum *>(DATA_ARRAY_GET_DATA(terminal_globals.output_lines)) +
        DATUM_INDEX_TO_ABSOLUTE_INDEX(new_line_index);

    new_line->newer_line_index = NONE;
    new_line->older_line_index = terminal_globals.newest_output_line_index;
    new_line->tabstop = tabstop;
    csstrnzcpy(new_line->buffer, buffer, NUMBEROF(new_line->buffer));
    new_line->color = *color;
    new_line->timer = 0.0f;

    terminal_globals.newest_output_line_index = new_line_index;

    if (new_line->older_line_index != NONE)
    {
        (static_cast<output_line_datum *>(DATA_ARRAY_GET_DATA(terminal_globals.output_lines)) +
            DATUM_INDEX_TO_ABSOLUTE_INDEX(new_line->older_line_index))->newer_line_index = new_line_index;
    }
    else
    {
        terminal_globals.oldest_output_line_index = new_line_index;
    }

    return new_line_index;
}

static void terminal_remove_line(long line_index)
{
    c_critical_section_scope local_critical_section_scope(
        false ? g_omaha_invalid_critical_section : g_omaha_critical_sections[_critical_section_terminal]);

    output_line_datum * line =
        static_cast<output_line_datum *>(DATA_ARRAY_GET_DATA(terminal_globals.output_lines)) +
        DATUM_INDEX_TO_ABSOLUTE_INDEX(line_index);

    if (line->older_line_index != NONE)
    {
        (static_cast<output_line_datum *>(DATA_ARRAY_GET_DATA(terminal_globals.output_lines)) +
            DATUM_INDEX_TO_ABSOLUTE_INDEX(line->older_line_index))->newer_line_index = line->newer_line_index;
    }
    else
    {
        terminal_globals.oldest_output_line_index = line->newer_line_index;
    }

    if (line->newer_line_index != NONE)
    {
        (static_cast<output_line_datum *>(DATA_ARRAY_GET_DATA(terminal_globals.output_lines)) +
            DATUM_INDEX_TO_ABSOLUTE_INDEX(line->newer_line_index))->older_line_index = line->older_line_index;
    }
    else
    {
        terminal_globals.newest_output_line_index = line->older_line_index;
    }

    datum_delete(terminal_globals.output_lines, line_index);
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
