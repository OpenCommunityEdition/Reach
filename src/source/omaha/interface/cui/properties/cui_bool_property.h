#ifndef __CUI_BOOL_PROPERTY_H__
#define __CUI_BOOL_PROPERTY_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_cui_property_value;

/* ---------- prototypes */

bool cui_property_value_get(s_cui_property_value const * property_value, bool * out_value);
void cui_property_value_set(s_cui_property_value * property_value, bool value);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_BOOL_PROPERTY_H__

