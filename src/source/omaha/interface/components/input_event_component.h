#ifndef __INPUT_EVENT_COMPONENT_H__
#define __INPUT_EVENT_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "omaha\interface\components\event_component.h"
#include "omaha\interface\cui\cui_input_event.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/input_event_component.h"

/* ---------- constants */

/* ---------- definitions */

typedef c_enum<e_controller_index, short, -1, 255, s_default_enum_string_resolver> t_input_event_controller_index;
typedef c_enum<e_event_type, char, 0, 17, s_default_enum_string_resolver> t_event_type_enum;
typedef c_enum<e_controller_index, short, -1, 255, s_default_enum_string_resolver> t_controller_index_enum;
typedef c_enum<e_controller_component, char, 0, 30, s_default_enum_string_resolver> t_controller_component_enum;

class c_input_event_component : public c_event_component
{
public:
    static c_cui_component * create(void);
    static c_cui_component * clone(c_cui_component const * source);
    static void destroy(c_cui_component * component);
    static bool create_or_update(c_input_event_component ** component, c_cui_input_event const * input_event);

    c_input_event_component(void);
    c_input_event_component(c_cui_input_event const & input_event);
    c_input_event_component(c_input_event_component const & other);
    virtual ~c_input_event_component(void);

    t_event_type_enum get_event_type(void) const;
    void set_event_type(t_event_type_enum event_type);
    t_input_event_controller_index get_controller_index(void) const;
    void set_controller_index(t_controller_index_enum controller_index);
    t_controller_component_enum get_controller_component(void) const;
    short get_input_value(void) const;
    void set_controller_component(t_controller_component_enum controller_component);
    c_cui_input_event * get_input_event(void);
    c_cui_input_event const * get_input_event(void) const { return &m_input_event; }
    void set_input_event(c_cui_input_event const * input_event);
    bool is_consumed(void) const;
    void set_consumed(bool consumed);

protected:
    c_cui_input_event m_input_event; // +0x3C
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

extern bool cui_property_value_get(s_cui_property_value const * property_value, c_input_event_component ** out_value);

inline c_cui_input_event * c_input_event_component::get_input_event(void)
{
    return &m_input_event;
}

inline void cui_property_value_set(s_cui_property_value * property_value, c_input_event_component * value)
{
    assert_tag_debug_untracked_jul_11_2011(77, property_value);
    property_value->type = _cui_property_type_component_ptr;
    property_value->component_ptr_value = value;
}

inline void c_input_event_component::set_controller_index(t_controller_index_enum controller_index)
{
    m_input_event.set_controller_index(controller_index);
}

inline t_input_event_controller_index c_input_event_component::get_controller_index(void) const
{
    return m_input_event.get_controller_index();
}

inline short c_input_event_component::get_input_value(void) const
{
    return m_input_event.get_input_value();
}

inline bool cui_property_value_get(s_cui_property_value const * property_value, c_input_event_component ** out_input_event_component)
{
    assert_tag_debug_untracked_jul_11_2011(65, property_value);
    assert_tag_debug_untracked_jul_11_2011(66, property_value->type == _cui_property_type_component_ptr);
    assert_tag_debug_untracked_jul_11_2011(67, out_input_event_component);
    *out_input_event_component = cui_dynamic_cast<c_input_event_component *>(property_value->component_ptr_value);
    return true;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __INPUT_EVENT_COMPONENT_H__


