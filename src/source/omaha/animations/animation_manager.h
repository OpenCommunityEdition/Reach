#pragma once
#ifndef __ANIMATION_MANAGER_H__
#define __ANIMATION_MANAGER_H__

#include "omaha\math\fixed_point_math.h"

/* ---------- definitions */

class c_model_animation_graph;
class c_mixing_board_slider;

struct s_animation_state_change_settings
{
    s_animation_state_change_settings(void);
    ~s_animation_state_change_settings(void);

    long mode;
    long weapon_class;
    unsigned char m_unknown_08[0xB4];
};
class c_model_animation;
class c_animation_channel;
class c_facial_animation_channel;

class c_animation_manager
{
public:
    bool valid(void) const;
    bool active_channel_playing(void) const;
    bool state_channel_reached_last_frame(void) const;
    void clear_search_cache_function(void);
    long get_mixing_board_address(void) const;
    long get_interpolation_mixing_board_address(void) const;
    c_short_fixed_unit get_slider_value_from_chain(c_mixing_board_slider const * slider) const;
    c_model_animation_graph const * get_graph(void) const;
    long get_node_count(void) const;
    void get_current_settings(s_animation_state_change_settings * settings) const;
    c_model_animation const * get_active_animation(void) const;
    c_animation_channel const * get_state_channel(void) const;
    c_facial_animation_channel * get_mixing_board_facial_animation_channel(void) const;

private:
    unsigned char m_data[548];
};

#endif // __ANIMATION_MANAGER_H__
