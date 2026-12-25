#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\cui_active_animation.cpp"
/* ---------- headers */

#include "interfacelib\cui_active_animation.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool cui_active_animation_compare_sort(void const *a, void const *b, void const *context)
{
	c_cui_active_animation const *active_animation_a = static_cast<c_cui_active_animation const *>(a);
	c_cui_active_animation const *active_animation_b = static_cast<c_cui_active_animation const *>(b);

	return active_animation_a->get_name() > active_animation_b->get_name();
}

/* ---------- private code */

