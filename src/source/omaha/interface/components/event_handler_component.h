#pragma once
#ifndef __EVENT_HANDLER_COMPONENT_H__
#define __EVENT_HANDLER_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\cui\properties\cui_tag_reference_property.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

class c_event_handler_component : public c_cui_object_component
{
public:
    c_event_handler_component(void);

    bool is_enabled(void) const
    {
        return m_enabled;
    }

    void set_enabled(bool enabled)
    {
        m_enabled = enabled;
    }

    bool get_suppress_default_sound(void) const
    {
        return m_suppress_default_sound;
    }

    void set_suppress_default_sound(bool suppress_default_sound)
    {
        m_suppress_default_sound = suppress_default_sound;
    }

    c_event_component * get_event(void) const
    {
        return m_event;
    }

    void set_event(c_event_component * event)
    {
        m_event = event;
    }

    c_cui_string_id get_test_event_name(void) const
    {
        return c_cui_string_id(m_test_event_name);
    }

    void set_test_event_name(c_cui_string_id test_event_name)
    {
        m_test_event_name = test_event_name;
    }

    void get_sound_reference(s_tag_reference * out_sound_reference) const;
    bool set_sound_reference(s_tag_reference const * sound_reference);

protected:
    c_event_handler_component(s_cui_component_description const * description, c_cui_object_property_table * property_table);
    c_event_handler_component(c_event_handler_component const & other);

    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event) = 0;

    bool event_valid(void) const;
    bool test_event(void) const;

private:
    bool m_suppress_default_sound;
    bool m_enabled;
    c_event_component * m_event;
    long m_test_event_name;
    s_tag_reference m_sound_reference;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline bool c_event_handler_component::event_valid(void) const
{
    return m_event != NULL
        && m_event->get_event_name() != k_string_id_invalid
        && m_event->get_event_name() != _string_id_empty_string;
}

inline bool c_event_handler_component::test_event(void) const
{
    return m_event != NULL
        && (m_event->get_event_name() == m_test_event_name
            || m_test_event_name == k_string_id_invalid
            || m_test_event_name == _string_id_empty_string);
}

#endif // __EVENT_HANDLER_COMPONENT_H__


