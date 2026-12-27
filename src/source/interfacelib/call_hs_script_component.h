#pragma once
#ifndef __CALL_HS_SCRIPT_COMPONENT_H__
#define __CALL_HS_SCRIPT_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\user_interface_hs.h"

/* ---------- constants */

/* ---------- definitions */

class c_call_hs_script_component :
    public c_cui_object_component
{
public:
    c_call_hs_script_component(void);
    c_call_hs_script_component(c_call_hs_script_component const & other);

    bool get_restart_script(void) const;
    void set_restart_script(bool restart_script);
    bool get_fire_and_forget(void) const;
    void set_fire_and_forget(bool fire_and_forget);
    c_cui_string_id get_script_name(void) const;
    void set_script_name(c_cui_string_id script_name);

protected:
    virtual void do_initialize(c_cui_update_context * update_context);

private:
    void start(void);

    bool m_restart_script;
    bool m_fire_and_forget;
    long m_script_name;
    c_hs_thread_handle m_thread_handle;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CALL_HS_SCRIPT_COMPONENT_H__

