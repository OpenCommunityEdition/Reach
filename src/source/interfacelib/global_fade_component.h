#pragma once
#ifndef __GLOBAL_FADE_COMPONENT_H__
#define __GLOBAL_FADE_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_object_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_global_fade_component :
    public c_cui_object_component
{
public:
    c_global_fade_component(void);
    virtual ~c_global_fade_component(void);

    bool get_fading(void) const;
    void set_fading(bool fading);

private:
    bool m_fading;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GLOBAL_FADE_COMPONENT_H__

