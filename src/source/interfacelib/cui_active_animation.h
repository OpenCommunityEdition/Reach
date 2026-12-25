#pragma once
#ifndef __CUI_ACTIVE_ANIMATION_H__
#define __CUI_ACTIVE_ANIMATION_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_cui_active_animation
{
public:
	long get_name() const;
};

/* ---------- prototypes */

bool cui_active_animation_compare_sort(void const *a, void const *b, void const *context);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_ACTIVE_ANIMATION_H__

