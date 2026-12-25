#pragma once
#ifndef __ANIMATION_GRAPH_H__
#define __ANIMATION_GRAPH_H__

/* ---------- headers */

#include "omaha\animations\animation_id.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

class c_animation_data;
class c_animation_graph_search_cache;
class c_animation_set;
class c_model_animation;
struct s_animation_graph_node;

struct s_additional_node_data
{
    long node_name;
    real_orientation default_orientation;
    real_point3d minimum_bounds;
    real_point3d maximum_bounds;
};

class c_weapon_type
{
public:
    c_animation_set const * find_set(long set_name) const;
};

class c_weapon_class
{
public:
    c_weapon_type const * find_type(long type_name) const;
};

class c_animation_mode
{
public:
    c_weapon_class const * find_class(long class_name) const;
};
class suspension_animation_iterator;

class c_model_animation_graph
{
public:
    static c_model_animation_graph * get_writable(long graph_index);
    c_model_animation * get_local_writable_animation(long animation_index);
    short get_node_count(void) const;
    s_animation_graph_node * get_node(long node_index) const;
    s_additional_node_data const * get_additional_node_data(long node_index) const;
    bool get_animation_data(c_animation_id animation_id, c_animation_data * animation_data) const;
    bool get_local_animation_data(c_model_animation const * animation, c_animation_data * animation_data) const;
    c_animation_mode const * find_mode(long mode_name, c_animation_graph_search_cache * search_cache) const;
    static c_model_animation_graph const * get(long graph_index);
    bool find_next_vehicle_suspension(suspension_animation_iterator * iterator) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ANIMATION_GRAPH_H__

