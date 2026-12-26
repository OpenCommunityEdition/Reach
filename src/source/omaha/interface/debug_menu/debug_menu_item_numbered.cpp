/* ---------- headers */

#include "omaha\interface\debug_menu\debug_menu_item_numbered.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\debug_menu\debug_menu.h"
#include "omaha\math\color_math.h"
#include "omaha\math\integer_math.h"
#include "omaha\rasterizer\rasterizer_text.h"

/* ---------- public code */

c_debug_menu_item_numbered::c_debug_menu_item_numbered(c_debug_menu * menu, char const * name, c_debug_menu * child, bool constant_name) :
    c_debug_menu_item(menu, name, child, true, constant_name)
{
}

void c_debug_menu_item_numbered::render_number(c_font_cache_base * font_cache, int16_point2d const & position)
{
    long const index = get_index();
    bool const is_number = index < 10;
    bool const is_letter = index >= 10 && index < 36;
    c_rasterizer_draw_string draw_string;
    short_rectangle2d bounds;
    debug_menu_get_current_display_bounds(&bounds);

    assert_decomp(!(is_number&&is_letter), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\debug_menu\\debug_menu_item_numbered.cpp", 38);

    char number_string[64];
    if (is_number)
    {
        csnzprintf(number_string, sizeof(number_string), "   %s%d", index < 9 ? " " : "", get_index() + 1);
    }
    else if (is_letter)
    {
        csnzprintf(number_string, sizeof(number_string), "(%c)%d", index + 'a' - 10, get_index() + 1);
    }
    else
    {
        csnzprintf(number_string, sizeof(number_string), "   %d", index + 1);
    }

    set_rectangle2d(&bounds, position.x - 3, bounds.x1, position.y, bounds.y1);
    draw_string.set_color(get_active() ? get_enabled_color() : global_real_argb_black);
    draw_string.set_bounds(&bounds);
    draw_string.draw(font_cache, number_string);
}

void c_debug_menu_item_numbered::render(c_font_cache_base * font_cache, int16_point2d const & position)
{
    render_number(font_cache, position);

    int16_point2d item_position;
    set_point2d(&item_position, position.x + get_indent(), position.y);
    c_debug_menu_item::render(font_cache, item_position);
}

short c_debug_menu_item_numbered::get_indent(void)
{
    return 45;
}
