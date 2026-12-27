#pragma once
#ifndef __DISCARD_SCREENSHOT_COMPONENT_H__
#define __DISCARD_SCREENSHOT_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_film_screenshot_storage_component;

class c_discard_screenshot_component : public c_event_handler_component
{
public:
    c_discard_screenshot_component(void);
    c_discard_screenshot_component(c_discard_screenshot_component const & other);

    c_film_screenshot_storage_component * get_screenshot_storage(void) const
    {
        return m_screenshot_storage;
    }

    void set_screenshot_storage(c_film_screenshot_storage_component * screenshot_storage)
    {
        m_screenshot_storage = screenshot_storage;
    }

protected:
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    c_film_screenshot_storage_component * m_screenshot_storage;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DISCARD_SCREENSHOT_COMPONENT_H__

