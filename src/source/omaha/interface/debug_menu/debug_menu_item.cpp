/* ---------- headers */

#include "omaha\interface\debug_menu\debug_menu_item.h"

#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\debug_menu\debug_menu.h"
#include "omaha\interface\debug_menu\debug_menu_main.h"
#include "omaha\math\color_math.h"
#include "omaha\math\integer_math.h"
#include "omaha\rasterizer\rasterizer_text.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void * c_debug_menu_item::operator new(unsigned int size)
{
    return debug_menu_malloc(size);
}

void * c_debug_menu_item::operator new(unsigned int size, void * address)
{
    return address;
}

c_debug_menu_item::c_debug_menu_item(c_debug_menu * menu, char const * name, c_debug_menu * child, bool active, bool constant_name) :
    m_name(NULL),
    m_menu_ref(menu),
    m_child_ref(child)
{
    assert_decomp(is_debug_menu_address(this), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\debug_menu\\debug_menu_item.cpp", 32);

    if (constant_name)
    {
        m_name = const_cast<char *>(name);
    }
    else
    {
        set_name(name != NULL ? name : "Item???");
    }

    set_active(active);
    set_data(NONE);
}

c_debug_menu_item::~c_debug_menu_item(void)
{
    do
    {
        if (!assert_handle("unreachable", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\debug_menu\\debug_menu_item.cpp", 42))
        {
            do
            {
                if (assert_is_debugger_present())
                {
                    __debugbreak();
                }
                else
                {
                    assert_halt();
                }
            } while (0);
        }
    } while (0);
}

void c_debug_menu_item::update(void)
{
}

argb_color const * c_debug_menu_item::get_enabled_color(void)
{
    return get_child() ? debug_real_argb_tv_green : debug_real_argb_grey;
}

argb_color const * c_debug_menu_item::get_background_color(void)
{
    if (get_is_selection())
    {
        long const time = debug_menu_get_time();
        long const period = 80;
        static argb_color color;

        float fade = static_cast<float>(time % period) / static_cast<float>(period - 1);
        fade = (fade < 0.5f) ? (fade * 2.0f) : (1.0f - 2.0f * (fade - 0.5f));
        fade = fade * 0.4f + 0.05f;

        color.alpha = 1.0f;
        for (short channel_index = 0; channel_index < 3; channel_index++)
        {
            color.rgb.n[channel_index] =
                debug_real_argb_tv_white->rgb.n[channel_index] * fade +
                global_real_argb_black->rgb.n[channel_index] * (1.0f - fade);
        }

        return &color;
    }
    else
    {
        return debug_real_argb_tv_white;
    }
}

void c_debug_menu_item::render(c_font_cache_base * font_cache, int16_point2d const & position)
{
    argb_color const * color =
        (get_active() && get_menu()->get_enabled())
            ? get_enabled_color()
            : global_real_argb_black;

    c_rasterizer_draw_string draw_string;
    short_rectangle2d bounds;
    debug_menu_get_current_display_bounds(&bounds);
    set_rectangle2d(&bounds, position.x, bounds.x1, position.y, bounds.y1);
    draw_string.set_bounds(&bounds);
    draw_string.set_color(color);
    draw_string.draw(font_cache, get_name());
}

void c_debug_menu_item::set_name(char const * name)
{
    long const string_length = static_cast<long>(strlen(name) + 1);

    assert_decomp(name!=NULL && m_name==NULL, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\debug_menu\\debug_menu_item.cpp", 110);

    char * new_name = static_cast<char *>(debug_menu_malloc(string_length));
    csstrnzcpy(new_name, name, string_length);
    m_name = new_name;
}

char const * c_debug_menu_item::get_name(void) const
{
    return m_name == NULL ? "" : m_name;
}

bool c_debug_menu_item::get_is_selection(void)
{
    return get_menu()->get_selection() == get_index();
}

short c_debug_menu_item::get_index(void)
{
    for (short item_index = 0; item_index < get_menu()->get_num_items(); item_index++)
    {
        c_debug_menu_item const * item = get_menu()->get_item(item_index);
        if (item == this)
        {
            return item_index;
        }
    }

    do
    {
        if (!assert_handle("unreachable", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\debug_menu\\debug_menu_item.cpp", 145))
        {
            do
            {
                if (assert_is_debugger_present())
                {
                    __debugbreak();
                }
                else
                {
                    assert_halt();
                }
            } while (0);
        }
    } while (0);
    return 0;
}

void c_debug_menu_item::notify_selected(void)
{
    if (get_child() != NULL)
    {
        debug_menu_set_active_menu(get_child(), false);
    }
}

void c_debug_menu_item::open(void)
{
    set_active(true);
}

/* ---------- private code */
