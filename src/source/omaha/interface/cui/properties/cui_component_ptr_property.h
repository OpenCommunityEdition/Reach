#ifndef __CUI_COMPONENT_PTR_PROPERTY_H__
#define __CUI_COMPONENT_PTR_PROPERTY_H__
#pragma once

/* ---------- headers */

#include "omaha\interface\cui\cui_property_editor.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_component;
class c_input_event_component;
class c_screen_pipe_component;

/* ---------- prototypes */

extern void cui_property_value_set(s_cui_property_value * property_value, c_input_event_component * value);
extern bool cui_property_value_get(s_cui_property_value const * property_value, c_screen_pipe_component ** out_value);
extern void cui_property_value_set(s_cui_property_value * property_value, c_screen_pipe_component * value);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_COMPONENT_PTR_PROPERTY_H__

