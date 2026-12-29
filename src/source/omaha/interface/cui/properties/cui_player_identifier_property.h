#ifndef __CUI_PLAYER_IDENTIFIER_PROPERTY_H__
#define __CUI_PLAYER_IDENTIFIER_PROPERTY_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_cui_property_value;
struct s_player_identifier;

/* ---------- prototypes */

extern void cui_property_value_set(s_cui_property_value * property_value, s_player_identifier const & value);
extern bool cui_property_value_get(s_cui_property_value const * property_value, s_player_identifier * out_value);

/* ---------- globals */

/* ---------- public code */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\game\players.h"
#include "omaha\interface\cui\cui_property_editor.h"
#include <string.h>

inline void cui_property_value_set(s_cui_property_value * property_value, s_player_identifier const & player_identifier)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_player_identifier_property.h", 42);
    property_value->type = _cui_property_type_player_identifier;
    memcpy(property_value->storage, &player_identifier, sizeof(s_player_identifier));
}

inline bool cui_property_value_get(s_cui_property_value const * property_value, s_player_identifier * out_player_identifier_value)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_player_identifier_property.h", 26);
    assert_decomp(property_value->type == _cui_property_type_player_identifier, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_player_identifier_property.h", 27);
    assert_decomp(out_player_identifier_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_player_identifier_property.h", 28);
    memcpy(out_player_identifier_value, property_value->storage, 8);
    return true;
}

#endif // __CUI_PLAYER_IDENTIFIER_PROPERTY_H__

