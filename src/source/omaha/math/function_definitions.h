#pragma once
#ifndef __FUNCTION_DEFINITIONS_H__
#define __FUNCTION_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

class c_function_definition
{
public:
    float evaluate_scalar(float input, float range) const;

private:
    s_tag_data m_data;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FUNCTION_DEFINITIONS_H__

