#ifndef __CUI_REAL_PROPERTY_H__
#define __CUI_REAL_PROPERTY_H__
#pragma once

/* ---------- headers */

#include "omaha\interface\cui\cui_property_editor.h"

/* ---------- constants */

/* ---------- definitions */

struct s_cui_property_value;

/* ---------- prototypes */

bool cui_property_value_get(s_cui_property_value const * property_value, float * out_value);
void cui_property_value_set(s_cui_property_value * property_value, float value);
float cui_property_value_get_real(s_cui_property_value const * property_value);
void cui_property_value_set_real(s_cui_property_value * property_value, float value);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_REAL_PROPERTY_H__

