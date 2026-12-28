#ifndef __CUI_QWORD_PROPERTY_H__
#define __CUI_QWORD_PROPERTY_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_cui_property_value;

/* ---------- prototypes */

extern void cui_property_value_set(s_cui_property_value * property_value, unsigned __int64 value);

extern bool cui_property_value_get(s_cui_property_value const * property_value, unsigned __int64 * out_value);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_QWORD_PROPERTY_H__

