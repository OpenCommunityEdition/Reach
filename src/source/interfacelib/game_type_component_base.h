#pragma once
#ifndef __GAME_TYPE_COMPONENT_BASE_H__
#define __GAME_TYPE_COMPONENT_BASE_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_game_type_component_base : public c_cui_object_component
{
public:
    long get_current_game_type_index(void) const;
    void set_current_game_type_index(long index);
    wchar_t const * get_current_game_type_name(void) const;
    long get_item_count(void) const;
    wchar_t const * get_item_name(long index) const;

protected:
    c_game_type_component_base(s_cui_component_description const * description, c_cui_object_property_table * property_table);

private:
    static int const k_game_type_length_max = 80;
    static int const k_maximum_game_types = 64;

    void update_data(void);

    c_static_sized_dynamic_array<c_static_wchar_string<k_game_type_length_max>, k_maximum_game_types> m_game_types; // 0x38
    long m_current_game_type_index; // 0x283C
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline c_game_type_component_base::c_game_type_component_base(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_cui_object_component(description, property_table),
    m_game_types(),
    m_current_game_type_index(-1)
{
    update_data();
}

inline long c_game_type_component_base::get_current_game_type_index(void) const
{
    return m_current_game_type_index;
}

inline long c_game_type_component_base::get_item_count(void) const
{
    return m_game_types.count();
}

inline wchar_t const * c_game_type_component_base::get_item_name(long index) const
{
    return m_game_types[index];
}

#endif // __GAME_TYPE_COMPONENT_BASE_H__

