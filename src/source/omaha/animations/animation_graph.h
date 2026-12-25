#pragma once
#ifndef __ANIMATION_GRAPH_H__
#define __ANIMATION_GRAPH_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_model_animation;
struct s_animation_graph_node;

class c_model_animation_graph
{
public:
    static c_model_animation_graph * get_writable(long graph_index);
    c_model_animation * get_local_writable_animation(long animation_index);
    s_animation_graph_node * get_node(long node_index) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ANIMATION_GRAPH_H__

