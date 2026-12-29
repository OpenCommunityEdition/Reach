#ifndef __CUI_EMBLEM_INFO_PROPERTY_H__
#define __CUI_EMBLEM_INFO_PROPERTY_H__
#pragma once

/* ---------- headers */

#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\cui_property_editor.h"
#include "omaha\objects\emblems.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

struct s_cui_property_value;
struct s_emblem_info;
extern void cui_property_value_set(s_cui_property_value * property_value, s_emblem_info const & value);

/* ---------- globals */

/* ---------- public code */

inline void cui_property_value_set(s_cui_property_value * property_value, s_emblem_info const * emblem_info)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_emblem_info_property.h", 56);
    assert_decomp(emblem_info, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_emblem_info_property.h", 57);
    property_value->type = _cui_property_type_emblem_info;
    *reinterpret_cast<s_emblem_info *>(property_value->storage) = *emblem_info;
}

inline void cui_property_value_set(s_cui_property_value * property_value, s_emblem_info const & emblem_info)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_emblem_info_property.h", 43);
    property_value->type = _cui_property_type_emblem_info;
    memcpy(property_value->storage, &emblem_info, sizeof(s_emblem_info));
}

inline bool cui_property_value_get(s_cui_property_value const * property_value, s_emblem_info * out_emblem_info_value)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_emblem_info_property.h", 27);
    assert_decomp(property_value->type == _cui_property_type_emblem_info, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_emblem_info_property.h", 28);
    assert_decomp(out_emblem_info_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_emblem_info_property.h", 29);
    memcpy(out_emblem_info_value, property_value->storage, sizeof(s_emblem_info));
    return true;
}

#endif // __CUI_EMBLEM_INFO_PROPERTY_H__

