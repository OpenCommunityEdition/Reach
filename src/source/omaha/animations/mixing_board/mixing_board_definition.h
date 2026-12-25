#ifndef __MIXING_BOARD_DEFINITION_H__
#define __MIXING_BOARD_DEFINITION_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"

/* ---------- constants */

enum e_mixing_board_definition_list
{
    k_biped_mixing_board_definition = 0,
    k_vehicle_mixing_board_definition,
    k_giant_mixing_board_definition,
    k_data_driven_mixing_board_definition,
    k_total_mixing_board_definitions
};

enum
{
    k_maximum_components_per_type = 12
};

enum e_mixing_board_component_type
{
    _mixing_board_slider = 0,
    _mixing_board_animation_channel,
    _mixing_board_auxilary_channel,
    _mixing_board_aiming_channel,
    _mixing_board_facial_animation_channel,
    _mixing_board_pose_blend_channel,
    k_total_mixing_board_component_types,
    k_mixing_board_first_component_type = _mixing_board_slider,
    k_mixing_board_last_component_type = _mixing_board_pose_blend_channel
};

/* ---------- definitions */

class c_animation_manager;

class c_mixing_board_component_data
{
public:
    c_mixing_board_component_data(long component_offset, long component_count);

    long offset;
    long count;
};

struct s_mixing_board_component_titles
{
    char const * title[k_maximum_components_per_type];
};

class c_mixing_board_definition
{
public:
    long get_total_size(void) const;
    long get_component_type_count(long component_type) const;
    long get_component_type_offset(long component_type) const;
    bool validate_component_index(long component_type, long component_index) const;
    long get_component_offset(long component_type, long component_index) const;
    char const * get_component_name(long component_type, long component_index) const;

    char const * m_name;
    long m_total_size;
    void (* setup_function)(c_animation_manager * animation_manager);
    void (* reset_interpolators_function)(long object_index, c_animation_manager * animation_manager);
    void (* locate_auxilary_animations_function)(long object_index, c_animation_manager * animation_manager, void * context);
    c_mixing_board_component_data m_component_data[k_total_mixing_board_component_types];
    s_mixing_board_component_titles component_name[k_total_mixing_board_component_types];
};

/* ---------- prototypes */

extern c_mixing_board_definition const * get_mixing_board_definition(long index);
extern e_mixing_board_component_type operator++(e_mixing_board_component_type & component_type, int);

/* ---------- globals */

extern long g_mixing_board_component_sizes[k_total_mixing_board_component_types];
extern c_mixing_board_definition g_mixing_board_definition_list[k_total_mixing_board_definitions];

/* ---------- public code */

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\animations\\mixing_board\\mixing_board_definition.h"

inline c_mixing_board_component_data::c_mixing_board_component_data(long component_offset, long component_count) :
    offset(component_offset),
    count(component_count)
{
    assert_tag_debug_untracked_jul_11_2011(61, count>=0 && count<k_maximum_components_per_type);
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __MIXING_BOARD_DEFINITION_H__

