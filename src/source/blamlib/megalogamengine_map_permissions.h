#pragma once
#ifndef __MEGALOGAMENGINE_MAP_PERMISSIONS_H__
#define __MEGALOGAMENGINE_MAP_PERMISSIONS_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_stack.h"

/* ---------- constants */

enum
{
    k_maximum_megalogamengine_map_permission_exceptions = 32,
};

/* ---------- definitions */

class c_bitstream;
enum e_map_id;

class c_megalogamengine_map_permissions
{
public:
    void initialize(void);
    bool is_valid(void) const;
    void encode(c_bitstream * bitstream) const;
    void decode(c_bitstream * bitstream);
    bool is_default_map_allowed(e_map_id map_id) const;

private:
    bool map_in_exception_list(e_map_id map_id) const;

    c_static_stack<short, k_maximum_megalogamengine_map_permission_exceptions> m_exceptions;
    bool m_default_permission;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_MAP_PERMISSIONS_H__
