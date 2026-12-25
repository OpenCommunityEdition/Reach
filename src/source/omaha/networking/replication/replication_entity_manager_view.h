#ifndef __REPLICATION_ENTITY_MANAGER_VIEW_H__
#define __REPLICATION_ENTITY_MANAGER_VIEW_H__
#pragma once

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_replication_entity_manager_view
{
public:
    void reset(void);
    void create_entity(long entity_index);
    void set_entity_dirty(long entity_index, c_flags<long, unsigned __int64, 64, s_default_enum_string_resolver> update_mask);
    void mark_entity_for_deletion(long entity_index);
    void delete_entity_immediate(long entity_index);
    void validate(void) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __REPLICATION_ENTITY_MANAGER_VIEW_H__
