#pragma once
#ifndef __CHUD_MEGALO_H__
#define __CHUD_MEGALO_H__

/* ---------- headers */

#include "omaha\game\megalogamengine\megalogamengine_hud_widgets.h"
#include "omaha\math\real_math.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

enum
{
    k_number_of_megalo_widget_positions = 12,
    k_maximum_megalo_omni_widgets_per_anchor = 6
};

const float k_maximum_state_timer_msec = k_real_max / 2.0f;

/* ---------- definitions */

enum e_output_user_index;

class c_chud_megalo_manager
{
public:
    struct s_omni_widget
    {
        long last_update_time;
        c_static_wchar_string<128> label;
        c_static_wchar_string<128> value;
        bool meter_active;
        float meter_value;
        long meter_color_index;
    };

    struct s_progress_bar
    {
        long last_update_time;
        c_static_wchar_string<128> label;
        float value;
    };

    void initialize(void);
    void update(void);
    void submit_omni_widget(
        e_megalo_widget_position anchor_index,
        long widget_index,
        c_static_wchar_string<128> const & label,
        c_static_wchar_string<128> const & value,
        bool meter_active,
        float meter_value,
        long meter_color_index);
    void submit_progress_bar(
        c_static_wchar_string<128> const & label,
        float value);
    bool omni_widget_is_active(e_megalo_widget_position anchor_index, long widget_index) const;
    bool omni_widget_is_label_active(e_megalo_widget_position anchor_index, long widget_index) const;
    bool omni_widget_is_value_active(e_megalo_widget_position anchor_index, long widget_index) const;
    bool omni_widget_is_meter_active(e_megalo_widget_position anchor_index, long widget_index) const;
    bool progress_bar_is_active(void);

    s_omni_widget * omni_widget_get(e_megalo_widget_position anchor_index, long widget_index);
    s_omni_widget const * omni_widget_get_const(e_megalo_widget_position anchor_index, long widget_index) const;

    static c_chud_megalo_manager * get(e_output_user_index output_user_index);

private:
    s_progress_bar m_progress_bar;
    bool m_omni_widget_active[k_number_of_megalo_widget_positions * k_maximum_megalo_omni_widgets_per_anchor];
};

/* ---------- prototypes */

extern void chud_submit_megalo_omni_widget(
    e_output_user_index output_user_index,
    e_megalo_widget_position anchor_index,
    long widget_index,
    c_static_wchar_string<128> const & label,
    c_static_wchar_string<128> const & value,
    bool meter_active,
    float meter_value,
    long meter_color_index);

extern void chud_submit_megalo_progress_bar(
    e_output_user_index output_user_index,
    c_static_wchar_string<128> const & label,
    float value);

/* ---------- globals */

/* ---------- public code */

#endif // __CHUD_MEGALO_H__
