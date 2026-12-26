/* ---------- headers */

#include "omaha\interface\debug_menu\debug_menu_scroll.h"
#include "omaha\interface\debug_menu\debug_menu_main.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\math\integer_math.h"
#include "omaha\rasterizer\rasterizer_text.h"

/* ---------- constants */

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\debug_menu\\debug_menu_scroll.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_debug_menu_scroll::c_debug_menu_scroll(c_debug_menu * parent, short num_visible, char const * name) :
    c_debug_menu(parent, name)
{
    set_num_visible(num_visible);
    set_first(0);
}

void c_debug_menu_scroll::update(void)
{
    c_debug_menu::update();

    if (get_selection() + 1 >= get_first() + get_num_visible())
    {
        set_first(static_cast<short>(MIN(get_first() + 1, MAX(get_num_items(), get_num_visible()) - get_num_visible())));
    }

    if (get_selection() - 1 < get_first())
    {
        if (get_num_items() > 0)
        {
            set_first(static_cast<short>(PIN(get_first() - 1, 0, get_num_items() - 1)));
        }
        else
        {
            set_first(0);
        }
    }
}

void c_debug_menu_scroll::render(c_font_cache_base * font_cache, int16_point2d const & position)
{
    render_background(font_cache, position);
    render_title(font_cache, position);
    render_caption(font_cache, position);
    render_global_caption(font_cache, position);

    if (get_num_visible() > 0)
    {
        render_items(font_cache, position, get_first(), static_cast<short>(get_first() + get_num_visible() - 1));
    }

    c_rasterizer_draw_string draw_string;
    short_rectangle2d bounds;

    debug_menu_get_current_display_bounds(&bounds);

    draw_string.set_color(debug_real_argb_tv_magenta);

    if (get_first() > 0)
    {
        set_rectangle2d(&bounds, position.x, bounds.x1, static_cast<short>(position.y + get_title_height()), bounds.y1);
        draw_string.set_bounds(&bounds);
        draw_string.draw(font_cache, "^");

        bounds.y0 += get_item_height();
        draw_string.set_bounds(&bounds);
        draw_string.draw(font_cache, "|");
    }

    if (get_num_items() - get_first() > get_num_visible())
    {
        set_rectangle2d(
            &bounds,
            position.x,
            bounds.x1,
            static_cast<short>(position.y + get_title_height() + (get_num_visible() - 2) * get_item_height()),
            bounds.y1);
        draw_string.set_bounds(&bounds);
        draw_string.draw(font_cache, "|");

        bounds.y0 += get_item_height();
        draw_string.set_bounds(&bounds);
        draw_string.draw(font_cache, "v");
    }
}

short c_debug_menu_scroll::get_num_visible(void) const
{
    return m_num_visible;
}

void c_debug_menu_scroll::set_num_visible(short num_visible)
{
    assert_tag_debug_untracked_jul_11_2011(96, num_visible >= 0);

    m_num_visible = num_visible;
}

short c_debug_menu_scroll::get_first(void) const
{
    return m_first;
}

void c_debug_menu_scroll::set_first(short first)
{
    assert_tag_debug_untracked_jul_11_2011(109, first==0 || VALID_INDEX(first, get_num_items()));

    m_first = first;
}

void c_debug_menu_scroll::open(void)
{
    c_debug_menu::open();

    set_first(0);
}

/* ---------- private code */
