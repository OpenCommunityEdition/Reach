#pragma once
#ifndef __CUI_ARGB_COLOR_PROPERTY_H__
#define __CUI_ARGB_COLOR_PROPERTY_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

enum e_cui_property_type;

struct s_cui_property_value;
union argb_color;

/* ---------- prototypes */

extern bool cui_argb_color_property_to_string(struct s_cui_property_value const * value, wchar_t * buffer, unsigned int buffer_length);
extern bool cui_argb_color_property_from_string(wchar_t const * string, unsigned int string_length, struct s_cui_property_value * value);
extern bool argb_color_property_can_convert_from(enum e_cui_property_type type);
extern bool argb_color_property_convert_from(struct s_cui_property_value const * source, struct s_cui_property_value * destination);

extern void cui_property_value_get_argb_color(struct s_cui_property_value const * value, union argb_color * color);
extern void cui_property_value_set_argb_color(struct s_cui_property_value * value, union argb_color const * color);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_ARGB_COLOR_PROPERTY_H__
