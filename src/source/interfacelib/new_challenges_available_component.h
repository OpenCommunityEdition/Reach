#pragma once
#ifndef __NEW_CHALLENGES_AVAILABLE_COMPONENT_H__
#define __NEW_CHALLENGES_AVAILABLE_COMPONENT_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_update_context;

class c_new_challenges_available_component :
    public c_cui_object_component
{
public:
    c_new_challenges_available_component(void);
    c_new_challenges_available_component(c_new_challenges_available_component const & other);

    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_driving_controller_index(void) const
    {
        return m_driving_controller_index;
    }
    void set_driving_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index)
    {
        m_driving_controller_index = controller_index;
    }
    bool get_are_new_challenges_available(void) const
    {
        return m_are_new_challenges_available;
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    bool m_are_new_challenges_available;
    e_controller_index m_driving_controller_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __NEW_CHALLENGES_AVAILABLE_COMPONENT_H__

