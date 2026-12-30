#ifndef __CUI_PLAYER_CONFIGURATION_PTR_PROPERTY_H__
#define __CUI_PLAYER_CONFIGURATION_PTR_PROPERTY_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"

#include "omaha\interface\cui\cui_property_editor.h"

/* ---------- constants */

/* ---------- definitions */

struct s_player_configuration;

/* ---------- prototypes */

extern void cui_property_value_set(s_cui_property_value * property_value, s_player_configuration const * value);
extern bool cui_property_value_get(s_cui_property_value const * property_value, s_player_configuration const ** out_value);

/* ---------- globals */

/* ---------- public code */

inline void cui_property_value_set(s_cui_property_value * property_value, s_player_configuration const * value)
{
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_player_configuration_ptr_property.h"
    assert_tag_debug_untracked_jul_11_2011(39, property_value);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
    property_value->type = _cui_property_type_player_configuration_ptr;
    *reinterpret_cast<s_player_configuration const **>(property_value->storage) = value;
}

#endif // __CUI_PLAYER_CONFIGURATION_PTR_PROPERTY_H__

