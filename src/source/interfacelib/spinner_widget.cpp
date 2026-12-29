/* ---------- headers */

#include "interfacelib\spinner_widget.h"

#include "omaha\interface\c_controller.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\animation\cui_component_animation.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_input_event.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\user_interface.h"
#include "omaha\interface\user_interface_memory.h"
#include "omaha\interface\user_interface_widget_group.h"
#include "omaha\interface\widgets\spinner_item_widget.h"
#include "omaha\math\function_definitions.h"
#include "omaha\math\real_math.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_spinner_widget_type_name = 0x0010013D,
    k_spinner_widget_category = 94,

    k_spinner_item_widget_type_name = 0x0010013C,

    k_spinner_widget_flag_wrap = 8,
    k_spinner_widget_flag_selection_changed = 9,
    k_spinner_widget_flag_item_selected = 10,

    k_spinner_widget_animation_select = 0x000A0013,
    k_spinner_widget_animation_next = 0x000A0014,
    k_spinner_widget_animation_prev = 0x000A0015,
    k_spinner_widget_animation_selection_changed_off = 0x000A0016,
    k_spinner_widget_animation_selection_changed_on = 0x000A0017,

    k_spinner_trigger_threshold = 15000,
};

extern long cui_component_get_bound_element(c_cui_component const * component);
extern bool cui_component_set_bound_element(c_cui_component * component, long element_index);

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

template<>
s_cui_component_description const c_cui_class_component_description<c_spinner_widget>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_cui_container_widget>::get()),
    k_spinner_widget_type_name,
    k_spinner_widget_category,
    cui_component_create<c_spinner_widget>,
    cui_component_clone<c_spinner_widget>,
    cui_component_destroy,
};

static c_cui_long_property_enum_table::s_entry const g_input_mode_enum_entries[] =
{
    { c_spinner_widget::_input_mode_default, NONE },
    { c_spinner_widget::_input_mode_triggers, NONE },
};

static c_cui_long_property_enum_table g_input_mode_enum_table(
    g_input_mode_enum_entries,
    NUMBEROF(g_input_mode_enum_entries));

static s_cui_object_property_table_entry g_spinner_widget_properties[] =
{
    {
        { 0x000E06BA, _cui_property_type_bool, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_spinner_widget, bool, &c_spinner_widget::get_wrap>,
        cui_set_scalar_property_by_value<c_spinner_widget, bool, &c_spinner_widget::set_wrap>
    },
    {
        { 0x000E0595, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_spinner_widget, bool, &c_spinner_widget::get_selection_changed>,
        0
    },
    {
        { 0x000E032F, _cui_property_type_long, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_spinner_widget, long, &c_spinner_widget::get_item_count>,
        cui_set_scalar_property_by_value<c_spinner_widget, long, &c_spinner_widget::set_item_count>
    },
    {
        { 0x000E0299, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_spinner_widget, bool, &c_spinner_widget::has_preceding_items>,
        0
    },
    {
        { 0x000E0292, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_spinner_widget, bool, &c_spinner_widget::has_following_items>,
        0
    },
    {
        { 0x000E02ED, _cui_property_type_long, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_spinner_widget, long, &c_spinner_widget::get_initial_selected_item_index>,
        cui_set_scalar_property_by_value<c_spinner_widget, long, &c_spinner_widget::set_initial_selected_item_index>
    },
    {
        { 0x000E0591, _cui_property_type_long, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_spinner_widget, long, &c_spinner_widget::get_selected_item_index>,
        cui_set_scalar_property_by_value<c_spinner_widget, long, &c_spinner_widget::set_selected_item_index>
    },
    {
        { 0x000E0592, _cui_property_type_string_id, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_spinner_widget, c_cui_string_id, &c_spinner_widget::get_selected_item_name>,
        0
    },
    {
        { 0x000E0590, _cui_property_type_component_ptr, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_spinner_widget, c_input_event_component *, &c_spinner_widget::get_selected_event>,
        0
    },
    {
        { 0x000E0547, _cui_property_type_component_ptr, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_spinner_widget, c_cui_widget *, &c_spinner_widget::get_return_focus_to>,
        cui_set_scalar_property_by_value<c_spinner_widget, c_cui_widget *, &c_spinner_widget::set_return_focus_to>
    },
    {
        { 0x000E001A, _cui_property_type_long, 3, &g_input_mode_enum_table },
        0,
        cui_get_scalar_property_by_return_value<c_spinner_widget, c_spinner_widget::t_input_mode_enum, &c_spinner_widget::get_alternate_input_mode>,
        cui_set_scalar_property_by_value<c_spinner_widget, c_spinner_widget::t_input_mode_enum, &c_spinner_widget::set_alternate_input_mode>
    },
};

c_cui_object_property_table c_cui_class_property_table<c_spinner_widget>::g_instance(
    c_cui_class_property_table<c_cui_container_widget>::get_instance(),
    g_spinner_widget_properties,
    NUMBEROF(g_spinner_widget_properties));

/* ---------- public code */

c_spinner_widget::c_spinner_widget(void) :
    c_cui_container_widget(
        c_cui_class_component_description<c_spinner_widget>::get(),
        c_cui_class_property_table<c_spinner_widget>::get_instance()),
    m_item_count(0),
    m_initial_selected_item_index(NONE),
    m_previous_selected_item_index(NONE),
    m_selected_item_index(NONE),
    m_selected_item_widget(0),
    m_alternate_input_mode(_input_mode_default),
    m_last_tab_input_time(0),
    m_selected_event(0),
    m_event_flags(),
    m_return_focus_to(0),
    m_pending_focus_target(0)
{
}

c_spinner_widget::c_spinner_widget(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_cui_container_widget(description, property_table),
    m_item_count(0),
    m_initial_selected_item_index(NONE),
    m_previous_selected_item_index(NONE),
    m_selected_item_index(NONE),
    m_selected_item_widget(0),
    m_alternate_input_mode(_input_mode_default),
    m_last_tab_input_time(0),
    m_selected_event(0),
    m_event_flags(),
    m_return_focus_to(0),
    m_pending_focus_target(0)
{
}

c_spinner_widget::c_spinner_widget(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table,
    unsigned long flags) :
    c_cui_container_widget(description, property_table, flags),
    m_item_count(0),
    m_last_bound_element(0),
    m_initial_selected_item_index(NONE),
    m_previous_selected_item_index(NONE),
    m_selected_item_index(NONE),
    m_selected_item_widget(0),
    m_alternate_input_mode(_input_mode_default),
    m_last_tab_input_time(0),
    m_selected_event(0),
    m_event_flags(),
    m_return_focus_to(0),
    m_pending_focus_target(0)
{
}

c_spinner_widget::c_spinner_widget(c_spinner_widget const & other) :
    c_cui_container_widget(other),
    m_item_count(other.m_item_count),
    m_last_bound_element(other.m_last_bound_element),
    m_initial_selected_item_index(other.m_initial_selected_item_index),
    m_previous_selected_item_index(other.m_previous_selected_item_index),
    m_selected_item_index(other.m_selected_item_index),
    m_selected_item_widget(0),
    m_alternate_input_mode(other.m_alternate_input_mode),
    m_last_tab_input_time(other.m_last_tab_input_time),
    m_selected_event(0),
    m_event_flags(),
    m_return_focus_to(0),
    m_pending_focus_target(0)
{
}

c_spinner_widget::~c_spinner_widget(void)
{
    if (m_selected_event != 0)
    {
        ui_track_delete(m_selected_event);
    }
}

bool c_spinner_widget::is_tab_input(e_controller_index controller_index)
{
    bool pool = false;
    s_user_interface_shared_globals const * default_val = user_interface_shared_tag_globals_try_and_get();
    if (default_val != 0)
    {
        c_controller_interface * volume = controller_get(controller_index);
        unsigned long tab_timer = user_interface_milliseconds();
        unsigned long prev_time = volume->get_initial_run_tab_timer(static_cast<e_gamepad_stick>(0));
        unsigned long elapsed = tab_timer - prev_time;
        float kind = (*reinterpret_cast<long const *>(default_val->reserved_13C + (0x150 - 0x13C)) > 0)
            ? static_cast<float>(elapsed) / static_cast<float>(*reinterpret_cast<long const *>(default_val->reserved_13C + (0x150 - 0x13C)))
            : 0.0f;
        kind = real_pin_0_1(kind);
        float base = reinterpret_cast<c_function_definition const *>(default_val->reserved_13C)->evaluate_scalar(kind, 0.0f);
        if (static_cast<float>(tab_timer) > static_cast<float>(m_last_tab_input_time) + base)
        {
            pool = true;
        }
    }
    return pool;
}

bool c_spinner_widget::get_wrap(void) const
{
    return test_flag(k_spinner_widget_flag_wrap);
}

void c_spinner_widget::set_wrap(bool wrap)
{
    set_flag(k_spinner_widget_flag_wrap, wrap);
}

bool c_spinner_widget::get_selection_changed(void) const
{
    return test_flag(k_spinner_widget_flag_selection_changed);
}

long c_spinner_widget::get_item_count(void) const
{
    return m_item_count;
}

void c_spinner_widget::set_item_count(long item_count)
{
    m_item_count = item_count;
}

bool c_spinner_widget::has_preceding_items(void) const
{
    return m_selected_item_index > 0;
}

bool c_spinner_widget::has_following_items(void) const
{
    return m_selected_item_index < m_item_count - 1;
}

long c_spinner_widget::get_initial_selected_item_index(void) const
{
    return m_initial_selected_item_index;
}

void c_spinner_widget::set_initial_selected_item_index(long index)
{
    m_initial_selected_item_index = index;
}

long c_spinner_widget::get_selected_item_index(void) const
{
    return PIN(m_selected_item_index, 0, m_item_count - 1);
}

void c_spinner_widget::set_selected_item_index(long index)
{
    m_selected_item_index = PIN(index, 0, m_item_count - 1);
}

c_cui_string_id c_spinner_widget::get_selected_item_name(void) const
{
    return c_cui_string_id(m_selected_item_widget != 0 ? m_selected_item_widget->get_item_name() : NONE);
}

c_input_event_component * c_spinner_widget::get_selected_event(void) const
{
    return m_selected_event;
}

c_cui_widget * c_spinner_widget::get_return_focus_to(void) const
{
    return m_return_focus_to;
}

void c_spinner_widget::set_return_focus_to(c_cui_widget * widget)
{
    m_return_focus_to = widget;
}

void c_spinner_widget::set_alternate_input_mode(t_input_mode_enum mode)
{
    m_alternate_input_mode = mode;
}

/* ---------- private code */

void c_spinner_widget::set_selection_changed(bool changed)
{
    bool previous = test_flag(k_spinner_widget_flag_selection_changed);
    set_flag(k_spinner_widget_flag_selection_changed, changed);
    if (changed != previous && animation_enabled())
    {
        long start_anim;
        long status;
        status = changed ? k_spinner_widget_animation_selection_changed_on : k_spinner_widget_animation_selection_changed_off;
        start_anim = changed ? k_spinner_widget_animation_selection_changed_off : k_spinner_widget_animation_selection_changed_on;
        cui_component_stop_animation(this, status, true);
        cui_component_start_animation(this, start_anim, true, false, true);
    }
}

void c_spinner_widget::set_item_selected(bool selected)
{
    if (selected != get_item_selected())
    {
        if (animation_enabled())
        {
            if (selected)
            {
                cui_component_start_animation(this, k_spinner_widget_animation_select, true, false, true);
            }
            else
            {
                cui_component_stop_animation(this, k_spinner_widget_animation_select, true);
            }
        }
        set_flag(k_spinner_widget_flag_item_selected, selected);
    }
}

bool c_spinner_widget::get_item_selected(void) const
{
    return test_flag(k_spinner_widget_flag_item_selected);
}

bool c_spinner_widget::is_input_next(
    e_controller_index controller_index,
    e_event_type event_type,
    e_controller_component component,
    short input_value)
{
    bool result = false;
    switch (m_alternate_input_mode)
    {
    case _input_mode_default:
        result = event_type == static_cast<e_event_type>(4);
        break;
    case _input_mode_triggers:
        if ((event_type == static_cast<e_event_type>(15) && component == static_cast<e_controller_component>(26) && input_value > k_spinner_trigger_threshold)
            || (event_type == static_cast<e_event_type>(13) && component == static_cast<e_controller_component>(11)))
        {
            result = is_tab_input(controller_index);
            if (result)
            {
                m_last_tab_input_time = user_interface_milliseconds();
            }
        }
        break;
    }
    return result;
}

bool c_spinner_widget::is_input_prev(
    e_controller_index controller_index,
    e_event_type event_type,
    e_controller_component component,
    short input_value)
{
    bool result = false;
    switch (m_alternate_input_mode)
    {
    case _input_mode_default:
        result = event_type == static_cast<e_event_type>(2);
        break;
    case _input_mode_triggers:
        if ((event_type == static_cast<e_event_type>(15) && component == static_cast<e_controller_component>(26) && input_value < k_spinner_trigger_threshold)
            || (event_type == static_cast<e_event_type>(13) && component == static_cast<e_controller_component>(10)))
        {
            result = is_tab_input(controller_index);
            if (result)
            {
                m_last_tab_input_time = user_interface_milliseconds();
            }
        }
        break;
    }
    return result;
}

bool c_spinner_widget::do_initialize_mode(e_cui_component_mode mode)
{
    bool result = c_cui_container_widget::do_initialize_mode(mode);
    if (result)
    {
        switch (mode)
        {
        case _cui_component_mode_inactive:
            result = initialize_design_mode();
            break;
        }
    }
    return result;
}

bool c_spinner_widget::do_replicates_descendant(c_cui_component const * descendant) const
{
    return descendant->get_parent() == this
        && cui_dynamic_cast<c_spinner_item_widget const *>(descendant) != 0;
}

bool c_spinner_widget::do_is_focusable(void) const
{
    return true;
}

bool c_spinner_widget::do_handle_input_event(
    c_cui_update_context * update_context,
    c_cui_input_event * input_event)
{
    e_controller_index slot = input_event->get_controller_index();
    e_event_type owner = input_event->get_event_type();
    e_controller_component component = input_event->get_controller_component();
    short input_value = input_event->get_input_value();
    bool low = false;

    if (is_input_prev(slot, owner, component, input_value))
    {
        if (m_selected_item_index > 0)
        {
            if (m_previous_selected_item_index == NONE)
            {
                m_previous_selected_item_index = m_selected_item_index;
            }
            m_selected_item_index--;
            m_event_flags.set(_event_flag_prev, true);
            set_selection_changed(m_selected_item_index != m_previous_selected_item_index);
        }
        else if (m_selected_item_index == 0 && get_wrap())
        {
            if (m_previous_selected_item_index == NONE)
            {
                m_previous_selected_item_index = m_selected_item_index;
            }
            m_selected_item_index = m_item_count - 1;
            m_event_flags.set(_event_flag_prev, true);
            set_selection_changed(m_selected_item_index != m_previous_selected_item_index);
        }
        set_item_selected(false);
        low = true;
    }
    else if (is_input_next(slot, owner, component, input_value))
    {
        if (m_selected_item_index < m_item_count - 1)
        {
            if (m_previous_selected_item_index == NONE)
            {
                m_previous_selected_item_index = m_selected_item_index;
            }
            m_selected_item_index++;
            m_event_flags.set(_event_flag_next, true);
            set_selection_changed(m_selected_item_index != m_previous_selected_item_index);
        }
        else if (m_selected_item_index == m_item_count - 1 && get_wrap())
        {
            if (m_previous_selected_item_index == NONE)
            {
                m_previous_selected_item_index = m_selected_item_index;
            }
            m_selected_item_index = 0;
            m_event_flags.set(_event_flag_next, true);
            set_selection_changed(m_selected_item_index != m_previous_selected_item_index);
        }
        set_item_selected(false);
        low = true;
    }
    else if (owner == static_cast<e_event_type>(13))
    {
        e_controller_component stage = input_event->get_controller_component();
        if (stage == static_cast<e_controller_component>(0))
        {
            if (m_selected_item_widget != 0 && m_selected_item_widget->is_enabled())
            {
                if (c_input_event_component::create_or_update(&m_selected_event, input_event))
                {
                    m_previous_selected_item_index = m_selected_item_index;
                    m_selected_event->set_event_name(m_selected_item_widget->get_item_name());
                    m_event_flags.set(_event_flag_selected, true);
                    m_pending_focus_target = m_return_focus_to;
                    input_event->set_consumed(get_item_selected());
                    m_selected_event->set_consumed(!get_item_selected());
                }
                set_item_selected(true);
            }
            low = true;
        }
        else if (stage == static_cast<e_controller_component>(1))
        {
            m_selected_item_index = m_previous_selected_item_index;
            m_pending_focus_target = m_return_focus_to;
            low = true;
        }
    }

    if (!low)
    {
        low = c_cui_widget::do_handle_input_event(update_context, input_event);
    }

    return low;
}

void c_spinner_widget::do_initialize(c_cui_update_context * update_context)
{
    c_cui_widget::do_initialize(update_context);
    m_selected_item_index = PIN(m_initial_selected_item_index, 0, m_item_count);
    if (animation_enabled())
    {
        cui_component_finish_animation(this, k_spinner_widget_animation_selection_changed_on, true, false, true);
    }
}

void c_spinner_widget::do_pre_update(c_cui_update_context * update_context)
{
    c_cui_component::do_pre_update(update_context);
    if (m_selected_item_index == NONE && m_initial_selected_item_index >= 0)
    {
        m_selected_item_index = m_initial_selected_item_index;
    }
    else
    {
        m_selected_item_index = PIN(m_selected_item_index, 0, m_item_count);
    }
    m_selected_item_widget = static_cast<c_spinner_item_widget *>(get_first_child_of_type(k_spinner_item_widget_type_name));
    if (m_selected_item_widget != 0)
    {
        cui_component_set_bound_element(m_selected_item_widget, m_selected_item_index);
    }
}

void c_spinner_widget::do_update(c_cui_update_context * update_context)
{
    long bound_element = cui_component_get_bound_element(this);
    c_cui_widget::do_update(update_context);
    if (m_last_bound_element != bound_element)
    {
        m_selected_item_index = PIN(m_initial_selected_item_index, 0, m_item_count);
        m_last_bound_element = bound_element;
    }
    if (m_pending_focus_target != 0)
    {
        update_context->transfer_focus(m_pending_focus_target);
        m_pending_focus_target = 0;
    }
    if (!m_event_flags.test(_event_flag_selected) && m_selected_event != 0)
    {
        ui_track_delete(m_selected_event);
        m_selected_event = 0;
    }
    if (!is_focused())
    {
        set_item_selected(false);
    }
    if (animation_enabled())
    {
        if (m_event_flags.test(_event_flag_next))
        {
            cui_component_start_animation(this, k_spinner_widget_animation_next, false, true, true);
        }
        if (m_event_flags.test(_event_flag_prev))
        {
            cui_component_start_animation(this, k_spinner_widget_animation_prev, false, true, true);
        }
    }
    m_event_flags.clear();
    if (m_selected_item_widget != 0)
    {
        m_selected_item_widget->update(update_context);
    }
}

bool c_spinner_widget::initialize_design_mode(void)
{
    bool result;
    c_cui_component * target = get_first_child_of_type(k_spinner_item_widget_type_name);
    result = false;
    if (target != 0)
    {
        result = true;
    }
    else
    {
        target = c_spinner_item_widget::create();
        if (target != 0)
        {
            if (!add_child(target))
            {
                cui_component_description_destroy_component(target);
            }
            else
            {
                target->initialize_mode(_cui_component_mode_inactive);
                result = true;
            }
        }
    }
    return result;
}
