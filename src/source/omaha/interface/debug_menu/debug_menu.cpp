/* ---------- headers */

#include "omaha\interface\debug_menu\debug_menu.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\input\input.h"
#include "omaha\input\input_abstraction.h"
#include "omaha\input\input_xinput.h"
#include "omaha\interface\debug_menu\debug_menu_constants.h"
#include "omaha\interface\debug_menu\debug_menu_item.h"
#include "omaha\interface\debug_menu\debug_menu_main.h"
#include "omaha\interface\interface_constants.h"
#include "omaha\math\integer_math.h"
#include "omaha\rasterizer\rasterizer_text.h"
#include "omaha\text\draw_string.h"

#include <stdlib.h>
#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern unsigned long fast_checksum_new(void);
extern unsigned long fast_checksum_buffer(unsigned long checksum, void const * buffer, long size);
int sort_items_alphabetically_compare(void const * a, void const * b);

/* ---------- globals */

/* ---------- public code */

void * c_debug_menu::operator new(unsigned int size)
{
    return debug_menu_malloc(size);
}

c_debug_menu::c_debug_menu(c_debug_menu * parent_ref, char const * name_ptr)
{
    m_name = NULL;
    m_caption = NULL;
    m_parent = parent_ref;

#line 45 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\debug_menu\\debug_menu.cpp"
    assert(is_debug_menu_address(this));

    set_name(name_ptr != NULL ? name_ptr : "Menu???");

    set_num_items(0);
    set_selection(0);
    set_enabled(true);
}

c_debug_menu::~c_debug_menu(void)
{
#line 56 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\debug_menu\\debug_menu.cpp"
    unreachable();
}

void c_debug_menu::update(void)
{
    if (get_selection() >= 0 && get_selection() < get_num_items() && !get_item(get_selection())->get_active())
    {
        short const old_selection = get_selection();

        for (short item_index = 1; item_index < get_num_items(); item_index++)
        {
            short const index = (item_index + old_selection) % get_num_items();

            if (get_item(index)->get_active())
            {
                set_selection(index);
                break;
            }
        }
    }

    for (short item_index = 0; item_index < get_num_items(); item_index++)
    {
        get_item(item_index)->update();
    }

    gamepad_state const & state = debug_menu_get_gamepad_state();
    gamepad_state const & last_state = debug_menu_get_last_gamepad_state();
    s_game_input_state * input_state;
    input_abstraction_get_input_state(_controller_0, &input_state);

    if (get_enabled())
    {
        if (input_key_frames_down(_key_up_arrow) == 1 || state.button_frames[_gamepad_binary_button_dpad_up] != 0)
        {
            input_state->abstract_gamepad_buttons[_button_switch_weapon].latch();
            notify_up();
        }
        else if (input_key_frames_down(_key_down_arrow) == 1 || state.button_frames[_gamepad_binary_button_dpad_down] != 0)
        {
            input_state->abstract_gamepad_buttons[_button_action_weapon_primary].latch();
            notify_down();
        }
        else if (input_key_frames_down(_key_left_arrow) == 1 || state.button_frames[_gamepad_binary_button_dpad_left] != 0)
        {
            input_state->abstract_gamepad_buttons[_button_dpad_left].latch();
            try_left();
        }
        else if (input_key_frames_down(_key_right_arrow) == 1 || state.button_frames[_gamepad_binary_button_dpad_right] != 0)
        {
            input_state->abstract_gamepad_buttons[_button_dpad_right].latch();
            try_right();
        }
        else
        {
            m_last_up = 0;
            m_last_down = 0;
            m_last_left = 0;
            m_last_right = 0;
        }
    }

    if (get_enabled()
        && get_num_items() > 0
        && get_item(get_selection())->get_active()
        && (state.button_frames[_gamepad_binary_button_a] == 1
            || input_key_frames_down(_keypad_enter) == 1
            || input_key_frames_down(_key_return) == 1))
    {
        input_state->abstract_gamepad_buttons[_button_fire_tertiary].latch();
        get_item(get_selection())->notify_selected();
        notify_selected(get_selection());
        return;
    }

    if ((state.button_frames[_gamepad_binary_button_b] != 0 && last_state.button_frames[_gamepad_binary_button_b] == 0)
        || input_key_frames_down(_key_end) == 1)
    {
        input_state->abstract_gamepad_buttons[_button_menu_back].latch();
        close(false);
        return;
    }

    {
        long const letters_to_keys[26] =
        {
            _key_a, _key_b, _key_c, _key_d, _key_e, _key_f, _key_g, _key_h, _key_i,
            _key_j, _key_k, _key_l, _key_m, _key_n, _key_o, _key_p, _key_q, _key_r,
            _key_s, _key_t, _key_u, _key_v, _key_w, _key_x, _key_y, _key_z
        };
        short selected_item = NONE;

        for (short key = _key_1; key <= _key_0; key++)
        {
            if (input_key_frames_down(key) == 1)
            {
                selected_item = key == _key_0 ? 9 : key - _key_1;
                break;
            }
        }

        for (short key = _keypad_0; key <= _keypad_9; key++)
        {
            if (input_key_frames_down(key) == 1)
            {
                selected_item = key == _keypad_0 ? 9 : key - _keypad_1;
                break;
            }
        }

        for (short key_index = 0; static_cast<size_t>(key_index) < NUMBEROF(letters_to_keys); key_index++)
        {
            if (input_key_frames_down(static_cast<short>(letters_to_keys[key_index])) == 1)
            {
                selected_item = static_cast<short>(key_index + 10);
                break;
            }
        }

        if (selected_item != NONE && selected_item < get_num_items())
        {
            set_selection(selected_item);

            get_item(get_selection())->notify_selected();
            notify_selected(get_selection());
        }
    }
}

void c_debug_menu::try_left(void)
{
#line 197 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\debug_menu\\debug_menu.cpp"
    assert(get_selection()>=0);

    if (debug_menu_get_time() - m_last_left >= get_menu_rate())
    {
        if (get_num_items() != 0)
        {
            m_last_left = debug_menu_get_time();

            notify_left();

            if (get_selection() < get_num_items())
            {
                get_item(get_selection())->notify_left();
            }
        }
    }
}

void c_debug_menu::try_right(void)
{
#line 215 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\debug_menu\\debug_menu.cpp"
    assert(get_selection() >=0);

    if (debug_menu_get_time() - m_last_right >= get_menu_rate())
    {
        if (get_num_items() != 0)
        {
            m_last_right = debug_menu_get_time();

            notify_right();

            if (get_selection() < get_num_items())
            {
                get_item(get_selection())->notify_right();
            }
        }
    }
}

void c_debug_menu::open(void)
{
    for (short item = 0; item < get_num_items(); item++)
    {
        get_item(item)->open();
    }

    set_selection(0);
    set_enabled(true);
}

void c_debug_menu::close(bool selected)
{
    debug_menu_set_active_menu(get_parent(), false);

    notify_closed();

    if (get_parent() != NULL)
    {
        selected ? get_parent()->notify_selection_closed() : get_parent()->notify_selection_exited();
    }
}

void c_debug_menu::notify_selected(short selection)
{
    (void)selection;
}

short c_debug_menu::get_menu_rate(void)
{
    return 5;
}

void c_debug_menu::notify_up(void)
{
    if (is_active_menu())
    {
        if (debug_menu_get_time() - m_last_up >= get_menu_rate())
        {
            if (get_num_items() != 0)
            {
                short const old_selection = get_selection();

                m_last_up = debug_menu_get_time();

                do
                {
                    if (get_selection() > 0)
                    {
                        set_selection(get_selection() - 1);
                    }
                    else
                    {
                        set_selection(get_num_items() - 1);
                    }
                }
                while (!get_item(get_selection())->get_active());

                if (!get_item(get_selection())->get_active())
                {
                    set_selection(old_selection);
                }
            }
        }
    }
}

void c_debug_menu::notify_down(void)
{
    if (is_active_menu())
    {
        if (debug_menu_get_time() - m_last_down >= get_menu_rate())
        {
            if (get_num_items() != 0)
            {
                short const old_selection = get_selection();

                m_last_down = debug_menu_get_time();

                do
                {
                    if (get_selection() < get_num_items() - 1)
                    {
                        set_selection(get_selection() + 1);
                    }
                    else
                    {
                        set_selection(0);
                    }
                }
                while (!get_item(get_selection())->get_active());

                if (!get_item(get_selection())->get_active())
                {
                    set_selection(old_selection);
                }
            }
        }
    }
}

void c_debug_menu::render(c_font_cache_base * font_cache, int16_point2d const & position)
{
    render_background(font_cache, position);
    render_title(font_cache, position);
    render_caption(font_cache, position);
    render_global_caption(font_cache, position);

    render_items(font_cache, position, 0, get_num_items() - 1);
}

void c_debug_menu::render_background(c_font_cache_base * font_cache, int16_point2d const & position)
{
    (void)font_cache;

    float const alpha = get_enabled() ? 0.7f : 0.1f;

    debug_menu_draw_rect(
        static_cast<short>(static_cast<float>(position.x) - debug_menu_get_item_margin() - static_cast<float>(get_value_width()) - (get_value_width() != 0 ? debug_menu_get_item_margin() : 0.0f) - 60.0f),
        position.y,
        static_cast<short>(static_cast<float>(position.x) + debug_menu_get_item_width() + debug_menu_get_item_margin()),
        static_cast<short>(position.y + get_title_height() + (get_num_items_to_render() + get_max_active_captions()) * get_item_height()),
        alpha,
        debug_real_argb_tv_blue);
}

void c_debug_menu::render_title(c_font_cache_base * font_cache, int16_point2d const & position)
{
    float alpha = get_enabled() ? 0.7f : 0.1f;
    c_rasterizer_draw_string draw_string;
    short_rectangle2d bounds;

    interface_get_current_display_settings(NULL, NULL, NULL, &bounds);

    debug_menu_draw_rect(
        position.x,
        static_cast<short>(static_cast<float>(position.y) + debug_menu_get_item_indent_y()),
        static_cast<short>(static_cast<float>(position.x) + debug_menu_get_item_width()),
        static_cast<short>(static_cast<float>(position.y + get_item_height()) - 2.0f * debug_menu_get_item_indent_y()),
        alpha,
        debug_real_argb_grey);

    set_rectangle2d(&bounds, position.x, static_cast<short>(static_cast<float>(position.x) + debug_menu_get_item_width()), position.y, bounds.y1);
    draw_string.set_bounds(&bounds);
    draw_string.set_color(debug_real_argb_tv_magenta);
    draw_string.draw(font_cache, get_name());
}

short c_debug_menu::get_max_active_captions(void)
{
    short max = 0;
    if (get_caption()[0] != 0)
    {
        max = 1;
    }
    for (short caption = 0; caption < DEBUG_MENU_NUM_GLOBAL_CAPTIONS; caption++)
    {
        if (debug_menu_get_caption(caption)[0] != 0)
        {
            max = caption + 2;
        }
    }
    return max;
}

bool c_debug_menu::is_active_menu(void)
{
    bool active_menu = false;
    for (long item_index = 0; item_index < get_num_items(); item_index++)
    {
        if (get_item(static_cast<short>(item_index))->get_active())
        {
            active_menu = true;
            break;
        }
    }
    return active_menu;
}

void c_debug_menu::render_caption(c_font_cache_base * font_cache, int16_point2d const & position)
{
    c_rasterizer_draw_string draw_string;
    short_rectangle2d bounds;

    debug_menu_get_current_display_bounds(&bounds);

    if (get_caption()[0] != 0)
    {
        float const alpha = get_enabled() ? 0.7f : 0.1f;

        debug_menu_draw_rect(
            position.x,
            static_cast<short>(static_cast<float>(position.y + get_title_height() + get_num_items_to_render() * get_item_height()) + debug_menu_get_item_indent_y()),
            static_cast<short>(static_cast<float>(position.x) + debug_menu_get_item_width()),
            static_cast<short>(static_cast<float>(position.y + get_title_height() + (get_num_items_to_render() + 1) * get_item_height()) - 2.0f * debug_menu_get_item_indent_y()),
            alpha,
            debug_real_argb_grey);
    }

    set_rectangle2d(
        &bounds,
        position.x,
        static_cast<short>(static_cast<float>(position.x) + debug_menu_get_item_width()),
        static_cast<short>(position.y + get_title_height() + get_num_items_to_render() * get_item_height()),
        bounds.y1);
    draw_string.set_bounds(&bounds);
    draw_string.set_color(debug_real_argb_tv_magenta);
    draw_string.draw(font_cache, get_caption());
}

void c_debug_menu::render_global_caption(c_font_cache_base * font_cache, int16_point2d const & position)
{
    c_rasterizer_draw_string draw_string;
    short_rectangle2d bounds;

    debug_menu_get_current_display_bounds(&bounds);

    set_rectangle2d(
        &bounds,
        position.x,
        static_cast<short>(static_cast<float>(position.x) + debug_menu_get_item_width()),
        static_cast<short>(position.y + get_title_height() + (get_num_items_to_render() + 1) * get_item_height()),
        bounds.y1);
    draw_string.set_color(debug_real_argb_tv_magenta);

    for (short caption = 0; caption < DEBUG_MENU_NUM_GLOBAL_CAPTIONS; caption++)
    {
        if (debug_menu_get_caption(caption)[0] != 0)
        {
            float const alpha = get_enabled() ? 0.7f : 0.1f;

            debug_menu_draw_rect(
                position.x,
                static_cast<short>(static_cast<float>(position.y + get_title_height() + (caption + 1 + get_num_items_to_render()) * get_item_height()) + debug_menu_get_item_indent_y()),
                static_cast<short>(static_cast<float>(position.x) + debug_menu_get_item_width()),
                static_cast<short>(static_cast<float>(position.y + get_title_height() + (caption + 2 + get_num_items_to_render()) * get_item_height()) - 2.0f * debug_menu_get_item_indent_y()),
                alpha,
                debug_real_argb_grey);
        }

        if (bounds.x1 - bounds.x0 > 0 && bounds.y1 - bounds.y0 > 0)
        {
            draw_string.set_bounds(&bounds);
            draw_string.draw(font_cache, debug_menu_get_caption(caption));
        }

        debug_menu_set_caption(caption, "");

        bounds.y0 += get_item_height();
    }
}

void c_debug_menu::render_items(c_font_cache_base * font_cache, int16_point2d const & position, short start_index, short end_index)
{
#line 478 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\debug_menu\\debug_menu.cpp"
    assert(start_index >= 0);

    for (short item_index = start_index; item_index <= end_index && item_index < get_num_items(); item_index++)
    {
        int16_point2d render_position;
        c_debug_menu_item * item = get_item(item_index);

        if (item->get_active())
        {
            float const alpha = get_enabled() ? 0.7f : 0.1f;

            debug_menu_draw_rect(
                position.x,
                static_cast<short>(static_cast<float>(position.y + get_title_height() + (item_index - start_index) * get_item_height()) + debug_menu_get_item_indent_y()),
                static_cast<short>(static_cast<float>(position.x) + debug_menu_get_item_width()),
                static_cast<short>(static_cast<float>(position.y + get_title_height() + (item_index - start_index + 1) * get_item_height()) - 2.0f * debug_menu_get_item_indent_y()),
                alpha,
                item->get_background_color());
        }

        set_point2d(&render_position, position.x, static_cast<short>(position.y + get_title_height() + (item_index - start_index) * get_item_height()));
        item->render(font_cache, render_position);
    }
}

short c_debug_menu::get_num_items_to_render(void)
{
    return get_num_items();
}

void c_debug_menu::set_name(char const * name_ptr)
{
    long string_length = static_cast<long>(strlen(name_ptr) + 1);

#line 512 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\debug_menu\\debug_menu.cpp"
    assert(m_name==NULL);

#line 516 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\debug_menu\\debug_menu.cpp"
    assert(!strstr(name_ptr, "."));

    m_name = static_cast<char *>(debug_menu_malloc(string_length));
    csstrnzcpy(m_name, name_ptr, static_cast<size_t>(string_length));

    char temp_name[1024];
    csstrnzcpy(temp_name, name_ptr, sizeof(temp_name));
    csstrnlwr(temp_name, sizeof(temp_name));
    m_name_length = fast_checksum_buffer(fast_checksum_new(), temp_name, string_length - 1);
}

char const * c_debug_menu::get_name(void) const
{
    return m_name;
}

long c_debug_menu::get_name_checksum(void) const
{
    return m_name_length;
}

short c_debug_menu::get_num_items(void)
{
#line 544 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\debug_menu\\debug_menu.cpp"
    assert(m_num_items>=0 && m_num_items<=k_max_items);

    return m_num_items;
}

void c_debug_menu::set_num_items(short num_items)
{
#line 552 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\debug_menu\\debug_menu.cpp"
    assert(num_items >= 0 && num_items<=k_max_items);

    m_num_items = num_items;
    m_selection = static_cast<short>(PIN(m_selection, 0, MAX(0, m_num_items - 1)));
}

void c_debug_menu::add_item(c_debug_menu_item * item_ref)
{
#line 563 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\debug_menu\\debug_menu.cpp"
    assert(get_num_items() < k_max_items);

    m_items[get_num_items()] = item_ref;
    set_num_items(get_num_items() + 1);
}

c_debug_menu_item * c_debug_menu::get_item(short item_index)
{
#line 572 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\debug_menu\\debug_menu.cpp"
    assert(get_num_items()>=0 && get_num_items()<=k_max_items);
#line 573 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\debug_menu\\debug_menu.cpp"
    assert(VALID_INDEX(item_index, NUMBEROF(m_items)));
#line 574 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\debug_menu\\debug_menu.cpp"
    assert(VALID_INDEX(item_index, get_num_items()));
#line 575 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\debug_menu\\debug_menu.cpp"
    assert(m_items[item_index] != NULL);

    return m_items[item_index];
}

short c_debug_menu::get_selection(void) const
{
    return m_selection;
}

void c_debug_menu::set_selection(short selection)
{
#line 589 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\debug_menu\\debug_menu.cpp"
    assert(selection >= 0 && (get_num_items() == 0 || selection < get_num_items()));

    m_selection = selection;
}

short c_debug_menu::get_title_height(void)
{
    return static_cast<short>(debug_menu_get_title_height());
}

short c_debug_menu::get_item_indent(void)
{
    return static_cast<short>(debug_menu_get_item_indent_x());
}

short c_debug_menu::get_item_height(void)
{
    return static_cast<short>(debug_menu_get_item_height());
}

void c_debug_menu::set_caption(char const * caption_ptr)
{
    long caption_size = static_cast<long>(strlen(caption_ptr) + 1);

#line 616 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\debug_menu\\debug_menu.cpp"
    assert(m_caption==NULL);

    m_caption = static_cast<char *>(debug_menu_malloc(caption_size));
    csstrnzcpy(m_caption, caption_ptr, static_cast<size_t>(caption_size));
}

char const * c_debug_menu::get_caption(void)
{
    return m_caption == NULL ? "" : m_caption;
}

void c_debug_menu::sort_items_alphabetically(void)
{
    qsort(m_items, get_num_items(), sizeof(c_debug_menu_item *), sort_items_alphabetically_compare);
}

int sort_items_alphabetically_compare(void const * a, void const * b)
{
    c_debug_menu_item const * first_item;
    c_debug_menu_item const * second_item;
    first_item = *static_cast<c_debug_menu_item const * const *>(a);
    second_item = *static_cast<c_debug_menu_item const * const *>(b);
    return strcmp(first_item->get_name(), second_item->get_name());
}

float debug_menu_get_item_indent_y(void)
{
    return draw_string_get_glyph_scaling_for_display_settings() * 2.0f;
}

float debug_menu_get_item_indent_x(void)
{
    return draw_string_get_glyph_scaling_for_display_settings() * 40.0f;
}

float debug_menu_get_title_height(void)
{
    return draw_string_get_glyph_scaling_for_display_settings() * 20.0f;
}

float debug_menu_get_item_height(void)
{
    return draw_string_get_glyph_scaling_for_display_settings() * 20.0f;
}

float debug_menu_get_item_width(void)
{
    return draw_string_get_glyph_scaling_for_display_settings() * 650.0f;
}

float debug_menu_get_item_margin(void)
{
    return draw_string_get_glyph_scaling_for_display_settings() * 10.0f;
}

void debug_menu_get_current_display_bounds(short_rectangle2d * bounds)
{
    set_rectangle2d(bounds, 0, 3000, 0, 3000);
}
