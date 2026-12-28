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

#endif // __CUI_PLAYER_IDENTIFIER_PROPERTY_H__

