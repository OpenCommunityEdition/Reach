#pragma once
#ifndef __CUI_BOOL_PROPERTY_H__
#define __CUI_BOOL_PROPERTY_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

enum e_cui_property_type;
struct s_cui_property_value;

/* ---------- prototypes */

extern bool bool_property_can_convert_from(enum e_cui_property_type type);
extern bool bool_property_convert_from(struct s_cui_property_value const * source, struct s_cui_property_value * destination);
extern bool bool_property_to_string(struct s_cui_property_value const * value, wchar_t * buffer, unsigned int buffer_length);
extern bool cui_property_value_get(struct s_cui_property_value const * property_value, bool * out_value);
extern void cui_property_value_set(struct s_cui_property_value * property_value, bool value);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_BOOL_PROPERTY_H__
