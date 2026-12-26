#pragma once
#ifndef __WIDGETS_H__
#define __WIDGETS_H__

/* ---------- headers */

#include "omaha\objects\widgets\widget_types.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void widget_type_new_on_object(long object_index, short widget_type, long definition_index);
extern long object_get_first_widget(long object_index);
extern long widget_get_next_widget(long widget_index);
extern void widget_get_type_data(long widget_index, long * out_widget_type, long * out_type_datum_index);
extern void widget_transfer_objects(long widget_index, long old_object_index, long new_object_index);

/* ---------- globals */

/* ---------- public code */

#endif // __WIDGETS_H__

