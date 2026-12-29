#pragma once
#ifndef __TRANSFER_FOCUS_COMPONENT_H__
#define __TRANSFER_FOCUS_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_widget;

class c_transfer_focus_component :
    public c_event_handler_component
{
public:
    static c_cui_component * create(void);
    static c_cui_component * clone(c_cui_component const * other);
    static void destroy(c_cui_component * component);

    c_transfer_focus_component(void);

    c_cui_widget * get_focus_to(void) const
    {
        return m_focus_to;
    }

    void set_focus_to(c_cui_widget * focus_to)
    {
        m_focus_to = focus_to;
    }

protected:
    c_transfer_focus_component(c_transfer_focus_component const & other);

    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    c_cui_widget * m_focus_to; // 0x54
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __TRANSFER_FOCUS_COMPONENT_H__
