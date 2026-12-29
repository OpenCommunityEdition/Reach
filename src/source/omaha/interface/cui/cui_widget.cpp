/* ---------- headers */

#include "omaha\interface\cui\cui_widget.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "interfacelib\explicit_shader_component.h"
#include "omaha\interface\components\shader_base_component.h"
#include "omaha\interface\cui\animation\cui_component_animation.h"
#include "omaha\interface\cui\animation\cui_property_animator.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_input_event.h"
#include "omaha\interface\cui\cui_render_buffer.h"
#include "omaha\interface\cui\cui_render_context.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_argb_color_property.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_real_property.h"
#include "omaha\interface\user_interface_memory.h"
#include "omaha\math\real_math.h"
#include "omaha\tag_files\string_ids.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_widget.cpp"

/* ---------- constants */

#ifndef STRING_ID
#define STRING_ID(ns, name) k_cui_component_type_##name
#endif

enum
{
    k_cui_component_type_widget = 0x0010016D,

    k_cui_animation_initialize = 0x000A0000,
    k_cui_animation_descendant_focused = 0x000A001E,
    k_cui_animation_descendant_unfocused = 0x000A001F,
    k_cui_animation_disabled = 0x000A0020,
    k_cui_animation_enabled = 0x000A0021,
    k_cui_animation_focused = 0x000A0022,
    k_cui_animation_hide = 0x000A0023,
    k_cui_animation_show = 0x000A0024,
    k_cui_animation_unfocused = 0x000A0025,

    k_cui_property_enabled = 0x000E01FF,
    k_cui_property_focused = 0x000E0247,
    k_cui_property_height = 0x000E02C6,
    k_cui_property_left = 0x000E03AA,
    k_cui_property_opacity = 0x000E046E,
    k_cui_property_shader = 0x000E059C,
    k_cui_property_tint_color = 0x000E063D,
    k_cui_property_top = 0x000E0644,
    k_cui_property_visible = 0x000E0684,
    k_cui_property_width = 0x000E06B6,
};

enum
{
    k_cui_property_flag_input = 1 << 0,
    k_cui_property_flag_output = 1 << 1,
    k_cui_property_flag_read_only = 1 << 2,
    k_cui_property_flag_animatable = 1 << 3,
};

static float const k_default_widget_width = 240.0f;
static float const k_default_widget_height = 160.0f;

/* ---------- definitions */

struct s_cui_widget_not_focusable
{
    bool operator()(c_cui_widget const * widget) const
    {
        return !widget->is_focusable();
    }
};

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_cui_widget_property_entries[] =
{
    {
        { k_cui_property_visible, _cui_property_type_bool, k_cui_property_flag_input | k_cui_property_flag_output, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_cui_widget, bool, &c_cui_widget::is_visible>,
        cui_set_scalar_property_by_value<c_cui_widget, bool, &c_cui_widget::set_visible>,
    },
    {
        { k_cui_property_enabled, _cui_property_type_bool, k_cui_property_flag_input | k_cui_property_flag_output, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_cui_widget, bool, &c_cui_widget::is_enabled>,
        cui_set_scalar_property_by_value<c_cui_widget, bool, &c_cui_widget::set_enabled>,
    },
    {
        { k_cui_property_focused, _cui_property_type_bool, k_cui_property_flag_output, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_cui_widget, bool, &c_cui_widget::is_focused>,
        0,
    },
    {
        { k_cui_property_opacity, _cui_property_type_real, k_cui_property_flag_input | k_cui_property_flag_output | k_cui_property_flag_animatable, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_cui_widget, float, &c_cui_widget::get_opacity>,
        cui_set_scalar_property_by_value<c_cui_widget, float, &c_cui_widget::set_opacity>,
    },
    {
        { k_cui_property_left, _cui_property_type_real, k_cui_property_flag_input | k_cui_property_flag_output | k_cui_property_flag_animatable, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_cui_widget, float, &c_cui_widget::get_left>,
        cui_set_scalar_property_by_value<c_cui_widget, float, &c_cui_widget::set_left>,
    },
    {
        { k_cui_property_top, _cui_property_type_real, k_cui_property_flag_input | k_cui_property_flag_output | k_cui_property_flag_animatable, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_cui_widget, float, &c_cui_widget::get_top>,
        cui_set_scalar_property_by_value<c_cui_widget, float, &c_cui_widget::set_top>,
    },
    {
        { k_cui_property_width, _cui_property_type_real, k_cui_property_flag_input | k_cui_property_flag_output | k_cui_property_flag_animatable, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_cui_widget, float, &c_cui_widget::get_width>,
        cui_set_scalar_property_by_value<c_cui_widget, float, &c_cui_widget::set_width>,
    },
    {
        { k_cui_property_height, _cui_property_type_real, k_cui_property_flag_input | k_cui_property_flag_output | k_cui_property_flag_animatable, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_cui_widget, float, &c_cui_widget::get_height>,
        cui_set_scalar_property_by_value<c_cui_widget, float, &c_cui_widget::set_height>,
    },
    {
        { k_cui_property_tint_color, _cui_property_type_argb_color, k_cui_property_flag_input | k_cui_property_flag_output | k_cui_property_flag_animatable, 0 },
        0,
        cui_get_scalar_property_by_out_pointer<c_cui_widget, argb_color, &c_cui_widget::get_tint_color>,
        cui_set_scalar_property_by_const_pointer<c_cui_widget, argb_color, &c_cui_widget::set_tint_color>,
    },
    {
        { k_cui_property_shader, _cui_property_type_component_ptr, k_cui_property_flag_input, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_cui_widget, c_shader_base_component *, &c_cui_widget::get_shader>,
        cui_set_scalar_property_by_value<c_cui_widget, c_shader_base_component *, &c_cui_widget::set_shader>,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_cui_widget>::g_instance(
    g_cui_widget_property_entries,
    NUMBEROF(g_cui_widget_property_entries));

/* ---------- public code */

c_cui_component * c_cui_widget::create(void)
{
    return new("C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_widget.cpp", 190, _ui_allocation_marker) c_cui_widget();
}

c_cui_component * c_cui_widget::clone(c_cui_component const * source)
{
    return new("C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_widget.cpp", 196, _ui_allocation_marker) c_cui_widget(*static_cast<c_cui_widget const *>(source));
}

void c_cui_widget::destroy(c_cui_component * component)
{
    ui_track_delete<c_cui_component>(component);
}

c_cui_widget::c_cui_widget(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_cui_widget>::get(),
        c_cui_class_property_table<c_cui_widget>::get_instance()),
    m_widget_flags(FLAG(_cui_widget_flag_visible) | FLAG(_cui_widget_flag_enabled)),
    m_tint_color(global_real_argb_white),
    m_opacity(1.0f),
    m_left(0.0f),
    m_top(0.0f),
    m_width(k_default_widget_width, 0.0f),
    m_height(k_default_widget_height, 0.0f),
    m_shader(0),
    m_animation_manager()
{
}

c_cui_widget::c_cui_widget(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_cui_object_component(description, property_table),
    m_widget_flags(FLAG(_cui_widget_flag_visible) | FLAG(_cui_widget_flag_enabled)),
    m_tint_color(global_real_argb_white),
    m_opacity(1.0f),
    m_left(0.0f),
    m_top(0.0f),
    m_width(k_default_widget_width, 0.0f),
    m_height(k_default_widget_height, 0.0f),
    m_shader(0),
    m_animation_manager()
{
}

c_cui_widget::c_cui_widget(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table,
    unsigned long flags) :
    c_cui_object_component(description, property_table),
    m_widget_flags(flags | FLAG(_cui_widget_flag_visible) | FLAG(_cui_widget_flag_enabled)),
    m_tint_color(global_real_argb_white),
    m_opacity(1.0f),
    m_left(0.0f),
    m_top(0.0f),
    m_width(k_default_widget_width, 0.0f),
    m_height(k_default_widget_height, 0.0f),
    m_shader(0),
    m_animation_manager()
{
}

c_cui_widget::c_cui_widget(c_cui_widget const & other) :
    c_cui_object_component(other),
    m_widget_flags(other.m_widget_flags),
    m_tint_color(other.m_tint_color),
    m_opacity(other.m_opacity),
    m_left(other.m_left),
    m_top(other.m_top),
    m_width(other.m_width),
    m_height(other.m_height),
    m_shader(other.m_shader),
    m_animation_manager()
{
}

c_cui_widget * c_cui_widget::get_first_child_widget(void) const
{
    c_cui_widget * result = 0;
    for (c_cui_component * child = get_first_child();
         child != 0;
         child = get_next_child(child))
    {
        s_cui_component_description const * component_description = child->get_description();
        assert_tag_debug_untracked_jul_11_2011(275, component_description);
        if (TEST_BIT(static_cast<unsigned long>(component_description->category), _cui_component_type_flags_widget_bit))
        {
            assert_decomp(cui_component_is_type(child, STRING_ID(components, widget)), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_widget.cpp", 279);
            result = static_cast<c_cui_widget *>(child);
            break;
        }
    }
    return result;
}

c_cui_widget * c_cui_widget::get_last_child_widget(void) const
{
    c_cui_widget * result = 0;
    for (c_cui_component * child = get_last_child();
         child != 0;
         child = get_prev_child(child))
    {
        s_cui_component_description const * component_description = child->get_description();
        assert_tag_debug_untracked_jul_11_2011(298, component_description);
        if (TEST_BIT(static_cast<unsigned long>(component_description->category), _cui_component_type_flags_widget_bit))
        {
            assert_decomp(cui_component_is_type(child, STRING_ID(components, widget)), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_widget.cpp", 302);
            result = static_cast<c_cui_widget *>(child);
            break;
        }
    }
    return result;
}

c_cui_widget * c_cui_widget::get_prev_child_widget(c_cui_widget const * child) const
{
    assert_tag_debug_untracked_jul_11_2011(315, child);
    c_cui_widget * result = 0;
    for (c_cui_component * prev_child = get_prev_child(child);
         prev_child != 0;
         prev_child = get_prev_child(prev_child))
    {
        s_cui_component_description const * component_description = prev_child->get_description();
        assert_tag_debug_untracked_jul_11_2011(325, component_description);
        if (TEST_BIT(static_cast<unsigned long>(component_description->category), _cui_component_type_flags_widget_bit))
        {
            assert_decomp(cui_component_is_type(prev_child, STRING_ID(components, widget)), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_widget.cpp", 329);
            result = static_cast<c_cui_widget *>(prev_child);
            break;
        }
    }
    return result;
}

c_cui_widget * c_cui_widget::get_next_child_widget(c_cui_widget const * child) const
{
    assert_tag_debug_untracked_jul_11_2011(342, child);
    c_cui_widget * result = 0;
    for (c_cui_component * next_child = get_next_child(child);
         next_child != 0;
         next_child = get_next_child(next_child))
    {
        s_cui_component_description const * component_description = next_child->get_description();
        assert_tag_debug_untracked_jul_11_2011(352, component_description);
        if (TEST_BIT(static_cast<unsigned long>(component_description->category), _cui_component_type_flags_widget_bit))
        {
            assert_decomp(cui_component_is_type(next_child, STRING_ID(components, widget)), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_widget.cpp", 356);
            result = static_cast<c_cui_widget *>(next_child);
            break;
        }
    }
    return result;
}

void c_cui_widget::set_visible(bool visible)
{
    bool was_visible = is_visible();
    set_flag(_cui_widget_flag_visible, visible);
    if (visible != was_visible && animation_enabled())
    {
        long stop_animation = visible ? k_cui_animation_hide : k_cui_animation_show;
        long start_animation = visible ? k_cui_animation_show : k_cui_animation_hide;
        cui_component_stop_animation(this, stop_animation, false);
        cui_component_start_animation(this, start_animation, false, true, false);
    }
}

bool c_cui_widget::is_visible(void) const
{
    return test_flag(_cui_widget_flag_visible);
}

void c_cui_widget::set_enabled(bool enabled)
{
    bool was_enabled = is_enabled();
    set_flag(_cui_widget_flag_enabled, enabled);
    if (enabled != was_enabled && animation_enabled())
    {
        long stop_animation = enabled ? k_cui_animation_disabled : k_cui_animation_enabled;
        long start_animation = enabled ? k_cui_animation_enabled : k_cui_animation_disabled;
        cui_component_stop_animation(this, stop_animation, true);
        cui_component_start_animation(this, start_animation, true, true, true);
    }
}

void c_cui_widget::set_focused(bool focused)
{
    bool was_focused = is_focused();
    set_flag(_cui_widget_flag_focused, focused);
    if (focused != was_focused && animation_enabled() && is_focusable())
    {
        long stop_animation = focused ? k_cui_animation_unfocused : k_cui_animation_focused;
        long start_animation = focused ? k_cui_animation_focused : k_cui_animation_unfocused;
        cui_component_stop_animation(this, stop_animation, true);
        cui_component_start_animation(this, start_animation, true, false, s_cui_widget_not_focusable());
    }
}

bool c_cui_widget::is_focused(void) const
{
    return test_flag(_cui_widget_flag_focused);
}

bool c_cui_widget::is_focusable(void) const
{
    return do_is_focusable();
}

void c_cui_widget::set_descendant_focused(bool descendant_focused)
{
    bool was_descendant_focused = is_descendant_focused();
    set_flag(_cui_widget_flag_descendant_focused, descendant_focused);
    if (descendant_focused != was_descendant_focused && animation_enabled())
    {
        long stop_animation = descendant_focused ? k_cui_animation_descendant_unfocused : k_cui_animation_descendant_focused;
        long start_animation = descendant_focused ? k_cui_animation_descendant_focused : k_cui_animation_descendant_unfocused;
        cui_component_stop_animation(this, stop_animation, false);
        cui_component_start_animation(this, start_animation, true, false, false);
    }
}

bool c_cui_widget::is_descendant_focused(void) const
{
    return test_flag(_cui_widget_flag_descendant_focused);
}

void c_cui_widget::do_initialize(c_cui_update_context * update_context)
{
    c_cui_component::do_initialize(update_context);
    if (animation_enabled())
    {
        cui_component_start_animation(this, k_cui_animation_initialize, true, false, false);
        long visibility_animation = is_visible() ? k_cui_animation_show : k_cui_animation_hide;
        cui_component_finish_animation(this, visibility_animation, false, true, false);
        if (is_focusable())
        {
            long focus_animation = is_focused() ? k_cui_animation_focused : k_cui_animation_unfocused;
            cui_component_finish_animation(this, focus_animation, true, false, s_cui_widget_not_focusable());
        }
        {
            long descendant_focus_animation = is_descendant_focused() ? k_cui_animation_descendant_focused : k_cui_animation_descendant_unfocused;
            cui_component_finish_animation(this, descendant_focus_animation, true, false, false);
        }
    }
}

void c_cui_widget::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    m_animation_manager.prepare_frame(update_context->get_milliseconds());
    set_hiding(m_animation_manager.is_active(k_cui_animation_hide));
    if (m_animation_manager.any_active())
    {
        c_cui_property_animator tint_color_animator(
            k_cui_property_tint_color,
            _cui_property_absolute_composition_relative,
            _cui_property_relative_composition_multiply,
            m_tint_color.get_absolute());
        c_cui_property_animator opacity_animator(
            k_cui_property_opacity,
            _cui_property_absolute_composition_relative,
            _cui_property_relative_composition_multiply,
            m_opacity.get_absolute());
        c_cui_property_animator left_animator(
            k_cui_property_left,
            _cui_property_absolute_composition_relative,
            _cui_property_relative_composition_add,
            m_left.get_absolute());
        c_cui_property_animator top_animator(
            k_cui_property_top,
            _cui_property_absolute_composition_relative,
            _cui_property_relative_composition_add,
            m_top.get_absolute());
        c_cui_property_animator width_animator(
            k_cui_property_width,
            _cui_property_absolute_composition_relative,
            _cui_property_relative_composition_add,
            m_width.get_absolute());
        c_cui_property_animator height_animator(
            k_cui_property_height,
            _cui_property_absolute_composition_relative,
            _cui_property_relative_composition_add,
            m_height.get_absolute());

        c_cui_property_animator * property_animators[] =
        {
            &tint_color_animator,
            &opacity_animator,
            &left_animator,
            &top_animator,
            &width_animator,
            &height_animator,
        };

        m_animation_manager.animate(update_context->get_milliseconds(), property_animators, NUMBEROF(property_animators));
        tint_color_animator.get(&m_tint_color);
        opacity_animator.get(&m_opacity);
        left_animator.get(&m_left);
        top_animator.get(&m_top);
        width_animator.get(&m_width);
        height_animator.get(&m_height);
    }
}

void c_cui_widget::set_hiding(bool hiding)
{
    set_flag(_cui_widget_flag_hiding, hiding);
}

bool c_cui_widget::do_is_focusable(void) const
{
    return false;
}

void c_cui_widget::render_children(c_cui_render_context * render_context) const
{
    c_cui_widget * first_child = get_first_child_widget();
    if (first_child != 0)
    {
        render_context->render_begin_container(get_name());
    }
    for (c_cui_widget * child = first_child;
         child != 0;
         child = get_next_child_widget(child))
    {
        child->render(render_context);
    }
    if (first_child != 0)
    {
        render_context->render_end_container(get_name());
    }
}

bool c_cui_widget::handle_local_input_event(c_cui_update_context * update_context, c_cui_input_event * input_event)
{
    assert_tag_debug_untracked_jul_11_2011(581, update_context);
    assert_tag_debug_untracked_jul_11_2011(582, input_event);

    bool handled = do_handle_input_event(update_context, input_event);
    bool consumed = false;
    if (handled && !input_event->is_consumed())
    {
        update_context->play_input_event_sound(input_event);
        input_event->set_consumed(true);
        consumed = true;
    }

    if (cui_input_event_get_id(input_event) > _cui_input_event_id_none &&
        cui_input_event_get_id(input_event) < _cui_input_event_id_magnitude)
    {
        char const * format = "cui:widget: %s (type: %s) did not handle event (%s)";
        if (handled)
        {
            format = consumed
                ? "cui:widget: %s (type: %s) handled and consumed event (%s)"
                : "cui:widget: %s (type: %s) handled event (%s) but did not consume";
        }
        generate_event(
            _event_verbose,
            format,
            string_id_get_string_const(get_name()),
            string_id_get_string_const(get_description()->name),
            cui_input_event_to_string(*input_event).get_string());
    }

    return handled;
}

bool c_cui_widget::handle_input_event(c_cui_update_context * update_context, c_cui_input_event * input_event)
{
    assert_tag_debug_untracked_jul_11_2011(624, update_context);
    assert_tag_debug_untracked_jul_11_2011(625, input_event);

    bool handled = handle_local_input_event(update_context, input_event);
    if (!handled)
    {
        c_cui_widget * parent_widget = cui_dynamic_cast<c_cui_widget *>(get_parent());
        if (parent_widget != 0)
        {
            handled = parent_widget->handle_input_event(update_context, input_event);
        }
    }
    return handled;
}

void c_cui_widget::render(c_cui_render_context * render_context) const
{
    assert_tag_debug_untracked_jul_11_2011(645, render_context);

    if (is_visible() || is_hiding())
    {
        float saved_opacity = render_context->get_opacity();
        float opacity = saved_opacity * get_opacity();
        if (opacity != 0.0f || get_always_render())
        {
            real_point3d translation;
            translation.x = get_left();
            translation.y = get_top();
            translation.z = 0.0f;

            argb_color saved_tint = *render_context->get_tint_color();

            render_context->push_model_view_matrix();
            render_context->translate_model_view_matrix(&translation);
            render_context->set_opacity(opacity);

            argb_color widget_tint;
            get_tint_color(&widget_tint);
            real_argb_colors_multiply(&saved_tint, &widget_tint, &widget_tint);
            render_context->set_tint_color(&widget_tint);

            if (begin_render_shader(render_context))
            {
                do_render(render_context);
                end_render_shader(render_context);
            }
            else
            {
                do_render(render_context);
            }

            render_context->set_tint_color(&saved_tint);
            render_context->set_opacity(saved_opacity);
            render_context->pop_model_view_matrix();
        }
    }
}

bool c_cui_widget::get_always_render(void) const
{
    return test_flag(_cui_widget_flag_always_render);
}

float c_cui_widget::get_left(void) const
{
    return m_left.get_additive();
}

float c_cui_widget::get_top(void) const
{
    return m_top.get_additive();
}

bool c_cui_widget::is_hiding(void) const
{
    return test_flag(_cui_widget_flag_hiding);
}

bool c_cui_widget::do_dispatch_input_event(c_cui_update_context * update_context, c_cui_input_event * input_event)
{
    return handle_input_event(update_context, input_event);
}

bool c_cui_widget::do_handle_input_event(c_cui_update_context * update_context, c_cui_input_event * input_event)
{
    (void)update_context;
    (void)input_event;
    return false;
}

void c_cui_widget::do_render(c_cui_render_context * render_context) const
{
    render_children(render_context);
}

bool c_cui_widget::begin_render_shader(c_cui_render_context * render_context) const
{
    bool began = false;
    if (!TEST_BIT(static_cast<unsigned long>(m_widget_flags), _cui_widget_flag_shader_fast_path))
    {
        c_explicit_shader_component const * explicit_shader = cui_dynamic_cast<c_explicit_shader_component const *>(m_shader);
        if (explicit_shader != 0)
        {
            real_rectangle2d bounds;
            bounds.x0 = 0.0f;
            bounds.x1 = get_width();
            bounds.y0 = 0.0f;
            bounds.y1 = get_height();

            c_static_sized_dynamic_array<s_cui_render_explicit_shader_constant, 14> outputs;
            explicit_shader->get_outputs(&outputs);

            render_context->begin_explicit_shader(
                &bounds,
                global_real_argb_white,
                explicit_shader->get_shader_index(),
                explicit_shader->get_additional_texture_ref(),
                &outputs);
            render_context->set_opacity(1.0f);
            render_context->set_tint_color(global_real_argb_white);
            began = true;
        }
    }
    return began;
}

void c_cui_widget::end_render_shader(c_cui_render_context * render_context) const
{
    vassert_tag_debug_untracked_jul_11_2011(745, !TEST_BIT(static_cast<unsigned long>(m_widget_flags), _cui_widget_flag_shader_fast_path), "!TEST_BIT(m_flags, _widget_flags_shader_fast_path_bit)");
    assert_tag_debug_untracked_jul_11_2011(746, cui_dynamic_cast<const c_explicit_shader_component *>(m_shader));
    render_context->end_explicit_shader();
}

/* ---------- private code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
