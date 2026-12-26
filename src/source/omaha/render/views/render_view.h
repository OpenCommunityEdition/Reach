#pragma once
#ifndef __RENDER_VIEW_H__
#define __RENDER_VIEW_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_world_view
{
public:
    c_world_view(void);

private:
    bool m_using_stored_cluster;
    unsigned char m_stored_cluster[3];
};

/* ---------- prototypes */

extern void render_debug_frame_render(void);

/* ---------- globals */

extern bool render_debug_pix_events;

/* ---------- public code */

#endif // __RENDER_VIEW_H__

