#pragma once
#ifndef __MEGALOGAMENGINE_MAP_PERMISSIONS_H__
#define __MEGALOGAMENGINE_MAP_PERMISSIONS_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_stack.h"

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;
enum e_map_id;

class c_megalogamengine_map_permissions
{
public:
    void initialize(void);
    bool is_valid(void) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    bool is_default_map_allowed(e_map_id map_id) const;

private:
    bool map_in_exception_list(e_map_id map_id) const;

    c_static_stack<short, 32> m_exceptions;
    bool m_default_permission; // 0x44
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_MAP_PERMISSIONS_H__

