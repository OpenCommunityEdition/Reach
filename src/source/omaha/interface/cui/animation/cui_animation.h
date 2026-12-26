#pragma once
#ifndef __CUI_ANIMATION_H__
#define __CUI_ANIMATION_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_cui_animation_component_definition;
class c_cui_property_animator;

/* ---------- prototypes */

extern void cui_component_animation_animate(
    struct s_cui_animation_component_definition const * definition,
    unsigned long start_milliseconds,
    unsigned long current_milliseconds,
    bool allow_looping,
    class c_cui_property_animator * const * animators,
    unsigned int animator_count,
    bool * out_finished,
    bool * out_looping);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_ANIMATION_H__
