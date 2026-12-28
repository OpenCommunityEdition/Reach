#pragma once
#ifndef __FILE_SHARE_SUMMARY_COMPONENT_H__
#define __FILE_SHARE_SUMMARY_COMPONENT_H__

/* ---------- headers */

#include "interfacelib\file_manager_summary_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_file_share_summary_component :
    public c_file_manager_summary_component
{
public:
    enum e_file_share_requirements
    {
        _file_share_requirements_none = 0,
        k_file_share_requirements_count = 4,
    };

    c_file_share_summary_component(void);
    c_file_share_summary_component(c_file_share_summary_component const & other);
    virtual ~c_file_share_summary_component(void);

    bool file_share_is_owned_by_current_user(void) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FILE_SHARE_SUMMARY_COMPONENT_H__

