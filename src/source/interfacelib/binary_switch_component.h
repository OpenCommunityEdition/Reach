#pragma once
#ifndef __BINARY_SWITCH_COMPONENT_H__
#define __BINARY_SWITCH_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_object_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_binary_switch_component :
    public c_cui_object_component
{
public:
    c_binary_switch_component(void);
    c_binary_switch_component(c_binary_switch_component const & other);

    bool get_initial_value(void) const;
    void set_initial_value(bool initial_value);
    bool get_value(void) const;

protected:
    virtual void do_initialize(c_cui_update_context * update_context);

private:
    bool m_initial_value_set;
    bool m_initial_value;
    bool m_value;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __BINARY_SWITCH_COMPONENT_H__
