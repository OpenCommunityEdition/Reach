#pragma once
#ifndef __GAME_VARIANT_COMPONENT_H__
#define __GAME_VARIANT_COMPONENT_H__

/* ---------- headers */

#include "omaha\game\game_variant.h"
#include "omaha\game\players.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\saved_games\content\content.h"

/* ---------- constants */

/* ---------- definitions */

struct s_owned_content_item
{
    s_owned_content_item(void);
    s_owned_content_item(e_controller_index controller_index, s_content_item_platform_handle const & handle);

    s_player_identifier owner; // 0x00
    s_content_item_platform_handle platform_handle; // 0x08
}; // 0x13C

class c_game_variant_component :
    public c_cui_object_component
{
public:
    c_game_variant_component(void);
    c_game_variant_component(c_game_variant_component const & other);

    c_game_variant const * get_variant(void) const;
    c_game_variant * get_variant(void);
    void set_variant(c_game_variant const * variant);
    s_owned_content_item const & get_owned_content_item(void) const;
    void set_owned_content_item(s_owned_content_item const & item);

private:
    c_game_variant m_game_variant; // 0x38
    s_owned_content_item m_owned_content_item; // 0xF83C
}; // 0xF978

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\cui_property_editor.h"

inline c_game_variant * c_game_variant_component::get_variant(void)
{
    return &m_game_variant;
}

inline void c_game_variant_component::set_variant(c_game_variant const * variant)
{
    assert_decomp(variant, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/game_variant_component.h", 31);
    m_game_variant.copy_from_unsafe(variant);
}

inline void c_game_variant_component::set_owned_content_item(s_owned_content_item const & item)
{
    m_owned_content_item = item;
}

inline s_owned_content_item const & c_game_variant_component::get_owned_content_item(void) const
{
    return m_owned_content_item;
}

inline bool cui_property_value_get(s_cui_property_value const * property_value, c_game_variant_component ** out_game_variant_component)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/game_variant_component.h", 47);
    assert_decomp(property_value->type == _cui_property_type_component_ptr, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/game_variant_component.h", 48);
    assert_decomp(out_game_variant_component, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/game_variant_component.h", 49);
    *out_game_variant_component = cui_dynamic_cast<c_game_variant_component *>(property_value->component_ptr_value);
    return true;
}

inline void cui_property_value_set(s_cui_property_value * property_value, c_game_variant_component * value)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/game_variant_component.h", 59);
    property_value->type = _cui_property_type_component_ptr;
    property_value->component_ptr_value = value;
}

#endif // __GAME_VARIANT_COMPONENT_H__

