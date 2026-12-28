#ifndef __CUI_WIDGET_H__
#define __CUI_WIDGET_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\animation\cui_animated_value.h"
#include "omaha\interface\cui\animation\cui_animation_manager.h"
#include "omaha\interface\cui\cui_component.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\math\color_math.h"

/* ---------- constants */

enum e_cui_widget_flags
{
    _cui_widget_flag_clip_children = 7,
};

/* ---------- definitions */

class c_cui_animation_manager;
class c_cui_input_event;
class c_cui_update_context;
class c_cui_render_context;
class c_shader_base_component;

class c_cui_widget :
    public c_cui_object_component
{
public:
    bool is_enabled(void) const;
    void set_enabled(bool enabled);
    bool is_focusable(void) const;
    float get_opacity(void) const;
    float get_left(void) const;
    float get_top(void) const;
    float get_width(void) const;
    float get_height(void) const;
    c_shader_base_component * get_shader(void) const;
    void set_left(float left);
    void set_top(float top);
    void set_focused(bool focused);
    void get_tint_color(argb_color * out_tint_color) const;
    c_cui_animation_manager * get_animation_manager(void);
    c_cui_widget * get_first_child_widget(void) const;
    c_cui_widget * get_next_child_widget(c_cui_widget const * child) const;
    bool animation_enabled(void) const;
    bool dispatch_input_event(c_cui_update_context * update_context, c_cui_input_event * input_event);
    bool handle_local_input_event(c_cui_update_context * update_context, c_cui_input_event * input_event);

protected:
    c_cui_widget(s_cui_component_description const * description, c_cui_object_property_table * property_table, unsigned long flags);
    c_cui_widget(c_cui_widget const & other);

    virtual void do_initialize(c_cui_update_context * update_context);
    virtual void do_update(c_cui_update_context * update_context);
    virtual bool do_is_focusable(void) const;
    virtual bool do_dispatch_input_event(c_cui_update_context * update_context, c_cui_input_event * input_event);
    virtual bool do_handle_input_event(c_cui_update_context * update_context, c_cui_input_event * input_event);
    virtual void render_children(c_cui_render_context * render_context) const;
    virtual void do_render(c_cui_render_context * render_context) const;
    bool test_flag(long flag) const;
    void set_flag(long flag, bool value);

    long m_widget_flags;
    c_cui_animated_value<argb_color> m_tint_color;
    c_cui_animated_value<float> m_opacity;
    c_cui_animated_value<float> m_left;
    c_cui_animated_value<float> m_top;
    c_cui_animated_value<float> m_width;
    c_cui_animated_value<float> m_height;
    c_shader_base_component * m_shader;
    c_cui_animation_manager m_animation_manager;
};

/* ---------- prototypes */

extern void cui_property_value_set(s_cui_property_value * property_value, c_cui_widget * value);
extern bool cui_property_value_get(s_cui_property_value const * property_value, c_cui_widget ** out_value);

/* ---------- globals */

/* ---------- public code */

inline float c_cui_widget::get_opacity(void) const
{
    return m_opacity.get_multiplicative();
}

inline bool c_cui_widget::dispatch_input_event(c_cui_update_context * update_context, c_cui_input_event * input_event)
{
    assert_decomp(update_context, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_widget.h", 193);
    assert_decomp(input_event, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_widget.h", 194);
    return do_dispatch_input_event(update_context, input_event);
}

inline void c_cui_widget::get_tint_color(argb_color * out_tint_color) const
{
    assert_decomp(out_tint_color, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_widget.h", 148);
    m_tint_color.get_multiplicative(out_tint_color);
}

#endif // __CUI_WIDGET_H__
