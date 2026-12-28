#pragma once
#ifndef __CUI_PROPERTY_DESCRIPTION_H__
#define __CUI_PROPERTY_DESCRIPTION_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_cui_property_description
{
	long name;
	long type;
	unsigned long flags;
	void * enum_table;
};

/* ---------- prototypes */

bool cui_property_description_compare_sort(void const *a, void const *b, void const *context);
long cui_property_description_compare_search(void const *a, void const *b, void const *context);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_PROPERTY_DESCRIPTION_H__

