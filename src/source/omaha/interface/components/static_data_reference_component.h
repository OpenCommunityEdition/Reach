#ifndef __STATIC_DATA_REFERENCE_COMPONENT_H__
#define __STATIC_DATA_REFERENCE_COMPONENT_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "omaha\interface\components\static_data_local_component.h"

class c_static_data_reference_component : public c_static_data_base_component
{
public:
    s_tag_reference const * get_static_data_reference() const;

private:
    s_tag_reference m_reference;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __STATIC_DATA_REFERENCE_COMPONENT_H__

