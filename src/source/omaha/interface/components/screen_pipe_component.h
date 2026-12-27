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
    c_screen_pipe_component(void);
    c_screen_pipe_component(c_screen_pipe_component const & other);
    virtual ~c_screen_pipe_component(void);

    c_cui_screen_pipe_endpoint * get_endpoint(void)
    {
        return &m_endpoint;
    }

    void set_close_screen_on_disconnect(bool close_screen_on_disconnect)
    {
        m_close_screen_on_disconnect = close_screen_on_disconnect;
    }

protected:
    c_screen_pipe_component(s_cui_component_description const * description, c_cui_object_property_table * property_table);
    virtual void do_update(c_cui_update_context * update_context);

private:
    virtual c_cui_screen_pipe * do_create_pipe(void) = 0;

    c_cui_screen_pipe_endpoint m_endpoint;
    bool m_was_connected;
    bool m_close_screen_on_disconnect;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SCREEN_PIPE_COMPONENT_H__

