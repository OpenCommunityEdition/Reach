#pragma once
#ifndef __MAP_INSERTION_POINT_DATA_COMPONENT_H__
#define __MAP_INSERTION_POINT_DATA_COMPONENT_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\cui_vector.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

typedef c_enum<e_controller_index, short, -1, 255, s_default_enum_string_resolver> t_map_insertion_controller_index;

class c_map_insertion_point_data_component :
    public c_cui_object_component
{
public:
    struct s_item
    {
        s_item(wchar_t const * name, wchar_t const * description, short insertion_point_index, bool locked);

        c_static_wchar_string<32> m_name;
        c_static_wchar_string<128> m_description;
        short m_insertion_point_index;
        bool m_locked;
    };

    c_map_insertion_point_data_component(void);
    c_map_insertion_point_data_component(c_map_insertion_point_data_component const & other);

    t_map_insertion_controller_index get_controller_index(void) const;
    void set_controller_index(t_map_insertion_controller_index controller_index);
    long get_map_id(void) const;
    void set_map_id(long map_id);
    long get_item_count(void) const;
    bool get_item_locked(long index) const;
    long get_item_insertion_point_index(long index) const;
    wchar_t const * get_item_name(long index) const;
    wchar_t const * get_item_description(long index) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    c_cui_static_vector<s_item, 12> m_items; // 0x38
    e_controller_index m_controller_index; // 0xF6C
    long m_map_id; // 0xF70
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MAP_INSERTION_POINT_DATA_COMPONENT_H__

