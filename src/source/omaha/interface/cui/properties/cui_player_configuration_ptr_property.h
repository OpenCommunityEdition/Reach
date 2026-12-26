#ifndef __CUI_PLAYER_CONFIGURATION_PTR_PROPERTY_H__
#define __CUI_PLAYER_CONFIGURATION_PTR_PROPERTY_H__
#pragma once

/* ---------- headers */

#include "omaha\interface\cui\cui_property_editor.h"

/* ---------- constants */

/* ---------- definitions */

struct s_player_configuration;

/* ---------- prototypes */

extern void cui_property_value_set(s_cui_property_value * property_value, s_player_configuration const * value);
extern bool cui_property_value_get(s_cui_property_value const * property_value, s_player_configuration const ** out_value);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_PLAYER_CONFIGURATION_PTR_PROPERTY_H__

