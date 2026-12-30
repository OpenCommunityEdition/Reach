#pragma once
#ifndef __PLAYER_MODEL_COLOR_LIST_DATA_COMPONENT_H__
#define __PLAYER_MODEL_COLOR_LIST_DATA_COMPONENT_H__

/* ---------- headers */

#include "omaha\game\player_configuration.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\math\color_math.h"

/* ---------- constants */

/* ---------- definitions */

typedef c_enum<e_controller_index, short, k_no_controller, k_any_controller> t_color_list_controller_index;
typedef c_enum_no_init<e_player_color_index, char, k_player_color_index_none, k_player_color_index_count> t_player_color_index_enum;

class c_player_model_color_list_data_component : public c_cui_object_component
{
public:
    c_player_model_color_list_data_component(void);
    c_player_model_color_list_data_component(c_player_model_color_list_data_component const & other);

    t_color_list_controller_index get_driving_controller_index(void) const;
    void set_driving_controller_index(t_color_list_controller_index driving_controller_index);
    s_player_configuration const * get_player_configuration(void) const;
    void set_player_configuration(s_player_configuration const * player_configuration);
    long get_color_count(void) const;
    t_player_color_index_enum get_color_index(long index) const;
    void get_color_rgb(long index, argb_color * out_rgb) const;
    long get_visor_color_count(void) const;
    t_player_color_index_enum get_visor_color_index(long index) const;
    void get_visor_color_rgb(long index, argb_color * out_rgb) const;
    bool get_visor_color_locked(long index) const;
    bool get_visor_color_new(long index) const;
    long get_initial_primary_color_index(void) const;
    long get_initial_secondary_color_index(void) const;
    long get_initial_tertiary_color_index(void) const;
    long get_initial_visor_color_index(void) const;

private:
    enum
    {
        k_max_colors = 32,
    };

    struct s_color_entry
    {
        t_player_color_index_enum color_index;
        argb_color rgb;
        bool locked;
        bool is_new;
    };

    void update_items(void);
    void clear_items(void);
    void update_color(void);
    void update_visor_color(void);
    void update_initial_indices(void);
    void add_color(e_player_color_index color_index);
    void add_visor_color(e_player_color_index color_index, bool locked, bool is_new);

    long m_color_count;
    s_color_entry m_colors[k_max_colors];
    long m_visor_color_count;
    s_color_entry m_visor_colors[k_max_colors];
    e_controller_index m_driving_controller_index;
    s_player_configuration m_player_configuration;
    long m_initial_primary_color_index;
    long m_initial_secondary_color_index;
    long m_initial_tertiary_color_index;
    long m_initial_visor_color_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_MODEL_COLOR_LIST_DATA_COMPONENT_H__

