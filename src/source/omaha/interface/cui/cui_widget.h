#ifndef __CUI_WIDGET_H__
#define __CUI_WIDGET_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\animation\cui_animated_value.h"
#include "omaha\interface\cui\cui_component.h"
#include "omaha\math\color_math.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_widget.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_input_event;
class c_cui_update_context;

class c_cui_widget :
    public c_cui_component
{
public:
    virtual void on_initialize(void);
    virtual void on_dispose(void);
    virtual void on_pre_update(c_cui_update_context * update_context);
    virtual void on_update(c_cui_update_context * update_context);
    virtual void on_post_update(c_cui_update_context * update_context);
    virtual void on_render(void);
    virtual void on_bounds_changed(void);
    virtual void on_visibility_changed(void);
    virtual void on_enabled_changed(void);
    virtual void on_focus_gained(void);
    virtual void on_focus_lost(void);
    virtual void on_child_added(c_cui_widget * child);
    virtual void on_child_removed(c_cui_widget * child);
    virtual void on_parent_changed(c_cui_widget * parent);
    virtual void on_property_changed(long property_id);
    virtual void on_animation_started(void);
    virtual void on_animation_stopped(void);
    virtual void on_transition_in(void);
    virtual void on_transition_out(void);
    virtual bool handle_input_event(c_cui_update_context * update_context, c_cui_input_event * input_event);

    bool dispatch_input_event(c_cui_update_context * update_context, c_cui_input_event * input_event)
    {
#line 193
        assert_tag_debug_untracked_jul_11_2011(193, update_context);
#line 194
        assert_tag_debug_untracked_jul_11_2011(194, input_event);
        return handle_input_event(update_context, input_event);
    }

    bool is_enabled(void) const;
    void set_enabled(bool enabled);
    float get_opacity(void) const;
    void get_tint_color(argb_color * out_tint_color) const;

protected:
    bool test_flag(long flag) const;

    void * m_property_table;
    void * m_widget_flags;
    long m_widget_state;
    long m_widget_layer;
    long m_widget_padding[2];
    c_cui_animated_value<argb_color> m_tint_color;
    c_cui_animated_value<float> m_opacity;
    unsigned char m_widget_data[0x8C];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline float c_cui_widget::get_opacity(void) const
{
    return m_opacity.get_multiplicative();
}

inline void c_cui_widget::get_tint_color(argb_color * out_tint_color) const
{
    assert_decomp(out_tint_color, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_widget.h", 148);
    m_tint_color.get_multiplicative(out_tint_color);
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __CUI_WIDGET_H__
