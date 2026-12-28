#ifndef __CUI_CONST_WCHAR_PTR_PROPERTY_H__
#define __CUI_CONST_WCHAR_PTR_PROPERTY_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_cui_property_value;

/* ---------- prototypes */

extern void cui_property_value_set(s_cui_property_value * property_value, wchar_t const * value);

/* ---------- globals */

/* ---------- public code */

extern bool cui_property_value_get(s_cui_property_value const * property_value, wchar_t const ** out_value);

#endif // __CUI_CONST_WCHAR_PTR_PROPERTY_H__

