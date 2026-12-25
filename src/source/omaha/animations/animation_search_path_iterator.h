#pragma once
#ifndef __ANIMATION_SEARCH_PATH_ITERATOR_H__
#define __ANIMATION_SEARCH_PATH_ITERATOR_H__

/* ---------- headers */

class c_animation_graph_search_cache;
class c_animation_mode;
class c_animation_set;
class c_model_animation_graph;
class c_weapon_class;
class c_weapon_type;

/* ---------- constants */

enum e_animation_path_string_id
{
    _animation_path_string_id_invalid = -1,
    _animation_path_string_id_empty = 0,
    _animation_path_string_id_any = 0xFF,
};

enum e_animation_path_iteration_bit
{
    _animation_path_set_bit = 0,
    _animation_path_weapon_type_bit,
    _animation_path_weapon_class_bit,
    _animation_path_mode_bit,
    k_animation_path_iteration_bit_count,
};

/* ---------- definitions */

class c_animation_graph_universal_path_iterator
{
public:
    c_animation_graph_universal_path_iterator(void);
    c_animation_graph_universal_path_iterator(long mode, long weapon_class, long weapon_type, long set);
    c_animation_graph_universal_path_iterator(long object_index);

    void initialize(long object_index);
    void initialize(long mode, long weapon_class, long weapon_type, long set);
    void reset(void);
    bool next(long * result_mode, long * result_weapon_class, long * result_weapon_type, long * result_set, long valid_path_flags);

private:
    void advance(bool mode_valid, bool weapon_class_valid, bool weapon_type_valid);

    long m_desired_mode;
    long m_desired_weapon_class;
    long m_desired_weapon_type;
    long m_desired_set;
    long m_current_mode;
    long m_current_weapon_class;
    long m_current_weapon_type;
    long m_current_set;
    long m_iteration_flags;
};

class c_animation_search_path_iterator
{
public:
    c_animation_search_path_iterator(c_model_animation_graph const * graph, c_animation_graph_search_cache * search_cache, long mode, long weapon_class, long weapon_type, long set);

    c_weapon_class const * get_next_weapon_class(long * result_mode, long * result_weapon_class);
    c_animation_set const * get_next_animation_set(long * result_mode, long * result_weapon_class, long * result_weapon_type, long * result_set);

private:
    c_animation_graph_universal_path_iterator m_path_iterator;
    c_model_animation_graph const * m_graph;
    c_animation_graph_search_cache * m_search_cache;
    c_animation_mode const * m_desired_mode;
    c_animation_mode const * m_any_mode;
    c_weapon_class const * m_desired_weapon_class;
    c_weapon_class const * m_any_weapon_class;
    c_weapon_type const * m_desired_weapon_type;
    c_weapon_type const * m_any_weapon_type;
    long m_valid_path_flags;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ANIMATION_SEARCH_PATH_ITERATOR_H__

