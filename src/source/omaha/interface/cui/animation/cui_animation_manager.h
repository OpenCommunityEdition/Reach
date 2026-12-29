#ifndef __CUI_ANIMATION_MANAGER_H__
#define __CUI_ANIMATION_MANAGER_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\animation\cui_active_animation_collection.h"
#include "omaha\tag_files\string_ids.h"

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

inline c_cui_animation_manager::c_cui_animation_manager(void) :
    m_animations()
{
}

inline bool c_cui_animation_manager::is_active(long name) const
{
    enum
    {
        k_string_id_empty_string = 0
    };
    assert_decomp(name != k_string_id_invalid && name != k_string_id_empty_string, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/animation/cui_animation_manager.h", 104);
    return m_animations.find(name) != m_animations.end();
}

#endif // __CUI_ANIMATION_MANAGER_H__
