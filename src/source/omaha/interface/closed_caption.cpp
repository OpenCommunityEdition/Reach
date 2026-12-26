#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\closed_caption.cpp"

/* ---------- headers */

#include "omaha\interface\closed_caption.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\interface_constants.h"
#include "omaha\interface\user_interface.h"
#include "omaha\math\color_math.h"
#include "omaha\math\integer_math.h"
#include "omaha\math\real_math.h"
#include "omaha\profiler\profiler.h"
#include "omaha\rasterizer\rasterizer_profile.h"
#include "omaha\rasterizer\rasterizer_text.h"
#include "omaha\render\views\render_view.h"
#include "omaha\text\draw_string.h"
#include "omaha\text\font_cache.h"
#include "omaha\text\unicode.h"

#include <string.h>
#include <xtl.h>

/* ---------- constants */

#define ROUND(x) ((x) + (real_sgn(x) * 0.5f))

static float const k_closed_caption_vertical_display_percentage = 0.2f;
static float const k_closed_caption_horizontal_display_percentage = 0.8f;

/* ---------- definitions */

/* ---------- prototypes */

static void closed_caption_scroll_one_entry(void);
static wchar_t const * closed_caption_get_text(s_caption_entry const * caption);

/* ---------- globals */

static s_closed_caption_globals g_closed_caption_globals;

/* ---------- public code */

void closed_caption_initialize(void)
{
    closed_caption_reset();
}

void closed_caption_initialize_for_new_map(void)
{
    closed_caption_reset();
}

void closed_caption_dispose_from_old_map(void)
{
    closed_caption_reset();
}

void closed_caption_dispose(void)
{
    closed_caption_reset();
}

void closed_caption_enable(bool enable)
{
    if (!enable)
    {
        closed_caption_reset();
    }

    SET_FLAG(g_closed_caption_globals.flags, s_closed_caption_globals::_caption_active_bit, enable);
}

bool closed_caption_enabled(void)
{
    return TEST_BIT(g_closed_caption_globals.flags, s_closed_caption_globals::_caption_active_bit) != 0;
}

void closed_caption_add_caption(long sound_definition_index, bool sound_is_dialog)
{
    long caption_index;
    unsigned long now = user_interface_milliseconds();
    s_caption_entry * caption = NULL;

    for (caption_index = NUMBEROF(g_closed_caption_globals.entries) - 1;
        caption_index >= 0;
        caption_index--)
    {
        if (!TEST_BIT(g_closed_caption_globals.entries[caption_index].flags, s_caption_entry::_caption_valid_bit))
        {
            caption = &g_closed_caption_globals.entries[caption_index];
        }
        else
        {
            break;
        }
    }

    if (caption == NULL)
    {
        closed_caption_scroll_one_entry();
        caption = g_closed_caption_globals.entries + NUMBEROF(g_closed_caption_globals.entries) - 1;
    }

    assert_tag_debug_untracked_jul_11_2011(157, caption!=NULL);

    SET_FLAG(caption->flags, s_caption_entry::_caption_valid_bit, true);
    SET_FLAG(caption->flags, s_caption_entry::_caption_is_dialog_bit, sound_is_dialog);

    caption->sound_definition_index = sound_definition_index;
    caption->entry_time_milliseconds = now;
}

void closed_caption_reset(void)
{
    g_closed_caption_globals.font = _subtitle_font;
    g_closed_caption_globals.justification = _text_justification_left;
    memset(g_closed_caption_globals.entries, 0, sizeof(g_closed_caption_globals.entries));
}

void closed_caption_update(void)
{
    long caption_index;
    unsigned long now = user_interface_milliseconds();

    for (caption_index = 0; caption_index < NUMBEROF(g_closed_caption_globals.entries); caption_index++)
    {
        s_caption_entry * caption = &g_closed_caption_globals.entries[caption_index];
        if (TEST_BIT(caption->flags, s_caption_entry::_caption_valid_bit))
        {
            unsigned long age = now - caption->entry_time_milliseconds;
            if (age >= k_caption_maximum_lifetime_milliseconds)
            {
                memset(caption, 0, sizeof(s_caption_entry));
            }
        }
    }
}

void closed_caption_render(void)
{
    static long profile_index = profiler_add_new_definition("closed_caption", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 205);
    c_profile_instance profile(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

    if (render_debug_pix_events)
    {
        PIXBeginNamedEvent(g_rasterizer_profile_pix_colors[0], "closed_caption_render");
    }

    if (closed_caption_enabled())
    {
        long caption_index;
        unsigned long now = user_interface_milliseconds();

        __declspec(align(16)) c_rasterizer_draw_string draw_string;
        c_font_cache_mt_safe font_cache;

        bool next_line_will_be_vertically_clipped = false;

        argb_color text_color;
        argb_color shadow_color;

        text_color.rgb.red = 0.760784f;
        text_color.rgb.green = 0.929412f;
        text_color.rgb.blue = 1.0f;
        shadow_color.rgb.red = 0.0f;
        shadow_color.rgb.green = 0.0f;
        shadow_color.rgb.blue = 0.0f;

        draw_string.set_font(g_closed_caption_globals.font);
        draw_string.set_justification(g_closed_caption_globals.justification);
        draw_string.set_wrap_horizontally(true);

        long line_height = draw_string.get_line_height();

        short_rectangle2d title_safe_display_bounds;
        interface_get_current_display_settings(NULL, NULL, NULL, &title_safe_display_bounds);

        long used_height = static_cast<long>(ROUND(static_cast<float>(title_safe_display_bounds.y1 - title_safe_display_bounds.y0) * k_closed_caption_vertical_display_percentage));
        long unused_width = (title_safe_display_bounds.x1 - title_safe_display_bounds.x0) - static_cast<long>(ROUND(static_cast<float>(title_safe_display_bounds.x1 - title_safe_display_bounds.x0) * k_closed_caption_horizontal_display_percentage));

        title_safe_display_bounds.y0 = static_cast<short>(title_safe_display_bounds.y1 - used_height);
        title_safe_display_bounds.x0 += unused_width >> 1;
        title_safe_display_bounds.x1 -= unused_width >> 1;

        for (caption_index = 0; caption_index < NUMBEROF(g_closed_caption_globals.entries); caption_index++)
        {
            s_caption_entry * caption = &g_closed_caption_globals.entries[caption_index];
            if (TEST_BIT(caption->flags, s_caption_entry::_caption_valid_bit))
            {
                if (next_line_will_be_vertically_clipped)
                {
                    closed_caption_scroll_one_entry();
                    break;
                }

                wchar_t const * caption_text = closed_caption_get_text(caption);
                unsigned long age = now - caption->entry_time_milliseconds;
                int16_point2d cursor;
                float alpha;

                if (age <= k_caption_non_fade_lifetime_milliseconds)
                {
                    alpha = 1.0f;
                }
                else
                {
                    age -= k_caption_non_fade_lifetime_milliseconds;
                    alpha = 1.0f - static_cast<float>(age) / static_cast<float>(k_caption_fade_time_milliseconds);
                }

                text_color.alpha = alpha;
                shadow_color.alpha = alpha;

                draw_string.set_color(&text_color);
                draw_string.set_shadow_color(&shadow_color);

                if (caption->vertical_position > 0)
                {
                    title_safe_display_bounds.y0 = caption->vertical_position;
                }
                else
                {
                    caption->vertical_position = title_safe_display_bounds.y0;
                }

                draw_string.set_bounds(&title_safe_display_bounds);
                draw_string.draw(&font_cache, caption_text);
                draw_string.get_cursor(&cursor);

                cursor.y += k_caption_line_spacing_pixels;
                if (cursor.y + line_height >= title_safe_display_bounds.y1)
                {
                    next_line_will_be_vertically_clipped = true;
                }

                title_safe_display_bounds.y0 = cursor.y;
            }
        }
    }

    if (render_debug_pix_events)
    {
        PIXEndNamedEvent();
    }
}

void closed_caption_test_add_line(bool sound_is_dialog)
{
    closed_caption_add_caption(NONE, sound_is_dialog);
}

/* ---------- private code */

static void closed_caption_scroll_one_entry(void)
{
    memmove(
        &g_closed_caption_globals.entries[0],
        &g_closed_caption_globals.entries[1],
        sizeof(s_caption_entry) * (NUMBEROF(g_closed_caption_globals.entries) - 1));
    memset(
        &g_closed_caption_globals.entries[NUMBEROF(g_closed_caption_globals.entries) - 1],
        0,
        sizeof(s_caption_entry));

    for (long caption_index = 0; caption_index < NUMBEROF(g_closed_caption_globals.entries); caption_index++)
    {
        g_closed_caption_globals.entries[caption_index].vertical_position = 0;
    }
}

static wchar_t const * closed_caption_get_text(s_caption_entry const * caption)
{
    static wchar_t caption_text[128];
    usnzprintf(caption_text, NUMBEROF(caption_text), L"test caption line [ %ld ]", caption->entry_time_milliseconds);
    return caption_text;
}
