#ifndef __SCREEN_PIPE_COMPONENT_H__
#define __SCREEN_PIPE_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\cui_screen_pipe.h"

/* ---------- constants */

/* ---------- definitions */

class c_screen_pipe_component :
    public c_cui_object_component
{
public:
    c_cui_screen_pipe_endpoint * get_endpoint(void)
    {
        return &m_endpoint;
    }

    void set_close_screen_on_disconnect(bool close_screen_on_disconnect)
    {
        m_close_screen_on_disconnect = close_screen_on_disconnect;
    }

private:
    c_cui_screen_pipe_endpoint m_endpoint;
    bool m_was_connected;
    bool m_close_screen_on_disconnect;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SCREEN_PIPE_COMPONENT_H__

