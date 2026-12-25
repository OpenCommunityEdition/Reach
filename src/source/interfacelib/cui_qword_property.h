#pragma once
#ifndef __CUI_QWORD_PROPERTY_H__
#define __CUI_QWORD_PROPERTY_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

enum e_cui_property_type;
struct s_cui_property_value;

/* ---------- prototypes */

extern bool qword_property_can_convert_from(enum e_cui_property_type type);
extern bool qword_property_convert_from(struct s_cui_property_value const * source, struct s_cui_property_value * destination);
extern bool qword_property_to_string(struct s_cui_property_value const * value, wchar_t * buffer, unsigned int buffer_length);
extern void cui_property_value_set_qword(struct s_cui_property_value * value, unsigned __int64 qword_value);
extern void cui_property_value_set(struct s_cui_property_value * value, unsigned __int64 qword_value);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_QWORD_PROPERTY_H__

