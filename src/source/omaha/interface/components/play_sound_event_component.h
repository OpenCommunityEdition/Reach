#pragma once
#ifndef __PLAY_SOUND_EVENT_COMPONENT_H__
#define __PLAY_SOUND_EVENT_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_update_context;
class c_event_component;

class c_play_sound_event_component :
    public c_cui_object_component
{
public:
    c_play_sound_event_component(void);
    c_play_sound_event_component(c_play_sound_event_component const & other);

    bool is_enabled(void) const
    {
        return m_enabled;
    }
    void set_enabled(bool enabled)
    {
        m_enabled = enabled;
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
        return m_test_event_name;
    }
    void set_test_event_name(c_cui_string_id test_event_name)
    {
        m_test_event_name = test_event_name;
    }
    void get_sound_reference(s_tag_reference * out_sound_reference) const;
    bool set_sound_reference(s_tag_reference const * sound_reference);
    bool get_stop_previous_sound(void) const
    {
        return m_stop_previous_sound;
    }
    void set_stop_previous_sound(bool stop_previous_sound)
    {
        m_stop_previous_sound = stop_previous_sound;
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);
    bool is_event_valid(void) const;
    bool should_handle_event(void) const;

private:
    bool m_enabled;
    c_event_component * m_event;
    long m_test_event_name;
    long m_previous_sound_tracker_index;
    bool m_stop_previous_sound;
    s_tag_reference m_sound_reference;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PLAY_SOUND_EVENT_COMPONENT_H__

