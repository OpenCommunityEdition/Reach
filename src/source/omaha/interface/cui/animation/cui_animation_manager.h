#ifndef __CUI_ANIMATION_MANAGER_H__
#define __CUI_ANIMATION_MANAGER_H__
#pragma once

/* ---------- headers */

#include "omaha\interface\cui\animation\cui_active_animation_collection.h"

/* ---------- constants */

/* ---------- definitions */

struct s_cui_animation_component_definition;
class c_cui_property_animator;

class c_cui_animation_manager
{
public:
    c_cui_animation_manager(void);

    bool any_active(void) const;
    bool is_active(long name) const;
    bool start(
        long name,
        struct s_cui_animation_component_definition const * definition,
        unsigned long start_milliseconds,
        bool allow_looping,
        bool auto_stop);
    bool restart(
        long name,
        unsigned long start_milliseconds,
        bool allow_looping,
        bool auto_stop);
    bool start_or_restart(
        long name,
        struct s_cui_animation_component_definition const * definition,
        unsigned long start_milliseconds,
        bool allow_looping,
        bool auto_stop);
    bool stop(long name);
    void prepare_frame(unsigned long current_milliseconds);
    void animate(
        unsigned long current_milliseconds,
        class c_cui_property_animator * const * animators,
        unsigned int animator_count);

private:
    c_cui_active_animation_collection m_animations;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_ANIMATION_MANAGER_H__
