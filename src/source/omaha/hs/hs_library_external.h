#pragma once
#ifndef __HS_LIBRARY_EXTERNAL_H__
#define __HS_LIBRARY_EXTERNAL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void hs_object_create_anew(short object_name_index);
extern void hs_object_create_if_necessary(short object_name_index);
extern void hs_object_hide(long object_index, bool hide);
extern void hs_effect_new_from_object_marker(long effect_index, long object_index, long marker_name);

/* ---------- globals */

/* ---------- public code */

#endif // __HS_LIBRARY_EXTERNAL_H__

