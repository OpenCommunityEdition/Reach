#ifndef __CUI_ARGB_COLOR_PROPERTY_H__
#define __CUI_ARGB_COLOR_PROPERTY_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

struct s_cui_property_value;
union argb_color;
extern void cui_property_value_set(s_cui_property_value * property_value, argb_color const & value);
extern bool cui_property_value_get(s_cui_property_value const * property_value, argb_color * out_value);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_ARGB_COLOR_PROPERTY_H__

