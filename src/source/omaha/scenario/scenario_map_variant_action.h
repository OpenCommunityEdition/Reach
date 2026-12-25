#pragma once
#ifndef __SCENARIO_MAP_VARIANT_ACTION_H__
#define __SCENARIO_MAP_VARIANT_ACTION_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_sandbox_action_type
{
    k_sandbox_action_type_count = 12
};

/* ---------- definitions */

class c_bitstream;

class c_sandbox_action
{
public:
    void apply_to_world(void) const;
    long extract_object_index(void) const;
    void replace_object_index(long object_index);
    void encode(c_bitstream * bitstream) const;
    void decode(c_bitstream * bitstream);

private:
    unsigned char m_data[60];
    c_enum<e_sandbox_action_type, unsigned short, 0, k_sandbox_action_type_count> m_type;
    unsigned char m_pad_3E[2];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SCENARIO_MAP_VARIANT_ACTION_H__
