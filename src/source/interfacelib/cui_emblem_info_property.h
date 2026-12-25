#pragma once
#ifndef __CUI_EMBLEM_INFO_PROPERTY_H__
#define __CUI_EMBLEM_INFO_PROPERTY_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

enum e_cui_property_type;
struct s_cui_property_value;

/* ---------- prototypes */

extern bool emblem_info_property_can_convert_from(enum e_cui_property_type type);
extern bool emblem_info_property_convert_from(struct s_cui_property_value const * source, struct s_cui_property_value * destination);
extern bool emblem_info_property_to_string(struct s_cui_property_value const * value, wchar_t * buffer, unsigned int buffer_length);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_EMBLEM_INFO_PROPERTY_H__
