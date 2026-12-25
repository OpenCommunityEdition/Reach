/* ---------- headers */

#include <limits.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\game\game_time.h"
#include "omaha\interface\chud\chud_megalo.h"

/* ---------- constants */

#define __CHUD_MEGALO_CPP_FILE__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_megalo.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_chud_megalo_manager::initialize(void)
{
    for (long anchor_index = 0; anchor_index < k_number_of_megalo_widget_positions; anchor_index++)
    {
        for (long widget_index = 0; widget_index < k_maximum_megalo_omni_widgets_per_anchor; widget_index++)
        {
            s_omni_widget * widget = omni_widget_get(static_cast<e_megalo_widget_position>(anchor_index), widget_index);
            widget->last_update_time = LONG_MIN;
        }
    }

    m_progress_bar.last_update_time = LONG_MIN;
}

void c_chud_megalo_manager::update(void)
{
    float current_time = static_cast<float>(game_time_get());

    for (long anchor_index = 0; anchor_index < k_number_of_megalo_widget_positions; anchor_index++)
    {
        for (long widget_index = 0; widget_index < k_maximum_megalo_omni_widgets_per_anchor; widget_index++)
        {
            m_omni_widget_active[anchor_index * k_maximum_megalo_omni_widgets_per_anchor + widget_index] =
                (current_time - omni_widget_get(static_cast<e_megalo_widget_position>(anchor_index), widget_index)->last_update_time) <= 1.0f;
        }
    }
}

void c_chud_megalo_manager::submit_omni_widget(
    e_megalo_widget_position anchor_index,
    long widget_index,
    c_static_wchar_string<128> const & label,
    c_static_wchar_string<128> const & value,
    bool meter_active,
    float meter_value,
    long meter_color_index)
{
    if (VALID_INDEX(anchor_index, k_number_of_megalo_widget_positions) &&
        VALID_INDEX(widget_index, k_maximum_megalo_omni_widgets_per_anchor))
    {
        s_omni_widget * widget = omni_widget_get(anchor_index, widget_index);
        widget->last_update_time = game_time_get();
        widget->label = label;
        widget->value = value;
        widget->meter_active = meter_active;
        widget->meter_value = meter_value;
        widget->meter_color_index = meter_color_index;
    }
}

void c_chud_megalo_manager::submit_progress_bar(
    c_static_wchar_string<128> const & label,
    float value)
{
    m_progress_bar.last_update_time = game_time_get();
    m_progress_bar.label = label;
    m_progress_bar.value = value;
}

bool c_chud_megalo_manager::omni_widget_is_active(
    e_megalo_widget_position anchor_index,
    long widget_index) const
{
    assert_decomp(VALID_INDEX(anchor_index, k_number_of_megalo_widget_positions), __CHUD_MEGALO_CPP_FILE__, 95);
    assert_decomp(VALID_INDEX(widget_index, k_maximum_megalo_omni_widgets_per_anchor), __CHUD_MEGALO_CPP_FILE__, 96);
    return m_omni_widget_active[anchor_index * k_maximum_megalo_omni_widgets_per_anchor + widget_index];
}

bool c_chud_megalo_manager::omni_widget_is_label_active(
    e_megalo_widget_position anchor_index,
    long widget_index) const
{
    return omni_widget_get_const(anchor_index, widget_index)->label[0] != 0;
}

bool c_chud_megalo_manager::omni_widget_is_value_active(
    e_megalo_widget_position anchor_index,
    long widget_index) const
{
    return omni_widget_get_const(anchor_index, widget_index)->value[0] != 0;
}

bool c_chud_megalo_manager::omni_widget_is_meter_active(
    e_megalo_widget_position anchor_index,
    long widget_index) const
{
    return omni_widget_get_const(anchor_index, widget_index)->meter_active;
}

bool c_chud_megalo_manager::progress_bar_is_active(void)
{
    return m_progress_bar.last_update_time == game_time_get();
}

void chud_submit_megalo_omni_widget(
    e_output_user_index output_user_index,
    e_megalo_widget_position anchor_index,
    long widget_index,
    c_static_wchar_string<128> const & label,
    c_static_wchar_string<128> const & value,
    bool meter_active,
    float meter_value,
    long meter_color_index)
{
    c_chud_megalo_manager::get(output_user_index)->submit_omni_widget(
        anchor_index,
        widget_index,
        label,
        value,
        meter_active,
        meter_value,
        meter_color_index);
}

void chud_submit_megalo_progress_bar(
    e_output_user_index output_user_index,
    c_static_wchar_string<128> const & label,
    float value)
{
    c_chud_megalo_manager::get(output_user_index)->submit_progress_bar(label, value);
}

/* ---------- private code */
