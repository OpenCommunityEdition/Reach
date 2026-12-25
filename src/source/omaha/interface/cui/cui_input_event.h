#ifndef __CUI_INPUT_EVENT_H__
#define __CUI_INPUT_EVENT_H__
#pragma once

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\user_interface_messages.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_input_event
{
public:
    enum e_flags
    {
        k_flag_count = 1
    };

    c_cui_input_event(e_event_type event_type, e_controller_index controller_index, e_controller_component component, short value) :
        m_flags()
    {
        m_event_type = event_type;
        m_controller_index = controller_index;
        m_component = component;
        m_value = value;
    }

private:
    e_event_type m_event_type;
    e_controller_index m_controller_index;
    e_controller_component m_component;
    short m_value;
    short m_reserved;
    c_flags<e_flags, unsigned char, k_flag_count> m_flags;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_INPUT_EVENT_H__
