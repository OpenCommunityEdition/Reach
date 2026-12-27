#pragma once
#ifndef __BUILD_VERSION_DATA_COMPONENT_H__
#define __BUILD_VERSION_DATA_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_build_version_data_component :
    public c_cui_object_component
{
public:
    c_build_version_data_component(void);
    c_build_version_data_component(c_build_version_data_component const & other);

    wchar_t const * get_string(void) const;
    bool is_tracked(void) const;
    bool is_untracked(void) const;

private:
    c_static_wchar_string<256> m_build_string;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __BUILD_VERSION_DATA_COMPONENT_H__

