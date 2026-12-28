/* ---------- headers */

#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__

#include <xtl.h>

#include "interfacelib\scroll_list_widget.h"

#include "omaha\cseries\cseries.h"
#include "omaha\interface\cui\animation\cui_component_animation.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "interfacelib\list_item_widget.h"
#include "omaha\math\integer_math.h"

/* ---------- constants */

enum
{
    k_scroll_list_widget_type_name = 0x0010012E,
    k_scroll_list_widget_category = 0x5E,

    k_scroll_list_property_scroll_lock_time_override = 0x000E056D,

    k_scroll_list_anim_top_out = 0x000A000D,
    k_scroll_list_anim_top_in = 0x000A000E,
    k_scroll_list_anim_bottom_out = 0x000A000C,
    k_scroll_list_anim_bottom_in = 0x000A000F,
    k_scroll_list_anim_mid_up = 0x000A0010,
    k_scroll_list_anim_mid_down = 0x000A0011,
};

enum e_scroll_list_direction
{
    _scroll_direction_none = 0,
    _scroll_direction_decrease = 1,
    _scroll_direction_increase = 2,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static long const k_scroll_list_default_scroll_lock_time = 500;

static s_cui_object_property_table_entry g_scroll_list_widget_properties[] =
{
    {
        { k_scroll_list_property_scroll_lock_time_override, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_scroll_list_widget, long, &c_scroll_list_widget::get_scroll_lock_time_override>,
        cui_set_scalar_property_by_value<c_scroll_list_widget, long, &c_scroll_list_widget::set_scroll_lock_time_override>
    },
};

s_cui_component_description const c_cui_class_component_description<c_scroll_list_widget>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_list_widget>::get()),
    k_scroll_list_widget_type_name,
    k_scroll_list_widget_category,
    cui_component_create<c_scroll_list_widget>,
    cui_component_clone<c_scroll_list_widget>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_scroll_list_widget>::g_instance(
    c_cui_class_property_table<c_list_widget>::get_instance(),
    g_scroll_list_widget_properties,
    sizeof(g_scroll_list_widget_properties) / sizeof(g_scroll_list_widget_properties[0]));

/* ---------- public code */

c_scroll_list_widget::c_scroll_list_widget(void) :
    c_list_widget(
        c_cui_class_component_description<c_scroll_list_widget>::get(),
        c_cui_class_property_table<c_list_widget>::get_instance()),
    m_scroll_direction(_scroll_direction_none),
    m_scroll_lock_time_remaining(NONE),
    m_scroll_lock_time_override(NONE),
    m_last_update_milliseconds(NONE)
{
}

c_scroll_list_widget::c_scroll_list_widget(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_list_widget(description, property_table),
    m_scroll_direction(_scroll_direction_none),
    m_scroll_lock_time_remaining(NONE),
    m_scroll_lock_time_override(NONE),
    m_last_update_milliseconds(NONE)
{
}

c_scroll_list_widget::c_scroll_list_widget(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table,
    unsigned long flags) :
    c_list_widget(description, property_table, flags),
    m_scroll_direction(_scroll_direction_none),
    m_scroll_lock_time_remaining(NONE),
    m_scroll_lock_time_override(NONE),
    m_last_update_milliseconds(NONE)
{
}

c_scroll_list_widget::c_scroll_list_widget(c_scroll_list_widget const & other) :
    c_list_widget(other),
    m_scroll_direction(other.m_scroll_direction),
    m_scroll_lock_time_remaining(other.m_scroll_lock_time_remaining),
    m_scroll_lock_time_override(other.m_scroll_lock_time_override),
    m_last_update_milliseconds(other.m_last_update_milliseconds)
{
}

c_scroll_list_widget::~c_scroll_list_widget(void)
{
}

long c_scroll_list_widget::get_scroll_lock_time_override(void) const
{
    return m_scroll_lock_time_override;
}

void c_scroll_list_widget::set_scroll_lock_time_override(long scroll_lock_time_override)
{
    m_scroll_lock_time_override = scroll_lock_time_override;
}

/* ---------- private code */

bool c_scroll_list_widget::is_scrolling_locked(void)
{
    return m_scroll_lock_time_remaining > 0;
}

long c_scroll_list_widget::get_replicate_count(void)
{
    return c_list_widget::get_replicate_count() + 1;
}

long c_scroll_list_widget::get_child_list_item_count(void) const
{
    return c_list_widget::get_child_list_item_count() - (get_manual_mode() ? 0 : 1);
}

float c_scroll_list_widget::get_row_initial_position(void)
{
    return (m_scroll_direction == _scroll_direction_increase && !get_manual_mode()) ? -m_scroll_position : 0.0f;
}

long c_scroll_list_widget::get_bound_index(long index)
{
    return ((m_scroll_direction == _scroll_direction_increase && !get_manual_mode()) ? -1 : 0) +
        c_list_widget::get_bound_index(index);
}

void c_scroll_list_widget::do_update(c_cui_update_context * update_context)
{
    if (m_scroll_lock_time_remaining != NONE)
    {
        if (m_last_update_milliseconds != NONE)
        {
            m_scroll_lock_time_remaining -= update_context->get_milliseconds() - m_last_update_milliseconds;
        }
        m_last_update_milliseconds = update_context->get_milliseconds();
        if (m_scroll_lock_time_remaining < 0)
        {
            m_scroll_lock_time_remaining = NONE;
        }
    }
    c_list_widget::do_update(update_context);
}

bool c_scroll_list_widget::is_input_next_page(e_event_type event_type, e_controller_component component)
{
    return false;
}

bool c_scroll_list_widget::is_input_prev_page(e_event_type event_type, e_controller_component component)
{
    return false;
}

void c_scroll_list_widget::on_top_item_increase(void)
{
    c_list_item_widget * first = get_first_child_of_type<c_list_item_widget>();
    c_list_item_widget * last = get_last_child_of_type<c_list_item_widget>();
    m_scroll_lock_time_remaining = int_max(0, m_scroll_lock_time_override);

    if (animation_enabled())
    {
        for (c_list_item_widget * item = get_first_child_of_type<c_list_item_widget>();
             item != NULL;
             item = get_next_child_of_type<c_list_item_widget>(item))
        {
            long stop_1;
            long stop_2;
            long play;
            if (item == first)
            {
                stop_1 = k_scroll_list_anim_top_out;
                stop_2 = k_scroll_list_anim_top_in;
                play = k_scroll_list_anim_top_in;
            }
            else if (item == last)
            {
                stop_1 = k_scroll_list_anim_bottom_out;
                stop_2 = k_scroll_list_anim_bottom_in;
                play = k_scroll_list_anim_bottom_out;
            }
            else
            {
                stop_1 = k_scroll_list_anim_mid_up;
                stop_2 = k_scroll_list_anim_mid_down;
                play = k_scroll_list_anim_mid_up;
            }

            cui_component_stop_animation(item, stop_1, true);
            cui_component_stop_animation(item, stop_2, true);
            cui_component_start_animation(item, play, false, true, true);

            if (m_scroll_lock_time_override == NONE)
            {
                m_scroll_lock_time_remaining = int_max<long>(
                    m_scroll_lock_time_remaining,
                    cui_component_get_animation_total_milliseconds(item, play, true));
            }
        }
        m_scroll_lock_time_remaining = int_min<long>(m_scroll_lock_time_remaining, k_scroll_list_default_scroll_lock_time);
        m_last_update_milliseconds = NONE;
    }

    m_scroll_direction = _scroll_direction_increase;
}

void c_scroll_list_widget::on_top_item_decrease(void)
{
    c_list_item_widget * first = get_first_child_of_type<c_list_item_widget>();
    c_list_item_widget * last = get_last_child_of_type<c_list_item_widget>();
    m_scroll_lock_time_remaining = int_max(0, m_scroll_lock_time_override);

    for (c_list_item_widget * item = get_first_child_of_type<c_list_item_widget>();
         item != NULL;
         item = get_next_child_of_type<c_list_item_widget>(item))
    {
        if (animation_enabled())
        {
            long stop_1;
            long stop_2;
            long play;
            if (item == first)
            {
                stop_1 = k_scroll_list_anim_top_out;
                stop_2 = k_scroll_list_anim_top_in;
                play = k_scroll_list_anim_top_out;
            }
            else if (item == last)
            {
                stop_1 = k_scroll_list_anim_bottom_out;
                stop_2 = k_scroll_list_anim_bottom_in;
                play = k_scroll_list_anim_bottom_in;
            }
            else
            {
                stop_1 = k_scroll_list_anim_mid_up;
                stop_2 = k_scroll_list_anim_mid_down;
                play = k_scroll_list_anim_mid_down;
            }

            cui_component_stop_animation(item, stop_1, true);
            cui_component_stop_animation(item, stop_2, true);
            cui_component_start_animation(item, play, false, true, true);

            if (m_scroll_lock_time_override == NONE)
            {
                m_scroll_lock_time_remaining = int_max<long>(
                    m_scroll_lock_time_remaining,
                    cui_component_get_animation_total_milliseconds(item, play, true));
            }
        }
        m_scroll_lock_time_remaining = int_min<long>(m_scroll_lock_time_remaining, k_scroll_list_default_scroll_lock_time);
        m_last_update_milliseconds = NONE;
    }

    m_scroll_direction = _scroll_direction_decrease;
}
