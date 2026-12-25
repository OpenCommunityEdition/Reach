#pragma once
#ifndef __FUNCTION_DEFINITIONS_H__
#define __FUNCTION_DEFINITIONS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_function_definition
{
public:
    float evaluate_scalar(float input, float range) const;

private:
    unsigned char m_data[20];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FUNCTION_DEFINITIONS_H__

