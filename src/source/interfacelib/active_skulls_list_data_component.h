#pragma once
#ifndef __ACTIVE_SKULLS_LIST_DATA_COMPONENT_H__
#define __ACTIVE_SKULLS_LIST_DATA_COMPONENT_H__

/* ---------- headers */

#ifndef __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#endif
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\game\game_options.h"
#include "omaha\interface\cui\cui_object_component.h"


/* ---------- constants */

/* ---------- definitions */

class c_cui_update_context;

class c_active_skulls_list_data_component :
    public c_cui_object_component
{
public:
    c_active_skulls_list_data_component(void);
    c_active_skulls_list_data_component(c_active_skulls_list_data_component const & other);

    long get_active_skulls_count(void) const;
    long get_active_skulls_index(long index) const;

protected:
    virtual void do_update(c_cui_update_context * context);

private:
    c_static_sized_dynamic_array<long, k_game_skulls_count> m_active_skulls;
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ACTIVE_SKULLS_LIST_DATA_COMPONENT_H__

