#ifndef __BINARY_SWITCH_COMPONENT_H__
#define __BINARY_SWITCH_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\cui_property_editor.h"

/* ---------- constants */

/* ---------- definitions */

class c_binary_switch_component :
    public c_cui_object_component
{
public:
    c_binary_switch_component(void);
    c_binary_switch_component(c_binary_switch_component const & other);

    bool get_initial_value(void) const;
    void set_initial_value(bool initial_value);
    bool get_value(void) const;
    void toggle_value(void);

protected:
    virtual void do_initialize(c_cui_update_context * update_context);

private:
    bool m_initial_value_set;
    bool m_initial_value;
    bool m_value;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline void c_binary_switch_component::toggle_value(void)
{
    m_value = !m_value;
}

inline bool cui_property_value_get(
    s_cui_property_value const * property_value,
    c_binary_switch_component ** out_binary_switch)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/binary_switch_component.h", 55);
    assert_decomp(property_value->type == _cui_property_type_component_ptr, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/binary_switch_component.h", 56);
    assert_decomp(out_binary_switch, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/binary_switch_component.h", 57);
    *out_binary_switch = cui_dynamic_cast<c_binary_switch_component *>(property_value->component_ptr_value);
    return true;
}

inline void cui_property_value_set(
    s_cui_property_value * property_value,
    c_binary_switch_component * binary_switch)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/binary_switch_component.h", 67);
    property_value->type = _cui_property_type_component_ptr;
    property_value->component_ptr_value = binary_switch;
}

#endif // __BINARY_SWITCH_COMPONENT_H__


