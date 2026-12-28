#pragma once
#ifndef __CAMPAIGN_SKULL_LIST_DATA_COMPONENT_H__
#define __CAMPAIGN_SKULL_LIST_DATA_COMPONENT_H__

/* ---------- headers */

#ifndef __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#endif
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\game\game_options.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_object_component.h"

/* ---------- constants */

enum
{
    k_primary_skull_count = 9,
    k_secondary_skull_count = 5,
    k_custom_skull_count = 3,
};

/* ---------- definitions */

class c_cui_update_context;

class c_campaign_skull_list_data_component :
    public c_cui_object_component
{
public:
    struct s_skull
    {
        c_enum<e_game_skulls, char, -1, k_game_skulls_count> type;
        bool locked;
        bool active;
    };

    c_campaign_skull_list_data_component(void);

    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_controller_index(void) const;
    void set_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index);

    long get_primary_skull_count(void) const;
    c_enum<e_game_skulls, char, -1, k_game_skulls_count> get_primary_skull_type(long index) const;
    bool get_primary_skull_locked(long index) const;
    bool get_primary_skull_active(long index) const;

    long get_secondary_skull_count(void) const;
    c_enum<e_game_skulls, char, -1, k_game_skulls_count> get_secondary_skull_type(long index) const;
    bool get_secondary_skull_locked(long index) const;
    bool get_secondary_skull_active(long index) const;

    long get_custom_skull_count(void) const;
    c_enum<e_game_skulls, char, -1, k_game_skulls_count> get_custom_skull_type(long index) const;
    bool get_custom_skull_locked(long index) const;
    bool get_custom_skull_active(long index) const;

protected:
    virtual void do_update(c_cui_update_context * context);

private:
    c_static_sized_dynamic_array<s_skull, k_primary_skull_count> m_primary_skulls;
    c_static_sized_dynamic_array<s_skull, k_secondary_skull_count> m_secondary_skulls;
    c_static_sized_dynamic_array<s_skull, k_custom_skull_count> m_custom_skulls;
    e_controller_index m_controller_index;
    long m_selected_skull_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CAMPAIGN_SKULL_LIST_DATA_COMPONENT_H__

