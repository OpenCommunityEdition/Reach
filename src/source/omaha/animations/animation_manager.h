#pragma once
#ifndef __ANIMATION_MANAGER_H__
#define __ANIMATION_MANAGER_H__

/* ---------- definitions */

struct s_animation_state_change_settings
{
    s_animation_state_change_settings(void);
    ~s_animation_state_change_settings(void);

    long mode;
    long weapon_class;
    unsigned char m_unknown_08[0xB4];
};
class c_model_animation;
class c_facial_animation_channel;

class c_animation_manager
{
public:
    bool valid(void) const;
    bool active_channel_playing(void) const;
    bool state_channel_reached_last_frame(void) const;
    void clear_search_cache_function(void);
    long get_mixing_board_address(void) const;
    void get_current_settings(s_animation_state_change_settings * settings) const;
    c_model_animation const * get_active_animation(void) const;
    c_facial_animation_channel * get_mixing_board_facial_animation_channel(void) const;

private:
    unsigned char m_data[548];
};

#endif // __ANIMATION_MANAGER_H__
