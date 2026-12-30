#ifndef __SCREEN_PIPE_COMPONENT_H__
#define __SCREEN_PIPE_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\cui_screen_pipe.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_screen_widget;
class c_cui_update_context;

class c_screen_pipe_component :
    public c_cui_object_component
{
public:
    c_screen_pipe_component(void);
    c_screen_pipe_component(c_screen_pipe_component const & other);

    static bool connect(c_screen_pipe_component * left_pipe_component, c_screen_pipe_component * right_pipe_component);
    static bool connect(c_screen_pipe_component * pipe_component, c_cui_screen_widget * screen);

    bool create_and_connect_pipe(void);
    bool is_open(void) const;
    bool get_close_screen_on_disconnect(void) const
    {
        return m_close_screen_on_disconnect;
    }

    c_cui_screen_pipe_endpoint * get_endpoint(void)
    {
        return &m_endpoint;
    }

    void set_close_screen_on_disconnect(bool close_screen_on_disconnect)
    {
        m_close_screen_on_disconnect = close_screen_on_disconnect;
    }

    c_cui_screen_pipe * get_pipe(void) const;
    void disconnect(void);

protected:
    c_screen_pipe_component(s_cui_component_description const * description, c_cui_object_property_table * property_table);
    virtual void do_update(c_cui_update_context * update_context);

private:
    virtual c_cui_screen_pipe * do_create_pipe(void) = 0;

    c_cui_screen_pipe_endpoint m_endpoint;
    bool m_was_connected;
    bool m_close_screen_on_disconnect;
};

class c_screen_pipe_client_component :
    public c_cui_object_component
{
public:
    c_screen_pipe_client_component(void);
    c_screen_pipe_client_component(c_screen_pipe_client_component const & other);

    c_screen_pipe_component * get_pipe_component(void) const;
    void set_pipe_component(c_screen_pipe_component * pipe_component);

protected:
    c_screen_pipe_client_component(s_cui_component_description const * description, c_cui_object_property_table * property_table);

    c_screen_pipe_component * m_pipe_component;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline bool cui_property_value_get(s_cui_property_value const * property_value, c_screen_pipe_component ** out_screen_pipe_component)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/screen_pipe_component.h", 88);
    assert_decomp(property_value->type == _cui_property_type_component_ptr, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/screen_pipe_component.h", 89);
    assert_decomp(out_screen_pipe_component, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/screen_pipe_component.h", 90);
    *out_screen_pipe_component = cui_dynamic_cast<c_screen_pipe_component *>(property_value->component_ptr_value);
    return true;
}

inline void cui_property_value_set(s_cui_property_value * property_value, c_screen_pipe_component * screen_pipe_component)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/screen_pipe_component.h", 100);
    property_value->type = _cui_property_type_component_ptr;
    property_value->component_ptr_value = screen_pipe_component;
}

inline bool c_screen_pipe_component::is_open(void) const
{
    return m_endpoint.is_open();
}

inline c_screen_pipe_component::c_screen_pipe_component(c_screen_pipe_component const & other) :
    c_cui_object_component(other),
    m_endpoint(other.m_endpoint),
    m_was_connected(other.m_was_connected),
    m_close_screen_on_disconnect(other.m_close_screen_on_disconnect)
{
}

inline c_cui_screen_pipe * c_screen_pipe_component::get_pipe(void) const
{
    return m_endpoint.get_pipe();
}

inline c_screen_pipe_client_component::c_screen_pipe_client_component(c_screen_pipe_client_component const & other) :
    c_cui_object_component(other),
    m_pipe_component(other.m_pipe_component)
{
}

inline c_screen_pipe_component * c_screen_pipe_client_component::get_pipe_component(void) const
{
    return m_pipe_component;
}

#endif // __SCREEN_PIPE_COMPONENT_H__

