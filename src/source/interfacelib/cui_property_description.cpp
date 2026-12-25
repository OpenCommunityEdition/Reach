#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\cui_property_description.cpp"
/* ---------- headers */

#include "interfacelib\cui_property_description.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool cui_property_description_compare_sort(void const *a, void const *b, void const *context)
{
	s_cui_property_description const *description_a = static_cast<s_cui_property_description const *>(a);
	s_cui_property_description const *description_b = static_cast<s_cui_property_description const *>(b);

	return description_a->name > description_b->name;
}

long cui_property_description_compare_search(void const *a, void const *b, void const *context)
{
	s_cui_property_description const *description_a = static_cast<s_cui_property_description const *>(a);
	s_cui_property_description const *description_b = static_cast<s_cui_property_description const *>(b);

	return description_a->name - description_b->name;
}

/* ---------- private code */

