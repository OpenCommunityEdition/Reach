#pragma once
#ifndef __MAP_VARIANT_COMPONENT_H__
#define __MAP_VARIANT_COMPONENT_H__

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "interfacelib\game_variant_component.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\scenario\scenario_map_variant.h"

/* ---------- constants */

/* ---------- definitions */

class c_map_variant_component :
    public c_cui_object_component
{
public:
    c_map_variant_component(void);
    c_map_variant_component(c_map_variant_component const & other);

    c_map_variant * get_variant(void);
    void set_variant(c_map_variant const * variant);
    s_owned_content_item const & get_owned_content_item(void) const;
    void set_owned_content_item(s_owned_content_item const & item);

private:
    c_map_variant m_map_variant; // 0x38
    s_owned_content_item m_owned_content_item; // 0xD9E4
}; // 0xDB20

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline c_map_variant * c_map_variant_component::get_variant(void)
{
    return &m_map_variant;
}

inline void c_map_variant_component::set_variant(c_map_variant const * variant)
{
    assert_decomp(variant, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/map_variant_component.h", 31);
    m_map_variant.rebuild_from(variant);
}

inline s_owned_content_item const & c_map_variant_component::get_owned_content_item(void) const
{
    return m_owned_content_item;
}

inline void c_map_variant_component::set_owned_content_item(s_owned_content_item const & item)
{
    m_owned_content_item = item;
}

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\cui_property_editor.h"

inline bool cui_property_value_get(s_cui_property_value const * property_value, c_map_variant_component ** out_map_variant_component)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/map_variant_component.h", 47);
    assert_decomp(property_value->type == _cui_property_type_component_ptr, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/map_variant_component.h", 48);
    assert_decomp(out_map_variant_component, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/map_variant_component.h", 49);
    *out_map_variant_component = cui_dynamic_cast<c_map_variant_component *>(property_value->component_ptr_value);
    return true;
}

inline void cui_property_value_set(s_cui_property_value * property_value, c_map_variant_component * value)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/map_variant_component.h", 59);
    property_value->type = _cui_property_type_component_ptr;
    property_value->component_ptr_value = value;
}

#endif // __MAP_VARIANT_COMPONENT_H__


