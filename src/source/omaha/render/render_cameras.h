#pragma once
#ifndef __RENDER_CAMERAS_H__
#define __RENDER_CAMERAS_H__

/* ---------- definitions */

class c_player_view
{
public:
    static c_player_view * get_global_player_view(long player_window_index);

    unsigned char pad0[0xA24];
    float m_camera_move_distance;
};

#endif // __RENDER_CAMERAS_H__
