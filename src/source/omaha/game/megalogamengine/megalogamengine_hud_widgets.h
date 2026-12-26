#pragma once
#ifndef __MEGALOGAMENGINE_HUD_WIDGETS_H__
#define __MEGALOGAMENGINE_HUD_WIDGETS_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_stack.h"
#include "omaha\game\megalogamengine\megalogamengine_custom_timer_reference.h"
#include "omaha\game\megalogamengine\megalogamengine_custom_variable_reference.h"
#include "omaha\game\megalogamengine\megalogamengine_text.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

enum e_megalo_widget_position
{
    _megalo_widget_position_0 = 0,
    k_megalo_widget_position_count = 12
};

enum e_megalogamengine_hud_meter_input_type
{
    _megalogamengine_hud_meter_input_type_none = 0,
    _megalogamengine_hud_meter_input_type_custom_variable = 1,
    _megalogamengine_hud_meter_input_type_custom_timer = 2,
    k_megalogamengine_hud_meter_input_type_count
};

/* ---------- definitions */

class c_bitstream;

struct s_megalogamengine_widget_persistent_state
{
    c_enum<e_megalo_widget_position, unsigned char, _megalo_widget_position_0, k_megalo_widget_position_count> m_position;

    bool is_valid(void) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
};

struct s_megalogamengine_widget_interface_state
{
    e_megalo_widget_position position;
    long widget_index;
    c_static_wchar_string<128> label; // 0x8
    c_static_wchar_string<128> value; // 0x108
    float meter_value; // 0x208
    long icon_index; // 0x20C
};

struct s_megalogamengine_interface_state
{
    c_static_stack<s_megalogamengine_widget_interface_state, 4> widgets;
};

class c_megalogamengine_hud_meter_input
{
public:
    void initialize(void);
    bool operator==(c_megalogamengine_hud_meter_input const & other) const;
    bool operator!=(c_megalogamengine_hud_meter_input const & other) const;
    float get_theta(void) const;

    e_megalogamengine_hud_meter_input_type get_type(void) const
    {
        return m_type;
    }

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

private:
    friend class c_megalogamengine_widget;

    c_enum<e_megalogamengine_hud_meter_input_type, unsigned char, _megalogamengine_hud_meter_input_type_none, k_megalogamengine_hud_meter_input_type_count> m_type;
    union
    {
        struct
        {
            c_custom_variable_reference m_value; // 0x1
            c_custom_variable_reference m_maximum_value; // 0x4
        };
        c_custom_timer_reference m_timer; // 0x1
    };
};

class c_megalogamengine_widget
{
public:
    void initialize(e_megalo_widget_position position);
    void build_interface_state(long player_index, long widget_index, s_megalogamengine_interface_state * interface_state) const;
    void submit(long * const widget_counts) const;
    void build_simulation_baseline(e_megalo_widget_position position);
    bool build_simulation_update(c_megalogamengine_widget * baseline) const;
    void apply_simulation_update(c_megalogamengine_widget const * update);
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

private:
    c_enum<e_megalo_widget_position, unsigned char, _megalo_widget_position_0, k_megalo_widget_position_count> m_position; // 0x0
    c_flags_no_init<long, unsigned long, 16> m_player_visibility; // 0x4
    c_dynamic_string m_label; // 0x8
    c_dynamic_string m_value; // 0x12
    c_megalogamengine_hud_meter_input m_meter_input; // 0x1C
    long m_icon_index; // 0x24
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_HUD_WIDGETS_H__
