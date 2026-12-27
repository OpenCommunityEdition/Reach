/* ---------- headers */

#include "omaha\interface\debug_menu\debug_menu_item_type.h"

#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\debug_menu\debug_menu.h"
#include "omaha\interface\debug_menu\debug_menu_main.h"
#include "omaha\rasterizer\rasterizer_text.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_debug_menu_item_type::c_debug_menu_item_type(c_debug_menu *menu, char const *name, bool readonly, bool numbered) :
    c_debug_menu_item_numbered(menu, name, NULL, numbered),
    m_readonly(readonly)
{
}

void c_debug_menu_item_type::notify_selected(void)
{
    c_debug_menu_item::notify_selected();
    notify_right();
}

void c_debug_menu_item_type::to_string(char *string, long size)
{
    csstrnzcpy(string, "overload toString", size);
}

void c_debug_menu_item_type::update(void)
{
    c_debug_menu_item::update();
}

void c_debug_menu_item_type::render(c_font_cache_base *font_cache, int16_point2d const &position)
{
    int16_point2d render_value_position;
    int16_point2d render_number_position;
    int16_point2d super_class_render_position;

    set_point2d(&render_value_position, static_cast<short>(position.n[0] - k_value_width - k_value_margin), position.n[1]);
    set_point2d(&render_number_position, position.n[0], position.n[1]);
    set_point2d(&super_class_render_position, static_cast<short>(position.n[0] + get_indent()), position.n[1]);
    render_value(font_cache, render_value_position);
    render_number(font_cache, render_number_position);
    c_debug_menu_item::render(font_cache, super_class_render_position);
}

void c_debug_menu_item_type::render_value(c_font_cache_base *font_cache, int16_point2d const &position)
{
    c_rasterizer_draw_string draw_string;
    short_rectangle2d bounds;
    char buffer[1025];

    to_string(buffer, NUMBEROF(buffer) - 1);
    set_rectangle2d(
        &bounds,
        static_cast<short>(position.n[0] + 2),
        static_cast<short>(position.n[0] + k_value_width),
        position.n[1],
        static_cast<short>(position.n[1] + get_menu()->get_item_height()));

    if (get_active())
    {
        float const alpha = get_menu()->get_enabled() ? 0.7f : 0.1f;

        debug_menu_draw_rect(
            position.n[0],
            static_cast<short>(static_cast<float>(position.n[1]) + debug_menu_get_item_indent_y()),
            static_cast<short>(position.n[0] + k_value_width),
            static_cast<short>(static_cast<float>(position.n[1] + get_menu()->get_item_height()) - 2.0f * debug_menu_get_item_indent_y()),
            alpha,
            get_background_color());
    }

    draw_string.set_color(get_active() && !get_readonly() ? debug_real_argb_grey : global_real_argb_black);
    draw_string.set_bounds(&bounds);
    draw_string.draw(font_cache, buffer);
}

bool c_debug_menu_item_type::get_readonly(void) const
{
    return m_readonly;
}

c_debug_menu_item_type_bool::c_debug_menu_item_type_bool(c_debug_menu *menu, char const *name, bool readonly, char const *variable, bool *value_pointer) :
    c_debug_menu_item_type(menu, name, readonly, false),
    m_value_pointer(value_pointer),
    m_value(variable)
{
}

void c_debug_menu_item_type_bool::notify_left(void)
{
    c_debug_menu_item::notify_left();
    if (!get_readonly())
    {
        if (m_value_pointer != NULL)
        {
            *m_value_pointer = !*m_value_pointer;
        }
        else
        {
            m_value.set(!m_value.get());
        }
    }
}

void c_debug_menu_item_type_bool::notify_right(void)
{
    c_debug_menu_item::notify_right();
    if (!get_readonly())
    {
        if (m_value_pointer != NULL)
        {
            *m_value_pointer = !*m_value_pointer;
        }
        else
        {
            m_value.set(!m_value.get());
        }
    }
}

void c_debug_menu_item_type_bool::to_string(char *string, long size)
{
    csnzprintf(string, size, "%s", (m_value_pointer != NULL ? *m_value_pointer : m_value.get()) ? "True" : "False");
}

c_debug_menu_item_type_short::c_debug_menu_item_type_short(c_debug_menu *menu, char const *name, bool readonly, char const *variable, short min, short max, short inc) :
    c_debug_menu_item_type(menu, name, readonly, false),
    m_value(variable),
    m_minimum(min),
    m_maximum(max),
    m_increment(inc)
{
}

void c_debug_menu_item_type_short::to_string(char *string, long size)
{
    csnzprintf(string, size, "%d", m_value.get());
}

void c_debug_menu_item_type_short::notify_left(void)
{
    c_debug_menu_item::notify_left();
    short value = m_value.get();

    value = static_cast<short>(PIN(value - m_increment, m_minimum, m_maximum));
    if (!get_readonly())
    {
        m_value.set(value);
    }
}

void c_debug_menu_item_type_short::notify_right(void)
{
    c_debug_menu_item::notify_right();
    short value = m_value.get();

    value = static_cast<short>(PIN(value + m_increment, m_minimum, m_maximum));
    if (!get_readonly())
    {
        m_value.set(value);
    }
}

c_debug_menu_item_type_long::c_debug_menu_item_type_long(c_debug_menu *menu, char const *name, bool readonly, char const *variable, long min, long max, long inc) :
    c_debug_menu_item_type(menu, name, readonly, false),
    m_value(variable),
    m_minimum(min),
    m_maximum(max),
    m_increment(inc)
{
}

void c_debug_menu_item_type_long::to_string(char *string, long size)
{
    csnzprintf(string, size, "%d", m_value.get());
}

void c_debug_menu_item_type_long::notify_left(void)
{
    c_debug_menu_item::notify_left();
    long value = m_value.get();

    value = PIN(value - m_increment, m_minimum, m_maximum);
    if (!get_readonly())
    {
        m_value.set(value);
    }
}

void c_debug_menu_item_type_long::notify_right(void)
{
    c_debug_menu_item::notify_right();
    long value = m_value.get();

    value = PIN(value + m_increment, m_minimum, m_maximum);
    if (!get_readonly())
    {
        m_value.set(value);
    }
}

c_debug_menu_item_type_real::c_debug_menu_item_type_real(c_debug_menu *menu, char const *name, bool readonly, char const *variable, float min, float max, float inc) :
    c_debug_menu_item_type(menu, name, readonly, false),
    m_value(variable),
    m_minimum(min),
    m_maximum(max),
    m_increment(inc)
{
}

void c_debug_menu_item_type_real::to_string(char *string, long size)
{
    csnzprintf(string, size, "%f", m_value.get());
}

void c_debug_menu_item_type_real::notify_left(void)
{
    c_debug_menu_item::notify_left();
    float value = m_value.get();

    value = PIN(value - m_increment, m_minimum, m_maximum);
    if (!get_readonly())
    {
        m_value.set(value);
    }
}

void c_debug_menu_item_type_real::notify_right(void)
{
    c_debug_menu_item::notify_right();
    float value = m_value.get();

    value = PIN(value + m_increment, m_minimum, m_maximum);
    if (!get_readonly())
    {
        m_value.set(value);
    }
}

void hs_evaluate_for_debug_menu_item(c_static_string<256> const *command)
{
    hs_compile_and_evaluate(_event_message, "debug-menu-item", command->get_string(), true);
}

void set_hs_global_to_value(hs_global_external const *global_external, bool value)
{
    c_static_string<256> command;
    command.print("%s %d", global_external->name, static_cast<long>(value != false));
    hs_evaluate_for_debug_menu_item(&command);
}

void set_hs_global_to_value(hs_global_external const *global_external, short value)
{
    set_hs_global_to_value(global_external, static_cast<long>(value));
}

void set_hs_global_to_value(hs_global_external const *global_external, long value)
{
    c_static_string<256> command;
    command.print("%s %d", global_external->name, value);
    hs_evaluate_for_debug_menu_item(&command);
}

void set_hs_global_to_value(hs_global_external const *global_external, float value)
{
    c_static_string<256> command;
    command.print("%s %f", global_external->name, value);
    hs_evaluate_for_debug_menu_item(&command);
}

/* ---------- private code */
