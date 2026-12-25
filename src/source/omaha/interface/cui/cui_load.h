#ifndef __CUI_LOAD_H__
#define __CUI_LOAD_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void cui_property_value_set_bool(struct s_cui_property_value * value, bool bool_value);
extern void cui_property_value_set_long(struct s_cui_property_value * value, long long_value);
extern void cui_property_value_set_real(struct s_cui_property_value * value, float real_value);
extern void cui_property_value_set_argb_color(struct s_cui_property_value * value, union argb_color const * argb_color_value);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_LOAD_H__

