#pragma once
#ifndef __TRIGGER_EVENT_COMPONENT_H__
#define __TRIGGER_EVENT_COMPONENT_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"

/* ---------- constants */

/* ---------- definitions */

class c_trigger_event_component :
    public c_cui_object_component
{
public:
    typedef c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver> t_controller_index_enum;

    c_trigger_event_component(void);
    c_trigger_event_component(c_trigger_event_component const & other);

    t_controller_index_enum get_controller_index(void) const;
    void set_controller_index(t_controller_index_enum controller_index);
    bool get_trigger_value(void) const;
    void set_trigger_value(bool trigger_value);
    bool is_enabled(void) const;
    void set_enabled(bool enabled);
    bool get_trigger_on_true_only(void) const;
    void set_trigger_on_true_only(bool trigger_on_true_only);
    bool get_trigger_on_initialize(void) const;
    void set_trigger_on_initialize(bool trigger_on_initialize);
    c_cui_string_id get_event_name(void) const;
    void set_event_name(c_cui_string_id event_name);
    c_input_event_component * get_input_event_component(void) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_initialize(c_cui_update_context * update_context);

private:
    e_controller_index m_controller_index;           // +0x38
    bool m_trigger_value;                            // +0x3C
    bool m_enabled;                                  // +0x3D
    bool m_trigger_on_true_only;                     // +0x3E
    bool m_trigger_on_initialize;                    // +0x3F
    long m_event_name;                               // +0x40
    bool m_pending_trigger;                          // +0x44
    c_input_event_component m_input_event_component; // +0x48
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __TRIGGER_EVENT_COMPONENT_H__
